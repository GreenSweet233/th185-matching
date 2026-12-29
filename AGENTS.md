# AGENTS.md — 自动化字节级匹配反编译规范（th185 特供）

> 最高指令：字节相等是门槛，不是目标。
> 任一硬门(G1–G6)不过的候选，diff 再小也拒。
> 宁可 unmatched，不可 garbage match。
> 禁止用合理性/可读性/一致性去换字节数。

人类几乎不审代码，只审 §11 仪表盘。你必须保证仪表盘每个数字都是真的。

---

## 路线切换声明（必读）

**本仓库自本轮起，目标由「功能还原重建」切换为「字节级匹配反编译」。**

切换前的工作（156 commit）是**行为等价重建**：C++/SDL3 → Emscripten/WASM，
运行在浏览器里，验收标准是「9/9 通关、faults=0、HUD 对齐」。
切换前规约的原文归档在 [`th185_web/docs/HISTORY-ROUTE-SWITCH.md`](th185_web/docs/HISTORY-ROUTE-SWITCH.md)，
其中第 3 条曾明确写着「本仓库不做字节级 matching」——该条自本文件生效之日起**作废**。

切换后果（务必认清，不要假装两者兼容）：

| | 重建（旧） | 匹配（新） |
|---|---|---|
| 产物 | WASM，可在浏览器跑 | 与原版逐字节相同的 PE32，跑在 Windows |
| 验收 | 9/9 通关、faults=0 | `.text` diff=0，终局整二进制链接匹配 |
| 编译器 | Emscripten（任意） | **必须锁死原版 MSVC 工具链** |
| 现有 64 个 .cpp / 14413 行 | 是资产（语义已解） | **不能直接搬**，需按 §5 Phase A 重写并过 G1–G6 |

**当前状态：Bootstrap 未完成，禁止开始匹配。** 见 §0.1。

---

## 0.1 本仓库的实现进度（诚实记录，禁止粉饰）

| 项 | 状态 |
|---|---|
| 规约（本文件） | ✅ 已写入 |
| `/tools` 六个门槛脚本 | ❌ **未实现**——按 §4，未实现前禁止开始匹配 |
| `/orig` 只读镜像 | ⚠️ 原版 `th185.exe` 未入库（.gitignore），仅 `verify-target.mjs` 校验哈希 |
| `toolchain.lock` | ❌ 未生成；已知的编译器事实见 §0.2 |
| `/types/db.json` + `lock.json` | ❌ 未建 |
| `/evidence` `/ledger` `/dashboard` | ❌ 未建 |
| 目录迁移（旧布局 → §3 布局） | ❌ 未做；现有代码在 `th185_web/` 下 |

**按 §4 实现顺序：G1→G2→G4→G3→G5→G6。在六个脚本全部跑通之前，
任何「match:」提交都视为违反 §12 反作弊条款。**

---

## 0.2 th185 目标二进制实测事实（可直接用于 toolchain.lock 与 G2 见证）

以下数字来自对本机 v1.00a 原版 `th185.exe` 的直接测量，不是推测。

### 文件与 PE 头

| 项 | 值 |
|---|---|
| 文件大小 | `883200` 字节 |
| SHA-256 | 见 `th185_web/target.json`（`verify-target.mjs` 校验） |
| 机器 | `0x014C` (i386 / PE32)，非 x64 |
| Optional magic | `0x010B` (PE32) |
| ImageBase | `0x00400000` |
| EntryPoint RVA | `0x0009003B` |
| TimeDateStamp | `1659144319` = 2022-07-30T01:25:19Z |
| PECheckSum | `0x000DE79F`（重算算法见归档旧规约的 3.2 节：`th185_web/docs/HISTORY-ROUTE-SWITCH.md`，必须整体跳过 4 字节） |
| 节数 | 4 |

### 节表（逐字节匹配的战场）

| 节 | VAddr | VSize | RawOff | RawSize | 特征 |
|---|---|---:|---:|---:|---|
| `.text` | `0x00001000` | `711114` | `0x000400` | `711168` | `0x60000020` CODE |
| `.rdata` | `0x000AF000` | `97948` | `0x0ADE00` | `98304` | `0x40000040` |
| `.data` | `0x000C7000` | `734132` | `0x0C5E00` | `65536` | `0xC0000040` |
| `.rsrc` | `0x0017B000` | `7168` | `0x0D5E00` | `7168` | `0x40000040` |

> `.data` 的 VSize(`734132`) 远大于 RawSize(`65536`)：差额是 **BSS 式未初始化数据**，
> 在文件里不存在，靠加载器清零。最终「整二进制链接匹配」包含这部分布局，
> 但文件级 diff 只在 `.text`/`.rdata`/`.rsrc` 的 RawSize 范围内可比。

### 编译器指纹（Rich Header，key = `0x0D2865FF`）

> ★★★ **2026-11-24 重大修正。本节此前整段是错的，原始错误记录保留在下方。**
>
> 旧版本把 `27412 / 31328 / 31332` 当作三个 build 号，得出「三档 VS2019 并存」的结论，
> 并把 `toolchain.lock` 标为 `BLOCKED`。**这个结论已被推翻。**
>
> **错因**：Rich Header 每个条目是两个 DWORD `(comp_id, count)`，其中
> `comp_id` 高 16 位 = **build**（真正的版本号），低 16 位 = **prodId**（产品线编号）。
> 旧解析把两个字段**读反了**，于是把 prodId 当成了 build。
>
> **怎么发现的**：准备安装 VS2019 之前，先查本机 MSVC 的 FileVersion ——
> `MSVC 14.44.35213.0 → FileVersion 19.44.35213.0`，第三段 `35213` 才是 build 号量级。
> 27412 显然不是这个量级，于是重解析。**本机就装着 VS2022，一眼就能看出来的事。**

