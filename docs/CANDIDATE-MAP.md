# 未匹配函数的真实构成（2026-11-25 统计）

> 本文件由第 244 轮统计得出，用于避免在错误方向上重复劳动。

## 一、P1 分母与 G2 候选池是两回事

| 概念 | 数量 | 定义 |
|---|---:|---|
| **P1 target** | **239** | 「已经写好源码、并声明了 `//@witness func=` 的函数」 |
| **G2 候选池** | 1675 | 二进制里所有可识别函数（含噪声） |
| **未匹配（去重）** | 1430 | 候选池 − 已声明 |

**关键：噪声（函数片段）只污染 G2 候选池，不影响 P1 分母。**

第 243 轮我曾提议「清理 9 个假目标可提升 P1 比例」——**这个提议是错的**，
核实后发现那 9 个地址根本不在 P1 target 里（`in_target=False`）。

## 二、1430 个未匹配函数的构成

```
函数片段（应从目标集剔除）   60   4.2%
含 call                    1099  76.9%
超长（>120 字节）             88   6.2%
叶子函数（可做）             183  12.8%
```

### 各分类的含义与可做性

| 类别 | 数量 | 可做性 |
|---|---:|---|
| **含 call** | 1099 | 低。需要函数间调用关系（callee 源码或正确符号）。少数已匹配（如 `0x0048F711`）。|
| **叶子函数** | 183 | **中**。唯一可批量尝试的部分，但已挖掉大部分。|
| **超长** | 88 | 低。语义分析成本高，每轮最多 +1。|
| **函数片段** | 60 | 应为 0。应从 G2 目标集剔除（`function_extent` 的回溯缺陷）。|

## 三、183 个叶子函数的现状

### 已处理的区间

| 区间 | 数量 | 结果 |
|---|---:|---|
| 5-22 字节 | 9 | 全部试过，6 个不可得 |
| 23-45 字节 | 20 | **匹配 4 个**，16 个不可得 |
| 46-110 字节 | 33 | 本轮列出，约 14 个可试 |

### 45-110 区间 33 个的构成（抽样）

| 地址 | 长度 | 状态 |
|---|---:|---|
| `0x004AB4D0` | 46 | CRT 汇编（`fprem`）|
| `0x0040A150` | 48 | **U7**（`push ecx` 栈帧）|
| `0x004923CC` | 48 | SEH 栈检查（`int 0x29`）|
| `0x004AC550` | 48 | CRT 汇编（`fsqrt`+`fnstsw`）|
| `0x00405930` | 49 | U12（`__vectorcall`，差 2 字节）|
| `0x004AADD0` | 49 | PE 头校验（`0x5a4d`/`0x4550`）|

## 四、结论：P1 的剩余空间

### 乐观估计

```
45-110 区间可试 14 个 x 约 30% 成功率 = 约 4 个
110+ 区间 88 个 x 约 10% 成功率 = 约 9 个
```

**P1 潜在上限约 227 / 252 约 90%**

### 现实约束

- 每轮只能试 2-4 个候选（读语义 + 试写法 + 跑门禁）
- 剩余轮次约 12 轮
- 按 30% 成功率，约能再拿 3-5 个

## 五、这份统计的用途

1. **避免重复提议**：不要再提「清理噪声能提升 P1」——不会
2. **评估方向价值**：含 call 占 77%，是真正的瓶颈，但难做
3. **记录工具缺陷**：60 个函数片段（4.2%）说明 `function_extent` 有回溯问题

## 附：`function_extent` 的片段问题

典型片段：

```asm
8b4510          mov  eax, [ebp+0x10]     ; ★ 读 [ebp+..] 但没有 push ebp
ff30            push dword [eax]
e8 ad480000     call 0x4A2533
59              pop  ecx
c3              ret
```

判据：**无 `push ebp` / `mov ebp,esp` 却读 `[ebp+N]`**（N > 8）。

这 60 个应该是同一段代码的不同 `call` 目标，被误识别为独立函数。

---

## 2026-12-15 更新

```
targets     1675（全部可识别函数）
known        250（//@witness 已声明 = P1 目标）
unmatched   1419（去重后）

  frag        60   4.2%
  hascall   1099  77.4%
  long        86   6.1%
  leaf       174  12.3%
```

P1 = 225 / 250（90.0%），25 个 DIFF 全部在已知不可得类别。

叶子函数区间已全部扫描：

| 区间 | 候选数 | 结果 |
|---|---:|---|
| 5-22 | 9 | 6 不可得 |
| 23-45 | 20 | 4 匹配，16 不可得 |
| 45-110 | 27 | 6 匹配（b28-b32），其余 CRT/不可得 |
| 110-200 | 6 | 2 匹配（b32），其余不可得 |
| 200-340 | 2 | 1 匹配（待做）|

不可得类别已累积到 U5–U20（16 类）。
---

## 2026-12-15 深夜更新（Batch37–41 之后）

```
targets     1675（全部可识别函数）
known        304（//@witness 已声明 = P1 目标）
unmatched   1371
  hascall   1109（其中 742 个不带 8bff 序言）
    长度 ≤70   125
    长度 ≤120  226
```

- P1 = **279 / 304 = 91.8%**；剩余 25 个 DIFF 与之前集合完全相同（fsincos 19 / 8bff 5 / and [mem],0 1）。
- 本轮 5 批共新增 **29 个地址**（Batch37 7、Batch38 10、Batch39 5、Batch40 5、Batch41 2），全部来自「非 8bff 的含 call 小函数」。
- 未匹配池里仍有 742 个非 8bff 的含 call 函数；其中 ≤70 字节 125 个、≤120 字节 226 个，是下一阶段主要可挖区。
- 新的未解类别：U22（noreturn 尾部 `cc`，3 个）、U23（switch 降级差异，2 个）；U7 新增 6 个缺未使用局部槽的候选。

---

## 2026-12-15 第 2 轮更新（Batch42–43 之后）

```
targets     1675（全部可识别函数）
known        317（//@witness 已声明 = P1 目标）
unmatched   1358
  hascall   1096（其中 729 个不带 8bff 序言）
    长度 ≤70   114
    长度 ≤120  213
```

- P1 = **292 / 317 = 92.1%**；剩余 25 个 DIFF 集合不变（fsincos 19 / 8bff 5 / and [mem],0 1）。
- 本轮 2 批新增 **13 个地址**（Batch42 10、Batch43 3），全部来自「非 8bff 的含 call 小函数」。
- 本轮还在候选池里确认了 3 个 extent 吞噬后继字节的候选（U24）、1 个 cmov 差异（U25）、1 个 U7 帧缺口（`0x0048A650`）与 3 个浮点包装帧缺口（`0x00404B90` 等）。

---

## 2026-12-15 第 3 轮更新（Batch44–45 之后）

```
targets     1675（全部可识别函数）
known        327（//@witness 已声明 = P1 目标）
unmatched   1348
  含 call    1094（其中 727 个不带 8bff；长度 ≤70 的 114 个、≤120 的 211 个）
  叶子（无 call）180（非 8bff）
```

- P1 = **302 / 327 = 92.4%**；剩余 25 个 DIFF 集合不变（fsincos 19 / 8bff 5 / and [mem],0 1）。
- 本轮 2 批新增 **10 个地址**（Batch44 8、Batch45 2），全部为 `/O2` 或 `/O1` 下的首试匹配。
- **纠正**：叶子函数池并未挖尽——仍有 180 个非 `8bff` 叶子未匹配；本轮 10 个里 8 个是叶子/纯成员。
- 新登记：U26「setter + 标志重置块」整族（≥18 个叶子，目标保留重复 store、flags 走 edx）；U27 寄存器/布局差异（`0x00440C20`、`0x00404CE0`、`0x0045DE80`、`0x0045E0A0`、`0x0049CD9B`/`BB`）。

---

## 2026-12-15 第 4 轮更新（Batch46 之后）

```
targets     1675（全部可识别函数）
known        333（//@witness 已声明 = P1 目标）
unmatched   1342
  含 call    1094（其中 727 个不带 8bff；长度 ≤70 的 114 个、≤120 的 211 个）
  叶子（无 call）174（非 8bff）
```

- P1 = **308 / 333 = 92.5%**；剩余 25 个 DIFF 集合不变（fsincos 19 / 8bff 5 / and [mem],0 1）。
- 本轮 1 批新增 **6 个地址**（Batch46，全部叶子/纯成员）：`0x431240`、`0x434020`、`0x48F650`、`0x429BA0`、`0x402A00`、`0x4AACC0`。
- 另有 2 个 P1 MATCH 候选 `0x421CF0`、`0x48F71F` 因引入新的 G3 `loop_count_mismatch` 被剔除，登记为 U28。
- 新规则：结果变量先声明；字段反复写而非局部下标；PE 节表查找计数循环写法（`0x4AACC0`）。
- U27 补充：`0x00405930` 仅差 1 字节寄存器、`0x00441550` 方向相反、`0x0045DE30` 寄存器分配、`0x00433F60` 计数折成 inc/add。

---

## 2026-12-15 第 5 轮更新（Batch47 之后）

