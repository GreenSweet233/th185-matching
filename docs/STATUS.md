# TH185 字节级匹配反编译 —— 现状与决策报告

> 生成时间：2026-12-15（第 47 批匹配后更新）
> 仓库提交：见 `git log`（本文件不维护提交号，避免漂移）
> 本文件是给人类看的**单一入口**：当前进度、已验证的事实、需要你裁决的事项。
> 数据全部来自实跑，不含估算。

---

## 一、一句话现状

**335 个函数有源码，其中 310 个通过 P1 逐字节比对（92.5%）。**
**剩余 25 个全部是已知不可得（U5–U21），不是技术问题，也不是还没做。**

```
P1        310 / 335  = 92.5%
G1         PASS（265 definitions / 273 instances）
G3         FAIL（5 项 source_fully_unrolled，全是 U21 共享尾部块误报）
G4         FAIL（18 项 while_should_be_for，全是 U13 误报；0 parse error）
G2         INCOMPLETE（335 / 1675 = 20.00%）
G2+        PASS（51 / 51，本轮未改动行为用例）
G5 / G6    INCOMPLETE
```

### 进展轨迹（第 236 轮 → 第 47 批）

```
194 → 196 → 197 → 198 → 200 → 201 → 202 → 203 → 205 → 207 → 209 → 210 → 211
    → 212 → 214 → 216 → 217 → 219 → 222 → 223 → 225 → 229 → 237 → 246 → 250
    → 257 → 267 → 272 → 279 → 289 → 292 → 300 → 302 → 308 → 310 / 335
    （Batch47，本轮 +2 个地址）
```

---

## 二、本轮新增（Batch47，2 个地址，全部 P1 MATCH）

| 地址 | 长度 | 内容 | flags |
|---|---:|---|---|
| `0x00423FC0` | 61 | `SearchList47::contains`：在 int 数组里查找值，找到返回 1 | /O2 |
| `0x00428320` | 137 | `VecSix47::add`：两个 6-float 向量相加，并把第 2..5 个 float 转成 4 个 byte | /O2 |

### 本轮新增的已验证代码生成规则

| # | 规则 | 说明 |
|---|---|---|
| 37 | `int n = count; for (int i = 0; i < n; ++i)` | 先把 `count` 读进 esi，再 `xor edx,edx` 开始下标；先写 `if (count <= 0) return 0;` 会差 1 条指令（`0x00423FC0`）|
| 38 | 编译器展开的 float 循环要手写 | 6 个 float 的加法若写 `for (i = 0; i < 6; ++i)`，v142 会完全展开（字节相同），但 G3 会报「源码 2 循环 vs 二进制 1 回边」；手写 6 句、只保留 4 次字节转换循环才过 G3（`0x00428320`）|

### 本轮 P1 字节级已验证、但因 `function_extent` 回溯问题未收入的候选（U29）

| 地址 | 长度 | P1 vs 探针 | 问题 | 处置 |
|---|---:|---|---|---|
| `0x00473650` | 24 | 源码编译产物与目标 24 字节完全一致（/O2）| `function_extent` 的 `find_function_start` 回溯到 `0x47361b`，把前置跳转表算进来（orig=77 字节）| 未收入 src；记录 U29 |

关键点：目标 24 字节构造体 = `xorps xmm0,xmm0; mov eax,ecx; movq [ecx+4],xmm0; mov [ecx+4], "bad array new length"; mov [ecx], vftable; ret`；
源模型是「非虚基类的 8 字节聚合成员 `: msg()` 零初始化（xorps+movq），再在函数体写 `msg.text`，派生类加 virtual 后 vftable 最后写」。

### 本轮 U27 补充（近失配，未收入）