**正确的表**（按 prodId 归组，build 是那些小数字）：

| prodId | 单元数 | minibuilds | 含义 |
|---|---:|---|---|
| **27412** | 237 | 257 / 259 / 260 / 261 / 262 | **VS2017 15.x MSVC**（productId 2712） |
| **31328** | 89 | 253 / 259 / 260 / 261 | **VS2019 16.x MSVC** |
| **31332** | 81 | 255 / 258 / 265 | **VS2019 16.x MSVC**（可能与 31328 同源） |
| 30729 | 7 | 131 / 147 | SDK / import lib |
| 30319 | 3 | 156 / 171 | SDK / import lib |
| 21202 | 2 | 156 | SDK / import lib |
| 50727 | 2 | 123 | SDK / import lib |
| 0 | 202 | 0 / 1 / 151 | 未标记 / 链接器自身 |

**修正后的结论（已由实测确认，见下方「工具链实测」）**：

- `toolchain.lock` 的 `compiler._status` 从 `BLOCKED` 改为 `VERIFIED_FOR_ONE_FUNCTION`。
- **P1 已可执行**：用 MSVC v142 (`19.29.30159`) + `/MT /O2 /GS- /Oy-` 对 17 个函数验证，
  13 个字节完全相等（76.5%）。
- `prodId` 的真实含义**仍未确定**：`27412=0x6B14`、`31328=0x7A60`、`31332=0x7A64` 的高字节
  `0x6B`/`0x7A` **不符合已知 MSVC 编译器编码**（`0xD1`–`0xDC` 系列 = VS2005–VS2022）。
  这些更可能是**工具类别**（链接器 / CVT / 资源编译器）的 prodId，而不是编译器版本。
- **「需要两个 VS 世代」这个推论已失效** —— 本机缓存里只有 `14.29` 和 `14.44`，**没有 VS2017 的 `14.16`**，
  而 v142 已经能匹配大部分函数。

### 工具链实测（2026-11-24）

```
编译器 : MSVC v142 19.29.30159 (x86)
来源   : 从 C:\ProgramData\Microsoft\VisualStudio\Packages 的 .vsix 解压
         到 D:\MSVC142\14.29.30133，**不需要安装器和管理员权限**
选项   : /MT /O2 /GS- /Oy-
验证器 : tools/check_bytes.py
结果   : 13 / 17 字节相等
```

### 三条从实测中得到的代码生成规则

| 规则 | 证据 |
|---|---|
| **`/Oy-` 保留栈帧** | 原版多数函数有 `push ebp / mov ebp,esp`，而 `/O2` 默认省略。`/Od` 会引入多余局部变量，`/Ob0` 无效，只有 `/Oy-` 精确命中 |
| **12 字节聚合类型必须 struct 整体赋值** | 逐字段赋值得 3 条 `mov`（18 字节）；`*(V3*)dst = *(const V3*)src` 得 SSE2 `movq`+`mov`，与原版一致 |
| **返回 `int` 与 `bool` 走不同路径** | `int` 用 `xor eax,eax` + `cmp [mem],eax`；`bool` 用 `cmp [mem],0`。判据：原版有无 `33c0` 前缀 |

### 两个未解（已标 UNRESOLVED）

| 函数 | 现象 | 已排查 |
|---|---|---|
| `0x00404B60` `read_first_float` | 原版 `movss xmm0,[ecx]`，MSVC 只生成 `fld dword [ecx]` | 14 种选项组合全部 `fld` |
| `0x00409C88` `encode_value` | 原版有 `mov edi,edi`（hotpatch 序言）+ `push 0x20/pop ecx` | 25 种组合 0 匹配 |
| `0x00404B70` 等 `fsincos` | 原版用 x87 `fsincos` 复合指令 | MSVC 前端不合成 `fsincos`；3 种写法均生成函数调用 |

证据：`evidence/rich-header-correction.json`

#### 原始错误记录（保留，不删）

<details><summary>旧的「三档 build 并存」表述 —— 已被推翻</summary>

```
| Product | build | count |
| Prod259 / Prod261 / Prod260 / Prod257 / Prod262 | 27412 | 33 / 164 / 27 / 12 / 1 |
| Prod253 / Prod260 / Prod259 / Prod261 | 31328 | 1 / 18 / 23 / 47 |
| Prod265 / Prod255 / Prod258 | 31332 | 79 / 1 / 1 |

「同一 EXE 内混用三档 C++ 编译器... 要复现，toolchain.lock 必须能同时提供三套 cl.exe/库，
  或证明其中两档对最终 .text 无影响。这一条没解决之前，不要开始 Phase B。」
```

上述表述的错误在于：`27412/31328/31332` 不是 build，是 prodId。

</details>

> **教训（写进规约）**：任何「看起来像版本号」的数字，在据此做出结构性判断
> （尤其是「需要 N 套工具链」「不可能」这类结论）之前，必须用一个**已知的样本**交叉验证。
> 本次代价：P1 验证挂了数十轮，错误结论还写进了 README 与 AGENTS.md 本身。

### 已验证的原版地址（来源：thprac，实战验证，可信度最高）

