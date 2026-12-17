# TH185 字节级匹配反编译 —— 现状与决策报告

> 生成时间：2026-12-17（第 110–112 批匹配后更新（工具链授权））
> 仓库提交：见 `git log`（本文件不维护提交号，避免漂移）
> 本文件是给人类看的**单一入口**：当前进度、已验证的事实、需要你裁决的事项。
> 数据全部来自实跑，不含估算。

---

## 一、一句话现状

**441 个函数有源码，其中 417 个通过 P1 逐字节比对（94.6%）。**
**剩余 24 个全部是已知不可得（U5–U21），不是技术问题，也不是还没做。**

```
P1        417 / 441  = 94.6%
G1         PASS（433 definitions / 450 instances）
G3         FAIL（6 项 source_fully_unrolled：U21 5 项共享尾部块 + 0x48F795）
G4         FAIL（18 项 while_should_be_for，全是 U13 误报；0 parse error）
G2         INCOMPLETE（441 / 1675 = 26.33%）
G2+        PASS（51 / 51，本轮未改动行为用例）
G5 / G6    INCOMPLETE
```

### 进展轨迹（第 236 轮 → 第 77 批）

```
194 → 196 → 197 → 198 → 200 → 201 → 202 → 203 → 205 → 207 → 209 → 210 → 211
    → 212 → 214 → 216 → 217 → 219 → 222 → 223 → 225 → 229 → 237 → 246 → 250
    → 257 → 267 → 272 → 279 → 289 → 292 → 300 → 302 → 308 → 310 → 311 → 360 / 384
    → 361 / 385 → 362 / 386 → 363 / 387 → 364 / 388 → 365 / 389 → 366 / 390 → 367 / 391 → 370 / 394 → 371 / 395 → 372 / 396 → 373 / 397 → 374 / 398 → 375 / 399 → 376 / 400 → 377 / 401 → 378 / 402 → 379 / 403 → 380 / 404 → 381 / 405 → 382 / 406 → 388 / 412 → 390 / 414 → 391 / 415 → 392 / 416 → 393 / 417 → 394 / 418 → 395 / 419 → 396 / 420 → 397 / 421 → … → 403 / 427 → 417 / 441（Batch110–112，本轮 +14 个地址：v141×3 + v143×11）
```

---

## 二、本轮新增（Batch110–112，14 个地址，P1 MATCH /O2）

工具链版本提案获批（AGENTS.md 附录 C 授权 + 多方交叉验证：v141/v143 同源均 103–135B MATCH、v142 全量回归不退化、TH16 同源方法论文档）。`tools/check_bytes.py` 加 `COMPILER_OVERRIDES`（默认仍 v142）。`toolchain.lock` 记录 v141/v143 路径与 hash。

| 批 | 地址 | 长度 | 函数 | 编译器 |
|---|---|---:|---|---|
| 110 | `0x0049CD9B` | 32 | FlagState110A::update | v141 19.10.25017 |
| 110 | `0x0049CDBB` | 32 | FlagState110B::update | v141 |
| 110 | `0x0048C780` | 133 | Outer110::open_bgm | v141 |
| 111 | `0x00404CE0` | 43 | ListNode111::unlink | v143 19.44.35207 |
| 111 | `0x0045DE30` | 65 | IntervalCls111::method(delta) | v143 |
| 111 | `0x0045DE80` | 62 | CounterCls111::advance() | v143 |
| 111 | `0x00470FD0` | 74 | skip_line(char*, int*) `__fastcall` | v143 |
| 111 | `0x00402790` | 103 | Rng::rand_u16() | v143 |
| 112 | `0x00401610` | 164 | UpdateFuncRegistry112::unregister | v143 |
| 112 | `0x00468AF0` | 111 | ReplayManager112::free_chunks(stage) | v143 |
| 112 | `0x00473810` | 126 | AnmManager112::release_textures() | v143 |
| 112 | `0x0048F230` | 135 | EclRunContext112::get_float_arg_ptr(index) | v143 |
| 112 | `0x00401150` | 171 | register_on_tick_401150(f, priority) `extern "C"` | v143 |
| 112 | `0x00401200` | 171 | register_on_draw_401200(f, priority) `extern "C"` | v143 |

关键点：

- `COMPILER_OVERRIDES` 只列这 14 个地址；其余 427 个目标仍用 v142，全量 P1 回归无退化（DIFF 仍 24：fsincos 19 / 8bff 5）。
- 源码来自 `build/` 各轮探针的已验证文本，重命名为唯一类型名（`FlagState110A/B`、`Outer110`、`ListNode111`、`IntervalCls111`、`CounterCls111`、`UpdateFunc112`、`ReplayManager112` 等），避免与已有同名 struct 的 G1 cross-TU 冲突。
- `Rng::rand_u16` 与 `UpdateFunc189` 的成员函数指针均改为 `void*` 字段 + 调用点显式 cast，避免 G1 `unknown_type`（typedef 函数指针）与 Batch85 `Rng::rand_u32` 的同字段冲突。
- G1 PASS（433 definitions / 450 instances / type_conflicts=0）；G3 失败仍 6 项（新增 14 项 loops/branches/ratio 全部在限内）；G4 仍 18 项 `while_should_be_for`、0 parse error。
### 上一轮保留