```
targets     1675（全部可识别函数）
known        335（//@witness 已声明 = P1 目标）
unmatched   1340
  含 call    1094（其中 727 个不带 8bff；长度 ≤70 的 114 个、≤120 的 211 个）
  叶子（无 call）172（非 8bff）
```

- P1 = **310 / 335 = 92.5%**；剩余 25 个 DIFF 集合不变（fsincos 19 / 8bff 5 / and [mem],0 1）。
- 本轮 1 批新增 **2 个地址**（Batch47）：`0x423FC0`（`SearchList47::contains`，61 字节，/O2）、`0x428320`（`VecSix47::add`，137 字节，/O2）。
- 新规则：先把 `count` 读入局部 `int n` 再开始 for；6 个 float 的加法手写 6 句避免 G3 看到源码循环 2/二进制 1。
- 另外 `0x473650` 24 字节构造体已 probe 字节一致，但 `function_extent` 回溯吞前置跳转表（77 字节）→ 未收入，登记 U29。
- U27 补充：`0x004914BA`（60 字节字符串比较，差 push ebx + 返回短路）、`0x004282B0`（106 字节仅最后两条 schedule 不同）、`0x004283B0`（xmm/栈参数分配不同）。

---

## 2026-12-15 第 6 轮更新（Batch48 之后）

```
targets     1675（全部可识别函数）
known        336（//@witness 已声明 = P1 目标）
unmatched   1339
  含 call    1093（其中 726 个不带 8bff；长度 ≤70 的 113 个、≤120 的 210 个）
  叶子（无 call）172（非 8bff）
```

- P1 = **311 / 336 = 92.6%**；剩余 25 个 DIFF 集合不变（fsincos 19 / 8bff 5 / and [mem],0 1）。
- 本轮 1 批新增 **1 个地址**（Batch48）：`0x491512`（`guard_init_491512`，14 字节，/O2），cdecl 条件包装。
- 新规则：自由函数的 helper 声明在 hpp 里必须写 `extern`，否则 check_bytes 的 hpp 前缀不会带入；被调函数按相对地址命名。
- 第 6 轮试了 15 个候选族：`0x471080/4710B0/4710F0`（解密三族，同长度但指针寄存器角色互换）、`0x48F6D3`（13 vs 14 字节）、`0x424000`、`0x43FE00`、`0x49443F`、`0x490B8B`（extent 吞后继 jmp）均未收入，详见 ledger。

---

## 2026-12-15 第 7 轮更新（Batch49 之后）

```
targets     1675（全部可识别函数）
known        340（//@witness 已声明 = P1 目标）
unmatched   1335
  含 call    1089（其中 722 个不带 8bff；长度 ≤70 的 109 个、≤120 的 206 个）
  叶子（无 call）172（非 8bff）
```

- P1 = **315 / 340 = 92.6%**；剩余 25 个 DIFF 集合不变（fsincos 19 / 8bff 5 / and [mem],0 1）。
- 本轮 1 批新增 **4 个地址**（Batch49，全部 /O2）：`0x45AE80`、`0x45AEC0`、`0x45AF00`、`0x45AF40`，同族状态 setter（55 字节，flagB28/flagB2c × 0/1）。
- 新规则：`child->doThing(...)` 不先存局部指针才得到 eax=child、ecx=vtable；`if(flag!=old){helper();flag=new;return child->doThing(a,new);}return 0;` 得到目标 store 调度；`virtual int __stdcall doThing(int,int)` 放在第 57 槽（57 个 dummy virtual 之后）得到 `call [ecx+0xe4]`。
- 第 7 轮未收入：`0x4415A0`（26 字节 `__vectorcall` 差角包装；目标 call+pop ecx+ret，v142 tail-jmp 23 字节）；`0x471080/4710B0/4710F0` 解密三族仍差寄存器角色。









---

## 2026-12-15 第 8 轮更新（Batch50 之后）

```
targets     1675（全部可识别函数）
known        341（//@witness 已声明 = P1 目标）
unmatched   1334
  含 call    1088（其中 721 个不带 8bff；长度 ≤70 的 109 个、≤120 的 205 个）
  叶子（无 call）172（非 8bff）
```

- P1 = **316 / 341 = 92.7%**；剩余 25 个 DIFF 集合不变（fsincos 19 / 8bff 5 / and [mem],0 1）。
- 本轮 1 批新增 **1 个地址**（Batch50）：`0x45ADC0`（`LogProbe50::toggle`，73 字节，/O2）。
- 经验：先查 parse_witnesses 地址是否已存在——`0x45AE10` 已在 Batch39 匹配，Batch50 初版的重复 witness 已删除。


---

## 2026-12-15 第 9 轮更新（Batch51 之后）

```
targets     1675（全部可识别函数）
known        342（//@witness 已声明 = P1 目标）
unmatched   1333
  含 call    1087（其中 720 个不带 8bff；长度 ≤70 的 108 个、≤120 的 204 个）
  叶子（无 call）172（非 8bff）
```

- P1 = **317 / 342 = 92.7%**；剩余 25 个 DIFF 集合不变（fsincos 19 / 8bff 5 / and [mem],0 1）。
- 本轮 1 批新增 **1 个地址**（Batch51）：`0x45AE40`（`FloatLogProbe51::run`，59 字节，/O2）。
- 关键规则：`g != 0.0f && !(g > 1.0f)` 才生成目标 `ucomiss/lahf/test/jnp/comiss/ja/divss` 序列；写 `g <= 1.0f` 得 63 字节。


---

## 2026-12-15 第 10 轮更新（Batch52 之后）

```
targets     1675（全部可识别函数）
known        343（//@witness 已声明 = P1 目标）
unmatched   1332
  含 call    1086（其中 719 个不带 8bff；长度 ≤70 的 107 个、≤120 的 203 个）
  叶子（无 call）172（非 8bff）
```

- P1 = **318 / 343 = 92.7%**；剩余 25 个 DIFF 集合不变（fsincos 19 / 8bff 5 / and [mem],0 1）。
- 本轮新增 **1 个地址**（Batch52）：`0x45C9F0`（`CallForwardProbe52::run`，37 字节，/O2）两段 helper 转发。
- 另 `0x45AD40` 用 /GS + strcpy/strlen 做到 P1 MATCH（124 字节），但 G3 `source_fully_unrolled`（源码 0 循环 vs 二进制 2 回边）拒绝，登记 U30。
- 新规则：cdecl helper 的 push 顺序反推形参 `(first,-1,second,0,&third)`；helperB 用 void 保留 `add esp,0x1c`；G4 参数名不能写 `a1/a2/a3`（bad_name_short）。


---

## 2026-12-15 第 11 轮更新（Batch53 之后）

```
targets     1675（全部可识别函数）
known        344（//@witness 已声明 = P1 目标）
unmatched   1331
  含 call    1086（其中 719 个不带 8bff；长度 ≤70 的 107 个、≤120 的 203 个）
  叶子（无 call）171（非 8bff）
```

- P1 = **319 / 344 = 92.7%**；剩余 25 个 DIFF 集合不变（fsincos 19 / 8bff 5 / and [mem],0 1）。
- 本轮 1 批新增 **1 个地址**（Batch53）：`0x490B07`（`LookupProbe53::run`，37 字节，/O2）。
- 新规则：`int result=...` 在 if 之前 + `if(origin>=0){...}` 块才得 37 字节；局部偏移不能叫 base（G4 bare_offset_cast）。


---

## 2026-12-15 第 12 轮更新（Batch54 之后）

```
targets     1675（全部可识别函数）
known        345（//@witness 已声明 = P1 目标）
unmatched   1330
  含 call    1085（其中 718 个不带 8bff；长度 ≤70 的 106 个、≤120 的 202 个）
  叶子（无 call）171（非 8bff）
```

- P1 = **320 / 345 = 92.8%**；剩余 25 个 DIFF 集合不变（fsincos 19 / 8bff 5 / and [mem],0 1）。
- 本轮 1 批新增 **1 个地址**（Batch54）：`0x41F860`（`MinFinderProbe54::findMin`，54 字节，/O2）。
- 新规则：helper 只声明不定义才保留 call；`if (best > v && v != 0)` 得 cmp/jle/test/cmovne。
- 0x490571 仅多 noreturn 后的 cc（33 vs 32）；0x49BAFE/0x4778F0 仍未解。


---

## 2026-12-15 第 13 轮更新（Batch55 之后）

```
targets     1675（全部可识别函数）
known        346（//@witness 已声明 = P1 目标）
unmatched   1329
  含 call    1084（其中 717 个不带 8bff；长度 ≤70 的 105 个、≤120 的 201 个）
  叶子（无 call）171（非 8bff）
```

- P1 = **321 / 346 = 92.8%**；剩余 25 个 DIFF 集合不变（fsincos 19 / 8bff 5 / and [mem],0 1）。
- 本轮 1 批新增 **1 个地址**（Batch55）：`0x490598`（`FlagOrProbe55::run`，29 字节，/O2）。
- 关键：unsigned long long v |= 常量 才会生成 64 位 RMW（mov ecx,[eax+4]; or [eax],imm; mov [eax+4],ecx）。


---

## 2026-12-15 第 14 轮更新（Batch56 之后）