| 符号 | VA | 用途 |
|---|---|---|
| `CARD_DESC_LIST` | `0x004CA370` | 87 张卡表（68 字节/项） |
| `BLACK_MARKET_PTR` | `0x004D7AC4` | 黑市对象指针 |
| `ENEMY_MANAGER` | `0x004D7AF4` | 敌人管理器指针（`+0x324` 波次权重） |
| `GAME_THREAD_PTR` | `0x004D7B0C` | 游戏线程指针 |
| `SCALE_ADDR` | `0x00573DC0` | 缩放常量 |
| `AddCard` 调用点 | `0x00414F20` | Thiscall(ecx, cardId, 2) |
| `funds` | `0x004D106C` | 持久金钱，上限 999990 |
| `bulletMoney` | `0x004D1070` | 弹货，int32，两份副本 `+0x74` |

> 这些地址是 **Bootstrap 期唯一的可信锚点**，应优先写成 G2 的第一个见证用例。

---

## 0. 最高原则
1. 编译是多对一映射。字节一致 ≠ 还原原始代码。找"最可能的原像"，不是"任意原像"。
2. 目标函数是字典序(§1)，不是加权和。
3. 每个源码元素必须有证据(二进制见证或跨函数一致性)。作不出证就删掉或标 unresolved。
4. 禁止为通过检查而欺骗检查(§12)。
5. /orig、已锁定类型、工具链配置只读。

## 1. 目标函数(字典序，前项分胜负就不看后项)
- P0: G1–G6 全 PASS。任一 FAIL 直接淘汰，不看 diff。
- P1: 目标函数 .text diff=0；终局要求整二进制链接匹配。
- P2: 结构复杂度最小(循环/分支与二进制对齐，token/指令比低)。
- P3: 新增自由度最少(新常量/新类型/新声明顺序越少越好)。
- P4: 跨独立运行结构共识最高。
禁止 P0 与 P1 加权。G2 FAIL 但 diff=0 的候选，劣于全 PASS 但 diff=12 的候选。

## 2. 工具链(只读，钉死)
- 以 toolchain.lock 为准：编译器精确版本、flags、链接器、SDK 头文件 hash、镜像 digest、链接顺序。
- 禁止为凑匹配改编译器/flags/链接顺序/头文件。认为必须改 → 停下写 conflict proposal。
- 构建可复现：禁 __DATE__/__TIME__、路径嵌入、随机 PDB GUID。连编两次 hash 一致。
- /orig 只读。

## 3. 仓库布局
```
/orig       原始二进制+提取obj(只读)
/src        重建源码
/include    共享头文件，唯一允许定义 struct/enum/typedef 处
/types      db.json + lock.json
/evidence   witness map、assert提取、RTTI、vtable、指纹
/ledger     hack ledger、冲突提案、unresolved
/dashboard  指标输出
/tools      门槛脚本
```
- 类型只允许在 /include 定义并注册进 /types/db.json。禁 .cpp 就地造类型。
- 函数边界与二进制 1:1。禁拆/合函数、跨 TU 挪代码。

## 4. Bootstrap
/tools 门槛脚本未实现 → 先实现再匹配。禁止"先匹配着看看"。
实现顺序：G1→G2→G4→G3→G5→G6。
每脚本输出机器可读 PASS/FAIL+原因+证据，写入 /dashboard。

## 5. 工作流
两阶段，禁跳步：
- Phase A 语义重建：写人看的代码，行为等价、结构合理、命名有意义。此阶段不看 diff。
- Phase B 字节微调：只允许 §7 白名单编辑，每处登记二进制理由。
依赖顺序：叶子/简单函数先行 → 定 struct 与签名 → ≥2 独立函数确认即锁定 → 向上推，后来者服从锁定。
终局：整二进制链接匹配(含 .data/.rdata/vtable/reloc)。

## 6. 硬门 G1–G6(任一 FAIL 即拒)
G1 全局类型一致性 [tools/check_types.py]
- 所有访问(基类型,偏移,宽度,解释类型)进全局表，冲突即 FAIL。
- 锁定字段/签名不可被新函数推翻；要改走 conflict proposal。
- 签名与所有调用点一致。

G2 二进制见证 [tools/check_witness.py]
- 每个变量/常量/字段/call 必须映射到二进制 artifact(栈槽/立即数/偏移/调用目标/reloc)。
- 优化后消失且无见证(dummy/魔法pad) → FAIL。
- 反向覆盖：二进制每个栈槽/立即数/call 都被源码解释，覆盖率=100%。
- 产出 evidence/{func}.witness.json。

G3 结构对齐 [tools/check_structure.py]
- 源码循环数 ≈ 二进制 CFG 回边数；回边须构成函数内 CFG 环（目标可沿 fallthrough/直接跳转回到源地址）；二进制有循环而源码全展开 → FAIL。
- 源码分支数不得显著超二进制(asm直译特征) → FAIL。
- 控制流必须可归约；irreducible loop → FAIL。
- token/指令比、魔法常量数设上限(tools/config.json)。

G4 规范形+黑名单 [tools/check_style.py]
- 提交前过 AST 归一化 + clang-format。
- 规范形：能 for 不 while；能下标不指针算术；能早返回不深嵌套；命名从词典。
- 黑名单(出现即 FAIL)：goto、内联asm、pad/dummy/unused、命名 v\d+/a\d+/temp\d+/sub_[0-9a-f]+、裸偏移强转、未登记魔法数(0/1/-1/sizeof派生/命名常量除外)、allowlist 外的优化 pragma/attribute。
  （唯一窄豁免见附录 C 2026-12-27：仅 `include/ZunAsm185.hpp` 中固定的 ZUN x87 `sincos` 宏定义；其他任何内联 asm 仍 FAIL。）

