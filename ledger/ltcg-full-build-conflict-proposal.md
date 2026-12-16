# 工具链冲突提案 2：LTCG（`/GL` + `/LTCG`）全程序验证模式

> 状态：**待人类裁决，未实施任何工具链改动**。
> 依据 AGENTS.md §2/§8：不得自行改编译器/flags；认为必须改 → 写 conflict proposal 等裁决。

## 提案

在不改变当前默认 P1（v142 单函数编译，`/MT /O2 /GS- /Oy-`）的前提下，新增一个**仅用于候选验证**的 LTCG 模式：

- 以完整 TU 或小型链接单元编译（`/GL`），再用 `link.exe /LTCG` 链接；
- 链接后按 `//@witness` 地址从最终 `.text` 提取函数字节，替换当前「单函数 `/c` 后取 `.text`」的路径；
- 只在候选函数需要跨函数寄存器约定时启用，不改变默认 P1 计数和工具链锁定值。

## 支持证据：TH16 同源构建的 LTCG 事实

同工作区 `D:\Windows\GreenSweet\Game\Tasks\thvip\th16` 是已完成的 TH16 匹配反编译：

- `README.md`：编译器 MSVC 19.10.25017（v141），链接为 **full `/LTCG` + `/OPT:NOICF`**；
- `docs/findings.md`：记录 LTCG 会改变跨函数寄存器约定、帧对齐、保留未使用栈槽、内联/不内联决策；
- `src/decomp.h` 有 `LTCG_VECTORCALL`、`HARNESS_CALLED`、`DECOMP_NOINLINE` 等用于复现 LTCG 约定的宏。

这些都说明「只看单个函数、只给 extern 声明」无法得到原始编译器所见的信息。

## TH185 中直接对应 LTCG 的残差

### 1. 跨 call 继续使用 volatile 寄存器

- `0x45E0A0`（88B）：目标在 `call 0x48a4a0` / `call 0x48a880` 后继续用 `edx` 保存全局对象；单函数编译只能把全局对象放 `esi`。
- `0x48A7D0` / `0x48A810` / `0x417B70`：目标在 `call 0x48a880` 后继续用 `eax` 作为 node 指针；当前为了字节匹配把 callee 写成返回 `Node*` 的假接口。实际 callee `0x48A880` 已在 Batch39 匹配为 `Markable::unmark()`（void，不修改 eax），说明原版编译器/链接器知道该 callee 不破坏 eax。
- `0x417BB0` / `0x41C920`（163B）：目标为 `push ecx` 帧 + `esi` 指针、`edi` 计数、`ebx` manager；单函数编译的寄存器角色和 spill 不同。

### 2. 浮点参数直接走 xmm，而上层调用可见性不同

- `0x4048F0` / `0x404930` / `0x404970`（`sqrtf`/`tanf`/`atan2f` wrapper）：目标把 float 实参放在 `xmm0`/`xmm1`；v142/v141 的普通 cdecl、显式 `__vectorcall`、`__m128` 形式都会把实参放栈上（`movss xmm0,[ebp+8]`）。
- 这与 TH16 `ZunMath` 的 wrapper 语义相同；TH16 用 LTCG 全程序构建，可让这些函数得到 `LTCG_VECTORCALL`/自定义寄存器约定。

### 3. 其它疑似版本/LTCG 残差

- `0x48FB43`（129B WinAPI loader）：`/O1` 源 130B 与目标前缀一致，只多 noreturn 调用后的尾部 `cc`（`function_extent` 不取该 `cc`）。
- `0x490571`（32B）：同类「noreturn 调用后尾部 `cc` 被 extent 排除」。
- `0x4915B2`（51B）：源与目标基本一致，但 G3 因共享返回块回跳多报 1 个循环，暂不能收。
- `0x428050/0x440800/0x440B50`、`0x405930`、`0x49E2D2` 等的 1 字节/寄存器角色差异，也符合「编译器/链接器全局决策」而非源码缺口。

### 4. 新表达式 / 参数常量 / 寄存器选择残差（第 184–190 轮补充）

- `0x0046BED0` `TitleInf::create`（目标 110B）：目标 `new TitleInf` 后无空指针检查，带 `push ebp/mov ebp,esp/push ecx` 帧并把分配结果写入 `[ebp-4]`（未见 load），结尾 `mov esp,ebp`；v142 `new` 源 108B（有 `test eax; je` 空指针分支，无帧、无 spill），raw alloc+construct 源 100B。
- `0x0048C060` `CStreamingSound` 构造（目标 90B）：源基类参数第三参为常量 `1`，目标基类调用实际 `push ecx`（this）；并带局部帧、this 溢出 `[ebp-4]`、`mov esp,ebp`；v142 对应写法为 84B（this）或 85B（字面量 `1`），无帧。
- `0x0048BF60` `CSound::SetVolume`（目标 114B）：目标在非零分支先加载 `m_apDSBuffer`，调用形态 `push eax(volume); push ecx(buffer); call [edx+0x3c]`、else 直接 `push -10000`；v142 同源要么把数组指针提升出分支（111B）、要么把 volume+5000 提前并交换 buffer/vtable 寄存器（116B）。
- `0x00424490` `StageInner::set_sky_interp`（目标 172B）：`ZunTimer::reset` 的 control 变量目标用 `edx`（`test dl,1`），v142/v141/v143 均用 `eax`（`test al,1`），171B vs 172B。
- `0x00463650` `ZunTimer::set(60)`（目标 81B）：同上，目标用 `edx`，v142/v141/v143 均用 `eax`，80B vs 81B。
- `0x00467BF0` `ReplayManager::set_end_stage`（目标 78B）：指令与分支已一致，目标多 `push ecx` 帧与两处 `mov esp,ebp`；v142 73B（无帧）。
- 注：`0x00401150` / `0x00401200`（`register_on_tick/draw`，目标 171B）已实测 **v143 MATCH**，归入工具链版本提案，不归 LTCG。

这些残差都指向「跨函数可见性 / 全局寄存器分配 / LTCG 优化」而非单函数源码缺失，支持本提案的验证模式。

## 若获批的最小实现路径

1. 新增只读校验脚本（如 `tools/check_bytes_ltcg.py`）或 `check_bytes.py` 的显式 `--ltcg` 模式；
2. 编译单元包含目标函数及其真实 callee/caller（必要时引入 TH16 式 `src/harness/` 或 `src/stub/` 的等价物）；
3. 用 v142（或经批准的 v141/v143）`/GL` 编译、`link /LTCG` 后，按地址从最终 exe 提取函数字节；
4. 默认 P1 不变，LTCG 模式只作为候选证据；先验证 `0x45E0A0`、`0x417BB0`、`0x4048F0/404930/404970` 等 5–8 个残差是否转 MATCH。

## 当前状态

- 本提案**未改动**任何 `tools/`、`toolchain.lock` 或 `src/`；
- 当前 P1 保持 **395 / 419（94.3%）**，DIFF 24；
- 等待人类决定是否允许扩展 LTCG 校验模式。