```
targets     1675（全部可识别函数）
known        347（//@witness 已声明 = P1 目标）
unmatched   1328
  含 call    1083（其中 716 个不带 8bff；长度 ≤70 的 104 个、≤120 的 200 个）
  叶子（无 call）171（非 8bff）
```

- P1 = **322 / 347 = 92.8%**；剩余 25 个 DIFF 集合不变（fsincos 19 / 8bff 5 / and [mem],0 1）。
- 本轮 1 批新增 **1 个地址**（Batch56）：`0x4179B0`（`DispatchTableProbe56::set`，57 字节，/O2）。
- 新规则：fastcall 函数表 `void (__fastcall*)(void*,int)` + `if(index!=0) table[index](this,v); value=v;`。


---

## 2026-12-15 第 16 轮更新（Batch57 之后）

```
targets     1675（全部可识别函数）
known        348（//@witness 已声明 = P1 目标）
unmatched   1327
  含 call    1083（其中 716 个不带 8bff；长度 ≤70 的 104 个、≤120 的 200 个）
  叶子（无 call）170（非 8bff）
```

- P1 = **323 / 348 = 92.8%**；剩余 25 个 DIFF 集合不变（fsincos 19 / 8bff 5 / and [mem],0 1）。
- 本轮 1 批新增 **1 个地址**（Batch57）：`0x440C20`（`SlotSetProbe57::set`，21 字节，/O2）。
- 关键：void 版 idx=eax/value=edx；改成 `int set(...)` + `return value;` 后 idx=edx/value=eax，逐字节 MATCH（U27 近失配转正）。


---

## 2026-12-15 第 18 轮更新（Batch58 之后）

```
targets     1675（全部可识别函数）
known        349（//@witness 已声明 = P1 目标）
unmatched   1326
  含 call    1082（其中 715 个不带 8bff；长度 ≤70 的 103 个、≤120 的 199 个）
  叶子（无 call）170（非 8bff）
```

- P1 = **324 / 349 = 92.8%**；剩余 25 个 DIFF 集合不变（fsincos 19 / 8bff 5 / and [mem],0 1）。
- 本轮 1 批新增 **1 个地址**（Batch58）：`0x48F795`（`BootOkProbe58`，57 字节，/O1）。
- 关键：volatile 全局字节保 branch；/O1 保早退布局（/O2 合并）。


---

## 2026-12-15 第 22 轮更新（Batch59 之后）

```
targets     1675（全部可识别函数）
known        350（//@witness 已声明 = P1 目标）
unmatched   1325
  含 call    1081（其中 714 个不带 8bff；长度 ≤70 的 102 个、≤120 的 198 个）
  叶子（无 call）170（非 8bff）
```

- P1 = **325 / 350 = 92.9%**；剩余 25 个 DIFF 集合不变（fsincos 19 / 8bff 5 / and [mem],0 1）。
- 本轮 1 批新增 **1 个地址**（Batch59）：`0x493C07`（`CursorClsProbe59::step`，38 字节，/O1 /arch:IA32）。
- 关键：`/arch:IA32` 禁用 CMOV，把 U27 的 cmovs（39B）改成目标 branch（38B）逐字节 MATCH。


---

## 2026-12-15 第 23 轮更新（Batch60 之后）

```
targets     1675（全部可识别函数）
known        351（//@witness 已声明 = P1 目标）
unmatched   1324
  含 call    1080（其中 713 个不带 8bff；长度 ≤70 的 101 个、≤120 的 197 个）
  叶子（无 call）170（非 8bff）
```

- P1 = **326 / 351 = 92.9%**；剩余 25 个 DIFF 集合不变（fsincos 19 / 8bff 5 / and [mem],0 1）。
- 本轮 1 批新增 **1 个地址**（Batch60）：`0x48F92E`（`LazyChooseProbe60`，45 字节，/O1 /arch:IA32）。
- 关键：`g==-1` 正序 + `/arch:IA32` 禁用 CMOV + `r ? 0 : value` → neg;sbb;not;and，逐字节 MATCH。


---

## 2026-12-15 第 25 轮更新（Batch61 之后）

```
targets     1675（全部可识别函数）
known        352（//@witness 已声明 = P1 目标）
unmatched   1323
  含 call    1079（其中 712 个不带 8bff；长度 ≤70 的 100 个、≤120 的 196 个）
  叶子（无 call）170（非 8bff）
```

- P1 = **327 / 352 = 92.9%**；剩余 25 个 DIFF 集合不变（fsincos 19 / 8bff 5 / and [mem],0 1）。
- 本轮 1 批新增 **1 个地址**（Batch61）：`0x49443F`（`BitFlagProbe61::check`，31 字节，/O2）。
- 关键：`bool bit=flags&0x20; if(bit)` 才能得 `shr eax,5; test al,1`（直接 `flags&0x20` 得 25B 短版）。


---

## 2026-12-15 第 35 轮更新（修复既有 DIFF `0x490463`）

- P1 = **328 / 352 = 93.2%**；DIFF 25 -> **24**（fsincos 19 / 8bff 5）。
- 修复的是既有 witness `0x490463`（`zero_global_4D72F4`，`and dword [0x4D72F4],0` 8B）：给它配 `/MT /O1 /GS- /Oy- /arch:IA32` 后，从 `mov [mem],0`（11B）变成目标 `and [mem],0`（8B），P1 MATCH。
- 该地址原来已有 witness，所以 target 数仍 352、known 349->352？不，known 一直 352；本轮 MATCH +1、DIFF -1。
- 注：`0x00492815` 的 /arch:IA32 修正也确认 MATCH（它已在 Batch44 且此前已是 MATCH，未计新增）。


---

## 2026-12-15 第 40 轮更新（Batch63 之后）

```
targets     1675（全部可识别函数）
known        356（//@witness 已声明 = P1 目标）
unmatched   1319
  含 call    1079（其中 712 个不带 8bff；长度 ≤70 的 100 个、≤120 的 196 个）
  叶子（无 call）166（非 8bff）
```

- P1 = **332 / 356 = 93.3%**；DIFF 仍 24（fsincos 19 / 8bff 5）。
- Batch63 新增 **4 个地址**：U20 step 家族 `0x4057C0`（104B）、`0x402B80`（100B）、`0x402B20`（81B）、`0x458740`（99B）。
- 关键：unsigned selector + normal-first 嵌套 + volatile count（仅带 increment 尾块的两个变体）+ `__vectorcall(float,float)` / `(float)(-delta)`。


---

## 2026-12-15 第 43 轮更新（Batch64 之后）

```
targets     1675（全部可识别函数）
known        363（//@witness 已声明 = P1 目标）
unmatched   1312
  含 call    1079（其中 712 个不带 8bff；长度 ≤70 的 100 个、≤120 的 196 个）
  叶子（无 call）159（非 8bff）
```

- P1 = **339 / 363 = 93.4%**；DIFF 仍 24（fsincos 19 / 8bff 5）。
- Batch64 新增 **7 个 U26 setter + flag reset 成员**：`0x45E050`（65B）、`0x46B940`（83B）、`0x41C9D0`（86B）、`0x41FAF0`（86B）、`0x433C00`（86B）、`0x44CDC0`（86B）、`0x45D0F0`（86B）。
- 关键：volatile f10 保留重复 store；int return 让 flags 走 edx；pointer+local cur 保证 load flags 在 setter store 后；分支内顺序 f10/f18/flags。


---

## 2026-12-15 第 44 轮更新（Batch65 之后）

```
targets     1675（全部可识别函数）
known        366（//@witness 已声明 = P1 目标）
unmatched   1309
  含 call    1079（其中 712 个不带 8bff；长度 ≤70 的 100 个、≤120 的 196 个）
  叶子（无 call）156（非 8bff）
```

- P1 = **342 / 366 = 93.4%**；DIFF 仍 24（fsincos 19 / 8bff 5）。
- Batch65 新增 **3 个 U26 带额外前置字段的变体**：`0x417E30`（98B）、`0x421510`（108B）、`0x4704D0`（108B）。
- 关键：在原有 flags reset 前插入 `previous=setter; setter=v;` / `previous=current; current=v; zero=0;`，其余沿用 Batch64 的 volatiley f10 + pointer cur。


---

## 2026-12-15 第 47 轮更新（Batch66 之后）

```
targets     1675（全部可识别函数）
known        367（//@witness 已声明 = P1 目标）
unmatched   1308
  含 call    1079（其中 712 个不带 8bff；长度 ≤70 的 100 个、≤120 的 196 个）
  叶子（无 call）155（非 8bff）
```

- P1 = **343 / 367 = 93.5%**；DIFF 仍 24（fsincos 19 / 8bff 5）。
- Batch66 新增 **1 个 U26 变体**：`0x46B8E0`（96B），额外前置字段 `previous=current; current=v; zero=0;`。


---

## 2026-12-15 第 74 轮更新（Batch67 之后）

```
targets     1675（全部可识别函数）
known        368（//@witness 已声明 = P1 目标）
unmatched   1307
  含 call    1079（其中 712 个不带 8bff；长度 ≤70 的 100 个、≤120 的 196 个）
  叶子（无 call）154（非 8bff）
```

