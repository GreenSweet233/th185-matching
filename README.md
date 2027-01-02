# th185-matching

![AI Slop](https://img.shields.io/badge/AI_Slop-FF0000?style=flat-square)

> ⚠️ **AI Slop 标识**：本仓库的源码、文档与提交记录由 AI 代理大量生成，可能包含错误、幻觉或低质量内容，请自行核实后使用。

> 東方言 project 第 18.5 作 *弾幕狂々の黒市場* (TH185) 的**字节级匹配反编译**。
>
> 与 [`th185`](https://github.com/GreenSweet233/th185)（功能还原）**独立**：
> `th185` 追求可读、行为等价的 C++ 重写；本仓库追求编译产物与原版**逐字节相同**。

---

## 当前状态

| 指标 | 值 |
|---|---|
 | 已匹配函数（P1） | **1074 / 1074**（100%；含 Batch163-174 共 307 个、Batch175 的 2 个、Batch176 的 1 个、Batch177 的 4 个、Batch178 的 2 个、Batch179 的 1 个、Batch180 的 1 个、Batch181 的 4 个、Batch182 的 1 个、Batch183 的 57 个与 Batch184 的 2 个与 Batch185 的 1 个与 Batch187 的 1 个 vtable 槽目标与 Batch188 的 1 个 call 目标与 Batch189 的 1 个与 Batch190 的 1 个 vtable 槽目标）|
 | 二进制函数覆盖 | **674 / 1675**（40.2388%，G2 call 目标口径；P1 字节匹配 1074/1074）|
| 门禁 PASS | G1 / G3 / G4 / G6（G4 的 clang-format 仍 UNAVAILABLE，如实标）|
| 门禁 FAIL | 无 |
| 门禁 INCOMPLETE | G2 / G5 |
| 行为验证（G2+）| 51 / 51 PASS |

详见 [`docs/STATUS.md`](docs/STATUS.md)（现状与决策）、[`docs/CANDIDATE-MAP.md`](docs/CANDIDATE-MAP.md)（候选构成）和 [`ledger/unresolved.md`](ledger/unresolved.md)（U5–U30）。

---

## 快速开始

### 1. 准备原版二进制

原版 `th185.exe` **不入库**（版权 + 体积）。三种提供方式，按优先级：

```
① 命令行参数    python tools/check_bytes.py --exe /path/to/th185.exe
② 环境变量      set TH185_EXE=D:\path\to\th185.exe
③ 仓库内文件    orig/th185.exe
④ 本地配置      local.target.json 里的 { "gameDir": "..." }
```

校验：SHA-256 见 `toolchain.lock` 的 `target.sha256`。

### 2. 准备编译器

```
MSVC v142 19.29.30159 (x86)
解压到 D:\MSVC142\14.29.30133
```

**不需要安装器、不需要管理员权限** —— 微软把工具集打包成 `.vsix` 放在
`C:\ProgramData\Microsoft\VisualStudio\Packages`，解压即用。
详见 `evidence/P1-first-byte-match.json` 的 `packages_needed`。

还需要 Windows SDK 的 UCRT 头（`math.h` 在那里，不在 MSVC 工具集里）：
```
C:\Program Files (x86)\Windows Kits\10\Include\10.0.19041.0\ucrt
```

### 3. 跑验证

```bash
python tools/check_types.py       # G1 类型一致性
python tools/check_witness.py     # G2 二进制见证（覆盖率）
python tools/check_structure.py   # G3 结构对齐
python tools/check_style.py       # G4 风格
python tools/check_stability.py   # G5 扰动稳定
python tools/check_evidence.py    # G6 独立证据
python tools/check_bytes.py       # P1 逐字节比对  ← 本仓库的核心
python tools/check_behavior.py    # G2+ 执行原版机器码比对
```

---

## 为什么需要两个额外的验证器

原规约的 G1-G6 是**静态门槛**，只查「形式对不对」。实测发现不够：

| 层次 | 验证器 | 查什么 |
|---|---|---|
| 形式 | G1-G6 | 反汇编见证、结构、签名、风格 |
| **语义** | **G2+** | 用 unicorn 执行**原版机器码**，与独立 Python 重算比对 |
| **产出** | **P1** | 编译源码，与 `.text` **逐字节**比对 |

**证据**：曾经有 9 个函数 G1/G2/G3/G4/G6 全过、G2+ 全过，但**字节 0% 匹配**。
三者缺一不可。

---

## 五条 MSVC 代码生成规则（全部实测得出）

| # | 规则 | 证据 |
|---|---|---|
| 1 | **`/Oy-` 保留栈帧** | `/O2` 默认省略帧指针；`/Od` 引入多余局部变量；`/Ob0` 无效。只有 `/Oy-` 精确命中 |
| 2 | **12 字节聚合类型必须 struct 整体赋值** | 逐字段 3 条 `mov`（18 字节）；整体赋值触发 SSE2 `movq`+`mov` |
| 3 | **返回 `int` 与 `bool` 走不同路径** | `int` → `xor eax,eax`+`cmp [mem],eax`；`bool` → `cmp [mem],0`。判据：有无 `33c0` |
| 4 | **只有宏能让偏移折叠进 disp8** | `inline` → `add eax,[ebp+0xC]`；`template` → `add eax,0x44`；**只有 `#define` 生成 `[ecx+0x44]`** |
| 5 | **优化级可能是 `/Os` 而非 `/O2`** | `pop ecx` vs `add esp,4` 是优化级差异，不是版本差异 |

## 最大发现：SSE 不是 float

```asm
原版: f30f1001c3   movss xmm0,[ecx]    ← SSE 返回
我们: d901c3       fld  dword [ecx]    ← x87 返回（MSVC 对 float 的默认）
```

**根因**：原版返回类型是 `__m128`，不是 `float`。
MSVC x86 上用 x87 栈返回 float，**只有返回 `__m128` 才走 XMM0**。

```cpp
__m128 __fastcall f(void* self, void* unused_edx) {
    return _mm_load_ss(FLOAT_AT(self, 0x44));
}
```

---

## 仓库结构

```
src/         字节匹配源码（117 个 .cpp，7671 行）
include/     头文件（118 个 .hpp，6248 行；含 ZunAsm185.hpp 的 ZUN x87 sincos 宏）
tools/       17 个验证/工作流脚本 + 公共库（约 6500 行）
evidence/    每次发现的证据（37 个 JSON）
docs/        STATUS.md（现状与决策）+ MATCHED.md（函数分类清单）
ledger/      违规登记 + 冲突提案 + unresolved
types/       全局类型表（db.json / lock.json）
orig/        原版二进制占位（不入库）
```

---

## 诚实边界

**这个仓库不追求「还原原始源码」** —— 编译是多对一映射，字节一致 ≠ 原像唯一。

> 2026-12-27 合并 `reverse/highaddr-20261227`（倒序高地址匹配 9 批）：以下按分支记录各轮历史口径；合并后 0x004A4C16 与 Batch142 重合已去重，去重后 P1 653/653；第 274 轮 Batch141Rev10 再增 0x004AABB0 → P1 654/654；第 275 轮 Batch146 再增 0x00494502 → P1 655/655；第 276 轮 Batch147 再增 0x00403090 → P1 656/656；第 277 轮 Batch148 再增 0x0049CE0F → P1 657/657；第 278 轮 Batch149 再增 0x00493FE0（12 路 switch 掩码表，/O2 /hotpatch）→ P1 658/658；第 279 轮 Batch150 解 U29 再增 0x00473650（基类/派生类构造链，/O2）→ P1 659/659；第 280 轮 Batch151/152 再增 0x0049BE34 与 0x0049BDC0（同形 10 路 switch 跳转表分派，/O1）→ P1 661/661；第 281 轮 Batch153 再增 0x004AB4D0（x87 atan2 名称字符串尾跳 thunk，/O2）→ P1 662/662；第 282 轮 Batch154 再增 0x0048FDEC（分配重试入口的带帧尾跳 thunk，/O2）→ P1 663/663；第 283 轮 Batch155 再增 0x00495FAE/0x004A764C/0x004A7C01/0x004AB1E0（int3 边界修正后露出的 8bff 尾跳 thunk，/O2 /hotpatch /arch:IA32）→ P1 667/667；第 284 轮 Batch156 再增 0x00490571/0x00494875（noreturn 调用尾部 cc 计入 extent 解 U22，/O2）→ P1 669/669；第 285 轮 Batch157 再增 0x004927F8（状态回调派发 + noreturn 尾部 cc，/O2）→ P1 670/670（40.00%）；第 286 轮 Batch158 再增 0x004A2311（带帧 5 参 noreturn 失败路径，/O1 /hotpatch /arch:IA32）→ P1 671/671（40.06%）；第 287 轮 Batch159 再增 0x00490B94（U24 尾部独立 noreturn 尾跳 thunk，5B /O2 /hotpatch /arch:IA32）→ P1 672/672，详见 `docs/STATUS.md`。第 288 轮 Batch160 再增 0x00492290（20B 状态计数器递减守卫，/O2 /GS- /Oy-；ret 后冷块 cc extent 修正）→ P1 673/673；第 291 轮 Batch161 再增 0x0046FAE0（74B 行尾跳过函数，与 0x00470FD0 逐字节相同，v143 /O2）→ P1 674/674；第 298 轮 Batch162 再增 0x0047FD20（39B 双输出指针 fsincos 极坐标缩放，ZUN_ASM_SINCOSMUL_PTRS，v142 /O2）→ P1 675/675；第 300 轮 Batch163 再增 217 个 vtable 槽目标（`.rdata` vtable 数组槽目标、13 种独立短形状，v142 /O2）→ P1 892/892，详见 `docs/STATUS.md`。
2026-12-27 第 273 轮（分支 reverse/highaddr-20261227）Batch141Rev9 新增 **1 个字节匹配函数**（P1 631→632，100%；二进制覆盖 632/1675 = 37.73%）：空对象 thiscall + 5 字段参数结构分发包装（0x4A402B），详见 evidence/B152-batch141rev9.json。2026-12-27 第 272 轮（分支 reverse/highaddr-20261227）Batch141Rev8 新增 **1 个字节匹配函数**（P1 630→631，100%；二进制覆盖 631/1675 = 37.67%）：CRT __get_entropy cookie 熵源混合（0x4904B8，对照 v142 gs_support.c 源码），详见 evidence/B151-batch141rev8.json。2026-12-27 第 271 轮（分支 reverse/highaddr-20261227）Batch141Rev7 新增 **1 个字节匹配函数**（P1 629→630，100%；二进制覆盖 630/1675 = 37.61%）：FILETIME→time64 转换（0x49D2DD，import 取时 + 0x4AAF60 __stdcall 除法助手），详见 `evidence/B150-batch141rev7.json`。2026-12-27 第 270 轮（分支 reverse/highaddr-20261227）Batch141Rev6 新增 **1 个字节匹配函数**（P1 628→629，100%；二进制覆盖 629/1675 = 37.55%）：分配重试循环 + noreturn 失败分支（0x48F6E1），详见 `evidence/B149-batch141rev6.json`。2026-12-27 第 269 轮（分支 reverse/highaddr-20261227）Batch141Rev5 新增 **2 个字节匹配函数**（P1 626→628，100%；二进制覆盖 628/1675 = 37.49%）：尾跳薄封装（0x49007F）、PE 节表查找（0x48F71F），详见 `evidence/B148-batch141rev5.json`。2026-12-27 第 268 轮（分支 reverse/highaddr-20261227）Batch141Rev4 新增 **1 个字节匹配函数**（P1 625→626，100%；二进制覆盖 626/1675 = 37.37%）：全局标志初始化 + TEB->PEB->Params 路径 + Interlocked 写回（0x4A11AF），详见 `evidence/B147-batch141rev4.json`。2026-12-27 第 267 轮（分支 reverse/highaddr-20261227）Batch141Rev3 新增 **2 个字节匹配函数**（P1 623→625，100%；二进制覆盖 625/1675 = 37.31%）：空对象 this 调用的栈临时包装（0x49E9AE/0x4A3CBB），详见 `evidence/B146-batch141rev3.json`。2026-12-27 第 266 轮（分支 reverse/highaddr-20261227）Batch141Rev2 新增 **4 个字节匹配函数**（P1 619→623，100%；二进制覆盖 623/1675 = 37.19%）：全局读屏障（0x49EE85）、noreturn 尾跳缓存重映射（0x49DF13）、malloc/free 薄封装（0x493374/0x49337F），详见 `evidence/B145-batch141rev2.json`。2026-12-27 第 265 轮（分支 reverse/highaddr-20261227）Batch141Rev 新增 **6 个字节匹配函数**（P1 613→619，100%；二进制覆盖 619/1675 = 36.96%）：高地址对象生命周期/引用计数/标志位辅助（0x4A4078/0x4A4135/0x4A4ABA/0x4A4C16/0x4A6B7E/0x4A90D4，均为 `_ReadBarrier()` 零开销屏障还原），详见 `evidence/B144-batch141rev.json`。2026-12-27 第 264 轮 Batch140 新增 **3 个字节匹配函数**（P1 610→613，100%；二进制覆盖 613/1675 = 36.60%）：RAII Guard 局部对象 + 内联析构函数（0x4A2E6B/0x4A518A/0x4A6E93），详见 `evidence/B143-batch140.json`。2026-12-27 第 263 轮 Batch139 新增 **1 个字节匹配函数**（P1 609→610，100%；二进制覆盖 610/1675 = 36.42%）：块标志 + locale 检查 + 导入条件调用（0x4A83FF），详见 `evidence/B142-batch139.json`。2026-12-27 第 262 轮 Batch138 新增 **1 个字节匹配函数**（P1 608→609，100%；二进制覆盖 609/1675 = 36.36%）：realloc 封装（0x4A7E63），详见 `evidence/B141-batch138.json`。2026-12-27 第 261 轮 Batch137 新增 **4 个字节匹配函数**（P1 604→608，100%；二进制覆盖 608/1675 = 36.30%）：环境块复制（0x4A36EE）、malloc/calloc（0x49F003/0x4A0C02）、CFG 回调校验（0x49DA5A，/guard:cf），详见 `evidence/B140-batch137.json`。2026-12-27 第 260 轮 Batch136 新增 **2 个字节匹配函数**（P1 602→604，100%；二进制覆盖 604/1675 = 36.06%）：外层 6 参初始化（0x498E78 / 0x498EBC，12 字节块复制 + 内嵌对象 init），详见 `evidence/B139-batch136.json`。2026-12-27 第 259 轮 Batch135 新增 **2 个字节匹配函数**（P1 600→602，100%；二进制覆盖 602/1675 = 35.94%）：64 位倒计时/环形回调成员（0x49CEF7）、引用计数指针槽赋值（0x49FA8E），详见 `evidence/B138-batch135.json`。2026-12-27 第 258 轮 Batch134 新增 **4 个字节匹配函数**（P1 596→600，100%；二进制覆盖 600/1675 = 35.82%）：4/5 字节与 4/5 宽字符两表 delta 变换循环（0x4978F3/49796D/49792D/4979A7），详见 `evidence/B137-batch134.json`。2026-12-27 第 257 轮 Batch133 新增 **6 个字节匹配函数**（P1 590→596，100%；二进制覆盖 596/1675 = 35.58%）：成员 6 参构造、遍历回调 helper、偏移返回成员、strcmp 内联（/Oi）、EH 记录检查、fastfail 终止；G3 工具补登 strcmp 内联回边，详见 `evidence/B136-batch133.json`。2026-12-27 第 256 轮 Batch132 新增 **19 个字节匹配函数**（P1 571→590，100%；二进制覆盖 590/1675 = 35.22%）：cdecl 参数/构造转发 5（含 3 个需 `/Os+/hotpatch` 保留 call）、稀疏 switch/查表/闰年 3、错误路径与批量释放/thunk 3、宽字符二分查表/数组扫描/wcslen 内联 3（含 `/Oi`）、块标志位/TEB 探测 2（含 v141 单字节修复）、本地缓冲与 strlen 内联 3（含 `/Oi`）；另修正 G3 AST 统计（主文件过滤 + UTF-8 字节偏移 + wcslen 内联）与 G5 扰动的主文件过滤，并扩展 v141 白名单 `0x004A6BBE`，详见 `evidence/B135-batch132.json`。第 255 轮 Batch131 新增 **2 个字节匹配函数**（P1 569→571，100%）：双 int 结果校验 1、哨兵生成校验 1，详见 `evidence/B134-batch131.json`。第 254 轮 Batch130 新增 **5 个字节匹配函数**（P1 564→569）：switch 成员分派 2、CFG 回调包装 3（3 参/9 参），详见 `evidence/B133-batch130.json`。第 253 轮 Batch129 新增 **4 个字节匹配函数**（P1 560→564）：switch 成员 2、槽位重建 1、查表钳位 1，详见 `evidence/B132-batch129.json`。第 252 轮 Batch128 新增 **8 个字节匹配函数**（P1 552→560）：7 个 CFG 查表回调包装 + 1 个网络模式交换，详见 `evidence/B131-batch128.json`。第 251 轮 Batch127 新增 **6 个字节匹配函数**（P1 546→552）：解析成员 1、switch 查表 1、CFG 回调分发 1、成员回调 1、原子释放 1、CFG 钩子遍历 1，详见 `evidence/B130-batch127.json`。第 250 轮 Batch126 新增 **10 个字节匹配函数**（P1 536→546）：临时对象转发 4、惰性字段读取 2、错误标志 1、表查找 1、CFG 钩子 1、位图置位 1，详见 `evidence/B129-batch126.json`。第 249 轮 Batch125 新增 **19 个字节匹配函数**（P1 517→536）：临界区包装/索引 6、栈顶校验成员 2、错误码映射 2、指针/范围辅助 4、小转发/无分支 4、CFG 回调 1，详见 `evidence/B128-batch125.json`。第 248 轮 Batch124 新增 **38 个字节匹配函数**（P1 479→517）：转发 wrapper 8、释放/清理 5、成员逻辑 3、谓词/分类 3、全局/错误路径 5、原子/初始化 3、表/算法 4、数组释放 3、CFG 回调 2（`/guard:cf`），详见 `evidence/B127-batch124.json`。第 247 轮形状交集扫描确认剩余 call 目标需逐函数语义重建；第 240 轮 Batch118 新增 5 个 8bff 族函数；第 239 轮 Batch117 新增 **16 个 8bff hotpatch 族函数**（Holder 清除 6、字段初始化 2、节点写入 2、全局 setter 5、异常码谓词 1），P1 目标集达到 **465 / 465 全部字节匹配**。第 237 轮 Batch116 清零的最后 24 个 DIFF 处置：
2026-12-27 第 269 轮 Batch145 新增 **2 个字节匹配函数**（P1 633→635，100%；二进制覆盖 635/1675 = 37.91%）：thiscall 尾转发 0x4400B0、locale 模式切换 0x49EE23，详见 `evidence/B148-batch145.json`。2026-12-27 第 268 轮 Batch144 新增 **4 个字节匹配函数**（P1 631→633，100%；二进制覆盖 633/1675 = 37.79%）：类型分派写入 0x49C109/0x49C151、循环读类型 0x498C54/0x498C83，详见 `evidence/B147-batch144.json`。2026-12-27 第 267 轮 Batch143 新增 **4 个字节匹配函数**（P1 627→631，100%；二进制覆盖 631/1675 = 37.67%）：回调释放 0x494714、指针数组释放 0x4A468D、带符号 0/∞ 位型写入 0x4997B5/0x49928C，详见 `evidence/B146-batch143.json`。2026-12-27 第 266 轮 Batch142 新增 **4 个字节匹配函数**（P1 623→627，100%；二进制覆盖 627/1675 = 37.43%）：延迟缓冲分配 0x4A1A47、溢出校验分配 0x49E1F9、引用槽替换 0x4A4C16、类型表校验 0x49C037，详见 `evidence/B145-batch142.json`。2026-12-27 第 265 轮 Batch141 新增 **10 个字节匹配函数**（P1 613→623，100%；二进制覆盖 623/1675 = 37.19%）：栈槽回读/类型写入 6 个（0x498CB2/498CE6/498D1A/498D54/49D138/49D1A6）+ 延迟分配 0x49B564 + 校验赋值 0x495F14 + 错误模式分派 0x4AA9E2 + vptr 初始化 0x48F6BB，详见 `evidence/B144-batch141.json`。2026-12-27 第 264 轮 Batch140 新增 **3 个字节匹配函数**（P1 610→613，100%；二进制覆盖 613/1675 = 36.60%）：RAII Guard 局部对象 + 内联析构函数（0x4A2E6B/0x4A518A/0x4A6E93），详见 `evidence/B143-batch140.json`。2026-12-27 第 263 轮 Batch139 新增 **1 个字节匹配函数**（P1 609→610，100%；二进制覆盖 610/1675 = 36.42%）：块标志 + locale 检查 + 导入条件调用（0x4A83FF），详见 `evidence/B142-batch139.json`。2026-12-27 第 262 轮 Batch138 新增 **1 个字节匹配函数**（P1 608→609，100%；二进制覆盖 609/1675 = 36.36%）：realloc 封装（0x4A7E63），详见 `evidence/B141-batch138.json`。2026-12-27 第 261 轮 Batch137 新增 **4 个字节匹配函数**（P1 604→608，100%；二进制覆盖 608/1675 = 36.30%）：环境块复制（0x4A36EE）、malloc/calloc（0x49F003/0x4A0C02）、CFG 回调校验（0x49DA5A，/guard:cf），详见 `evidence/B140-batch137.json`。2026-12-27 第 260 轮 Batch136 新增 **2 个字节匹配函数**（P1 602→604，100%；二进制覆盖 604/1675 = 36.06%）：外层 6 参初始化（0x498E78 / 0x498EBC，12 字节块复制 + 内嵌对象 init），详见 `evidence/B139-batch136.json`。2026-12-27 第 259 轮 Batch135 新增 **2 个字节匹配函数**（P1 600→602，100%；二进制覆盖 602/1675 = 35.94%）：64 位倒计时/环形回调成员（0x49CEF7）、引用计数指针槽赋值（0x49FA8E），详见 `evidence/B138-batch135.json`。2026-12-27 第 258 轮 Batch134 新增 **4 个字节匹配函数**（P1 596→600，100%；二进制覆盖 600/1675 = 35.82%）：4/5 字节与 4/5 宽字符两表 delta 变换循环（0x4978F3/49796D/49792D/4979A7），详见 `evidence/B137-batch134.json`。2026-12-27 第 257 轮 Batch133 新增 **6 个字节匹配函数**（P1 590→596，100%；二进制覆盖 596/1675 = 35.58%）：成员 6 参构造、遍历回调 helper、偏移返回成员、strcmp 内联（/Oi）、EH 记录检查、fastfail 终止；G3 工具补登 strcmp 内联回边，详见 `evidence/B136-batch133.json`。2026-12-27 第 256 轮 Batch132 新增 **19 个字节匹配函数**（P1 571→590，100%；二进制覆盖 590/1675 = 35.22%）：cdecl 参数/构造转发 5（含 3 个需 `/Os+/hotpatch` 保留 call）、稀疏 switch/查表/闰年 3、错误路径与批量释放/thunk 3、宽字符二分查表/数组扫描/wcslen 内联 3（含 `/Oi`）、块标志位/TEB 探测 2（含 v141 单字节修复）、本地缓冲与 strlen 内联 3（含 `/Oi`）；另修正 G3 AST 统计（主文件过滤 + UTF-8 字节偏移 + wcslen 内联）与 G5 扰动的主文件过滤，并扩展 v141 白名单 `0x004A6BBE`，详见 `evidence/B135-batch132.json`。第 255 轮 Batch131 新增 **2 个字节匹配函数**（P1 569→571，100%）：双 int 结果校验 1、哨兵生成校验 1，详见 `evidence/B134-batch131.json`。第 254 轮 Batch130 新增 **5 个字节匹配函数**（P1 564→569）：switch 成员分派 2、CFG 回调包装 3（3 参/9 参），详见 `evidence/B133-batch130.json`。第 253 轮 Batch129 新增 **4 个字节匹配函数**（P1 560→564）：switch 成员 2、槽位重建 1、查表钳位 1，详见 `evidence/B132-batch129.json`。第 252 轮 Batch128 新增 **8 个字节匹配函数**（P1 552→560）：7 个 CFG 查表回调包装 + 1 个网络模式交换，详见 `evidence/B131-batch128.json`。第 251 轮 Batch127 新增 **6 个字节匹配函数**（P1 546→552）：解析成员 1、switch 查表 1、CFG 回调分发 1、成员回调 1、原子释放 1、CFG 钩子遍历 1，详见 `evidence/B130-batch127.json`。第 250 轮 Batch126 新增 **10 个字节匹配函数**（P1 536→546）：临时对象转发 4、惰性字段读取 2、错误标志 1、表查找 1、CFG 钩子 1、位图置位 1，详见 `evidence/B129-batch126.json`。第 249 轮 Batch125 新增 **19 个字节匹配函数**（P1 517→536）：临界区包装/索引 6、栈顶校验成员 2、错误码映射 2、指针/范围辅助 4、小转发/无分支 4、CFG 回调 1，详见 `evidence/B128-batch125.json`。第 248 轮 Batch124 新增 **38 个字节匹配函数**（P1 479→517）：转发 wrapper 8、释放/清理 5、成员逻辑 3、谓词/分类 3、全局/错误路径 5、原子/初始化 3、表/算法 4、数组释放 3、CFG 回调 2（`/guard:cf`），详见 `evidence/B127-batch124.json`。第 247 轮形状交集扫描确认剩余 call 目标需逐函数语义重建；第 240 轮 Batch118 新增 5 个 8bff 族函数；第 239 轮 Batch117 新增 **16 个 8bff hotpatch 族函数**（Holder 清除 6、字段初始化 2、节点写入 2、全局 setter 5、异常码谓词 1），P1 目标集达到 **465 / 465 全部字节匹配**。第 237 轮 Batch116 清零的最后 24 个 DIFF 处置：

| 项 | 数量 | 处置 |
|---|---:|---|
| `fsincos` 极坐标函数 | 19 | 与 TH16 同源的 ZUN 内联 x87 宏 `ZUN_ASM_SINCOSMUL`（`include/ZunAsm185.hpp`，附录 C 唯一窄豁免）|
| `encode_value`（`8bff` 序言） | 5 | v142 `/MT /O1 /GS- /Oy- /hotpatch /arch:IA32` + volatile 重读 + 手写移位（未用内联 asm）|

仍为 INCOMPLETE 的门禁边界：

| 项 | 原因 |
|---|---|
| G5 | 安全扰动（注释/格式/局部改名/字面量换 constexpr）已实跑且 .text 不变（1074/1074）；原文要求 1（`-O0/-O2/-Os` 同组随机输入行为一致）的行为 harness 目前 263/674 PASS（含第 299 轮 /FORCE:UNRESOLVED 新增 58），尚未全量 |
| G2 反向覆盖 | 674 / 1675（40.24% call 目标口径）；其余 1001 个二进制 call 目标尚无 `//@witness` 声明 |

2026-12-27 第 238 轮已完成的门禁修正：

- G3 PASS：回边要求构成函数内 CFG 环（`_can_reach`），6 项共享尾部块误报消除，449 函数 0 失败。
- G4 PASS：`while_should_be_for` 要求自增变量出现在 while 条件中，18 项 U13 误报消除；`inline_asm` 违规 0（唯一窄豁免 1）。
- G6 PASS：RTTI/.pdata 缺失经实测记 `NOT_APPLICABLE`；capstone vs `llvm-objdump` 双独立解码器交叉验证 449 函数边界（6862 指令）与 593 个 vtable 槽目标 0 分歧；源码 50 个字面量全部命中 `.rdata`。

**宁可 unmatched，不可 garbage match。**

---

## 相关仓库

| 仓库 | 定位 |
|---|---|
| [`th185`](https://github.com/GreenSweet233/th185) | **功能还原** —— 可读、行为等价的 C++ 重写（37k 行）|
| `th185-matching`（本仓库）| **字节级匹配** —— 编译产物与原版逐字节相同（5k 行）|

---

## License

见 [LICENSE](LICENSE)。原版游戏资源版权归原作者（上海アリス幻樂団 / 製作者）所有。
