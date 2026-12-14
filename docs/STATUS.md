# TH185 字节级匹配反编译 —— 现状与决策报告

> 生成时间：2026-12-15（第 43 批匹配后更新）
> 仓库提交：见 `git log`（本文件不维护提交号，避免漂移）
> 本文件是给人类看的**单一入口**：当前进度、已验证的事实、需要你裁决的事项。
> 数据全部来自实跑，不含估算。

---

## 一、一句话现状

**317 个函数有源码，其中 292 个通过 P1 逐字节比对（92.1%）。**
**剩余 25 个全部是已知不可得（U5–U21），不是技术问题，也不是还没做。**

```
P1        292 / 317  = 92.1%
G1         PASS（233 definitions / 241 instances）
G3         FAIL（5 项 source_fully_unrolled，全是 U21 共享尾部块误报）
G4         FAIL（18 项 while_should_be_for，全是 U13 误报；0 parse error）
G2         INCOMPLETE（317 / 1675 = 18.93%）
G2+        PASS（51 / 51，本轮未改动行为用例）
G5 / G6    INCOMPLETE
```

### 进展轨迹（第 236 轮 → 第 43 批）

```
194 → 196 → 197 → 198 → 200 → 201 → 202 → 203 → 205 → 207 → 209 → 210 → 211
    → 212 → 214 → 216 → 217 → 219 → 222 → 223 → 225 → 229 → 237 → 246 → 250
    → 257 → 267 → 272 → 279 → 289 → 292 / 317（Batch42–43，本轮 +13 个地址）
```

---

## 二、本轮新增（Batch42–43，共 13 个地址，全部 P1 MATCH）

| 批 | 地址数 | 内容 |
|---|---:|---|
| Batch42 | 10 | `StreamObj::init`、`IdCollector::run`、`InitHelper::run`、`FloatInitObj::init`、`ResetTableOwner::reset`、`TableCaller::f`、`CloneTarget::CloneTarget`（构造函数）、`MarkOwner::mark`、`TokenParser::parse`、`AdvanceCls::advance` |
| Batch43 | 3 | `release_entry`、`sync_two_calls`、`notify_api` |

### 本轮新增的已验证代码生成规则

| # | 规则 | 说明 |
|---|---|---|
| 18 | 局部指针跨调用 | 全局管理员/表指针先拷进局部 `p = g`，两次成员调用之间编译器才把它留在 esi/ecx；直接 `g->` 会重新加载 |
| 19 | 聚合成员零初始化 `pair()` | 构造函数初始化列表 `: pair()`（8 字节聚合）→ `xorps xmm0,xmm0; movq [eax],xmm0`；`pair{0,0}` 或逐个赋 0 都不行 |
| 20 | 构造函数 vtable 由编译器写 | `CloneTarget::CloneTarget` 定义自动生成 `mov dword [esi], vtable`；有虚函数的类才能复现 |
| 21 | 函数表 `__fastcall` 调用 | `table[idx](this, 5)`（`extern void (__fastcall *table[])(void*, int)`）→ `mov eax,[eax*4+base]; mov edx,5; call eax` |
| 22 | 匿名 namespace 类型做全局 | 自由函数路径只带入 cpp 的匿名 namespace 块；带自定义类型的全局**定义**要写在匿名 namespace 内（只写 `extern` 报 C7631；写定义只多一个被重定位的符号，代码不变）|
| 23 | 静态成员承载自由函数 ABI | `__stdcall` 静态成员生成与自由函数相同的 `ret N`，但 check_bytes 走成员路径才带入 hpp 类型（`InitHelper::run`、`IdCollector::run`）|
| 24 | 虚调用表偏移 | `[eax+0x3c]` → 前 15 个虚函数；`[eax+0x28]` → 前 9 个（`call [edx+0x28]` 才是虚调用，函数指针成员是 `call eax`）|

---

## 三、剩余 25 个 DIFF 的构成（P1 分母内）