- P1 = **344 / 368 = 93.5%**；DIFF 仍 24（fsincos 19 / 8bff 5）。
- Batch67 新增 **1 个 U20 减法 step 变体**：`0x409D80`（119B）。
- 关键：extern float g_4bc774（1.0f）生成 mulss，直接 1.0f 会被折叠。


---

## 2026-12-15 第 79 轮更新（Batch68 之后）

```
targets     1675（全部可识别函数）
known        369（//@witness 已声明 = P1 目标）
unmatched   1306
  含 call    1078（其中 711 个不带 8bff；长度 ≤70 的 99 个、≤120 的 195 个）
  叶子（无 call）154（非 8bff）
```

- P1 = **345 / 369 = 93.5%**；DIFF 仍 24（fsincos 19 / 8bff 5）。
- Batch68 新增 **1 个链表释放循环**：`0x433980`（51B）。
- 关键：Node{payload,next}、owner head=+0x1220、同一 cdecl helper 两次调用（0x1208/0x10）、for 循环产生目标 NOP 与寄存器布局。


---

## 2026-12-15 第 80 轮更新（Batch69 之后）

```
targets     1675（全部可识别函数）
known        371（//@witness 已声明 = P1 目标）
unmatched   1304
  含 call    1076（其中 709 个不带 8bff；长度 ≤70 的 97 个、≤120 的 193 个）
  叶子（无 call）154（非 8bff）
```

- P1 = **347 / 371 = 93.5%**；DIFF 仍 24（fsincos 19 / 8bff 5）。
- Batch69 新增 **2 个 manager/flag/链表 helper**：`0x48A7D0`、`0x48A810`（各 49B）。
- 关键：Entry flags=+0x534/list=+0x598；Node{Source*,Node*}；for 循环 `n = n->source->method()->next`。


---

## 2026-12-15 第 81 轮更新（Batch70 之后）

```
targets     1675（全部可识别函数）
known        372（//@witness 已声明 = P1 目标）
unmatched   1303
  含 call    1075（其中 708 个不带 8bff；长度 ≤70 的 96 个、≤120 的 192 个）
  叶子（无 call）154（非 8bff）
```

- P1 = **348 / 372 = 93.5%**；DIFF 仍 24（fsincos 19 / 8bff 5）。
- Batch70 新增 **1 个 manager/flag/链表 helper**：`0x417B70`（53B）。
- 关键：与 Batch69 同为 manager find + flags&=~2 + list 遍历，差别仅 key 在 this+0x96a0。


---

## 2026-12-15 第 84 轮更新（Batch71 之后）

```
targets     1675（全部可识别函数）
known        373（//@witness 已声明 = P1 目标）
unmatched   1302
  含 call    1074（其中 707 个不带 8bff；长度 ≤70 的 95 个、≤120 的 191 个）
  叶子（无 call）154（非 8bff）
```

- P1 = **349 / 373 = 93.5%**；DIFF 仍 24（fsincos 19 / 8bff 5）。
- Batch71 新增 **1 个线程数组初始化循环**：`0x4923FC`（60B，/O1）。
- 关键：free 函数 constexpr/extern 放 hpp；helper 返回 int 才生成 `test eax,eax`。


---

## 2026-12-15 第 85 轮更新（Batch72 之后）

```
targets     1675（全部可识别函数）
known        374（//@witness 已声明 = P1 目标）
unmatched   1301
  含 call    1073（其中 706 个不带 8bff；长度 ≤70 的 94 个、≤120 的 190 个）
  叶子（无 call）154（非 8bff）
```

- P1 = **350 / 374 = 93.6%**；DIFF 仍 24（fsincos 19 / 8bff 5）。
- Batch72 新增 **1 个全局数组清理循环**：`0x492438`（47B，/O1）。
- 关键：offset = count * 0x18；while(count) 调 __stdcall 函数指针并递减全局计数。


---

## 2026-12-15 第 86 轮更新（Batch73 之后）

```
targets     1675（全部可识别函数）
known        375（//@witness 已声明 = P1 目标）
unmatched   1300
  含 call    1072（其中 705 个不带 8bff；长度 ≤70 的 93 个、≤120 的 189 个）
  叶子（无 call）154（非 8bff）
```

- P1 = **351 / 375 = 93.6%**；DIFF 仍 24（fsincos 19 / 8bff 5）。
- Batch73 新增 **1 个静态初始化调用序列**：`0x49E665`（55B，/O1）。
- 关键：两全局对象 init(fn) + 两 cdecl helper 释放；类型/对象定义在 cpp 匿名 namespace。


---

## 2026-12-15 第 87 轮更新（Batch74 之后）

```
targets     1675（全部可识别函数）
known        376（//@witness 已声明 = P1 目标）
unmatched   1299
  含 call    1071（其中 704 个不带 8bff；长度 ≤70 的 93 个、≤120 的 188 个）
  叶子（无 call）154（非 8bff）
```

- P1 = **352 / 376 = 93.6%**；DIFF 仍 24（fsincos 19 / 8bff 5）。
- Batch74 新增 **1 个静态初始化保护**：`0x4A3275`（72B，/O2）。
- 关键：早退 + 3 个全局指针赋值 + 注册 helper + 置位返回 true。


---

## 2026-12-15 第 88 轮更新（Batch75 之后）

```
targets     1675（全部可识别函数）
known        381（//@witness 已声明 = P1 目标）
unmatched   1294
  含 call    1066（其中 699 个不带 8bff；长度 ≤70 的 89 个、≤120 的 183 个）
  叶子（无 call）154（非 8bff）
```

- P1 = **357 / 381 = 93.7%**；DIFF 仍 24（fsincos 19 / 8bff 5）。
- Batch75 新增 **5 个线程启动包装函数**：`0x4926C2`（/O2）、`0x4926FD`、`0x492738`、`0x492773`、`0x4927B1`（/O1）。
- 关键：helper_4925d7 返回函数指针；重复地址用不同符号避免 /O1 复用寄存器。


---

## 2026-12-15 第 89 轮更新（Batch76 之后）

```
targets     1675（全部可识别函数）
known        382（//@witness 已声明 = P1 目标）
unmatched   1293
  含 call    1065（其中 698 个不带 8bff；长度 ≤70 的 89 个、≤120 的 182 个）
  叶子（无 call）154（非 8bff）
```

- P1 = **358 / 382 = 93.7%**；DIFF 仍 24（fsincos 19 / 8bff 5）。
- Batch76 新增 **1 个线程创建包装**：`0x492677`（75B，/O1）。
- 关键：g_4af124 __stdcall 三参；GetLastError==0x57 时 helper_49efc9 查表后重试。


---

## 2026-12-15 第 90 轮更新（Batch77 之后）

```
targets     1675（全部可识别函数）
known        384（//@witness 已声明 = P1 目标）
unmatched   1291
  含 call    1063（其中 696 个不带 8bff；长度 ≤70 的 87 个、≤120 的 180 个）
  叶子（无 call）154（非 8bff）
```

- P1 = **360 / 384 = 93.8%**；DIFF 仍 24（fsincos 19 / 8bff 5）。
- Batch77 新增 **2 个 PE 头检查**：`0x4903BC`、`0x49DE3A`（66/67B，/O2）。
- 关键：`g_4af1ac(0)` 取基址；唯一 struct 名避免 G1 cross-TU；padding 用 unknown_*。


---

## 2026-12-15 第 103 轮更新（Batch78 之后）

```
targets     1675（全部可识别函数）
known        386（//@witness 已声明 = P1 目标）
unmatched   1289
  含 call    1063（其中 696 个不带 8bff；长度 ≤70 的 87 个、≤120 的 180 个）
  叶子（无 call）152（非 8bff）
```

- P1 = **362 / 386 = 93.8%**；DIFF 仍 24（fsincos 19 / 8bff 5）。
- Batch78 新增 **2 个字符串 XOR 解密**：`0x471080`（44B，/O2）、`0x4710F0`（87B，/O2）。
- 关键：固定输出缓冲 `0x57A2A0`，key=0x77/step=7/step+=0x10；不引入 `char` 临时变量，直接 `*out = *src ^ key` + `for (;;) { ... if (!*out++) break; }` 才得到目标寄存器角色（ecx=src、esi=out-src、al/dl/bl），且不触发 G4 while 误报。
- `0x4710F0` 为 `__fastcall(index, a, b)`：记录查表 `index*0x704` 后，源指针 = `g_4D7D74 + index*0x704 + (b + a*3)*0x100`，直接 store 循环匹配 87B；同族 `0x4710B0` 仍未匹配（ecx/eax pointer 角色差异）。


---

## 2026-12-15 第 108 轮更新（Batch79 之后）

```
targets     1675（全部可识别函数）
known        387（//@witness 已声明 = P1 目标）
unmatched   1288
  含 call    1063（其中 696 个不带 8bff；长度 ≤70 的 87 个、≤120 的 180 个）
  叶子（无 call）151（非 8bff）
```

