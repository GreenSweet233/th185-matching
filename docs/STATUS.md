# TH185 字节级匹配反编译 —— 现状与决策报告

> 生成时间：2026-12-15（第 46 批匹配后更新）
> 仓库提交：见 `git log`（本文件不维护提交号，避免漂移）
> 本文件是给人类看的**单一入口**：当前进度、已验证的事实、需要你裁决的事项。
> 数据全部来自实跑，不含估算。

---

## 一、一句话现状

**333 个函数有源码，其中 308 个通过 P1 逐字节比对（92.5%）。**
**剩余 25 个全部是已知不可得（U5–U21），不是技术问题，也不是还没做。**

```
P1        308 / 333  = 92.5%
G1         PASS（263 definitions / 271 instances）
G3         FAIL（5 项 source_fully_unrolled，全是 U21 共享尾部块误报）
G4         FAIL（18 项 while_should_be_for，全是 U13 误报；0 parse error）
G2         INCOMPLETE（333 / 1675 = 19.88%）
G2+        PASS（51 / 51，本轮未改动行为用例）
G5 / G6    INCOMPLETE
```

### 进展轨迹（第 236 轮 → 第 46 批）

```
194 → 196 → 197 → 198 → 200 → 201 → 202 → 203 → 205 → 207 → 209 → 210 → 211
    → 212 → 214 → 216 → 217 → 219 → 222 → 223 → 225 → 229 → 237 → 246 → 250
    → 257 → 267 → 272 → 279 → 289 → 292 → 300 → 302 → 308 / 333
    （Batch46，本轮 +6 个地址）
```

---

## 二、本轮新增（Batch46，6 个地址，全部 P1 MATCH）

| 地址 | 长度 | 内容 | flags |
|---|---:|---|---|
| `0x00431240` | 30 | `BitFlagSlot::set`：按位改写 flags 第 11 位 | /O2 |
| `0x00434020` | 56 | `EnemyLookupById::run`：按 id 遍历敌人链表 | /O2 |
| `0x0048F650` | 50 | `SlotLookup::get`：两级表查找 + 0x10 + 偏移 | /O2 |
| `0x00429BA0` | 72 | `EnemyLookupByIndex::run`：按槽位取 id 再查链表 | /O2 |
| `0x00402A00` | 65 | `RingPushSlot::push`：环形表写入 + 计数钳位 | /O2 |
| `0x004AACC0` | 67 | `PeSectionFinder2::find`：PE 节表按 RVA 查找（计数循环）| /O2 |

### 本轮新增的已验证代码生成规则

| # | 规则 | 说明 |
|---|---|---|
| 31 | 结果变量先声明 | `Item* result = 0;` 放在 `if (id == 0) return 0;` 之前，才先 `xor ecx,ecx`；放在后面就多一条指令（`0x00434020`）|
| 32 | 反复写字段而不是局部下标 | `arr1[counter] = f0; arr2[counter] = f8; ++counter;` 让编译器每次重载 `[ecx+0x8c]`；用局部 `idx` 会被折叠成 48 字节（`0x00402A00`）|
| 33 | PE 节表查找两种写法 | 计数循环 `unsigned n = sections; for (unsigned i = 0; i < n; ++i)` 命中 `0x004AACC0`（/O2）；指针区间写法虽能 P1 MATCH 但会触发 G3，见 U28 |
| 34 | `while` 改 `for` 保持字节 | `while (sec != end) { ...; sec++; }` 会被 G4 判 `while_should_be_for`；`for (; sec != end; ++sec)` 字节不变（复验 /O1 MATCH）且 G4 恢复 18 项；但 `0x0048F71F` 仍被 G3 拒（U28）|
| 35 | `flags = (flags & ~M) | ((v << k) & M)` | 生成 `xor eax,[flags]; and eax,M; xor [flags],eax` 三连（`0x00431240`）|
| 36 | `__stdcall` 静态成员 + 自定义返回类型 | 继续用成员/静态成员路径带入 hpp 类型，避免 MSVC 丢弃 `.text` |

### 本轮因新增 G3 失败而被剔除的候选（U28）

| 地址 | 长度 | P1 | G3 问题 | 处置 |
|---|---:|---|---|---|
| `0x00421CF0` | 40 | MATCH（/O2）| `loop_count_mismatch`：源码 1 循环 vs 二进制 0 回边（127 dword 拷贝被编译成 `rep movsd`）| 未收入 src；记录 U28 |
| `0x0048F71F` | 68 | MATCH（/O1）| `loop_count_mismatch`：源码 1 循环 vs 二进制 2 回边（循环 `jne` + 命中路径 `jmp` 回共享尾声）| 未收入 src；记录 U28 |

---

## 三、剩余 25 个 DIFF 的构成（P1 分母内）

| 类 | 数量 | 性质 |
|---|---:|---|
| `fsincos`（U5）| 19 | CRT 内部 x87 复合指令，C 前端不生成 |
| cookie 编码（`8bff` 序言）| 5 | v142 只生成 `6690`；另有大量未声明地址带 `8bff`，属同一缺口 |
| `and [mem],0` | 1 | 现代 MSVC 不生成 |

---

