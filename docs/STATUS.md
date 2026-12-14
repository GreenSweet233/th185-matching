# TH185 字节级匹配反编译 —— 现状与决策报告

> 生成时间：2026-12-15（第 41 批匹配后更新）
> 仓库提交：见 `git log`（本文件不维护提交号，避免漂移）
> 本文件是给人类看的**单一入口**：当前进度、已验证的事实、需要你裁决的事项。
> 数据全部来自实跑，不含估算。

---

## 一、一句话现状

**304 个函数有源码，其中 279 个通过 P1 逐字节比对（91.8%）。**
**剩余 25 个全部是已知不可得（U5–U21），不是技术问题，也不是还没做。**

```
P1        279 / 304  = 91.8%
G1         PASS（210 definitions / 218 instances）
G3         FAIL（5 项 source_fully_unrolled，全是 U21 共享尾部块误报）
G4         FAIL（18 项 while_should_be_for，全是 U13 误报；0 parse error）
G2         INCOMPLETE（304 / 1675 = 18.15%）
G2+        PASS（51 / 51，本轮未改动行为用例）
G5 / G6    INCOMPLETE
```

### 进展轨迹（第 236 轮 → 第 41 批）

```
194 → 196 → 197 → 198 → 200 → 201 → 202 → 203 → 205 → 207 → 209 → 210 → 211
    → 212 → 214 → 216 → 217 → 219 → 222 → 223 → 225 → 229 → 237 → 246 → 250
    → 257 → 267 → 272 → 279 / 304（Batch37–41，本轮 +29 个地址）
```

---

## 二、本轮新增（Batch37–41，共 29 个地址，全部 P1 MATCH）

| 批 | 地址数 | 内容 |
|---|---:|---|
| Batch37 | 7（3 个源函数）| 错误校验族：`SingleSlot::check`（3 地址同码）、`Offset8Slot::check`（2）、`PairSlot::check`（2）|
| Batch38 | 10 | `roll_scaled`、`HandleSlot::release`、`Markable::mark`、`clear_flag_if_idle`、`call_with_eight`、`forward_pointer`、`OwnedSlot::release_slot`、`run_checks`、`create_handle`、`handle_ready` |
| Batch39 | 5 | `CollectAll::run`（虚调用累加）、`ListPush::push_front`、`Markable::unmark`、`ThreadCleanup::run`、`PlanSubmit::run` |
| Batch40 | 5 | `AddSlot::add`、`ListProcessor::process`（虚调用循环）、`DataSlot::apply`、`DispatchCaller::call`、`Destroyable::destroy` |
| Batch41 | 2 | `close_global_handles`、`read_input_state` |

### 本轮新增的已验证代码生成规则

| # | 规则 | 说明 |
|---|---|---|
| 11 | `_InterlockedExchange` | `xor eax,eax; mov ecx,imm; xchg [ecx],eax` 来自该 intrinsic；手写 `extern "C" long __cdecl _InterlockedExchange(long volatile*, long);` 即可（不加 `<intrin.h>`，clang 解析也过）|
| 12 | 返回值被使用 → 不尾调用 | `return fn(...);` 在 `/O2` 下变 `jmp fn`；`/Os` 保留 `call`（`0x0048FD03` / `0x0048FDDE`）|
| 13 | `int` 返回 vs `bool` 返回 | `0x004AA0A0` 写成 `bool` 只有 27 字节；写 `int` 才有 `xor eax,eax; cmp ecx,-1; setne al`（31 字节）|
| 14 | 虚调用表偏移 | 旧式函数指针成员（`call eax`）≠ 虚成员（`call [eax+0x28]`）；补足前置虚函数即可命中 |
| 15 | 局部指针跨调用 | 全局指针先拷进局部（`T* p = g;`），编译器才用 esi/ecx 跨 call 保存；直接 `g->` 会在调用后重新加载 |
| 16 | 静态成员 = 自由函数 + 类型可见 | check_bytes 只有成员路径带入 hpp 类型；且匿名 namespace 类型出现在函数签名里会让 MSVC 丢弃整个 `.text` |
| 17 | `switch` 与 if 链 | v142 对 0..9 全覆盖的 switch 一律生成跳转表；目标若是比较链，见 U23 |

---

## 三、剩余 25 个 DIFF 的构成（P1 分母内）

| 类 | 数量 | 性质 |
|---|---:|---|
| `fsincos`（U5）| 19 | CRT 内部 x87 复合指令，C 前端不生成 |
| cookie 编码（`8bff` 序言）| 5 | v142 只生成 `6690`；另有 441 个未声明地址带 `8bff`，属同一缺口 |
| `and [mem],0` | 1 | 现代 MSVC 不生成 |

---

## 四、不可得 / 未解类别（U5–U23）