- P1 = **363 / 387 = 93.8%**；DIFF 仍 24（fsincos 19 / 8bff 5）。
- Batch79 新增 **1 个敌人链表死敌计数**：`0x433F60`（70B，/O2）。
- 关键：`g_4D7AF4` Manager +0x4F38 链表；`int alive = (flags & 0x31) != 0 || hp > 0`；先取 next 再取当前 enemy；`for (;;) { if (!n) break; ... }` 得到目标 ecx/edx/esi/eax 布局且避开 G4 while 误报。


---

## 2026-12-15 第 110 轮更新（Batch80 之后）

```
targets     1675（全部可识别函数）
known        388（//@witness 已声明 = P1 目标）
unmatched   1287
  含 call    1062（其中 695 个不带 8bff；长度 ≤70 的 86 个、≤120 的 179 个）
  叶子（无 call）151（非 8bff）
```

- P1 = **364 / 388 = 93.8%**；DIFF 仍 24（fsincos 19 / 8bff 5）。
- Batch80 新增 **1 个全局门控计时调用**：`0x409140`（54B，/O2）。
- 关键：`g_4D7B08` +0x2A0 ==0、`g_4D7AF4` +0x4F44 !=0、this+0x38>0 时，`push this; add ecx,+0x34; call 0x409d80`；返回 0。


---

## 2026-12-15 第 121 轮更新（Batch81 之后）

```
targets     1675（全部可识别函数）
known        389（//@witness 已声明 = P1 目标）
unmatched   1286
  含 call    1062（其中 695 个不带 8bff；长度 ≤70 的 86 个、≤120 的 179 个）
  叶子（无 call）150（非 8bff）
```

- P1 = **365 / 389 = 93.8%**；DIFF 仍 24（fsincos 19 / 8bff 5）。
- Batch81 新增 **1 个字段加值钳位**：`0x441550`（39B，/O2）。
- 关键：条件分支写法 `if (field + v / 10 >= 1000000000u) field = 999999999u; else field += v / 10;`，让 `eax=和`、`edx=钳位常量` 并得到目标 39B。

---

## 2026-12-15 第 138 轮更新（Batch82 之后）

```
targets     1675（全部可识别函数）
known        390（//@witness 已声明 = P1 目标）
unmatched   1285
  含 call    1062（其中 695 个不带 8bff；长度 ≤70 的 86 个、≤120 的 179 个）
  叶子（无 call）149（非 8bff）
```

- P1 = **366 / 390 = 93.8%**；DIFF 仍 24（fsincos 19 / 8bff 5）。
- Batch82 新增 **1 个固定容量队列 pop**：`0x421CF0`（40B，/O2）。
- 关键：左移必须写 `memcpy(values, values + 1, 0x7f * 4)`；若写 `for` 循环会被折叠成 `rep movsd` 并触发 G3 `loop_count_mismatch`（原 U28），改用 memcpy 后 G3 恢复 6 项失败。

---

## 2026-12-16 第 152 轮更新（Batch83 之后）

```
targets     1675（全部可识别函数）
known        391（//@witness 已声明 = P1 目标）
unmatched   1284
  含 call    1061（其中 694 个不带 8bff；长度 ≤70 的 86 个、≤120 的 179 个）
  叶子（无 call）149（非 8bff）
```

- P1 = **367 / 391 = 93.8%**；DIFF 仍 24（fsincos 19 / 8bff 5）。
- Batch83 新增 **1 个 file_exists**：`0x402270`（128B，/O2）；来自 TH16 `FileSystem.cpp` 的 `file_exists` 源码适配，
  使用 `g_CriticalSections.cs[2]` 临界区 + `CreateFileA` / `CloseHandle`。
- 关键：G1 对 `CRITICAL_SECTION` 报 unknown_type，本批用 24B `Section` 结构体占位并在调用 WinAPI 时转换；其余字节与目标一致。

---

## 2026-12-16 第 153 轮更新（Batch84 之后）

```
targets     1675（全部可识别函数）
known        395（//@witness 已声明 = P1 目标）
unmatched   1280
  含 call    1057（其中 690 个不带 8bff；长度 ≤70 的 86 个、≤120 的 177 个）
  叶子（无 call）149（非 8bff）
```

- P1 = **371 / 395 = 93.9%**；DIFF 仍 24（fsincos 19 / 8bff 5）。
- Batch84 新增 **4 个 FileSystem 函数**：`0x4022f0` file_write（310B）、`0x402430` file_create（182B）、`0x4024f0` write_to_file（99B）、`0x402560` file_read（87B），全部来自 TH16 `FileSystem.cpp` 源码。
- 关键：`g_CriticalSections84` / `Section84` 使用独立类型名避免 G1 跨 TU 名称冲突；WinAPI 调用的重定位字节由比较器忽略；Batch84 不包含 windows.h/cstdlib，避免 G3 按行号误计头文件内联函数分支。

---

## 2026-12-16 第 155 轮更新（Batch85 之后）

```
targets     1675（全部可识别函数）
known        397（//@witness 已声明 = P1 目标）
unmatched   1278
  含 call    1055（其中 688 个不带 8bff；长度 ≤70 的 86 个、≤120 的 177 个）
  叶子（无 call）149（非 8bff）
```

- P1 = **372 / 396 = 93.9%**；DIFF 仍 24（fsincos 19 / 8bff 5）。
- Batch85 新增 **1 个 Rng::rand_u32**：`0x402800`（139B，/O2），对齐 TH16 `Rng.cpp` 源；
  临界区使用 `CriticalSections85`/`Section85`，WinAPI 自声明以避开 G3 行号误计头文件分支。
- 同族 `0x402790` Rng::rand_u16 在 v141/v143 下精确匹配 103B，v142 为 101B，作为工具链版本证据保留。

---

## 2026-12-16 第 156 轮更新（Batch86 之后）

```
targets     1675（全部可识别函数）
known        397（//@witness 已声明 = P1 目标）
unmatched   1278
  含 call    1055（其中 688 个不带 8bff；长度 ≤70 的 86 个、≤120 的 177 个）
  叶子（无 call）149（非 8bff）
```

- P1 = **373 / 397 = 93.9%**；DIFF 仍 24（fsincos 19 / 8bff 5）。
- Batch86 新增 **1 个回调注销方法**：`0x478690`（176B，/O2），对齐 TH16 `UpdateFunc.h` 的 `unregister_locked` 内联逻辑；

---

## 2026-12-16 第 157 轮更新（Batch87 之后）

```
targets     1675（全部可识别函数）
known        398（//@witness 已声明 = P1 目标）
unmatched   1277
  含 call    1054（其中 687 个不带 8bff；长度 ≤70 的 86 个、≤120 的 177 个）
  叶子（无 call）149（非 8bff）
```

- P1 = **374 / 398 = 93.9%**；DIFF 仍 24（fsincos 19 / 8bff 5）。
- Batch87 新增 **1 个 SoundManager::stop_threads**：`0x478750`（170B，/O2），两个等待循环与线程句柄关闭；

---

## 2026-12-16 第 158 轮更新（Batch88 之后）

```
targets     1675（全部可识别函数）
known        399（//@witness 已声明 = P1 目标）
unmatched   1276
  含 call    1053（其中 686 个不带 8bff；长度 ≤70 的 86 个、≤120 的 177 个）
  叶子（无 call）149（非 8bff）
```

- P1 = **375 / 399 = 94.0%**；DIFF 仍 24（fsincos 19 / 8bff 5）。
- Batch88 新增 **1 个 ThreadInf::join_if_running**：`0x402c30`（126B，/O2），一个 WaitForSingleObject 等待循环；

---

## 2026-12-16 第 159 轮更新（Batch89 之后）

```
targets     1675（全部可识别函数）
known        400（//@witness 已声明 = P1 目标）
unmatched   1275
  含 call    1052（其中 685 个不带 8bff；长度 ≤70 的 86 个、≤120 的 176 个）
  叶子（无 call）149（非 8bff）
```

- P1 = **376 / 400 = 94.0%**；DIFF 仍 24（fsincos 19 / 8bff 5）。
- Batch89 新增 **1 个 get_wav_chunk**：`0x478e70`（88B，/O2），WAV 块解析循环；

---

## 2026-12-16 第 160 轮更新（Batch90 之后）

```
targets     1675（全部可识别函数）
known        401（//@witness 已声明 = P1 目标）
unmatched   1274
  含 call    1051（其中 684 个不带 8bff；长度 ≤70 的 86 个、≤120 的 176 个）
  叶子（无 call）149（非 8bff）
```

- P1 = **377 / 401 = 94.0%**；DIFF 仍 24（fsincos 19 / 8bff 5）。
- Batch90 新增 **1 个 Supervisor::start_thread**：`0x45af80`（126B，/O2），CS 保护下 join + 创建线程；

---

## 2026-12-16 第 161 轮更新（Batch91 之后）

```
targets     1675（全部可识别函数）
known        402（//@witness 已声明 = P1 目标）
unmatched   1273
  含 call    1051（其中 684 个不带 8bff；长度 ≤70 的 86 个、≤120 的 176 个）
  叶子（无 call）148（非 8bff）
```