- Batch103 的 `0x41ca80`、Batch102 的 `0x48c560`、Batch101 的 `0x48c480`、Batch100 的 `0x48c680`、Batch99 的 `0x48bfe0`、Batch98 的 `0x45e320`、Batch97 的 `0x441690`/`0x4777b0`、Batch96 的 `0x44ce20`/`0x45d350`/`0x469a20`/`0x459220`/`0x4218e0`/`0x470b80`、Batch95 的 `0x440100`、Batch94 的 `0x48f100`、Batch93 的 `0x41cb00`、Batch92 的 `0x45b000`、Batch91 的 `0x48a700`、Batch90 的 `0x45af80`、Batch89 的 `0x478e70`、Batch88 的 `0x402c30`、Batch87 的 `0x478750`、Batch86 的 `0x478690`、Batch85 的 `0x402800`、Batch84 的四个 FileSystem 函数（`0x4022f0`/`0x402430`/`0x4024f0`/`0x402560`）、Batch83 的 `0x402270`，以及 Batch82/81/80/79/78/77 的既有匹配仍在 src。
- 第 72 轮工具链版本 conflict proposal（ledger/toolchain-version-conflict-proposal.md，待裁决）。
- DIFF 仍 24（fsincos 19 / 8bff 5）。

---

## 三、剩余 24 个 DIFF 的构成（P1 分母内）

| 类 | 数量 | 性质 |
|---|---:|---|
| `fsincos`（U5）| 19 | CRT 内部 x87 复合指令，C 前端不生成 |
| cookie 编码（`8bff` 序言）| 5 | v142 只生成 `6690`；另有大量未声明地址带 `8bff`，属同一缺口 |

---

## 四、不可得 / 未解类别（U5–U30）

| 类 | 主题 | 代表 |
|---|---|---|
| U5 | `fsincos` | 19 个 |
| U6 | `test dl,1` vs `test al,1`（寄存器选择）| 12 个 |
| U7 | `push ecx` 未使用局部槽 / 栈帧 / 对齐帧 | 旧 3 + 6 + `0x0048A650` + 3 个浮点包装 |
| U8 | `push esi` 中间保存 | 3 个 |
| U9 | TU 拼接限制 | 已绕过 |
| U10 | `inc [mem]` 内存自增 | 1 个 |
| U11 | SSE 累加器 `xmm0` vs `xmm1` | 1 个 |
| U12 | `float` 返回走 `xmm0` | 已由 `__vectorcall` 破解 |
| U13 | **G4 `while_should_be_for` 误报** | 18 项（Batch22/23/30/32）|
| U14 | 累加器 `eax` vs `edx` | 1 个 |
| U15 | 零值寄存器复用时机 | 1 个 |
| U16 | 分支方向反转（`7e` vs `7f`）| 1 个 |
| U17 | dead path 被收紧（多一条 `ret`）| 2 个 |
| U18 | CRT 手写汇编（`shld`/`fldcw`/`fprem`）| 4+ |
| U19 | 含 call 短函数（片段/CRT/errno）| 数十 |
| U20 | 两字段 store 顺序不可调（步进族）| 4 个 |
| U21 | G3 共享尾部块 → 回跳误判循环 | 5 个 |
| U22 | noreturn 调用结尾的 `cc` 填充（工具边界）| 3 个 |
| U23 | switch 降级差异 | 2 个 |
| U24 | `function_extent` 越过 `ret`/尾跳转吞入后继字节（工具边界）| 3 个 + `0x00490B8B` |
| U25 | 条件钳位 `cmov` vs 分支 `or [mem],-1` | 1 个 |
| U26 | setter + 标志重置块（保留重复 store、edx 存 flags）| 至少 18 个叶子 |
| U27 | 寄存器分配 / 条件返回布局差异 | 第 4-6 轮新增 `0x00405930`、`0x0045DE30`、`0x00433F60`、`0x004914BA`、`0x004282B0`、`0x004283B0`、`0x004710B0`（`0x00471080`/`F0` 已在 Batch78 匹配）、`0x0048F6D3`、`0x00424000`、`0x0043FE00`、`0x0049443F` 等 |
| U28 | **G3 `loop_count_mismatch` 误报（被拒候选）** | `0x0048F71F`（共享尾声回跳）；`0x00421CF0` 已在 Batch82 用 memcpy 解决 |
| U29 | **`function_extent` 回溯吞掉前置跳转表**（工具边界）| `0x00473650`（24 字节构造体与源模型字节一致，但 extent 从 0x47361b 起算 77 字节）|
| U30 | **G3 对 strcpy/strlen 内联的 source_fully_unrolled 误报（被拒候选）** | `0x0045AD40`（P1 MATCH 124 字节）、`0x00471750`（P1 MATCH 68 字节）；源码 0 循环 vs 二进制 2 回边 |