| 类 | 主题 | 代表 |
|---|---|---|
| U5 | `fsincos` | 19 个 |
| U6 | `test dl,1` vs `test al,1`（寄存器选择）| 12 个 |
| U7 | `push ecx` 未使用局部槽 + 栈帧 | 旧 3 个 + 本轮 6 个新候选（`0x004336E0` 等）|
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
| U21 | G3 共享尾部块 → 回跳误判循环 | **5 个**（本轮 +3：`0x0049117E` / `0x0049CFBF` / `0x0049CFE0`）|
| U22 | noreturn 调用结尾的 `cc` 填充（工具边界）| 3 个（`0x00499242` / `0x00499267` / `0x00490571`）|
| U23 | switch 降级差异（比较链 + 共享出口不可兼得）| 2 个（`0x0049BBE4` / `0x0049BC25`）|

> 各类详情见 `ledger/unresolved.md`。U22 只需裁剪 `.obj` 尾部填充即可验证（改门槛脚本需你批准）；
> U23 的 v141 `/O1` 只差共享出口合并，是否扩大工具链范围同样需要你裁决。

---

## 五、候选地图（2026-12-15 重算）

```
targets     1675（全部可识别函数）
known        304（//@witness 已声明 = P1 目标）
unmatched   1371
  含 call    1109（其中 742 个不带 8bff；长度 ≤70 的 125 个、≤120 的 226 个）
```

本轮全部 29 个新匹配都来自「无 8bff 的含 call 小函数」池；之前的叶子函数区间已挖尽。

---

## 六、需要你裁决的事项

### 裁决 1：U13 —— G4 `while_should_be_for` 误报（18 项）

`scan_while()` 的判据是「循环体里有 `++n` 就 FAIL」，没区分 n 是主控变量还是安全上限。
角度归一化族（Batch22/23/30/32）的 n 是后者。**改成 for 会破坏字节**，因此保持 while，G4 如实 FAIL。

### 裁决 2：U21 —— G3 `source_fully_unrolled` 误报（5 项）

共享错误/返回块被回跳，G3 当成循环；改成循环会破坏字节，保持源码原样，G3 如实 FAIL。

### 裁决 3：U22 —— 是否允许 check_bytes 裁剪 `.obj` 尾部 `cc` 填充

3 个函数的指令序列已逐字节一致（`0x00499242`/`0x00499267`/`0x00490571`），只差单函数 TU 末尾多出的 1 个 `cc`。
裁剪填充属于改门槛语义，Agent 不自行改。

### 裁决 4：U23 / `8bff` —— 是否扩大工具链范围

441 个未声明函数带 `8bff` 序言；U23 的 2 个函数用 v141 `/O1` 仅差 3 处共享出口。
两者都指向「部分 TU 可能由 v142 之外的编译器/选项生成」，但锁定 v142 下无法复现；需你决定是否允许 conflict proposal。

---

## 七、诚实评价

### 已达到

- **P1 279/304 = 91.8%**（本轮 5 批新增 29 个地址，全部首次通过）
- 剩余 25 个 DIFF 仍为原已知不可得集合，**无既有匹配退化**
- G1 恢复 PASS（Batch40 曾与既有 `ListNode`/`ListHolder`/`DispatchTarget` 重名，已改名修复）
- G4 parse error 清零（`<intrin.h>` 改为自声明并匹配 clang builtin 签名）

### 未解决

- 含 call 仍占 unmatched 的 81%（1109/1371）；本轮证明「非 8bff 短函数」仍有可挖空间（≤70 字节仍有 125 个）
- U7 的新 6 个候选（缺未使用 4 字节局部槽）与 U23（switch 降级）需工具链层面裁决
- U21 误报增至 5 项、G4 U13 误报 18 项，等待人类裁决

### 本轮新增的自我纠错

| 错误/差点犯的错 | 真相 | 教训 |
|---|---|---|
| Batch38 用 `<intrin.h>` | 成员函数路径不带 `<intrin.h>`，且 emsdk clang 解析报 builtin 冲突 | 自声明 intrinsic 并完全匹配 clang builtin 签名 |
| 自由函数签名用匿名 namespace 类型 | MSVC 丢弃 `.text`，只有 `.drectve/.debug$S/.chks64` | 改 static 成员走成员路径 |
| hpp 的 `extern SomeStruct* g;` | 自由函数路径只带 extern 行、不带 struct 定义 → 首行编译错 | 需要类型可见的单元统一走成员路径 |
| Batch40 新结构体与既有同名 | G1 cross_tu_mismatch 3 项 | 新增类型前先 grep 全仓重名 |

---

## 八、文件索引

| 路径 | 内容 |
|---|---|
| `AGENTS.md` | 完整规约（§0-§13 + 附录）|
| `docs/MATCHED.md` | 已匹配函数分类清单（历史快照，最新数字以本文件为准）|
| `docs/CANDIDATE-MAP.md` | 未匹配函数构成 + 扫描结论 |
| `ledger/unresolved.md` | U5–U23 各类不可得详情 |
| `ledger/violations.md` | V1–V3 违规记录 |
| `tools/check_bytes.py` | P1 验证器 |
| `tools/check_types.py` | G1 |
| `tools/check_structure.py` | G3 |
| `tools/check_style.py` | G4 |
| `tools/check_behavior.py` | G2+（unicorn 行为等价）|
