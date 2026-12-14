# TH185 字节级匹配反编译 —— 现状与决策报告

> 生成时间：2026-12-15（第 32 批匹配后更新）
> 仓库提交：见 `git log`（本文件不维护提交号，避免漂移）
> 本文件是给人类看的**单一入口**：当前进度、已验证的事实、需要你裁决的事项。
> 数据全部来自实跑，不含估算。

---

## 一、一句话现状

**275 个函数有源码，其中 250 个通过 P1 逐字节比对（90.9%）。**
**剩余 25 个全部是已知不可得（U5–U21 共 17 类），不是技术问题，也不是还没做。**

```
P1        250 / 275  = 90.9%
G1         PASS（178 definitions / 181 instances）
G3         FAIL（2 项 source_fully_unrolled：0x0049D001 / 0x0049D023，U21 误报）
G2+        PASS
G4         FAIL（19 项 = 17 项 while_should_be_for + 2 项 0x00404A10… 全是 U13）
G2         INCOMPLETE（275 / 1675 = 16.42%）
G5 / G6    INCOMPLETE
```

### 进展轨迹（第 236 → 256 轮）

```
194 → 196 → 197 → 198 → 200 → 201 → 202 → 203 → 205 → 207 → 209 → 210 → 211
    → 212 → 214 → 216 → 217 → 219 → 222 → 223 → 225 → 229 → 237 → 246 → 250 / 275
```

---

## 二、剩余 25 个 DIFF 的构成

| 类 | 数量 | 性质 |
|---|---:|---|
| `fsincos`（U5）| 19 | CRT 内部 x87 复合指令，C 前端不生成 |
| cookie 编码 | 5 | 需 `8bff` hotpatch 序言（v142 只生成 `6690`）|
| `and [mem],0` | 1 | 现代 MSVC 不生成 |

---

## 三、不可得类别（U5–U21，17 类）

| 类 | 主题 | 代表 |
|---|---|---|
| U5 | `fsincos` | 19 个 |
| U6 | `test dl,1` vs `test al,1`（寄存器选择）| 12 个 |
| U7 | `push ecx` 栈帧 | `0x00434180` 等 |
| U8 | `push esi` 中间保存 | 3 个 |
| U9 | TU 拼接限制 | 已绕过 |
| U10 | `inc [mem]` 内存自增 | 1 个 |
| U11 | SSE 累加器 `xmm0` vs `xmm1` | 1 个 |
| U12 | `float` 返回走 `xmm0` | 已由 `__vectorcall` 破解 |
| U13 | **G4 `while_should_be_for` 误报** | 19 项（含 17 原始）|
| U14 | 累加器 `eax` vs `edx` | 1 个 |
| U15 | 零值寄存器复用时机 | 1 个 |
| U16 | 分支方向反转（`7e` vs `7f`）| 1 个 |
| U17 | dead path 被收紧（多一条 `ret`）| 2 个 |
| U18 | CRT 手写汇编（`shld`/`fldcw`/`fprem`）| 4+ |
| U19 | 含 call 短函数（片段/CRT/errno）| 数十 |
| U20 | 两字段 store 顺序不可调（步进族）| 4 个 |
| U21 | G3 共享错误块→回跳误判循环 | 2 个（0x0049D001 / 0x0049D023）|

> 各类详情见 `ledger/unresolved.md`。

---

## 四、候选地图（扫描结论）

```
targets     1675（全部可识别函数）
known        250（//@witness 已声明 = P1 目标）
unmatched   1419（去重后）

  frag        60   4.2%   函数片段（function_extent 回溯缺陷）
  hascall   1099  77.4%   含 call —— 真正的瓶颈
  long        86   6.1%   >120 字节
  leaf       174  12.3%   叶子函数（已全部扫描）
```

叶子函数区间（已全部扫描完毕）：

| 区间 | 候选数 | 结果 |
|---|---:|---|
| 5-22 | 9 | 6 不可得 |
| 23-45 | 20 | 4 匹配，16 不可得 |
| 45-110 | 27 | 6 匹配（b28-b32），其余 CRT/不可得 |
| 含 call 短函数（8-40 字节）| 79 | 已匹配 20+（b33-b36），剩余仍有空间 |
| 110-200 | 6 | 2 匹配（b32），其余不可得 |
| 200-340 | 2 | 1 匹配（0x00433A30）；1 个未成（0x00460830）|
| 340-700 | 7 | 全为 CRT / 复杂几何（memset、浮点）|