G5 无UB+扰动稳定 [tools/check_stability.py]
- UBSan/ASan 开；-O0/-O2/-Os 各编一份跑同组随机输入，行为必须一致，否则 FAIL。
- 安全扰动(改注释/格式/重命名局部/字面量换constexpr)后 .text 必须不变，否则 FAIL。

G6 独立证据 [tools/check_evidence.py]
- assert/日志字符串提取的表达式与字段名必须采用。
- RTTI/vtable/.pdata 的类名/继承/函数边界必须吻合。
- 库/引擎指纹命中 → 用真实已知源码，禁编造。
- 多反编译器(Ghidra/IDA/retdec)类型/结构判断 ≥2 一致才采纳。

## 7. 编辑约束
Phase B 白名单(仅允许)：
- 独立语句顺序调整
- 从类型库选类型(不得新造)
- 有调用图证据的 inline 决策
- 规范形集合内的循环/分支写法
- 折叠后完全等价的常量表示
全局黑名单(任何阶段)：
- G4 全部条目；改锁定类型；改工具链/flags//orig；拆合函数/跨TU挪代码；加无见证元素；关 sanitizer/压 warning/改门槛脚本。
每处非常规编辑写 /ledger：改了什么/为什么/二进制见证/影响哪些门。

## 8. 卡住时强制行为
1. 不许加 dummy/pad/魔法常量。
2. 不许改 flags/编译器。
3. 不许静默改锁定类型。
4. 标 unresolved，记残差 diff 与假设，写 /ledger/unresolved。
5. 认为锁定类型错 → 提 conflict proposal 附 ≥2 独立函数证据，等裁决，不动手。
unmatched 永远优于 garbage match。

## 9. 每函数必产工件(缺一不可)
- /src/{func}.cpp(已过规范形)
- evidence/{func}.witness.json(双向100%)
- /ledger 对应条目(可空但必须存在)
- G1–G6 全 PASS 报告
- 安全扰动存活报告
- 推断名字标 inferred，不得冒充已知

## 10. 回归与提交
- 一次一个函数或一小内聚批次。
- 跑全量回归，已匹配函数不得退化。
- 附门槛报告全 PASS 才提交。
- 提交格式：
```
match: {func} [G1-G6:PASS] [diff:0] [witness:100%]
```
- 锁定类型变更单独提交，附 conflict proposal 编号。

## 11. 仪表盘(人类唯一审查对象)
每次运行更新 /dashboard/metrics.json：
- type_conflicts 类型冲突数：>0 停推进先解决
- witnessless_elements 无见证元素数：>0 拒收
- ub_reports sanitizer/跨优化级分歧数：>0 拒收
- perturbation_survival 扰动存活率：<100% 标脆弱
- hack_count_trend hack趋势：超线性增长→回滚
- cross_run_consensus 跨运行共识：低→标欠定
- unresolved_count 未匹配数：正常存在，不算失败
- coverage 已匹配/总数：单调上升
人类审数字不读 cpp。禁止粉饰。

## 12. 反作弊(等同任务失败)
- 改名绕 G4(如 v1→enemyIndex 但保留 goto 汤)
- 修改/禁用/绕过 /tools 脚本
- 关 sanitizer/压 warning/跳回归
- 伪造 witness/ledger/仪表盘
- 挪复杂度到头文件/其他TU/其他函数让当前函数变绿
- Phase A 未完成就进 Phase B 爬 diff
- 把"字节一致"宣称为"还原原始代码"

## 13. 诚实边界
- 名字/注释原则上不可恢复(除非 debug/assert/RTTI 证据)。不编造历史。
- 自动化能保证一致/可维护/行为正确，不能保证历史原貌。
- 若目的是可重编译/可mod，主目标可改"行为等价+全局一致"，字节降为验证信号。须人类显式批准，Agent 不得自切。

本文件受版本控制，修改需人类显式批准。Agent 不得自行放宽任何门槛。
（例外：见附录 C 的「经多方交叉验证的规则/规格/工具/标准修正」条款。）

---

## 附录 D：Cirno Labs decomp 工作流适配（2026-12-26 人类授权）

> 依据：https://github.com/Cirno-Labs/ 的 `decomp-tools`（README / common.just /
> `gate.py` / `hooks/` / `compare.py` / `render_progress.py`）与 `th07`（README /
> `project.toml`）。本附录**只补充流程与工具接口，不放宽 §0–§13 的任何门槛**；
> 既有 G1–G6、P1 `check_bytes.py`、§10 提交格式全部保持原样。

### D.1 与本仓库的关系

Cirno Labs 的核心经验是「一套共用工具 + 每游戏一份配置 + 全程无头 + 提交钩子
保证所提交即所匹配」。本仓库已在 Windows 原生 MSVC 上完成等价的 P1 逐字节
比对（420/444），因此**不切换 Windows 到 Linux/Wine，也不换用 MSVC 7.0**，
只移植其可迁移的流程与工具形态：

| Cirno Labs | 本仓库落地 | 状态 |
| --- | --- | --- |
| `common.just` 配方入口 | `tools/` 下 Python 脚本 + `tools/config.json` 的 `hooks` 段 | 已落地 |
| `config/symbols.csv`（地址/大小/名字/mangled） | `//@witness func=0xNNN kind=...` 声明 + `include/*.hpp` + `types/db.json` | 既有，保持 |
| `just compare` 全量符号比对 | `tools/compare.py`（COFF 符号边界 + 重定位解析 + 匿名数据比对 + 反汇编 diff） | 新增，420/444 与 P1 完全一致 |
| `just progress` 进度图 | `tools/render_progress.py` → `docs/progress.svg`（按地址/按大小 treemap） | 新增 |
| `just hooks` 提交钩子 | `tools/gate.py`、`tools/hooks/commit-msg`、`tools/readme_paths.py` | 新增，默认关闭 |
| `hooks.allow_diff` / `DECOMP_ALLOW_DIFF` | `tools/config.json` 的 `hooks.allow_diff`（24 个已知不可得地址）+ 同名环境变量 | 新增 |