- P1 = **378 / 402 = 94.0%**；二进制覆盖 **402 / 1675 = 24.00%**；DIFF 仍 24（fsincos 19 / 8bff 5）。
- Batch91 新增 **1 个 AnmManager::disable_vms_from_anm_file**：`0x48a700`（131B，/O2），world/ui 双链表遍历；

---

## 2026-12-16 第 162 轮更新（Batch92 之后）

```
targets     1675（全部可识别函数）
known        403（//@witness 已声明 = P1 目标）
unmatched   1272
  含 call    1050（其中 683 个不带 8bff；长度 ≤70 的 86 个、≤120 的 175 个）
  叶子（无 call）148（非 8bff）
```

- P1 = **379 / 403 = 94.0%**；二进制覆盖 **403 / 1675 = 24.06%**；DIFF 仍 24（fsincos 19 / 8bff 5）。
- Batch92 新增 **1 个 Supervisor::swap_transform_matrices**：`0x45b000`（106B，/O2），COM vtable SetTransform + 2D 偏移；

---

## 2026-12-16 第 164 轮更新（Batch93 之后）

```
targets     1675（全部可识别函数）
known        404（//@witness 已声明 = P1 目标）
unmatched   1271
  含 call    1049（其中 682 个不带 8bff；长度 ≤70 的 86 个、≤120 的 174 个）
  叶子（无 call）148（非 8bff）
```

- P1 = **380 / 404 = 94.1%**；二进制覆盖 **404 / 1675 = 24.12%**；DIFF 仍 24（fsincos 19 / 8bff 5）。
- Batch93 新增 **1 个 Player::start_stage_options**：`0x41cb00`（120B，/O2），4+12 组 interrupt tree 循环；

---

## 2026-12-16 第 170 轮更新（Batch94 之后）

```
targets     1675（全部可识别函数）
known        405（//@witness 已声明 = P1 目标）
unmatched   1270
  含 call    1048（其中 681 个不带 8bff；长度 ≤70 的 86 个、≤120 的 174 个）
  叶子（无 call）148（非 8bff）
```

- P1 = **381 / 405 = 94.1%**；二进制覆盖 **405 / 1675 = 24.18%**；DIFF 仍 24（fsincos 19 / 8bff 5）。
- Batch94 新增 **1 个 EclRunContext::pop_int_arg_given_value**：`0x48f100`（183B，/O2），EclStack 弹出路径与 VM 虚调用；

---

## 2026-12-16 第 171 轮更新（Batch95 之后）

```
targets     1675（全部可识别函数）
known        406（//@witness 已声明 = P1 目标）
unmatched   1269
  含 call    1047（其中 680 个不带 8bff；长度 ≤70 的 86 个、≤120 的 174 个）
  叶子（无 call）148（非 8bff）
```

- P1 = **382 / 406 = 94.1%**；二进制覆盖 **406 / 1675 = 24.24%**；DIFF 仍 24（fsincos 19 / 8bff 5）。
- Batch95 新增 **1 个 wrapper EclRunContext::get_int_arg_given_value**：`0x440100`（172B，/O2），wrapper +0x5590 → Inner +0xc → ctx；

---

## 2026-12-17 第 177 轮更新（Batch96 之后）

```
targets     1675（全部可识别函数）
known        412（//@witness 已声明 = P1 目标）
unmatched   1263
  含 call    1041（其中 674 个不带 8bff；长度 ≤70 的 86 个、≤120 的 174 个）
  叶子（无 call）148（非 8bff）
```

- P1 = **388 / 412 = 94.2%**；二进制覆盖 **412 / 1675 = 24.60%**；DIFF 仍 24（fsincos 19 / 8bff 5）。
- Batch96 新增 **6 个 Manager 删除析构**：`0x44ce20`、`0x45d350`、`0x469a20`、`0x459220`、`0x4218e0`、`0x470b80`（194–205B，/O2），复用 unregister_locked 模板；

---

## 2026-12-17 第 178 轮更新（Batch97 之后）

```
targets     1675（全部可识别函数）
known        414（//@witness 已声明 = P1 目标）
unmatched   1261
  含 call    1039（其中 672 个不带 8bff；长度 ≤70 的 86 个、≤120 的 172 个）
  叶子（无 call）148（非 8bff）
```

- P1 = **390 / 414 = 94.2%**；二进制覆盖 **414 / 1675 = 24.72%**；DIFF 仍 24（fsincos 19 / 8bff 5）。
- Batch97 新增 **2 个单回调 Manager 删除析构**：`0x441690`、`0x4777b0`（107B，/O2）；

---

## 2026-12-17 第 179 轮更新（Batch98 之后）

```
targets     1675（全部可识别函数）
known        415（//@witness 已声明 = P1 目标）
unmatched   1260
  含 call    1038（其中 671 个不带 8bff；长度 ≤70 的 86 个、≤120 的 172 个）
  叶子（无 call）148（非 8bff）
```

- P1 = **391 / 415 = 94.2%**；二进制覆盖 **415 / 1675 = 24.78%**；DIFF 仍 24（fsincos 19 / 8bff 5）。
- Batch98 新增 **1 个带 25 项循环的 Manager 删除析构**：`0x45e320`（247B，/O2），循环回边 1 与目标一致；

---

## 2026-12-17 第 181 轮更新（Batch99 之后）

```
targets     1675（全部可识别函数）
known        416（//@witness 已声明 = P1 目标）
unmatched   1259
  含 call    1037（其中 670 个不带 8bff；长度 ≤70 的 86 个、≤120 的 172 个）
  叶子（无 call）148（非 8bff）
```

- P1 = **392 / 416 = 94.2%**；二进制覆盖 **416 / 1675 = 24.84%**；DIFF 仍 24（fsincos 19 / 8bff 5）。
- Batch99 新增 **1 个 CSound::Stop**：`0x48bfe0`（128B，/O2），DirectSound 接口 +0x34/+0x48 vtable 调用、WAV 关闭；

---

## 2026-12-17 第 182 轮更新（Batch100 之后）

```
targets     1675（全部可识别函数）
known        417（//@witness 已声明 = P1 目标）
unmatched   1258
  含 call    1036（其中 669 个不带 8bff；长度 ≤70 的 86 个、≤120 的 172 个）
  叶子（无 call）148（非 8bff）
```

- P1 = **393 / 417 = 94.2%**；二进制覆盖 **417 / 1675 = 24.90%**；DIFF 仍 24（fsincos 19 / 8bff 5）。
- Batch100 新增 **1 个 CWaveFile::ResetFile**：`0x48c680`（244B，/O2），内存/文件模式重置、SetFilePointer、ck_size；

---

## 2026-12-17 第 184 轮更新（Batch101 之后）

```
targets     1675（全部可识别函数）
known        418（//@witness 已声明 = P1 目标）
unmatched   1257
  含 call    1035（其中 668 个不带 8bff；长度 ≤70 的 86 个、≤120 的 172 个）
  叶子（无 call）148（非 8bff）
```

- P1 = **394 / 418 = 94.3%**；二进制覆盖 **418 / 1675 = 24.96%**；DIFF 仍 24（fsincos 19 / 8bff 5）。
- Batch101 新增 **1 个 CStreamingSound::Reset**：`0x48c480`（224B，/O2），内联 DSoundBufferRestore 循环、FillBufferWithSound、ResetFile、SetCurrentPosition；

---

## 2026-12-17 第 186 轮更新（Batch102 之后）

```
targets     1675（全部可识别函数）
known        419（//@witness 已声明 = P1 目标）
unmatched   1256
  含 call    1034（其中 667 个不带 8bff；长度 ≤70 的 86 个、≤120 的 172 个）
  叶子（无 call）148（非 8bff）
```

- P1 = **395 / 419 = 94.3%**；二进制覆盖 **419 / 1675 = 25.01%**；DIFF 仍 24（fsincos 19 / 8bff 5）。
- Batch102 新增 **1 个 CWaveFile::open_file**：`0x48c560`（281B，/O2），CreateFileA/FormatMessage/内联 ResetFile；
---

## 2026-12-17 第 202 轮更新（Batch103 之后）

```
targets     1675（全部可识别函数）
known        420（//@witness 已声明 = P1 目标）
unmatched   1255
  含 call    1033（其中 666 个不带 8bff；长度 ≤70 的 86 个、≤120 的 171 个）
  叶子（无 call）148（非 8bff）
```

- P1 = **396 / 420 = 94.3%**；二进制覆盖 **420 / 1675 = 25.07%**；DIFF 仍 24（fsincos 19 / 8bff 5）。
- Batch103 新增 **1 个 Player103::stop_stage_options**：`0x41ca80`（120B，/O2），Batch93 `0x41cb00` 的镜像：`flags |= 2`、按 4+12 组选项调用 `interrupt_tree_48a540(id, 3)`、计时清零。
- 同轮 `build/r3_mnemonic_clones.py` 全量助记符相似度扫描只发现这一对高相似度未匹配→已匹配近克隆（0.971，等长 34 条指令，差异仅 OR/AND 与常量 3/2）。
- 其余 U26 无参 reset 近失配（`0x00428050`/`0x00440800`/`0x00440b50` 等 flags edx-vs-eax 寄存器差）仍未突破，见 `ledger/unresolved.md` §31.24。


---