**结论：叶子函数已挖尽；剩余 77% 是含 call 的函数，需要函数间调用关系才能推进。**

---

## 五、已验证的关键代码生成规则（精选）

| # | 规则 | 说明 |
|---|---|---|
| 1 | `__vectorcall` | float 参数在 xmm0..，返回在 xmm0；成员函数 `this` 占 ecx |
| 2 | 声明顺序影响寄存器分配 | `float a=...; int n=0;` → n 落 ecx；反过来落 edx |
| 3 | 三连 `xor/and/xor` | 源是 `x ^ ((v ^ x) & mask)`，不是 `x ^= v & mask` |
| 4 | `sub ecx,1 / jne` 在末尾 | 必须 do-while 递减计数器 |
| 5 | 两个独立出口 vs `cmov` | 先写 `!= 0` 返回大值 → 两出口；否则 cmov |
| 6 | `ret` 有无操作数 | `ret` = cdecl，`ret 4` = stdcall/thiscall(1 参) |
| 7 | 自由函数的 struct | 放 cpp 匿名 namespace；hpp 的 struct 只对成员函数生效 |
| 8 | 裸偏移 `reinterpret_cast` | 触发 G4 `bare_offset_cast`；改命名字段 struct |
| 9 | `constexpr` 不能放 hpp | 成员函数路径会再拼一次 hpp → C2374；放 cpp 匿名 namespace |
| 10 | 赋值顺序必须与目标一致 | 大对象初始化（0x00433A30）靠顺序匹配 |

---

## 六、需要你裁决的事项

### 裁决 1：U13 —— G4 `while_should_be_for` 误报（19 项）

`scan_while()` 的判据是「循环体里有 `++n` 就 FAIL」，没区分：
- `n` 驱动循环（真该 for）
- `n` 只是安全上限（`while (a > kPi) { old=n; a-=kPi; ++n; if(old>0x20) break; }`）

角度归一化族（Batch22/23/30/32）的 `n` 是后者。**改成 for 会破坏字节**（71→67），
因此保持 while，G4 如实 FAIL。

**需要你批准**：是否收紧 `scan_while()`（区分主控变量 vs 安全上限）。
按 §12，我不能自行改门槛脚本。

### 裁决 2：`fsincos` 19 个

物理不可得。建议标 `behaviour-equivalent` / unresolved，不再追。

---

## 七、诚实评价

### 已达到

- **P1 225/250 = 90.0%**（连续 6 轮每轮都有新匹配）
- 剩余 25 个 DIFF 全部为已知不可得（16 类，均已登记证据）
- 叶子函数区间全部扫描完毕，结论明确

### 未解决

- **含 call 占 78.5%** —— 正在逐个攻破短函数（b33–b36 共 +21 个地址）
- U13 的 19 项 G4 FAIL 需要你裁决
- U20 的 4 个步进函数（store 顺序 vs 寄存器分配不可兼得）

### 累计的自我纠错

| 错误结论 | 真相 | 教训 |
|---|---|---|
| Rich Header 需 VS2017+VS2019 两代 | prodId 解析读反字段 | 「像版本号」的数字要交叉验证 |
| G5/P1 永远无法验证（缺 VS2019）| `.vsix` 解压即可用 | 「环境缺 X」的多方法验证 |
| `pop ecx` 是版本差异 | 是 `/Os` vs `/O2` | 「某选项不生成 X」≠「编译器不生成 X」|
| 含 call 函数需 VS2017 | 工具缺 relocation 支持 | 归因外部前先检查自己的工具 |
| 清理噪声能提升 P1 | 噪声不在 P1 分母里 | 提建议前先核实 |

---

## 八、文件索引

| 路径 | 内容 |
|---|---|
| `AGENTS.md` | 完整规约（§0-§13 + 附录）|
| `docs/MATCHED.md` | 已匹配函数完整分类清单 |
| `docs/CANDIDATE-MAP.md` | 未匹配函数构成 + 扫描结论 |
| `ledger/unresolved.md` | U5–U20 各类不可得详情 |
| `ledger/violations.md` | V1–V3 违规记录 |
| `tools/check_bytes.py` | P1 验证器 |
| `tools/check_types.py` | G1 |
| `tools/check_structure.py` | G3 |
| `tools/check_style.py` | G4 |
| `tools/check_behavior.py` | G2+（unicorn 行为等价）|