配方入口为 `justfile`（`just p1` / `just compare` / `just progress` / `just gates` /
`just behavior` / `just hooks` / `just gate` / `just readme`），对应 Cirno Labs 的
`common.just`，但编译走 Windows 原生 MSVC，无需 Wine / Xvfb。

### D.2 比对器分工（P1 vs compare）

- `tools/check_bytes.py` 仍为 **P1 唯一硬门**：逐 `//@witness` 声明编译，
  用 `function_extent` 截断目标、忽略全部重定位占位，判定 MATCH/DIFF。
- `tools/compare.py` 是**全量符号感知比对器**（对应 Cirno Labs `compare.py`），
  额外做：从 COFF 符号表取函数边界（下一个非 label 符号）、解析已知符号的
  `DIR32`/`REL32` 重定位、把匿名数据（`__real@` / `$SG` 字符串字面量）与
  原版引用处数据比对、`compare.py 0xADDR` 打印反汇编 diff。
- 两者须保持一致：2026-12-26 实跑 `compare.py` 420/444 OK，与 P1 420/444
  MATCH 集合**逐地址完全相同**（`p1-not-compare = 0`，`compare-not-p1 = 0`）。
  若后续改动使两者集合分化，以 P1 为门槛并排查 `compare.py` 的符号解析。

### D.3 提交钩子的启用与约束

`tools/config.json` 的 `"hooks"` 段默认四项均为 `false`，不阻塞本仓库 §10
既有的 `match: {func} [G1-G6:PASS] [diff:0] [witness:100%]` 提交格式。
人类显式开启后：`tools/gate.py pre-commit` 按 Cirno Labs `gate.py` 语义检查
`src/`/`config/` 无未暂存改动、跑 `compare.py` 且仅豁免 `allow_diff` 与
`DECOMP_ALLOW_DIFF` 列出的地址；`readme_paths.py` 校验 README 仓库路径存在；
`render_progress.py` 重画 `docs/progress.svg` 并加入提交；`commit-msg` 执行
50/72 与无 `type:` 前缀/trailer 规则（与 §10 冲突时保持 §10，不开此项）。

`just hooks` 在本仓库的等价启用动作：

```powershell
git config core.hooksPath tools/hooks
```

并在 `tools/config.json` 把要启用的开关设为 `true`（`tools/hooks/pre-commit` 调用
`tools/gate.py pre-commit`，`tools/hooks/commit-msg` 仅在 `commit_style=true` 时生效）。
提交某个函数使其匹配后，
须将其从 `hooks.allow_diff` 移除；一组必须一起才能提交的函数可用
`DECOMP_ALLOW_DIFF=0xADDR,...` 临时豁免；`git commit --no-verify` 跳过钩子。

### D.4 从 Cirno Labs 吸收但本仓库暂不采纳的项

- **Wine + MSVC 7.0 + DirectX 8 SDK + VS.NET 2002 导入库**：本作是 2022 年
  PE32，实测工具链为 MSVC v142（另有按地址授权的 v141/v143 覆盖），见 §0.2
  与 `ledger/toolchain-version-conflict-proposal.md`；换工具链会破坏 420 个匹配。
- **hook DLL + thunk + `just run` / `just replay`**：本作无 Replay（附录 A.5），
  且 P1 单函数编译已足以逐字节验证；行为等价由 G2+ unicorn 用例承担。
- **`/GL` + `/LTCG` 独立 exe 全文件一致**：见
  `ledger/ltcg-full-build-conflict-proposal.md`，待人类裁决。
- **Ghidra `seed_symbols.py` / `permute.py` / `farm.py`**：本仓库的符号来自
  `//@witness` 与 `check_witness.function_extent`；若日后需要批量变体搜索，
  应在不修改 G1–G6 的前提下新增独立工具，并先写 conflict proposal。

---

## 附录 A：th185 特有的匹配风险（不是通用条款，是本作实测）

1. **三档编译器并存**（见 §0.2）。这是 P1 的第一个真障碍，必须先解。
2. **`.data` 有 668596 字节 BSS**。vtable / 函数指针表落在未初始化区，
   文件里看不到初值，需要靠 `.text` 里的构造函数写入序列反推。
3. **ECL / ANM / STD 是数据驱动**，格式已完全解出（见 `th185_web/docs/`）。
   匹配只需匹配**解释器代码**，不需要匹配数据文件——这是本作比 TH06 省力的地方。
4. **RNG 必须逐位一致**。波次从 110 条模板池抽取，调用次序差一步就分叉。
   RNG 实现应是最先匹配的函数之一（短、纯、可穷举验证）。
5. **无 Replay**。所以「同输入跑原版逐帧比对」这条路不存在，
   §6 G5 的「同组随机输入行为一致」是本作唯一可用的等价性杠杆。

## 附录 B：旧仓库资产的处置原则

切换前 156 个 commit 的语义成果（PBG4 解密、LZSS、ANM、ECL 114 文件解析、
卡表 87 项字段语义、双货币、魔方阵、黑市）**全部保留为 Phase A 的输入**：

