# TH185 字节级匹配反编译 —— 现状与决策报告

> 生成时间：2026-12-17（第 107 批匹配后更新）
> 仓库提交：见 `git log`（本文件不维护提交号，避免漂移）
> 本文件是给人类看的**单一入口**：当前进度、已验证的事实、需要你裁决的事项。
> 数据全部来自实跑，不含估算。

---

## 一、一句话现状

**425 个函数有源码，其中 401 个通过 P1 逐字节比对（94.4%）。**
**剩余 24 个全部是已知不可得（U5–U21），不是技术问题，也不是还没做。**

```
P1        401 / 425  = 94.4%
G1         PASS（398 definitions / 414 instances）
G3         FAIL（6 项 source_fully_unrolled：U21 5 项共享尾部块 + 0x48F795）
G4         FAIL（18 项 while_should_be_for，全是 U13 误报；0 parse error）
G2         INCOMPLETE（425 / 1675 = 25.37%）
G2+        PASS（51 / 51，本轮未改动行为用例）
G5 / G6    INCOMPLETE
```

### 进展轨迹（第 236 轮 → 第 77 批）

```
194 → 196 → 197 → 198 → 200 → 201 → 202 → 203 → 205 → 207 → 209 → 210 → 211
    → 212 → 214 → 216 → 217 → 219 → 222 → 223 → 225 → 229 → 237 → 246 → 250
    → 257 → 267 → 272 → 279 → 289 → 292 → 300 → 302 → 308 → 310 → 311 → 360 / 384
    → 361 / 385 → 362 / 386 → 363 / 387 → 364 / 388 → 365 / 389 → 366 / 390 → 367 / 391 → 370 / 394 → 371 / 395 → 372 / 396 → 373 / 397 → 374 / 398 → 375 / 399 → 376 / 400 → 377 / 401 → 378 / 402 → 379 / 403 → 380 / 404 → 381 / 405 → 382 / 406 → 388 / 412 → 390 / 414 → 391 / 415 → 392 / 416 → 393 / 417 → 394 / 418 → 395 / 419 → 396 / 420 → 397 / 421 → 398 / 422 → 399 / 423 → 400 / 424 → 401 / 425（Batch107，本轮 +2 个地址）
```

---

## 二、本轮新增（Batch107，2 个地址，P1 MATCH /O2）

| 地址 | 长度 | 形态 |
|---|---:|---|
| `0x00460740` | 89 | `Cls460::proc`：`__vectorcall` 成员，a/b 各 ×128 取整存 int 字段 f62c/f630，再 ×0.0078125 存 float 字段 f620/f624，调成员 helper(0x4607a0) |
| `0x004607a0` | 84 | `Cls460::helper`：this 在 ecx、一个 int 栈参；[+0x754]/[+0x854]/[+0x954]/[+0xa54]=1，再 loop 12 次把 grid[12][0x40] 的 grid[i][0]=1 |

关键点：

- 签名 `void __vectorcall Cls460::proc(float unused, float a, float b)`：this 在 ecx，a/b 落 xmm1/xmm2，xmm0 是未用首参；目标开头 `mulss xmm1,[0x4bc904]`（128.0f）、`push ecx` 后 `mulss xmm2,[0x4bc904]`，再 `cvttss2si edx,xmm1`、`cvttss2si eax,xmm2`；
- 关键差异：必须把 `f62c=(int)(a*128.0f); f630=(int)(b*128.0f);` 直接写进成员字段，再 `f620=(float)f62c*0.0078125f; f624=(float)f630*0.0078125f;` 从字段回读；用局部变量 ix/iy 缓存（variant A/B/D/H）时 v142 把 edx/eax 交换 → DIFF；
- 常量：0x4bc904=128.0f、0x4bc68c=0.0078125f（.rdata 实测）；末尾 `call 0x4607a0` 是成员 helper（`helper((int)this)` 写法得到 `e8` 目标，保留 call），注意不能把 helper 内联或写成无参。
- v142 `/MT /O2 /GS- /Oy-` 生成 89B 逐字节 MATCH；G1 PASS（398 definitions / 414 instances）、G3 该函数 loops 0=0、branches 0=0、token ratio 1.882；两函数同 TU 时 G1 仍 PASS、G3 失败仍 6 项、G4 仍 18 项 `while_should_be_for`、0 parse error。
- `0x4607a0`：v142 `/O2` 84B 逐字节 MATCH；`f754=f854=f954=fa54=1` 后 `for (int i=0;i<12;i++) grid[i][0]=1;` 得 `mov ecx,0xc ... mov [eax],1; lea eax,[eax+0x100]; sub ecx,1; jne` 循环（写成扁平索引 144 计数变 0x90 → DIFF）；G3 loops 1=1、branches 0≤1、token ratio 2.462 通过。
- 发现路径：从 never-mentioned 含 call 候选的反汇编里认出 `mulss ×128 → cvttss2si → cvtdq2ps ×0.0078125` 量化 idiom，按变体扫描命中 E/F/G；helper 0x4607a0 随即作为同族补入（Batch107b 同一提交）。

### 本轮其它探针（未入 src，P1 保持原状）

- `0x00433870`（Batch105）与 `0x00441280`（Batch106）已在先前后续轮入 src。
- `0x00402CF0`、`0x00402910`、`0x004337F0`、`0x00489EE0`/`0x0048A020` 的探针详见 ledger §31.33。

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
known        425（//@witness 已声明 = P1 目标）
unmatched   1250
  含 call    1030（其中 663 个不带 8bff；长度 ≤70 的 86 个、≤120 的 170 个）
  叶子（无 call）146（非 8bff）
```

本轮 2 个新匹配：Cls460::proc（`0x460740`，89B，/O2）与 Cls460::helper（`0x4607a0`，84B，/O2），见 STATUS 本轮说明。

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