## 2026-12-17 第 203 轮更新（Batch104 之后）

```
targets     1675（全部可识别函数）
known        421（//@witness 已声明 = P1 目标）
unmatched   1254
  含 call    1032（其中 665 个不带 8bff；长度 ≤70 的 86 个、≤120 的 171 个）
  叶子（无 call）148（非 8bff）
```

- P1 = **397 / 421 = 94.3%**；二进制覆盖 **421 / 1675 = 25.13%**；DIFF 仍 24（fsincos 19 / 8bff 5）。
- Batch104 新增 **1 个 Manager104::destroy_big**：`0x461260`（251B，/O2），Batch96 删除析构同型 + `g_d3dptr_529e88->release_field(...)`、free `+0x48240`、析构 `+0x14` 子对象、按 `0x482e4` delete this。
- 发现：operation-shape 相似度扫描命中 0x461260 ↔ 已匹配 0x44CE20（0.911）；尾部采用成员方法调用才得到目标 `mov ecx,[0x529e88]` thiscall 形式。
- G1 PASS（394 definitions / 410 instances）；G3 失败仍 6 项、G4 仍 18 项 `while_should_be_for`；G4 曾因 `char pad[...]` 误触 pad_array，改 `unknown` 后恢复。
- 其它候选（未入 src）：`0x424000`（24B wrapper）与 `0x4925C0`（23B）试多调用约定均未命中；`0x480DC0`（70B 线性全局初始化）v142 void 成员版 57B 无帧 / volatile 75B，尚未匹配。注：`0x44E720` 早在 Batch40 已匹配（`ListProcessor::process`），不是近失配。

---

## 2026-12-17 第 210 轮更新（Batch105 之后）

```
targets     1675（全部可识别函数）
known        422（//@witness 已声明 = P1 目标）
unmatched   1253
  含 call    1031（其中 664 个不带 8bff；长度 ≤70 的 86 个、≤120 的 171 个）
  叶子（无 call）148（非 8bff）
```

- P1 = **398 / 422 = 94.3%**；二进制覆盖 **422 / 1675 = 25.19%**；DIFF 仍 24（fsincos 19 / 8bff 5）。
- Batch105 新增 **1 个 Owner105::reset**：`0x00433870`（162B，/O2），先 `memset(this+0xc, 0, 0x1008)`（call 0x491360），再把 8 个 0x30 字节槽 `flags &= ~1u; value = 0;`，返回 this。
- 关键：源用 `return this` 得 `mov eax,esi` 位于尾部 8 组清零之后（同长度变体 `Cls* init()` 把 mov eax,esi 排在中间而 DIFF）；`for` 循环源在 /O2 也生成同一串字节（P1 MATCH），但按 G3 判据会因 loops=1 vs 二进制 0 回边被判 loop_count_mismatch（推断），展开写后实跑 G3 loops 0=0、branches 0=0、token ratio 2.111 通过。
- 本轮 G1 PASS（396 definitions / 412 instances）、G3 失败仍 6 项、G4 仍 18 项 `while_should_be_for`、0 parse error。
- 其它本轮探针（未入 src、未改 tools）：`0x4778F0` 同源 37B 缺 `and esp,-8; mov esp,ebp`（42B 目标）；`0x433FF0`/`0x434150` 全局位翻转 v142 31/30B 对目标 34/33B，缺 `push ecx` 帧与 ecx 载入（U7）；`0x4312D0`/`0x4312A0` dispatch+refresh 尾调用 45B 主体全对，但 check_witness 的 extent 把后继 `int get50()` 的 `8b4150c3` 并入（45 vs 52）——按仓库规则不自行改工具，未入 src。

---

## 2026-12-17 第 211 轮更新（Batch106 之后）

```
targets     1675（全部可识别函数）
known        423（//@witness 已声明 = P1 目标）
unmatched   1252
  含 call    1031（其中 664 个不带 8bff；长度 ≤70 的 86 个、≤120 的 171 个）
  叶子（无 call）147（非 8bff）
```

- P1 = **399 / 423 = 94.3%**；二进制覆盖 **423 / 1675 = 25.25%**；DIFF 仍 24（fsincos 19 / 8bff 5）。
- Batch106 新增 **1 个 AngleBox106::normalize**：`0x00441280`（136B，/O2），`void __vectorcall AngleBox106::normalize(float unused,float in)`：4 个角度归一化回边循环（n、m 各两个），末尾写 `this+0x28`。
- 关键：三个 float 常量放 cpp 匿名 namespace（同 Batch22），放 hpp 会被 check_bytes 成员分支重复拼入 → C2872 `kPi106` 歧义；循环写 `for (; a > kPi106; )` 才不触发 G4 `while_should_be_for`（while 版 P1 同样 MATCH 但 G4 18→22）。
- G1 PASS（397 definitions / 413 instances）、G3 失败仍 6 项（该函数 loops 4=4、branches 4≤12、token ratio 2.449）、G4 仍 18 项 `while_should_be_for`、0 parse error。
- 本轮其它探针（未入 src）：`0x4337F0`（44B 双累加定长循环）v142 /O2 展成 99B；`0x489EE0`/`0x48A020`（135B 链表插入+计数打包）自写 132B 缺 `push ecx` 帧；`0x402CF0`（256B 角度跳转表）/`0x402910`（64B RNG→角度）仅反汇编。

---

## 2026-12-17 第 212 轮更新（Batch107 之后）

```
targets     1675（全部可识别函数）
known        425（//@witness 已声明 = P1 目标）
unmatched   1250
  含 call    1030（其中 663 个不带 8bff；长度 ≤70 的 86 个、≤120 的 170 个）
  叶子（无 call）146（非 8bff）
```

- P1 = **401 / 425 = 94.4%**；二进制覆盖 **425 / 1675 = 25.37%**；DIFF 仍 24（fsincos 19 / 8bff 5）。
- Batch107 新增 **2 个 Cls460 成员**：`0x00460740` Cls460::proc（89B，/O2，__vectorcall 量化 a/b ×128 取整存 int f62c/f630、×0.0078125 存 float f620/f624、调用 helper 0x4607a0）与 `0x004607a0` Cls460::helper（84B，/O2，[+0x754]/[+0x854]/[+0x954]/[+0xa54]=1 后 loop 12 次把 grid[12][0x40] 的 grid[i][0]=1）。
- proc 关键：直接写成员字段再回读（`f62c=(int)(a*128.0f); ... f620=(float)f62c*0.0078125f;`）才得目标 `cvttss2si edx,xmm1/eax,xmm2`；局部 ix/iy 缓存版 v142 交换 edx/eax → DIFF；常量 128.0f@0x4bc904、0.0078125f@0x4bc68c。
- helper 关键：二维数组 grid[i][0] 产生 `mov ecx,0xc ... mov [eax],1; lea eax,[eax+0x100]; sub ecx,1; jne`；扁平索引 144 写会得计数 0x90 → DIFF；两函数同 TU，G1 PASS（398 definitions / 414 instances）、G3 失败仍 6 项（proc loops 0=0 ratio 1.882；helper loops 1=1 ratio 2.462）、G4 仍 18 项 `while_should_be_for`、0 parse error。
''

---

## 2026-12-17 第 215 轮更新（Batch108 之后）

```
targets     1675（全部可识别函数）
known        426（//@witness 已声明 = P1 目标）
unmatched   1249
  含 call    1029（其中 662 个不带 8bff；长度 ≤70 的 86 个、≤120 的 170 个）
  叶子（无 call）147（非 8bff）
```

- P1 = **402 / 426 = 94.4%**；二进制覆盖 **426 / 1675 = 25.43%**；DIFF 仍 24（fsincos 19 / 8bff 5）。
- Batch108 新增 **1 个 S2430::cleanup**：`0x00472430`（128B，/O2）成员清理：this+0x114 非空时经 `__stdcall` 全局函数指针 0x4af034/0x4af030/0x4af038 三连调用，复位 f100..f120 后返回 true。
- 关键：三个全局函数指针必须 `__stdcall`（无 add esp 收尾）；cdecl 声明会多 `add esp,0x10` → 131B DIFF；字段复位 store 序 100,104,108,114,11c,118,120；v142 128B MATCH。
- 本轮 G1 PASS（399 definitions / 415 instances）、G3 失败仍 6 项、G4 仍 18 项 `while_should_be_for`、0 parse error。
''

---

## 2026-12-17 第 219 轮更新（Batch109 之后）

```
targets     1675（全部可识别函数）
known        427（//@witness 已声明 = P1 目标）
unmatched   1248
  含 call    1029（其中 662 个不带 8bff；长度 ≤70 的 86 个、≤120 的 170 个）
  叶子（无 call）145（非 8bff）
```