| 类 | 数量 | 性质 |
|---|---:|---|
| `fsincos`（U5）| 19 | CRT 内部 x87 复合指令，C 前端不生成 |
| cookie 编码（`8bff` 序言）| 5 | v142 只生成 `6690`；另有大量未声明地址带 `8bff`，属同一缺口 |
| `and [mem],0` | 1 | 现代 MSVC 不生成 |

---

## 四、不可得 / 未解类别（U5–U25）

| 类 | 主题 | 代表 |
|---|---|---|
| U5 | `fsincos` | 19 个 |
| U6 | `test dl,1` vs `test al,1`（寄存器选择）| 12 个 |
| U7 | `push ecx` 未使用局部槽 / 栈帧 / 对齐帧 | 旧 3 + 6 + 新增 `0x0048A650`、`0x00404B90`/`0x00404BB0`/`0x0045C9C0` |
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
| U23 | switch 降级差异（比较链 + 共享出口不可兼得）| 2 个 |
| U24 | `function_extent` 越过 `ret`/尾跳转吞入后继字节（工具边界）| 3 个（`0x004903FE` / `0x004312D0` / `0x00448070`）|
| U25 | 条件钳位 `cmov` vs 分支 `or [mem],-1` | 1 个（`0x00493C07`）|

> 各类详情见 `ledger/unresolved.md`。U22/U24 只需修 `check_witness.function_extent`/尾部填充比较即可验证（改门槛脚本需你批准）；
> U23 的 v141 `/O1` 只差共享出口合并，是否扩大工具链范围同样需要你裁决。

---

## 五、候选地图（2026-12-15 第 2 轮重算）

```
targets     1675（全部可识别函数）
known        317（//@witness 已声明 = P1 目标）
unmatched   1358
  含 call    1096（其中 729 个不带 8bff；长度 ≤70 的 114 个、≤120 的 213 个）
```

本轮 13 个新匹配全部来自「无 8bff 的含 call 小函数」池；之前叶子函数区间已挖尽。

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

### 裁决 4：U23 / `8bff` / U25 —— 是否扩大工具链范围

U23 用 v141 `/O1` 仅差 3 处共享出口；`8bff` 序言（441+ 未声明函数）与大量 U7 帧缺口指向「部分 TU 可能由 v142 之外的编译器/选项生成」。需你决定是否允许 conflict proposal。

---

## 七、诚实评价

### 已达到

- **P1 292/317 = 92.1%**（第 2 轮 2 批新增 13 个地址，全部首次通过）
- 剩余 25 个 DIFF 仍为原已知不可得集合，**无既有匹配退化**
- G1 PASS（233 definitions / 241 instances）；G4 0 parse error；U24/U25 新边界均已登记证据

### 未解决

- 含 call 仍占 unmatched 的 81%（1096/1358）；非 8bff 短函数仍可挖（≤70 字节 114 个）
- U7 新增 `0x0048A650` 与 3 个 `cvtss2sd/call/cvtsd2ss` 对齐帧函数（14 vs 23 字节）
- U22/U24 是工具边界，U23/U25 是编译器选择差异，均需裁决

---

## 八、文件索引

| 路径 | 内容 |
|---|---|
| `AGENTS.md` | 完整规约（§0-§13 + 附录）|
| `docs/MATCHED.md` | 已匹配函数分类清单（历史快照，最新数字以本文件为准）|
| `docs/CANDIDATE-MAP.md` | 未匹配函数构成 + 扫描结论 |
| `ledger/unresolved.md` | U5–U25 各类不可得详情 |
| `ledger/violations.md` | V1–V3 违规记录 |
| `tools/check_bytes.py` | P1 验证器 |
| `tools/check_types.py` | G1 |
| `tools/check_structure.py` | G3 |
| `tools/check_style.py` | G4 |
| `tools/check_behavior.py` | G2+（unicorn 行为等价）|
