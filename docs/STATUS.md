# TH185 字节级匹配反编译 —— 现状与决策报告

> 生成时间：2026-12-15（第 48 批匹配后更新）
> 仓库提交：见 `git log`（本文件不维护提交号，避免漂移）
> 本文件是给人类看的**单一入口**：当前进度、已验证的事实、需要你裁决的事项。
> 数据全部来自实跑，不含估算。

---

## 一、一句话现状

**336 个函数有源码，其中 311 个通过 P1 逐字节比对（92.6%）。**
**剩余 25 个全部是已知不可得（U5–U21），不是技术问题，也不是还没做。**

```
P1        311 / 336  = 92.6%
G1         PASS（265 definitions / 273 instances）
G3         FAIL（5 项 source_fully_unrolled，全是 U21 共享尾部块误报）
G4         FAIL（18 项 while_should_be_for，全是 U13 误报；0 parse error）
G2         INCOMPLETE（336 / 1675 = 20.06%）
G2+        PASS（51 / 51，本轮未改动行为用例）
G5 / G6    INCOMPLETE
```

### 进展轨迹（第 236 轮 → 第 48 批）

```
194 → 196 → 197 → 198 → 200 → 201 → 202 → 203 → 205 → 207 → 209 → 210 → 211
    → 212 → 214 → 216 → 217 → 219 → 222 → 223 → 225 → 229 → 237 → 246 → 250
    → 257 → 267 → 272 → 279 → 289 → 292 → 300 → 302 → 308 → 310 → 311 / 336
    （Batch48，本轮 +1 个地址）
```

---

## 二、本轮新增（Batch48，1 个地址，P1 MATCH）

| 地址 | 长度 | 内容 | flags |
|---|---:|---|---|
| `0x00491512` | 14 | `guard_init_491512`：调用 `ensure_state_491520()`，返回 0 时再调用 `fail_state_49EF20()` | /O2 |

目标字节：`e809000000 85c0 0f8401da0000 c3` = call / test eax,eax / je（远目标 0x49EF20）/ ret。

### 本轮新增的已验证规则

| # | 规则 | 说明 |
|---|---|---|
| 39 | `if (helper() == 0) fail();` 直接编译成 test + je 远目标 + ret | je 的目标 0x49EF20 在远处冷块；P1 把 rel32 归零后字节一致（`0x00491512`）|
| 40 | 自由函数的 helper 声明要在 hpp 里写 `extern` | `check_bytes` 的 hpp 前缀只抄 `constexpr` / `static const` / `extern ...;` 行；写成 `int foo();` 会 C3861 找不到 |

### 本轮近失配（未收入，U27 / U24 补充）

- `0x00471080` / `0x004710B0` / `0x004710F0`：44/64/87 字节 XOR 解密三族。做到同长度（44）但寄存器角色对称（base 指针放 eax 而非 ecx）。
- `0x0048F6D3`：14 字节 singleton guard thunk。v142 给 13 字节 `jne helper(rel32); ret`，目标是 `jne short; ret; jmp helper`。
- `0x00424000`：24 字节 cdecl 壳（ecx 值 + 3 stack 参数）。thiscall 模型得 `ret 0xc` 无 `add esp`，调用约定仍待解。
- `0x0043FE00`：106 字节 0x88-byte 槽 setter，同长度但编译器把 0x6380 折进基址、push esi/edi 角色互换。
- `0x0049443F`：31 字节 bit5→or 0x80 的 helper 调用，编译器走 `test mem` / `cmov`，没有目标的 shr/test 形态。
- `0x00490B8B`：9 字节 `call; add eax,0x14; ret` 的 probe 与目标前 9 字节一致，但 P1 的 extent 是 14 字节（吞掉紧随的 `jmp 0x49EBA2` 下一 thunk）→ U24 补充。

---

## 三、剩余 25 个 DIFF 的构成（P1 分母内）

| 类 | 数量 | 性质 |
|---|---:|---|
| `fsincos`（U5）| 19 | CRT 内部 x87 复合指令，C 前端不生成 |
| cookie 编码（`8bff` 序言）| 5 | v142 只生成 `6690`；另有大量未声明地址带 `8bff`，属同一缺口 |
| `and [mem],0` | 1 | 现代 MSVC 不生成 |

---

## 四、不可得 / 未解类别（U5–U29）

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

> 各类详情见 `ledger/unresolved.md`。U22/U24/U29 修 `check_witness.function_extent` 即可验证；
> U23/U25/U26/U27 指向「另一版编译器/选项」的整族差异；U28 是 G3 对 rep movsd / 共享尾声回跳的误报。

---

## 五、候选地图（2026-12-15 第 6 轮重算）

```
targets     1675（全部可识别函数）
known        336（//@witness 已声明 = P1 目标）
unmatched   1339
  含 call    1093（其中 726 个不带 8bff；长度 ≤70 的 113 个、≤120 的 210 个）
  叶子（无 call）172（非 8bff）
```

本轮 1 个新匹配是带 1 个调用的 cdecl 守卫函数（`0x00491512`）。

---

## 六、需要你裁决的事项

### 裁决 1：U13 —— G4 `while_should_be_for` 误报（18 项）

`scan_while()` 没区分主控变量与安全上限。改成 for 会破坏字节，因此保持 while，G4 如实 FAIL。

### 裁决 2：U21 —— G3 `source_fully_unrolled` 误报（5 项）

共享错误/返回块被回跳，G3 当成循环；改成循环会破坏字节，保持源码原样，G3 如实 FAIL。

### 裁决 3：U22 / U24 / U29 —— 是否允许修 `check_witness.function_extent`

- U22：3 个函数指令序列一致，只差单函数 TU 末尾 1 个 `cc` 填充。
- U24：3 个函数实际函数体与目标前 N 字节一致，但 extent 吞入后继小函数/`cc`；第 6 轮 `0x00490B8B` 又是被吞掉后继 `jmp 0x49EBA2` 的 5 字节。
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

- **P1 311/336 = 92.6%**（第 6 轮 1 批新增 1 个地址，首次通过）
- 剩余 25 个 DIFF 仍为原已知不可得集合，**无既有匹配退化**
- G1 PASS（265 definitions / 273 instances）；G4 18 项、0 parse error（104 files）；G3 仍为 5 项（与上轮相同）
- 第 6 轮试了 15 个候选族，只收入 1 个；其余都以 1-2 条指令/寄存器差异记入 U27/U24

### 未解决

- 含 call 仍占 unmatched 的 82%（1093/1339）；非 8bff 含 call ≤70 字节 113 个
- U27 近失配：`0x004914BA`、`0x004282B0`、`0x004283B0`、`0x00471080` 三族、`0x0048F6D3`、`0x0043FE00` 等只差 1-2 条指令/寄存器分配
- U26 整族、U27 若干、U7 帧缺口、U22/U24/U29 工具边界、U28 两项被拒候选均未收录，需裁决

---

## 八、文件索引

| 路径 | 内容 |
|---|---|
| `AGENTS.md` | 完整规约（§0-§13 + 附录）|
| `docs/MATCHED.md` | 已匹配函数分类清单（历史快照，最新数字以本文件为准）|
| `docs/CANDIDATE-MAP.md` | 未匹配函数构成 + 扫描结论 |
| `ledger/unresolved.md` | U5–U29 各类不可得详情 |
| `ledger/violations.md` | V1–V3 违规记录 |
| `tools/check_bytes.py` | P1 验证器 |
| `tools/check_types.py` | G1 |
| `tools/check_structure.py` | G3 |
| `tools/check_style.py` | G4 |
| `tools/check_behavior.py` | G2+（unicorn 行为等价）|