## 四、不可得 / 未解类别（U5–U28）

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
| U24 | `function_extent` 越过 `ret`/尾跳转吞入后继字节（工具边界）| 3 个 |
| U25 | 条件钳位 `cmov` vs 分支 `or [mem],-1` | 1 个 |
| U26 | setter + 标志重置块（保留重复 store、edx 存 flags）| 至少 18 个叶子 |
| U27 | 寄存器分配 / 条件返回布局差异 | `0x00440C20`、`0x00404CE0`、`0x0045DE80`、`0x0045E0A0`、`0x0049CD9B`/`BB`、`0x00405930`（仅 1 字节寄存器差）、`0x00441550`、`0x0045DE30`、`0x00433F60` 等 |
| U28 | **G3 `loop_count_mismatch` 误报（被拒候选）** | `0x00421CF0`（循环→rep movsd）、`0x00448F71F`→`0x0048F71F`（共享尾声回跳）|

> 各类详情见 `ledger/unresolved.md`。U22/U24 修 `check_witness.function_extent`/尾部填充比较即可验证（改门槛脚本需你批准）；
> U23/U25/U26 指向「另一版编译器/选项」的整族差异；U28 是 G3 对 rep movsd / 共享尾声回跳的误报。

---

## 五、候选地图（2026-12-15 第 4 轮重算）

```
targets     1675（全部可识别函数）
known        333（//@witness 已声明 = P1 目标）
unmatched   1342
  含 call    1094（其中 727 个不带 8bff；长度 ≤70 的 114 个、≤120 的 211 个）
  叶子（无 call）174（非 8bff）
```

本轮 6 个新匹配全部是叶子/纯成员函数（PE 节表查找 1 个、链表查找 2 个、查表 1 个、环形表 1 个、位标志 1 个）。

---

## 六、需要你裁决的事项

### 裁决 1：U13 —— G4 `while_should_be_for` 误报（18 项）

`scan_while()` 没区分主控变量与安全上限。改成 for 会破坏字节，因此保持 while，G4 如实 FAIL。

### 裁决 2：U21 —— G3 `source_fully_unrolled` 误报（5 项）

共享错误/返回块被回跳，G3 当成循环；改成循环会破坏字节，保持源码原样，G3 如实 FAIL。

### 裁决 3：U22 / U24 —— 是否允许修 `check_witness.function_extent` 与尾部填充裁剪

- U22：3 个函数指令序列一致，只差单函数 TU 末尾 1 个 `cc` 填充。
- U24：3 个函数实际函数体与目标前 N 字节一致，但 extent 吞入后继小函数/`cc`。
修它们属于改门槛语义，Agent 不自行改。

### 裁决 4：U28 —— G3 `loop_count_mismatch` 是否区分编译器循环折叠 / 共享尾声

- `0x00421CF0`：P1 MATCH，但 127 次 dword 循环被编译成 `rep movsd`（二进制无回边），G3 判 1 vs 0；`__movsd` intrinsic 变体 39 字节、寄存器顺序不符，未采用。
- `0x0048F71F`：P1 MATCH（/O1），目标在命中路径用 `jmp` 回共享尾声，G3 把这条回跳也数成回边（1 vs 2）。
两者已从 src 剔除以保持 G3 失败集合与上一轮完全一致；如需收录需放宽/修正 G3 判据（需你批准）。

### 裁决 5：U23 / U25 / U26 / U27 / `8bff` —— 是否扩大工具链范围

多族函数语义已清、只差编译器寄存器/布局选择；`8bff` 与 U7 帧缺口同样指向「部分 TU 由 v142 之外的编译器/选项生成」。需你决定是否允许 conflict proposal。

---

## 七、诚实评价

### 已达到

- **P1 308/333 = 92.5%**（第 4 轮 1 批新增 6 个地址，全部首次通过）
- 剩余 25 个 DIFF 仍为原已知不可得集合，**无既有匹配退化**
- G1 PASS（263 definitions / 271 instances）；G4 18 项、0 parse error；G3 仍为 5 项（与上一轮相同）
- 本轮曾写出 8 个 P1 匹配，其中 2 个（`0x00421CF0`、`0x0048F71F`）因引入新的 G3 `loop_count_mismatch` 被剔除，已如实登记 U28

### 未解决

- 含 call 仍占 unmatched 的 82%（1094/1342）；非 8bff 含 call ≤70 字节 114 个
- U27 中 `0x00405930` 只差 1 字节寄存器（`[eax+0x5bc]` vs `[ecx+0x5bc]`）仍未能通过源码写法纠正
- U26 整族、U27 若干、U7 帧缺口、U22/U24 工具边界、U28 两项被拒候选均未收录，需裁决

---

## 八、文件索引

| 路径 | 内容 |
|---|---|
| `AGENTS.md` | 完整规约（§0-§13 + 附录）|
| `docs/MATCHED.md` | 已匹配函数分类清单（历史快照，最新数字以本文件为准）|
| `docs/CANDIDATE-MAP.md` | 未匹配函数构成 + 扫描结论 |
| `ledger/unresolved.md` | U5–U28 各类不可得详情 |
| `ledger/violations.md` | V1–V3 违规记录 |
| `tools/check_bytes.py` | P1 验证器 |
| `tools/check_types.py` | G1 |
| `tools/check_structure.py` | G3 |
| `tools/check_style.py` | G4 |
| `tools/check_behavior.py` | G2+（unicorn 行为等价）|