> 各类详情见 `ledger/unresolved.md`。U22/U24/U29 修 `check_witness.function_extent` 即可验证；
> U23/U25/U26/U27 指向「另一版编译器/选项」的整族差异；U28 是 G3 对 rep movsd / 共享尾声回跳的误报。

---

## 五、候选地图（2026-12-15 第 90 轮重算）

```
targets     1675（全部可识别函数）
known        427（//@witness 已声明 = P1 目标）
unmatched   1248
  含 call    1029（其中 662 个不带 8bff；长度 ≤70 的 86 个、≤120 的 170 个）
  叶子（无 call）145（非 8bff）
```

本轮 1 个新匹配是 StepCounterA4::advance（`0x441160`，101B，/O2），999 上限的 100 分桶单步回绕计数器，见 STATUS 本轮说明。

---

## 六、需要你裁决的事项

### 裁决 1：U13 —— G4 `while_should_be_for` 误报（18 项）

`scan_while()` 没区分主控变量与安全上限。改成 for 会破坏字节，因此保持 while，G4 如实 FAIL。

### 裁决 2：U21 —— G3 `source_fully_unrolled` 误报（5 项）

共享错误/返回块被回跳，G3 当成循环；改成循环会破坏字节，保持源码原样，G3 如实 FAIL。

### 裁决 3：U22 / U24 / U29 —— 是否允许修 `check_witness.function_extent`

- U22：3 个函数指令序列一致，只差单函数 TU 末尾 1 个 `cc` 填充。
- U24：3 个函数实际函数体与目标前 N 字节一致，但 extent 吞入后继小函数/`cc`；第 6 轮 `0x00490B8B` 又被吞掉后继 `jmp 0x49EBA2` 的 5 字节。
- U29：`0x00473650` 的 24 字节构造体已用 probe 做到字节一致，但 `function_extent` 回溯到 0x47361b 并吞掉前置跳转表，得到 77 字节。
修它们属于改门槛语义，Agent 不自行改。

### 裁决 4：U28 —— G3 `loop_count_mismatch` 是否区分编译器循环折叠 / 共享尾声

- `0x00421CF0`：**已解决（Batch82）**，源码改用 `memcpy(values, values + 1, 0x7f * 4)` 后 P1 40B MATCH 且 G3 通过；原 `for` 循环会被折叠成 `rep movsd`（二进制无回边），G3 判 1 vs 0。
- `0x0048F71F`：P1 MATCH（/O1），命中路径 `jmp` 回共享尾声被 G3 数成第 2 条回边（1 vs 2）。

### 裁决 5：U23 / U25 / U26 / U27 / `8bff` —— 是否扩大工具链范围

多族函数语义已清、只差编译器寄存器/布局选择；`8bff` 与 U7 帧缺口同样指向「部分 TU 由 v142 之外的编译器/选项生成」。需你决定是否允许 conflict proposal。

---

## 七、诚实评价

### 已达到

- **P1 360/384 = 93.8%**（第 90 轮 Batch77 新增 2 个 PE 头检查）
- 剩余 24 个 DIFF（fsincos 19 / 8bff 5），**无既有匹配退化**
- G1 PASS（312 definitions / 328 instances）；G4 18 项、0 parse error（162 files）；G3 为 6 项（U21 5 项 + 0x48F795，与上轮相同）
- 第 90 轮 Batch77 新增 PE 头检查：`0x4903BC`/`0x49DE3A`（66/67B）转 MATCH。`0x45AD40` 仍记 U30

### 未解决

- 含 call 仍占 unmatched 的 82%（1063/1291）；非 8bff 含 call ≤70 字节 87 个
- U27 近失配：`0x004914BA`、`0x004282B0`、`0x004283B0`、`0x004710B0`、`0x0048F6D3`、`0x0043FE00` 等只差 1-2 条指令/寄存器分配（`0x00441550` 已在 Batch81 匹配）（`0x00433F60` 已在 Batch79 匹配）
- 第 7 轮 `0x004415A0`（26 字节 `__vectorcall` 差角包装）：目标 call+pop ecx+ret，v142 生成 tail-jmp（23 字节）——待补充 U27
- U26 整族、U27 若干、U7 帧缺口、U22/U24/U29 工具边界、U28 两项被拒候选均未收录，需裁决

---

## 八、文件索引

| 路径 | 内容 |
|---|---|
| `AGENTS.md` | 完整规约（§0-§13 + 附录）|
| `docs/MATCHED.md` | 已匹配函数分类清单（历史快照，最新数字以本文件为准）|
| `docs/CANDIDATE-MAP.md` | 未匹配函数构成 + 扫描结论 |
| `ledger/unresolved.md` | U5–U30 各类不可得详情 |
| `ledger/violations.md` | V1–V3 违规记录 |
| `tools/check_bytes.py` | P1 验证器 |
| `tools/check_types.py` | G1 |
| `tools/check_structure.py` | G3 |
| `tools/check_style.py` | G4 |
| `tools/check_behavior.py` | G2+（unicorn 行为等价）|
