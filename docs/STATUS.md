# TH185 字节级匹配反编译 —— 现状与决策报告

> 生成时间：2026-12-15（第 64 批匹配后更新）
> 仓库提交：见 `git log`（本文件不维护提交号，避免漂移）
> 本文件是给人类看的**单一入口**：当前进度、已验证的事实、需要你裁决的事项。
> 数据全部来自实跑，不含估算。

---

## 一、一句话现状

**363 个函数有源码，其中 339 个通过 P1 逐字节比对（93.4%）。**
**剩余 24 个全部是已知不可得（U5–U21），不是技术问题，也不是还没做。**

```
P1        339 / 363  = 93.4%
G1         PASS（293 definitions / 303 instances）
G3         FAIL（5 项 source_fully_unrolled，全是 U21 共享尾部块误报）
G4         FAIL（18 项 while_should_be_for，全是 U13 误报；0 parse error）
G2         INCOMPLETE（363 / 1675 = 21.67%）
G2+        PASS（51 / 51，本轮未改动行为用例）
G5 / G6    INCOMPLETE
```

### 进展轨迹（第 236 轮 → 第 64 批）

```
194 → 196 → 197 → 198 → 200 → 201 → 202 → 203 → 205 → 207 → 209 → 210 → 211
    → 212 → 214 → 216 → 217 → 219 → 222 → 223 → 225 → 229 → 237 → 246 → 250
    → 257 → 267 → 272 → 279 → 289 → 292 → 300 → 302 → 308 → 310 → 311 → 339 / 363
    （Batch64，本轮 +7 个地址）
```

---

## 二、本轮新增（Batch64，7 个地址，P1 MATCH /O2）

| 地址 | 长度 | flags offset | setter offset |
|---|---:|---:|---:|
| `0x0045E050` | 65 | 0x1c | 0x1f4 |
| `0x0046B940` | 83 | 0x46c | 0x20 |
| `0x0041C9D0` | 86 | 0x1cc | 0x1250 |
| `0x0041FAF0` | 86 | 0x1cc | 0xe48 |
| `0x00433C00` | 86 | 0xc0 | 0xac |
| `0x0044CDC0` | 86 | 0x158 | 0x17c |
| `0x0045D0F0` | 86 | 0xf8 | 0x134 |

U26 关窍（7 个 clean 变体全部转 MATCH）：

- setter 存 [ecx+S]；flags 在 F；阈值字段 fc=F-0x10、f10=F-0xc（volatile）、f14=F-8、f18=F-4；
- `f10` 必须 `volatile int`，才能保留目标重复的 `mov [ecx+0x10],0`；
- 函数返回类型 int + `return v;` 才让 flags 走 edx（并保留两侧 store）；
- 条件读必须经局部指针 + local cur：`unsigned* flagSlot=&flags; unsigned cur=*flagSlot;`，
  才能把 load flags 放在 setter store 之后（直接读 flags 会被 hoist 到函数开头）；
- 分支内语句顺序必须 `f10=0; f18=0; *flagSlot=cur|1;` 才得到目标 65B 级的 store 次序；
- 每个函数用各自的 struct 名（字段偏移不同），避免同名方法解析冲突；无零长度数组（0x433c00 的 gap=0 直接省略）。

### 上一轮保留

- 第 40 轮 Batch63 的 U20 四个 step 成员（含 volatile count / unsigned selector / __vectorcall）仍在 src。
- 第 35 轮修复的 `0x490463`（and [mem],0，/O1 /arch:IA32）仍保持 MATCH。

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
| U27 | 寄存器分配 / 条件返回布局差异 | 第 4-6 轮新增 `0x00405930`、`0x00441550`、`0x0045DE30`、`0x00433F60`、`0x004914BA`、`0x004282B0`、`0x004283B0`、`0x00471080`/`B0`/`F0`、`0x0048F6D3`、`0x00424000`、`0x0043FE00`、`0x0049443F` 等 |
| U28 | **G3 `loop_count_mismatch` 误报（被拒候选）** | `0x00421CF0`（循环→rep movsd）、`0x0048F71F`（共享尾声回跳）|
| U29 | **`function_extent` 回溯吞掉前置跳转表**（工具边界）| `0x00473650`（24 字节构造体与源模型字节一致，但 extent 从 0x47361b 起算 77 字节）|
| U30 | **G3 对 strcpy/strlen 内联的 source_fully_unrolled 误报（被拒候选）** | `0x0045AD40`（P1 MATCH 124 字节，但源码 0 循环 vs 二进制 2 回边）|

> 各类详情见 `ledger/unresolved.md`。U22/U24/U29 修 `check_witness.function_extent` 即可验证；
> U23/U25/U26/U27 指向「另一版编译器/选项」的整族差异；U28 是 G3 对 rep movsd / 共享尾声回跳的误报。

---

## 五、候选地图（2026-12-15 第 43 轮重算）

```
targets     1675（全部可识别函数）
known        363（//@witness 已声明 = P1 目标）
unmatched   1312
  含 call    1079（其中 712 个不带 8bff；长度 ≤70 的 100 个、≤120 的 196 个）
  叶子（无 call）159（非 8bff）
```

本轮 1 个新匹配是 bool 位域检查 + helper(8,0) `0x0049443F`（31 字节，thiscall，/O2），见 STATUS 本轮说明。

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

- `0x00421CF0`：P1 MATCH，但 127 次 dword 循环被编译成 `rep movsd`（二进制无回边），G3 判 1 vs 0。
- `0x0048F71F`：P1 MATCH（/O1），命中路径 `jmp` 回共享尾声被 G3 数成第 2 条回边（1 vs 2）。

### 裁决 5：U23 / U25 / U26 / U27 / `8bff` —— 是否扩大工具链范围

多族函数语义已清、只差编译器寄存器/布局选择；`8bff` 与 U7 帧缺口同样指向「部分 TU 由 v142 之外的编译器/选项生成」。需你决定是否允许 conflict proposal。

---

## 七、诚实评价

### 已达到

- **P1 339/363 = 93.4%**（第 43 轮 Batch64 新增 7 个 U26 地址）
- 剩余 24 个 DIFF（fsincos 19 / 8bff 5），**无既有匹配退化**
- G1 PASS（293 definitions / 303 instances）；G4 18 项、0 parse error（134 files）；G3 仍为 5 项（与上轮相同）
- 第 43 轮 Batch64 修复 U26 族 7 个 setter+flag 重置成员（volatile f10 + int 返回值 + 指针局部 cur）。`0x45AD40` 仍记 U30

### 未解决

- 含 call 仍占 unmatched 的 82%（1079/1312）；非 8bff 含 call ≤70 字节 100 个
- U27 近失配：`0x004914BA`、`0x004282B0`、`0x004283B0`、`0x00471080` 三族、`0x0048F6D3`、`0x0043FE00` 等只差 1-2 条指令/寄存器分配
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
