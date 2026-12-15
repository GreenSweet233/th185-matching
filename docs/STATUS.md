# TH185 字节级匹配反编译 —— 现状与决策报告

> 生成时间：2026-12-15（第 45 批匹配后更新）
> 仓库提交：见 `git log`（本文件不维护提交号，避免漂移）
> 本文件是给人类看的**单一入口**：当前进度、已验证的事实、需要你裁决的事项。
> 数据全部来自实跑，不含估算。

---

## 一、一句话现状

**327 个函数有源码，其中 302 个通过 P1 逐字节比对（92.4%）。**
**剩余 25 个全部是已知不可得（U5–U21），不是技术问题，也不是还没做。**

```
P1        302 / 327  = 92.4%
G1         PASS（248 definitions / 256 instances）
G3         FAIL（5 项 source_fully_unrolled，全是 U21 共享尾部块误报）
G4         FAIL（18 项 while_should_be_for，全是 U13 误报；0 parse error）
G2         INCOMPLETE（327 / 1675 = 19.52%）
G2+        PASS（51 / 51，本轮未改动行为用例）
G5 / G6    INCOMPLETE
```

### 进展轨迹（第 236 轮 → 第 45 批）

```
194 → 196 → 197 → 198 → 200 → 201 → 202 → 203 → 205 → 207 → 209 → 210 → 211
    → 212 → 214 → 216 → 217 → 219 → 222 → 223 → 225 → 229 → 237 → 246 → 250
    → 257 → 267 → 272 → 279 → 289 → 292 → 300 → 302 / 327（Batch44–45，本轮 +10 个地址）
```

---

## 二、本轮新增（Batch44–45，共 10 个地址，全部 P1 MATCH）

| 批 | 地址数 | 内容 |
|---|---:|---|
| Batch44 | 8 | `TreeList::append`、`WaitCls::wait`、`NodeFinder::run`、`VReleaser::run`、`ByteStream::getByte`、`CharParser::scan`、`LimitReader::run`、`ClearSlot::clear` |
| Batch45 | 2 | `mask_sign`（`andps xmm0,[mask]`，`/O2`）、`exchange_low_dword`（`_InterlockedExchange` 返回旧值，`/O1`）|

### 本轮新增的已验证代码生成规则

| # | 规则 | 说明 |
|---|---|---|
| 25 | `if (cond) return A; return B;` 的极性 | 想得到 `jcc` 跳到后置块，条件要写成 `if (<=) return 窄; return 宽;`；反过来是 `jle` 布局（`0x00492815`）|
| 26 | `__m128` 向量 return/arg | `__vectorcall __m128 mask_sign(__m128)` + `_mm_and_ps` 直接生成 `andps xmm0,[mem]; ret`；hpp 里声明 `extern __m128` 必须 `#include <xmmintrin.h>`（G4 的 clang 单独解析 hpp）|
| 27 | `_InterlockedExchange` 返回值 | `return _InterlockedExchange(&g, 1);` 在 `/O1` 下是 `xor eax,eax; mov ecx,imm; inc eax; xchg [ecx],eax; ret`（11 字节）；`/O2` 为 13 字节 |
| 28 | 匿名 union 不能过 G1 | struct 里放匿名 union 会让 G1 报 `unknown_type`；拆成两个同布局 struct + `reinterpret_cast` 访问即可（`LimitReader::run`）|
| 29 | 叶子池并未挖尽 | 仍有 **180 个非 `8bff` 叶子函数**未匹配；本轮 10 个里 8 个是叶子/纯成员 |
| 30 | 模板化写法有时要避开「编译器更聪明」 | `flag` 重置块（U26）与 `cmov` 钳位（U25）里，目标保留了 v142 会消掉的重复 store / 分支，属于编译器差异 |

---

## 三、剩余 25 个 DIFF 的构成（P1 分母内）

| 类 | 数量 | 性质 |
|---|---:|---|
| `fsincos`（U5）| 19 | CRT 内部 x87 复合指令，C 前端不生成 |
| cookie 编码（`8bff` 序言）| 5 | v142 只生成 `6690`；另有大量未声明地址带 `8bff`，属同一缺口 |
| `and [mem],0` | 1 | 现代 MSVC 不生成 |

---