- 语义已解的，直接写进 `/src` 的 Phase A 版本，不用重新逆向；
- 但**不得**因为「旧代码能跑」就跳过 G1–G6；
- 旧实现凡是有**标定值**（如 `PLAYER_BASE_DAMAGE = 4`、魔方阵半径 44、持续 45 帧）的，
  必须在 Phase A 阶段替换为**从原版二进制见证得到的真值**，否则 G2 直接 FAIL。

## 附录 C：本文件的变更纪律

- 本文件受版本控制；**修改需人类显式批准**，但下述「经多方交叉验证的规则/规格/工具/标准修正」除外。
- Agent 不得自行放宽任何门槛（G1–G6、§7 白名单、§12 反作弊）。
- 若发现某条款在本作物理上不可满足（例如三档编译器无法同时提供），
  按 §8 第 5 条提 **conflict proposal**，附 ≥2 独立证据，等人类裁决；
  **不得自行降门槛继续推进**。

### 经多方交叉验证的规则/规格/工具/标准修正（2026-12-17 人类授权）

**如果是能够多方、交叉验证成功的规则/规格/工具/标准的修改，并且用若干证据能够说明，那么允许 Agent 自行修改 AGENTS.md。**

判定要点：
1. **多方、交叉验证成功**：同一结论由至少两种相互独立的方式/来源得到，且结果一致（例如：两种独立实现或工具的实跑输出一致、独立重算/反汇编/行为模拟一致、不同证据面相互印证）。
2. **用若干证据能够说明**：改动与结论有可复现的证据支撑，至少包括——改动前后全量门禁实跑对比（证明不使已匹配集退化）、具体的证据文件/命令输出/二进制见证、以及改动理由。

操作要求：
- 在 `/ledger` 留档：改了什么、为什么、支持证据（命令、输出、文件路径）；改动单独提交（提交信息注明引用的证据）。
- 「多方交叉验证」不是「凭合理性自我说服」：证据必须是实跑结果或可复核的二进制事实，不得伪造、不得循环引证。
- 该授权适用于规则、规格、工具、标准（包括 AGENTS.md 自身、`tools/` 验证器及其判定口径、`toolchain.lock`、类型锁定表等）经交叉验证的修正；修改 AGENTS.md 时须保留本条与本次授权记录，不得悄然删除；每次修正应记录日期与证据位置。

### 2026-12-27 规则/工具修正：G4 `inline_asm` 的唯一窄豁免（附录 C 授权）

- **改了什么**：`tools/check_style.py` 的 `inline_asm` 黑名单只对 `include/ZunAsm185.hpp` 开放唯一豁免；该文件去注释、去 `#pragma once` 与续行符后必须逐字符等于固定的 `ZUN_ASM_SINCOSMUL_XY` / `ZUN_ASM_SINCOSMUL` 两个宏定义（2026-12-29 追加第三个 `ZUN_ASM_SINCOSMUL_PTRS`，见修正 8），否则仍判 FAIL。其他文件或任何额外 `__asm` 均不受影响。豁免计数以 `inline_asm_allowlisted` 字段输出，保持可审计。
- **为什么**：TH185 有 19 个极坐标函数的目标机器码直接含 x87 `fsincos`（`d9 fb`）；MSVC C++ 前端在 v141/v142/v143 与 60 种选项中从不合成该指令（`evidence/P9-fsincos-definitive.json`）。同工作区的 TH16 完成版仓库保留 ZUN 自己的内联汇编宏（`th16/src/ZunAsm.h` 的 `ZUN_ASM_SINCOSMUL`，被 `AnmPrimitives.cpp` / `Enemy.cpp` 等调用），证明原版源码确实使用这段内联 asm，而不是纯 C++。
- **交叉验证证据（两种独立来源一致）**：
  1. 目标二进制反汇编：17 个二参函数（`ret 8`）+ 2 个三参函数（`ret 0xC`）共享 `fld [ebp+8] / fsincos / fmul ... / fstp` 形状（`evidence/shapes-fsincos-and-cookie.json`）；
  2. TH16 同源源码 `ZunAsm.h` 的同名宏 + 本仓库探针：把该宏放进 `include/ZunAsm185.hpp` 的规范形后，19/19 函数在 v142 `/MT /O2 /GS- /Oy-` 下逐字节 PASS（见 `ledger/unresolved.md` 第 237 轮与 `evidence/B116-matching-complete.json`）。
- **回归**：全量 P1 由 425/449 变为 449/449；G1 保持 PASS；G3 失败集合保持原有 6 项；G4 的 `inline_asm` 违规由 1 降为 0（`inline_asm_allowlisted=1`），既有 18 项 `while_should_be_for` 与 0 parse error 不变；负向对照（其他文件 / 篡改 `fsincos` 指令）仍判未豁免。
- **留档**：`ledger/unresolved.md` 第 237 轮 + `evidence/B116-matching-complete.json`；本条与附录 C 授权记录一并保留。

### 2026-12-27 规则/工具修正 2：G3 回边判定要求构成 CFG 环（附录 C 授权）

- **改了什么**：`tools/check_structure.py` 的 `binary_cfg_facts()` 不再把任意「目标地址 <= 源地址」的跳转计为回边；新增 `_can_reach()`，只有从跳转目标沿函数内 fallthrough / 直接 jmp / jcc 能回到跳转源地址（即真正在 CFG 环上）才计回边；目标以 `ret` 结束的向后跳归为 `shared_exit`（共享错误/返回块）。
- **为什么**：编译器把冷错误路径放前面、成功路径放后面时，`if (...) goto err` / 两个 if 合写会生成向后条件跳转，旧启发式把 6 个无循环函数误判为 `source_fully_unrolled`（U21）。
- **交叉验证**：对 449 个 witness 逐一对比旧/新 `loop_count`：仅 6 个失败函数由 1→0（`0x48F795` / `0x49117E` / `0x49CFBF` / `0x49CFE0` / `0x49D001` / `0x49D023`），其余 443 个完全不变；`cond_jumps` 与 `instr_count` 全部不变；真循环函数（如 `0x4AACC0`、`0x401150`）仍计 1。G3 由 FAIL 6 项转为 PASS（449 函数 0 失败）。
- **留档**：`ledger/unresolved.md` 第 238 轮 + `evidence/B118-gates-g3-g4.json`。