- P1 = **403 / 427 = 94.4%**；二进制覆盖 **427 / 1675 = 25.49%**；DIFF 仍 24（fsincos 19 / 8bff 5）。
- Batch109 新增 **1 个 StepCounterA4::advance**：`0x00441160`（101B，/O2）——Batch6 `CounterA4::advance_capped`(97B) 同偏移 +0xa4 的姊妹：单步 `next=count+1` 上界 999 钳位/下界归零/100 分桶回绕（next%100==99 存 next+1 否则 next）。
- 关键语句形状：`next = ((next % 100) != 99) ? current : next; count = ++next;` → 目标 `cmp ecx,0x63; cmovne esi,ebx; inc esi; mov [edi+0xa4],esi`；20+ 其他写法 103–107B 或 cmove/寄存器互换 DIFF。类名不能叫 `CounterA4`（Batch6.hpp 已有同名 struct → G1 cross_tu_mismatch），改 `StepCounterA4` 后 G1 PASS。
- 本轮 G1 PASS（400 definitions / 416 instances）、G3 失败仍 6 项、G4 仍 18 项 `while_should_be_for`、0 parse error。
''

---

## 2026-12-17 第 230 轮更新（Batch113 + function_extent 修正之后）

```
targets     1675（全部可识别函数）
known        444（//@witness 已声明 = P1 目标）
unmatched   1232
  含 call    1026（其中 659 个不带 8bff；长度 ≤70 的 84 个、≤120 的 170 个）
  叶子（无 call）146（非 8bff）
```

- P1 = **420 / 444 = 94.6%**；二进制覆盖 **444 / 1675 = 26.51%**；DIFF 仍 24（fsincos 19 / 8bff 5）。
- Batch113 新增 **3 个 dispatch setter**：`0x004312A0`（45B，mode=3）、`0x004312D0`（45B，mode=2）、`0x00448070`（45B，mode=4），均为 Batch7 同族（`g_dispatch_table_4b5cf8[index](this, mode); state = mode; refresh();`）。
- 关键：`function_extent()` 修正（far jmp ≥100 → tail call 信号）使这三个函数的 extent 从 52/100/87 正确截断为 45/45/45，解决了 U24 边界问题。交叉验证：441 个已匹配 witness 地址无一改变。
- 本轮 G1 PASS（436/453/0）、G3 失败仍 6 项、G4 仍 18 项 `while_should_be_for`、0 parse error。

---

## 2026-12-27 第 248 轮更新（Batch124 之后）

```
targets     1675
known        517（//@witness 已声明 = P1 目标；517/517 MATCH）
unmatched   1158（尚无 //@witness）
```

- Batch124 新增 38 个地址（P1 479→517，二进制覆盖 30.87%），候选来自 `build/_unmatched.txt` 中长度 ≤ 70 的 wrapper / 释放清理 / 谓词 / 位图辅助 / CFG 回调。
- 已确认的剩余阻力：U7（`push ecx` 死帧槽）函数仍无法生成；U22/U24（noreturn 尾部 `cc`、`function_extent` 吞后继小函数）仍使少量候选无法进入 P1；tail-call 被合并的同参转发 wrapper（0x49D214/0x49D238/0x4A90B9）与 `lock`/nop 形态需要另找写法。
- 证据：`evidence/B127-batch124.json`；台账：`ledger/unresolved.md` 第 248 轮。

---

## 2026-12-27 第 249 轮更新（Batch125 之后）

```
targets     1675
known        536（//@witness 已声明 = P1 目标；536/536 MATCH）
unmatched   1139（尚无 //@witness）
```

- Batch125 新增 19 个地址（P1 517→536，二进制覆盖 32.00%）；证据 `evidence/B128-batch125.json`。

---

## 2026-12-27 第 250 轮更新（Batch126 之后）

```
targets     1675
known        546（//@witness 已声明 = P1 目标；546/546 MATCH）
unmatched   1129（尚无 //@witness）
```

- Batch126 新增 10 个地址（P1 536→546，二进制覆盖 32.60%）；证据 `evidence/B129-batch126.json`。

---

## 2026-12-27 第 251 轮更新（Batch127 之后）

```
targets     1675
known        552（//@witness 已声明 = P1 目标；552/552 MATCH）
unmatched   1123（尚无 //@witness）
```

- Batch127 新增 6 个地址（P1 546→552，二进制覆盖 32.96%）；证据 `evidence/B130-batch127.json`。

---

## 2026-12-27 第 252 轮更新（Batch128 之后）

```
targets     1675
known        560（//@witness 已声明 = P1 目标；560/560 MATCH）
unmatched   1115（尚无 //@witness）
```

- Batch128 新增 8 个地址（P1 552→560，二进制覆盖 33.43%）；证据 `evidence/B131-batch128.json`。

---

## 2026-12-27 第 253 轮更新（Batch129 之后）

```
targets     1675
known        564（//@witness 已声明 = P1 目标；564/564 MATCH）
unmatched   1111（尚无 //@witness）
```

- Batch129 新增 4 个地址（P1 560→564，二进制覆盖 33.67%）；证据 `evidence/B132-batch129.json`。

---

## 2026-12-27 第 254 轮更新（Batch130 之后）

```
targets     1675
known        569（//@witness 已声明 = P1 目标；569/569 MATCH）
unmatched   1106（尚无 //@witness）
```

- Batch130 新增 5 个地址（P1 564→569，二进制覆盖 33.97%）；证据 `evidence/B133-batch130.json`。

---

## 2026-12-27 第 255 轮更新（Batch131 之后）

```
targets     1675
known        571（//@witness 已声明 = P1 目标；571/571 MATCH）
unmatched   1104（尚无 //@witness）
```

- Batch131 新增 2 个地址（P1 569→571，二进制覆盖 34.09%）；证据 `evidence/B134-batch131.json`。


---

## 2026-12-27 第 256 轮 Batch132 更新

```
targets     1675（全部可识别函数）
known        590（//@witness 已声明 = P1 目标，全部 MATCH）
unmatched   1085（去重后）
```

- Batch132 新增 19 个匹配（P1 571→590）：覆盖 5 个 cdecl 转发、3 个表/switch/逻辑、3 个错误/释放/thunk、3 个宽字符/查表、2 个位/环境探测、3 个本地缓冲/内联（其中 0x4A0671/0x4A3633 需 `/Oi`，0x4A6BBE 需 v141）。
- 近失配未入库：0x4A48AC（`sub eax,8` vs `add eax,-8`）、0x4A4ABA / 0x4A4C16 / 0x4A4078 / 0x4A6B7E（寄存器分配/头文件 era nop 形状）、0x49CE0F / 49CDDB / 49BB4A / 49BB9A（调用约定/布局）、0x49C1F0 / 0x493729（零寄存器分配）、0x49F14D 四件套（0x18 参数结构体栈布局）、0x4AA9E2（分支块顺序）。
- 0x4A9250 因 `function_extent` 把紧邻的 0x4A9282（17B）并入而 extent=66B，单独函数仅 50B，属边界噪声未纳入。

---

## 2026-12-27 第 257 轮 Batch133 更新

- P1 596/596；二进制覆盖 596/1675 = 35.58%。
- 新增 6：0x49376E、0x4936FD、0x4935DE、0x4914BA（/Oi strcmp 内联）、0x492160、0x49D7AD（__fastfail）。
- 近失配：0x494714（仅 pop ecx 与 and [edi],0 调度顺序差）、0x48F690（存 0 形状/帧布局）、0x48F6D3（尾跳布局）、0x495B78/0x49F14D 四件套（0x4948F5 8 字节实参栈布局）。

---

## 2026-12-27 合并与第 274 轮后的现状（实跑统计）

| 指标 | 值 |
|---|---:|
| call 目标总数 | 1675 |
| 已匹配（P1） | 654 |
| 未匹配 | 1021 |
| 未匹配中 8BFF hotpatch 序言 | 250 |
| 未匹配中强制帧 `55 8B EC 51` | 131 |
| 未匹配中 x87 指令 | 113 |
| 未匹配中 CFG 裸 thunk（`mov push call pop ret` 族） | 23 |

### 本轮确认的结构性难点（避免重复劳动）

1. **CFG 裸 thunk（23 个）**：如 `0x0049DC7C`（`mov eax,[ebp+0x10]; push [eax]; call 0x4A2533; pop ecx; ret`），
   无函数序言、直接引用调用方栈帧 `[ebp+...]`，属于 `/guard:cf` 编译器生成的回调片段，
   无法作为独立 C 函数用 MSVC v142 前端复现（G4 禁内联 asm）。
2. **强制帧 `55 8B EC 51 ... 8B E5 5D`（131 个）**：如 `0x00434180`/`0x004411D0`/`0x00433FF0`，
   实测单标志扫描（`/Zi /Z7 /Gy /Gd /Gz /Gr /EHsc /Oi /Og /Ot /Os /Ob0-2 /GF /RTC* /Oy-` 等）
   均无法从普通 C 源生成该帧；原像应含地址被取用的局部或内联析构，若在源码里补死局部即触犯
   G4 `pad/dummy/unused` 黑名单，故归入不可得。
3. **同形复用已穷尽**：对 654 个已匹配地址与 1021 个未匹配地址做原始字节、指令骨架、
   操作码序列三级比对，重合数均为 0 —— 剩余函数全部是新形状，没有「加一个地址到既有 witness」的捷径。

### 新增工具能力

`tools/try_candidate.py` 新增 `--flags`（精确编译选项串）、`--length`（显式目标长度，
绕过「遇到首个 ret 即停」的片段误判），并自动带 `-I include` 编译工程头。