## 四、不可得 / 未解类别（U5–U27）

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
| U22 | noreturn 调用结尾的 `cc` 填充（工具边界）| 3 个（`0x004908C0` 近似同因）|
| U23 | switch 降级差异（比较链 + 共享出口不可兼得）| 2 个 |
| U24 | `function_extent` 越过 `ret`/尾跳转吞入后继字节（工具边界）| 3 个 |
| U25 | 条件钳位 `cmov` vs 分支 `or [mem],-1` | 1 个（`0x00493C07`）|
| U26 | setter + 标志重置块（保留重复 store、edx 存 flags）| 至少 18 个叶子 |
| U27 | 寄存器分配 / 条件返回布局差异 | `0x00440C20`、`0x00404CE0`、`0x0045DE80`、`0x0045E0A0`、`0x0049CD9B`/`BB` 等 |

> 各类详情见 `ledger/unresolved.md`。U22/U24 修 `check_witness.function_extent`/尾部填充比较即可验证（改门槛脚本需你批准）；
> U23/U25/U26 指向「另一版编译器/选项」的整族差异；是否扩大工具链范围需你裁决。

---

## 五、候选地图（2026-12-15 第 3 轮重算）

```
targets     1675（全部可识别函数）
known        327（//@witness 已声明 = P1 目标）
unmatched   1348
  含 call    1094（其中 727 个不带 8bff；长度 ≤70 的 114 个、≤120 的 211 个）
  叶子（无 call）180（非 8bff）  ← 此前「叶子已挖尽」的判断不成立
```

本轮 10 个新匹配中 8 个是叶子/纯成员函数，2 个含 call（`WaitCls::wait`、`VReleaser::run`）。

---

## 六、需要你裁决的事项

### 裁决 1：U13 —— G4 `while_should_be_for` 误报（18 项）

`scan_while()` 没区分主控变量与安全上限。改成 for 会破坏字节，因此保持 while，G4 如实 FAIL。

### 裁决 2：U21 —— G3 `source_fully_unrolled` 误报（5 项）

共享错误/返回块被回跳，G3 当成循环；改成循环会破坏字节，保持源码原样，G3 如实 FAIL。

### 裁决 3：U22 / U24 —— 是否允许修 `check_witness.function_extent` 与尾部填充裁剪

- U22：3 个函数指令序列一致，只差单函数 TU 末尾 1 个 `cc` 填充（`0x00499242`/`0x00499267`/`0x00490571`）。
- U24：3 个函数 actual 函数体与目标前 N 字节一致，但 extent 吞入后继小函数/`cc`（`0x004903FE`/`0x004312D0`/`0x00448070`）。
修它们属于改门槛语义，Agent 不自行改。

### 裁决 4：U23 / U25 / U26 / `8bff` —— 是否扩大工具链范围

U23 用 v141 `/O1` 仅差 3 处共享出口；U26 影响至少 18 个叶子；`8bff` 序言与大量 U7 帧缺口
共同指向「部分 TU 可能由 v142 之外的编译器/选项生成」。需你决定是否允许 conflict proposal。

---

## 七、诚实评价

### 已达到

- **P1 302/327 = 92.4%**（第 3 轮 2 批新增 10 个地址，全部首次通过；本轮先写 8 个叶子 + 2 个含 call）
- 剩余 25 个 DIFF 仍为原已知不可得集合，**无既有匹配退化**
- G1 PASS（248 definitions / 256 instances）；G4 0 parse error
- 纠正了前两轮的错误判断：叶子函数池仍有 180 个非 `8bff` 未匹配，不是「已挖尽」

### 未解决

- 含 call 仍占 unmatched 的 81%（1094/1348）；非 8bff 含 call ≤70 字节 114 个
- U26 整族（≥18 个叶子）与 U27 的寄存器/布局差异、U7 帧缺口属编译器差异，未匹配
- U22/U24 是工具边界，U23/U25/U26 是编译器选择差异，均需裁决

---

## 八、文件索引

| 路径 | 内容 |
|---|---|
| `AGENTS.md` | 完整规约（§0-§13 + 附录）|
| `docs/MATCHED.md` | 已匹配函数分类清单（历史快照，最新数字以本文件为准）|
| `docs/CANDIDATE-MAP.md` | 未匹配函数构成 + 扫描结论 |
| `ledger/unresolved.md` | U5–U27 各类不可得详情 |
| `ledger/violations.md` | V1–V3 违规记录 |
| `tools/check_bytes.py` | P1 验证器 |
| `tools/check_types.py` | G1 |
| `tools/check_structure.py` | G3 |
| `tools/check_style.py` | G4 |
| `tools/check_behavior.py` | G2+（unicorn 行为等价）|