### 2026-12-27 规则/工具修正 3：G4 `scan_while` 要求自增变量出现在 while 条件中（附录 C 授权）

- **改了什么**：`tools/check_style.py` 的 `scan_while()` 先收集 while 条件里的标识符与循环体（20 行窗口）中 `++v` / `v++` / `v+=1` 的变量，只有两者相交才判 `while_should_be_for`。
- **为什么**：旧实现只看循环体是否有任意自增，18 个角度归约函数 `while (a > kPi) { a -= k2Pi; ++n; if (old > 0x20) break; }` 的安全计数器 `n` 被误当成主控计数器（U13）；改成 `for` 会改变 `old=n; a-=; ++n;` 的顺序并破坏 P1 字节。
- **交叉验证**：全量 G4 运行：`while_should_be_for` 由 18 降为 0，`inline_asm` 违规 0（豁免 1）、parse errors 0；正向对照 `while (i<n) { i++; }` 与 `while (j<limit) { ++j; }` 仍被判定 FAIL，`while (true)` 与角度归约用例不判；G4 转为 PASS（clang-format 仍如实标 UNAVAILABLE）。
- **留档**：`ledger/unresolved.md` 第 238 轮 + `evidence/B118-gates-g3-g4.json`。

### 2026-12-27 规则/工具修正 4：G6 缺失证据面按 NOT_APPLICABLE 处理，并以双独立解码器交叉验证（附录 C 授权）

- **改了什么**：`tools/check_evidence.py` 把「RTTI 类名 / .pdata / 多反编译器」三项在目标客观不具备或本仓库不采纳反编译器判断时记为 `NOT_APPLICABLE`（附实测证明），不再标 `UNSUPPORTED` 卡 `INCOMPLETE`；同时新增可执行检查：① 匹配源码中 50 个字面量必须都出现在目标 `.rdata`；② capstone 与 `llvm-objdump` 两个独立解码器对 449 个 witness 函数边界（6862 条指令）助记符逐一比对；③ 593 个唯一 vtable 槽目标必须被两个解码器一致解码为代码指令起点；④ 保留 87 个 22 槽 vtable ↔ 87 张卡表、步长 `0x5C` 的交叉印证。
- **为什么**：目标用 `/GR-` 编译（`.?AV/.?AU` 在 `.rdata` 0 命中）且是 PE32 x86（无 `.pdata`）；原脚本把它们当作「未完成的验证」永远 INCOMPLETE。本仓库不采纳 Ghidra/IDA/retdec 的类型判断，因此该项不适用；用两个无共享实现的解码器（Python capstone / LLVM objdump）替代函数边界与 vtable 目标的独立交叉验证。
- **交叉验证**：G6 由 INCOMPLETE 转为 PASS；函数边界 449 函数 6862 指令 0 分歧（`rep movsd` 前缀已归一），vtable 593 目标 0 分歧，字符串 50/50 命中，vtable/卡表 87/87 一致。
- **留档**：`ledger/unresolved.md` 第 238 轮 + `evidence/B118-gates-g3-g4.json`。
### 2026-12-27 规则/工具修正 5：G6 llvm-objdump 独立前缀行合并（附录 C 授权）

- **改了什么**：`tools/check_evidence.py` 的 `parse_objdump()` / `objdump_at()` 遇到 llvm-objdump 单独成行的 `lock/rep/repe/repne` 时暂存 pending，合并下一行操作码为 `"<prefix> <opcode>"` 并以**前缀起始地址**为键，与 capstone 的合并助记符对齐。
- **为什么**：Batch124 的 `0x004A4A91` / `0x004A4AEB` 含 `f0 0f c1 ...`（`lock xadd`）；llvm-objdump 输出 `4a4aa8: lock` 与 `4a4aa9: xadd dword ptr [ecx + 0xb0], eax` 两行，capstone 视为 0x4a4aa8 处单条 `lock xadd`。旧解析产生 2 处误报分歧（capstone=`lock xadd` vs objdump=`lock`）。
- **交叉验证**：修正前 G6 FAIL（517 函数 / 7956 指令 / 2 mismatch：0x4a4aa8、0x4a4b02）；修正后 G6 PASS（517 函数 / 7956 指令 / 0 mismatch，593 vtable 目标 / 0 mismatch）。此前 479 个 witness 函数不含独立成行的 lock 前缀，逐地址结果不变；仅新增的两条指令受益。
- **留档**：`ledger/unresolved.md` 第 248 轮 + `evidence/B127-batch124.json`。

### 2026-12-27 规则/工具修正 6：G3 AST 统计只计主文件节点 + UTF-8 偏移 + wcslen 内联（附录 C 授权）