- `0x004914BA`（60 字节）：跳过 5 字节、2 字节展开的无符号字符串比较。最接近的 `unsigned char` 手写展开 62 字节，比目标多 `push ebx`，且差异路径是 `and eax,-2; inc eax` 而不是 `or eax,1`。
- `0x004282B0`（106 字节）：成员 `__vectorcall`，4 个 float + 一个占 edx 的未用 int + 栈上 out 指针；已做到 106 字节，只差末尾两次乘法/store 顺序（目标 `mul v4; mul v5; store v4; store v5`，我们 `mul v4; store v4; mul v5; store v5`）。
- `0x004283B0`（88 字节）：成员 `__vectorcall`，目标用 xmm1..xmm3 + 3 个栈 float 填 6 个字段；v142 的 7 个 float 参数分配为 xmm1..xmm5 + 1 个栈 float。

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
| U24 | `function_extent` 越过 `ret`/尾跳转吞入后继字节（工具边界）| 3 个 |
| U25 | 条件钳位 `cmov` vs 分支 `or [mem],-1` | 1 个 |
| U26 | setter + 标志重置块（保留重复 store、edx 存 flags）| 至少 18 个叶子 |
| U27 | 寄存器分配 / 条件返回布局差异 | 第 4/5 轮新增 `0x00405930`、`0x00441550`、`0x0045DE30`、`0x00433F60`、`0x004914BA`、`0x004282B0`、`0x004283B0` 等 |
| U28 | **G3 `loop_count_mismatch` 误报（被拒候选）** | `0x00421CF0`（循环→rep movsd）、`0x0048F71F`（共享尾声回跳）|
| U29 | **`function_extent` 回溯吞掉前置跳转表**（工具边界）| `0x00473650`（24 字节构造体与源模型字节一致，但 extent 从 0x47361b 起算 77 字节）|

> 各类详情见 `ledger/unresolved.md`。U22/U24/U29 修 `check_witness.function_extent` 即可验证；
> U23/U25/U26/U27 指向「另一版编译器/选项」的整族差异；U28 是 G3 对 rep movsd / 共享尾声回跳的误报。

---

## 五、候选地图（2026-12-15 第 5 轮重算）

```
targets     1675（全部可识别函数）
known        335（//@witness 已声明 = P1 目标）
unmatched   1340
  含 call    1094（其中 727 个不带 8bff；长度 ≤70 的 114 个、≤120 的 211 个）
  叶子（无 call）172（非 8bff）
```

本轮 2 个新匹配全部是成员函数（int 数组查值、6-float 向量相加 + 4 字节截断）。

---

## 六、需要你裁决的事项

### 裁决 1：U13 —— G4 `while_should_be_for` 误报（18 项）

`scan_while()` 没区分主控变量与安全上限。改成 for 会破坏字节，因此保持 while，G4 如实 FAIL。

### 裁决 2：U21 —— G3 `source_fully_unrolled` 误报（5 项）

共享错误/返回块被回跳，G3 当成循环；改成循环会破坏字节，保持源码原样，G3 如实 FAIL。

### 裁决 3：U22 / U24 / U29 —— 是否允许修 `check_witness.function_extent`

- U22：3 个函数指令序列一致，只差单函数 TU 末尾 1 个 `cc` 填充。
- U24：3 个函数实际函数体与目标前 N 字节一致，但 extent 吞入后继小函数/`cc`。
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

- **P1 310/335 = 92.5%**（第 5 轮 1 批新增 2 个地址，全部首次通过）
- 剩余 25 个 DIFF 仍为原已知不可得集合，**无既有匹配退化**
- G1 PASS（265 definitions / 273 instances）；G4 18 项、0 parse error（102 files）；G3 仍为 5 项（与上轮相同）
- 本轮另找到 `0x00473650` 的 24 字节字节级源码模型，但 P1 因 function_extent 回溯无法定位，登记 U29 后剔除

### 未解决

- 含 call 仍占 unmatched 的 82%（1094/1340）；非 8bff 含 call ≤70 字节 114 个
- U27 近失配（`0x004914BA`、`0x004282B0`、`0x004283B0` 等）只差 1-2 条指令/寄存器分配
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