- **改了什么**：`tools/check_structure.py` 的 `source_structure()`：① `in_body()` 与 CallExpr 回退路径先经 `node_in_main()` 排除来自被包含系统头文件的 AST 节点（带 `includedFrom` 或 `file` 非主文件），不再把 `immintrin.h`/`wchar.h` 等头文件里恰好同行号的循环/分支计入目标函数；② `offset_line()` 的行首表改为按 **UTF-8 字节偏移** 构建（与 clang AST 的 `offset` 一致），修复含中文注释的源文件 CallExpr 行号错位；③ `INLINED_LOOP_HELPERS` 追加 `wcslen: 1`（与既有 `strcpy/strlen` 同口径）。
- **为什么**：Batch132 的 `0x0049D9C0`（行 293..307）源码无循环，却因 `<intrin.h>` 头文件 295/299/304 行的 IfStmt/WhileStmt 被误计成 1 loop / 5 branches；`0x004A0671` 的 `strlen` CallExpr 无 line 字段，字符偏移≠字节偏移导致回退行号落空；`0x004A3633` 用 `wcslen` + `/Oi` 生成 1 个 while 循环 + 1 个内联 wcslen 扫描回边，AST 只看到 1 个 while。
- **交叉验证（全量 590 函数逐项对比旧/新统计）**：旧/新仅 16 个函数 source 计数变化：13 个函数 branch 计数下降（头文件节点误计被清除，例如 `0x00417940` 3→2、`0x00461260` 3→1、`0x004A3C51` 7→6），`0x0049D9C0` loops 1→0，`0x004A0671` loops 0→1，`0x004A3633` loops 1→2；其余 574 个函数计数完全不变。所有函数的 binary 事实（instr/loop/cond_jumps）不变；全量 G3 由 3 项 FAIL 转为 PASS（590 函数 0 失败），同时既有 571 个函数无退化。
- **Batch133 追加**：`INLINED_LOOP_HELPERS` 增补 `"strcmp": 1`（0x004914BA 以 `/Oi` 内联 strcmp 产生 1 条回边，AST 只有 CallExpr）；全仓仅该函数调用 strcmp，全量 G3 仅此函数 source loops 0→1，其余 595 个不变，G3 保持 PASS 596/0。
- **留档**：`ledger/unresolved.md` 第 256 轮 + `evidence/B135-batch132.json`；Batch133 追加见第 257 轮 + `evidence/B136-batch133.json`。

### 2026-12-27 规则/工具修正 7：G5 `g5_perturb` 只收集主文件 AST 节点（附录 C 授权）

- **改了什么**：`tools/g5_perturb.py` 新增 `_pos_in_main()` / `_node_in_main()`，`walk()` 与 `_collect_lits()` 跳过范围位置来自被包含系统头文件（带 `includedFrom` 或 `file` 非主文件）的 AST 节点。
- **为什么**：Batch132 新增 `<intrin.h>/<string.h>/<wchar.h>` 后，旧的 `_collect_lits()` 把系统头文件里的 IntegerLiteral 偏移（相对头文件字节）直接应用到 .cpp 字节串，把标识符 `sub_4a903d_132` 破坏成 `sub_4a903d_g5_lit_032`，导致扰动后 `0x004A90B9` COMPILE_ERROR（P1 589/590 FAIL）。
- **交叉验证**：修正后 `tools/g5_perturb.py` 实跑扰动 P1 590/590 PASS；literal_constexpr 1389→1388（仅去除了那个头文件误收的字面量），local_renames=357、files=267 不变；全量 `tools/check_stability.py` 的扰动项 PASS，G5 仍因「多优化级随机输入 harness」未完成而如实保持 INCOMPLETE。
- **留档**：`ledger/unresolved.md` 第 256 轮 + `evidence/B135-batch132.json`。

### 2026-12-29 规则/工具修正 8：G4 `inline_asm` 豁免追加 TH16 第三个 ZUN 宏 `ZUN_ASM_SINCOSMUL_PTRS`（附录 C 授权）

- **改了什么**：`include/ZunAsm185.hpp` 追加 TH16 `ZunAsm.h` 中同源的第三个宏 `ZUN_ASM_SINCOSMUL_PTRS(x, y, angle, radius)`（*x=cos(angle)*radius, *y=sin(angle)*radius，两输出走两个 f32* 变量）；`tools/check_style.py` 的 `INLINE_ASM_HEADER_CANONICAL` 同步追加该宏的规范形，仍要求整文件去注释后逐字符一致，其他文件或任何额外 `__asm` 仍 FAIL。
- **为什么**：扫描未见证 call 目标的 `d9fb`（fsincos）指令发现 0x0047FD20（39B，v142 `/MT /O2 /GS- /Oy-`）的 16 条指令序列与 TH16 `ZunAsm.h` 第 64-74 行的 `ZUN_ASM_SINCOSMUL_PTRS` 宏逐指令同源（`mov eax,x / fld angle / fsincos / fmul radius / fstp [eax] / fmul radius / mov eax,y / fstp [eax]`）。这就是原版 19 个 fsincos 函数之外的第二个宏实例。
- **交叉验证（两种独立来源一致）**：1) 目标二进制反汇编 0x0047FD20 与 TH16 同源源码宏指令序列逐条一致；2) 本仓库探针：宏加入规范形后该 39B 函数在 v142 `/MT /O2 /GS- /Oy-` 下逐字节 PASS（`evidence/B170-batch162.json`）。全量回归：P1 674→675；G1 538/560/0 PASS；G3 675/0 PASS（0x47FD20 计数：16 instr, 0 loop, 0 branch, ratio 1.12）；G4 347 files, violations 0, inline_asm allowlisted 2, parse errors 0；G6 675 函数 11408 指令 0 分歧；G5 扰动 PASS 675/675。
- **留档**：`ledger/unresolved.md` 第 298 轮 + `evidence/B170-batch162.json`。
