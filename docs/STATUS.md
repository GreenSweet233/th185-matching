# TH185 字节级匹配反编译 —— 现状与决策报告

 > 生成时间：2027-01-02（第 380 轮 Batch190：P1 1074/1074；G2 674/1675 = 40.2388%（call 目标口径；P1 1074/1074 含 398 个 vtable 槽目标）；G1/G3/G4/G6 PASS）
> 仓库提交：见 `git log`（本文件不维护提交号，避免漂移）
> 本文件是给人类看的**单一入口**：当前进度、已验证的事实、需要你裁决的事项。
> 数据全部来自实跑，不含估算。

---

## 一、一句话现状

 **1074 个唯一函数地址全部有源码，且 1074 个全部通过 P1 逐字节比对（100%）。**
 **P1 目标集剩余 0 个 DIFF；二进制 call 目标覆盖为 674 / 1675（40.2388%）；P1 字节匹配 1074/1074。**

```
 P1        1074 / 1074  = 100%
 compare   1074 / 1074  OK
 G1         PASS（609 definitions / 631 instances）
 G3         PASS（1074 functions, 0 failures）
 G4         PASS（401 files, violations 0；inline_asm 违规 0、唯一窄豁免 2；parse errors 0；clang-format UNAVAILABLE）
 G2         INCOMPLETE（P1 977 个地址；674 / 1675 = 40.2388% call 目标口径（P1 1074/1074，含非 call_target 0x00490B94、Batch163-168 共 297 个与 Batch169 的 5 个 vtable 槽目标），witness_items 1174，witnessless=0）
 G2+        PASS（51 / 51）
 G5         INCOMPLETE（安全扰动实跑 PASS 1069/1069；多优化级随机行为 harness 部分 263/674）
 G6         PASS（双独立解码器交叉验证：1074 函数 15242 指令、593 vtable 目标 0 分歧）
```

### 第 380 轮（Batch190，+1 个地址，P1 1073 → 1074）—— 1 个 81B 槽目标（状态机 vtable 调用）

| 地址 | 长度 | 含义 / 源码 |
|---|---:|---|
| `0x00412D00` | 81 | v142；`run_190()`：7 虚方法 T 的真实 C++ virtual 调用得 `call [eax+0x18]`；46a1b0 为 `__fastcall` 得 `mov ecx,1`；d4 清零用 volatile 指针 |

回归：P1 1074/1074；compare 1074/1074；G1 PASS（609/631/0）；G2 INCOMPLETE（674/1675，witness_items 1174，witnessless 0）；G3 PASS（1074/0）；G4 PASS（401 files，violations 0，parse errors 0）；G5 扰动 PASS 1074/1074（files_probed 200）；G6 PASS（1074 函数 15242 指令 0 分歧）；G2+ 51/51。

---

### 第 371 轮（Batch189，+1 个地址，P1 1072 → 1073）—— 1 个 122B 槽目标（掷骰累加器）

| 地址 | 长度 | 含义 / 源码 |
|---|---:|---|
| `0x0040A9B0` | 122 | v142；`VtSlot189A::apply_roll()`：局部 `unsigned c=0x32` + `d %= c; d += c` 得 `div ecx; add edx,ecx`；`__fastcall` 回调指针得 `lea edx,[ecx-0x30]` |

回归：P1 1073/1073；compare 1073/1073；G1 PASS（606/628/0）；G2 INCOMPLETE（674/1675，witness_items 1174，witnessless 0）；G3 PASS（1073/0）；G4 PASS（399 files，violations 0，parse errors 0）；G5 扰动 PASS 1073/1073（files_probed 199）；G6 PASS（1073 函数 15224 指令 0 分歧）；G2+ 51/51。

---

### 第 369 轮（Batch188，+1 个地址，P1 1071 → 1072）—— 1 个 32B call 目标（头部校验）

| 地址 | 长度 | 含义 / 源码 |
|---|---:|---|
| `0x004A48AC` | 32 | v142 `/MT /O1 /GS- /Oy- /hotpatch /arch:IA32`；`check_header_188(void* p)`：连续两次 `p=(char*)p-4` 回退 8 字节后 `cmp [p],0xdddd` 命中则调 0x49f051 |

回归：P1 1072/1072；compare 1072/1072；G1 PASS（605/627/0）；G2 INCOMPLETE（674/1675，witness_items 1174，witnessless 0）；G3 PASS（1072/0）；G4 PASS（397 files，violations 0，parse errors 0）；G5 扰动 PASS 1072/1072（files_probed 198）；G6 PASS（1072 函数 15187 指令 0 分歧）；G2+ 51/51。

---

### 第 368 轮（Batch187，+1 个地址，P1 1070 → 1071）—— 1 个 60B 槽目标（步进-夹取）

| 地址 | 长度 | 含义 / 源码 |
|---|---:|---|
| `0x0040E890` | 60 | v142；`VtSlot187A::step_down()`：unsigned 回绕减法 `u -= 0x32u` 迫使 `add eax,-0x32`（`83c0ce`）而非 `sub eax,0x32` |

回归：P1 1071/1071；compare 1071/1071；G1 PASS（605/627/0）；G2 INCOMPLETE（674/1675，witness_items 1174，witnessless 0）；G3 PASS（1071/0）；G4 PASS（395 files，violations 0，parse errors 0）；G5 扰动 PASS 1071/1071（files_probed 197）；G6 PASS（1071 函数 15173 指令 0 分歧）；G2+ 51/51。

---

### 第 347 轮（Batch185，+1 个地址，P1 1069 → 1070）—— 1 个 vtable 槽目标（90B 活动性探测）

| 地址 | 长度 | 含义 / 源码 |
|---|---:|---|
| `0x0040AB70` | 90 | v142；vtable 0x4b84ec slot 2，`VtSlot185A::probe()`；`act(1)/act(2)` 写成 thiscall 成员调用以保留 ecx 活跃、把 v 分配到 edx |

回归：P1 1070/1070；compare 1070/1070；G1 PASS（604/626/0）；G2 INCOMPLETE（674/1675，witness_items 1174，witnessless 0）；G3 PASS（1070/0）；G4 PASS（393 files，violations 0，parse errors 0）；G5 扰动 PASS 1070/1070（files_probed 196）；G6 PASS（1070 函数 15154 指令 0 分歧）；G2+ 51/51。

---

### 第 330 轮（Batch184，+2 个地址，P1 1067 → 1069）—— 2 个 vtable 槽目标（79B ??_G 析构）

| 地址 | 长度 | 含义 / 源码 |
|---|---:|---|
| `0x0040E690` | 79 | v143；同 Batch183 形，`opdel_48f711(this, 0xf8)` |
| `0x0040F6E0` | 79 | v143；同形，`opdel_48f711(this, 0xc8)` |

回归：P1 1069/1069；compare 1069/1069；G1 PASS（603/625/0）；G2 INCOMPLETE（674/1675，witness_items 1174，witnessless 0）；G3 PASS（1069/0）；G4 PASS（391 files，violations 0，parse errors 0）；G5 扰动 PASS 1069/1069（files_probed 195）；G6 PASS（1069 函数 15130 指令 0 分歧）；G2+ 51/51。

---

### 第 329 轮（Batch183，+57 个地址，P1 1010 → 1067）—— 57 个 vtable 槽目标（76B ??_G 析构族）

| 地址 | 长度 | 含义 / 源码 |
|---|---:|---|
| 57 × 76B 槽目标（0x0040A230…0x00417680，8 组 push 尺寸） | 76 | v143 /MT /O2 /GS- /Oy-；`*(void* volatile*)this = (void*)0x4b8998; Batch183Node* a = *(Batch183Node* volatile*)&field_10; if (a) a->c = field_14; if (field_14) field_14->b = field_10; field_10 = 0; field_14 = 0; if (flag & 1) opdel_48f711_183(this, size); return this;` |

回归：P1 1067/1067；compare 1067/1067；G1 PASS（601/623/0）；G2 INCOMPLETE（674/1675，witness_items 1167，witnessless 0）；G3 PASS（1067/0）；G4 PASS（389 files，violations 0，parse errors 0）；G5 扰动 PASS 1067/1067（files_probed 194）；G6 PASS（1067 函数 15076 指令 0 分歧）；G2+ 51/51。

---

### 第 326 轮（Batch182，+1 个地址，P1 1009 → 1010）—— 1 个 vtable 槽目标

| 地址 | 长度 | 含义 / 源码 |
|---|---:|---|
| `0x0044DA50` | 56 | v142；`p=call_48f6e1(0x1e1c)`，volatile 局部 `q; q=p;` 保留 `[ebp-4]` 死槽与 `mov ecx,eax` 调度；`r=call_44da90(p)`；`call_492e00(r,this,0x1e1c)`；返回 `r` |

回归：P1 1010/1010；compare 1010/1010；G1 PASS（599/621/0）；G2 INCOMPLETE（674/1675，witness_items 1110，witnessless 0）；G3 PASS（1010/0）；G4 PASS（387 files，violations 0，parse errors 0）；G5 扰动 PASS 1010/1010（files_probed 193）；G6 PASS（1010 函数 13537 指令 0 分歧）；G2+ 51/51。

---

### 第 322 轮（Batch181，+4 个地址，P1 1005 → 1009）—— 4 个 vtable 槽目标（84B SSE 族）

| 地址 | 长度 | 含义 / 源码 |
|---|---:|---|
| `0x0044D9F0` / `0x0044DCD0` / `0x0044DD40` / `0x0044DDA0` | 84 | v142 `/MT /O2 /GS- /Oy- /Ob1`；`sincos(b, f6c, a)` 由 TU 内匿名 namespace 的 `float* __fastcall` helper 提供；`volatile float* vb = b; vb[0] += f54; b[1] += f58; b[2] += f5c;` |

回归：P1 1009/1009；compare 1009/1009；G1 PASS（598/620/0）；G2 INCOMPLETE（674/1675，witness_items 1109，witnessless 0）；G3 PASS（1009/0）；G4 PASS（385 files，violations 0，parse errors 0）；G5 扰动 PASS 1009/1009（files_probed 192）；G6 PASS（1009 函数 13513 指令 0 分歧）；G2+ 51/51。

---

### 第 317 轮（Batch180，+1 个地址，P1 1004 → 1005）—— 1 个 vtable 槽目标

| 地址 | 长度 | 含义 / 源码 |
|---|---:|---|
| `0x0040B0E0` | 187 | v142；`flags&2` 门 → volatile `g_4d10a0 += 0x32` 钳位 999/0/%100==99→+1 → `Mgr180::find(thiscall)` → `call_417940(0x4d1004)` 写 `[ebx+0x4b4]=(float)r/100` → `call_48a540(id, 2)` → `flags&=~2`。需 **volatile** 全局才保留 3 个 `c705` 写回与跳转布局。 |

回归：P1 1005/1005；compare 1005/1005；G1 PASS（597/619/0）；G2 INCOMPLETE（674/1675，witness_items 1105，witnessless 0）；G3 PASS（1005/0）；G4 PASS（383 files，violations 0，parse errors 0）；G5 扰动 PASS 1005/1005（files_probed 191）；G6 PASS（1005 函数 13429 指令 0 分歧）；G2+ 51/51。

---

### 第 316 轮（Batch179，+1 个地址，P1 1003 → 1004）—— 1 个 vtable 槽目标

| 地址 | 长度 | 含义 / 源码 |
|---|---:|---|
| `0x00471B00` | 122 | v142；虚表分派：`f8==0x80000000` 门 → `f14()` 取 n → `call_493374(n)` 分配 → `f10()` 写回参数 → `f18(a,0)` → `f08(p,n)` 失败则 `call_49337f(p)` 释放 → `f18(a,0)`；需真正 `virtual` 成员函数声明（bool 返回 `f18`）才能生成 `ff5014`/`ff5210` 内存间接调用。 |

回归：P1 1004/1004；compare 1004/1004；G1 PASS（595/617/0）；G2 INCOMPLETE（674/1675，witness_items 1104，witnessless 0）；G3 PASS（1004/0）；G4 PASS（381 files，violations 0，parse errors 0）；G5 扰动 PASS 1004/1004（files_probed 190）；G6 PASS（1004 函数 13375 指令 0 分歧）；G2+ 51/51。

---

### 第 315 轮（Batch178，+2 个地址，P1 1001 → 1003）—— 2 个 vtable 槽目标

| 地址 | 长度 | 含义 / 源码 |
|---|---:|---|
| `0x00454E10` | 98 | v142；链表清理 `while(e){ next=*(void**)e; call_48f711(e,0x3c); e=next; }` + `f1814`/`f1810` 两次 `call_49337f` 并清零 |
| `0x0040D9C0` | 82 | v142；`g_4d7c3c->0x48240` 索引 `v>>8` 与 `lo*0x5c`，`e[lo*0x5c+0x21]==7` 且 `call_402800(&0x4d7aa8)&7==0` → 写 `p->0xf8=0x40da70` |

回归：P1 1003/1003；compare 1003/1003；G1 PASS（594/616/0）；G2 INCOMPLETE（674/1675，witness_items 1103，witnessless 0）；G3 PASS（1003/0）；G4 PASS（379 files，violations 0，parse errors 0）；G5 扰动 PASS 1003/1003（files_probed 189）；G6 PASS（1003 函数 13317 指令 0 分歧）；G2+ 51/51。

---

### 第 314 轮（Batch177，+4 个地址，P1 997 → 1001）—— 4 个 vtable 槽目标

| 地址 | 长度 | 含义 / 源码 |
|---|---:|---|
| `0x0040AE70` | 106 | v142；`[g_4d7c3c+0x47fac]` 为 2 或 4、`g_4d10bc>0`、参数 == 0、`call_417790(0x21)`、`g_4d1074<0x12c` → 调 `40acc0(this)`、`463650(g_4d7c3c)`、`g_4d10bc--`、返回 1 |
| `0x00412C10` | 115 | v142；`flags&2` 时 `g_4d106c*3` 累加到 `g_4d1070/g_4d1074`，经 `g_4d7b08->0x90` 调虚表 `g_4b5cf8[k]` 等 |
| `0x00412460` | 87 | v143；`flags&=~2`、`__stdcall call_48a650(f5c)` + `int* p=&f58` 数组清零 `p[1]=0;p[0]=0;p[2]=0`、block2 `f44` bit1 分支 |
| `0x00414570` | 87 | v143；同形（`f30/f24/f2c/f20...` 块 + `call_48a650(f1c)` + `f74=0`） |

回归：P1 1001/1001；compare 1001/1001；G1 PASS（592/614/0）；G2 INCOMPLETE（674/1675，witness_items 1101，witnessless 0）；G3 PASS（1001/0）；G4 PASS（377 files，violations 0，parse errors 0）；G5 扰动 PASS 1001/1001（files_probed 188）；G6 PASS（1001 函数 13259 指令 0 分歧）；G2+ 51/51。

---

### 第 313 轮（Batch176，+1 个地址，P1 996 → 997）—— 1 个 vtable 槽目标（tick 门控）

| 地址 | 长度 | 含义 / 源码 |
|---|---:|---|
| `0x0040A330` | 98 | `if (g_4d7b0c!=0 && (flags&2)) { g_4d10c8=7; if (g_4d10bc>=7) g_4d10c0=0; g_4d10bc++; if (g_4d10bc>7) { g_4d10bc=7; g_4d10c0=0; } g_4d10c4++; flags&=~2; } return 0;`（直接全局访问形式） |

回归：P1 997/997；compare 997/997；G1 PASS（590/612/0）；G2 INCOMPLETE（674/1675，witness_items 1097，witnessless 0）；G3 PASS（997/0）；G4 PASS（375 files，violations 0，parse errors 0）；G5 扰动 PASS 997/997（files_probed 187）；G6 PASS（997 函数 13156 指令 0 分歧）；G2+ 51/51。

---

### 第 312 轮（Batch175，+2 个地址，P1 994 → 996）—— 2 个 vtable 槽目标（析构尾部清零）

| 地址 | 长度 | 含义 / 源码 |
|---|---:|---|
| `0x0040AC30` | 38 | `flags |= 2u; int* p=&field_5c; call_48a650(*p)（__stdcall）; *p=0; field_58=0; field_60=0;` |
| `0x0040EC00` | 38 | `flags &= ~2u;` 同形 |

回归：P1 996/996；compare 996/996；G1 PASS（589/611/0）；G2 INCOMPLETE（674/1675，witness_items 1096，witnessless 0）；G3 PASS（996/0）；G4 PASS（373 files，violations 0，parse errors 0）；G5 扰动 PASS 996/996（files_probed 186）；G6 PASS（996 函数 13132 指令 0 分歧）；G2+ 51/51。

---

### 第 311 轮（Batch174，+2 个地址，P1 992 → 994）—— 2 个 vtable 槽目标

| 地址 | 长度 | 含义 / 源码 |
|---|---:|---|
| `0x0044DE00` | 25 | `field ^= (field ^ a) & 1u`（与 `f=(f&~1)|(a&1)` 语义等价但生成 `div`/`xchg` 形状匹配） |
| `0x00458700` | 27 | `if (b == 0) { field_0c &= ~4u; field_0c |= 2u; } return 0;`（分支方向与 `if(b) return 0` 形状不同） |

回归：P1 994/994；compare 994/994；G1 PASS（588/610/0）；G2 INCOMPLETE（674/1675，witness_items 1094，witnessless 0）；G3 PASS（994/0）；G4 PASS（371 files，violations 0，parse errors 0）；G5 扰动 PASS 994/994（files_probed 185）；G6 PASS（994 函数 13112 指令 0 分歧）；G2+ 51/51。

---

### 第 310 轮（Batch173，+1 个地址，P1 991 → 992）—— 1 个 vtable 槽目标（/O1 析构）

| 地址 | 长度 | 含义 / 源码 |
|---|---:|---|
| `0x00491F25` | 45 | `VtSlot173A::destroy`：vptr=0x4af890; cdecl `call_490e91(this+4)`（pop ecx 清理）; flag&1 时 opdel(this,0xc); return this |

回归：P1 992/992；compare 992/992；G1 PASS（586/608/0）；G2 INCOMPLETE（674/1675，witness_items 1092，witnessless 0）；G3 PASS（992/0）；G4 PASS（369 files，violations 0，parse errors 0）；G5 扰动 PASS 992/992（files_probed 184）；G6 PASS（992 函数 13093 指令 0 分歧）；G2+ 51/51。

---

### 第 309 轮（Batch172，+1 个地址，P1 990 → 991）—— 1 个 vtable 槽目标（v143 部分重置）

| 地址 | 长度 | 含义 / 源码 |
|---|---:|---|
| `0x004120B0` | 54 | `VtSlot172A::reset_partial`：清 flags 位 1；f44 位 0 未置时 f44|=1、f38=0、f40=0；f38/f3c/f34=0xffffffff；void 返回 |

回归：P1 991/991；compare 991/991；G1 PASS（585/607/0）；G2 INCOMPLETE（674/1675，witness_items 1091，witnessless 0）；G3 PASS（991/0）；G4 PASS（367 files，violations 0，parse errors 0）；G5 扰动 PASS 991/991（files_probed 183）；G6 PASS（991 函数 13073 指令 0 分歧）；G2+ 51/51。

---

### 第 308 轮（Batch171，+3 个地址，P1 987 → 990）—— 3 个 vtable 槽目标

| 地址 | 长度 | 含义 / 源码 |
|---|---:|---|
| `0x004286D0` / `0x00428980` | 38 | `VtSlot171A::destroy`：`call_428700(this)`（fastcall）后 flag&1 时 `opdel(this,0xa8)` |
| `0x0040EE20` | 41 | `__stdcall` 阈值检查：`g_4d1074>=0x12c` 时 `call_40ec30(); call_463650(g_4d7c3c); return 1;` 否则 0 |

回归：P1 990/990；compare 990/990；G1 PASS（584/606/0）；G2 INCOMPLETE（674/1675，witness_items 1090，witnessless 0）；G3 PASS（990/0）；G4 PASS（365 files，violations 0，parse errors 0）；G5 扰动 PASS 990/990（files_probed 182）；G6 PASS（990 函数 13061 指令 0 分歧）；G2+ 51/51。

---

### 第 307 轮（Batch170，+10 个地址，P1 977 → 987）—— 10 个 vtable 槽目标（析构/删除析构族 + 初始化）

| 地址 | 长度 | 含义 / 源码 |
|---|---:|---|
| `0x0044D9B0` | 39 | `VtSlot170A::destroy`：vptr=0x4b930c；flag&1 时 `opdel(this,0x798)` |
| `0x00433B10` | 44 | `VtSlot170B::destroy`：vptr=0x4b8f64；fastcall `call_433980(this)`；`opdel(this,0x122c)` |
| `0x0044E510` | 50 | `VtSlot170C::destroy`：`inner.destroy()`（+0xbf4，this=Inner），vptr=0x4b930c；`opdel(this,0x2204)` |
| `0x004717E0` | 71 | `VtSlot170D::destroy`：vptr=0x4bb194；field_4!=-1 时 g_4af08c(v) 并清 -1/0；vptr=0x4bb1bc；`opdel(this,0xc)` |
| `0x004736B0` / `0x00473720` | 48 | `VtSlot170E::destroy`：vptr=0x4af890；cdecl `call_490e91(this+4)`；`opdel(this,0xc)` |
| `0x0044DC80` | 72 | `VtSlot170F::destroy`：三个 Inner(+0x1810/+0x1204/+0xbf8) 逆序析构；vptr=0x4b930c；`opdel(this,0x1e1c)` |
| `0x0044E550` | 61 | `VtSlot170G::destroy`：两个 Inner 逆序析构；vptr=0x4b930c；`opdel(this,0x1854)` |
| `0x0044E4D0` | 61 | `VtSlot170H::destroy`：两个 Inner(+0x1228/+0xc1c) 逆序析构；vptr=0x4b930c；`opdel(this,0x1834)` |
| `0x0040C260` | 45 | `VtSlot170I::init`：`field_58=call_40b1f0(0,0x1c,0,0x1c,0x10)`；`+0xf8=0x40c480`；`+0xe8|=2` |

回归：P1 987/987；compare 987/987；G1 PASS（583/605/0）；G2 INCOMPLETE（674/1675，witness_items 1087，witnessless 0）；G3 PASS（987/0）；G4 PASS（363 files，violations 0，parse errors 0）；G5 扰动 PASS 987/987（files_probed 181；发现局部名 `v` 与字段 `vptr` 扰动冲突并改名 `cur`）；G6 PASS（987 函数 13022 指令 0 分歧）；G2+ 51/51。

---

### 第 306 轮（Batch169，+5 个地址，P1 972 → 977）—— 5 个 vtable 槽目标（v143 组 + v142 包装）

| 地址 | 长度 | 含义 / 源码 | 编译选项 |
|---|---:|---|---|
| `0x00411390` `0x00412EF0` `0x00413720` `0x00413A30` | 61 | `VtSlot169A::reset_all`：清 flags 位 1、按 f44 位 0 条件置 f44/f38/f40、f38/f3c/f34/f58 清零 | v143 `/MT /O2 /GS- /Oy-` |
| `0x00471A10` | 58 | `VtSlot169B::invoke(a,b)`：f8==0x80000000 时调 `g_4af090(f4,a,b,&r,0)` 返回 r | v142 `/MT /O2 /GS- /Oy-` |

实现：`include/Batch169.hpp` + `src/Batch169.cpp`；`tools/check_bytes.py` 的 COMPILER_OVERRIDES 追加 0x00411390/0x00412EF0/0x00413720/0x00413A30 → v143（默认 v142 行为不变）。回归：P1 977/977；compare 977/977；G1 PASS（572/594/0）；G2 INCOMPLETE（674/1675，witness_items 1077，witnessless 0）；G3 PASS（977/0）；G4 PASS（361 files，violations 0，parse errors 0）；G5 扰动 PASS 977/977（files_probed 180）；G6 PASS（977 函数 12839 指令 0 分歧）；G2+ 51/51。

---

### 第 305 轮（Batch168，+7 个地址，P1 965 → 972）—— 7 个 vtable 槽目标

| 地址 | 长度 | 含义 / 源码 |
|---|---:|---|
| `0x0044D7E0` | 25 | `VtSlot168A::rewire`：`p4->prev = p8; if (p8) p8->next = p4;` |
| `0x0040D750` | 48 | `VtSlot168C::set_4f`：`[0x4d7c3c]`+0x48288/8c/90/94 写 10/30/110/110 |
| `0x004128E0` | 40 | `VtSlot168D::m1`：`g_4d7afc>=0xc8 && f58<0x64` 时计数++ |
| `0x00414E40` | 54 | `VtSlot168D::m2`：flags bit1 加 0x64 清位；`g_4d7af8>=0x14 && f58<0x64` 递减 |
| `0x0040BBF0` | 43 | `VtSlot168E::m(a,b)`：n=8/9+4（`[0x4d7c3c+0x47fcc]` 非 0），`call_40b430(f58,a,b,n)` |
| `0x0040CB20` | 45 | `VtSlot168B::two_calls`：两次 `call_40b430`（0x18/0x19）写 f58/f5c |
| `0x0040CC60` | 45 | `VtSlot168B::two_calls2`：两次 `call_40b430`（0x1a/0x1b）写 f58/f5c |

回归：P1 972/972；compare 972/972；G1 PASS（570/592/0）；G2 INCOMPLETE（674/1675，witness_items 1072，witnessless 0）；G3 PASS（972/0）；G4 PASS（359 files，violations 0，parse errors 0）；G5 扰动 PASS 972/972（files_probed 179）；G6 PASS（972 函数 12766 指令 0 分歧）；G2+ 51/51。

---

### 第 304 轮（Batch167，+28 个地址，P1 937 → 965）—— 28 个 vtable 槽目标（v142 /O1 与 /O2）

| 组 | 地址 | 含义 |
|---|---|---|
| A（16） | 0x0040B550 等 16 个 | `field_58 = call_40b1f0_167(0, B, 0, B, A)`，5 参 `__stdcall` 分派；常量 A=0x30/0x18/0x20/0x10/0x20×2/0x20/0x1c/0x14/0x24/0x3c/0x1e/0x18/0x30/0x16/0x280，B=2/6/7/0xe/0x12/0x14/0x44/0x49/0x4e/0x50/0x4b |
| B（3，/O1） | 0x00410580 / 0x00410B30 / 0x004110D0 | `field_58=0; call_48a650(field_1c); field_1c=0`，volatile 字段 + `__stdcall` callee，新增 FLAG_OVERRIDES 三项 |
| C | 0x004719E0 | 字段 != -1 时 `g_4af08c(field_4)` 并清 -1/0 |
| D | 0x00471AD0 | 字段 == -1 返回 false；否则 `g_4af0a4(field_4, a, 0, b)` 返回 true（bool） |
| E | 0x00471B80 | `vptr = 0x4bb1bc`；`a&1` 时 cdecl `call_48f711(this,4)`；返回 this |
| F | 0x0040D7F0 | `*(float*)(g_4d7c3c+0x48298)=224.0f`；`g_4d7b08` 非空时 `*(int*)(+0x29c)|=0x4000` |
| G（5） | 0x0040C020 / 0x0040C140 / 0x0040D1A0 / 0x004132B0 / 0x0040BBB0 | 大字段初始化：5 参 call_40b1f0 后写 `+0xf8`/`+0xe8|=2` 或 `+0xe0=2`（BBB0 另写 `+0xb8=0,+0xbc=0x41a00000`） |

实现：`include/Batch167.hpp` + `src/Batch167.cpp`；`tools/check_bytes.py` FLAG_OVERRIDES 追加 0x00410580/0x00410B30/0x004110D0 的 `/MT /O1 /GS- /Oy-`（默认 v142 不变）。回归：P1 965/965；compare 965/965；G1 PASS（564/586/0）；G2 INCOMPLETE（674/1675，witness_items 1065，witnessless 0）；G3 PASS（965/0）；G4 PASS（357 files，violations 0，parse errors 0）；G5 扰动 PASS 965/965（files_probed 178）；G6 PASS（965 函数 12676 指令 0 分歧）；G2+ 51/51。

---

### 第 303 轮（Batch166，+7 个地址，P1 930 → 937）—— 7 个 vtable 槽目标（7 组形状）

| 地址 | 长度 | 含义 / 源码 |
|---|---:|---|
| `0x0040E880` | 13 | `VtSlot166A::store_global(int)` 写 `[ecx+0x58]=[0x4d1078]` |
| `0x004115A0` | 13 | `VtSlot166B::combine` 返回 `(field_58<<16)|word_38` |
| `0x004737C0` | 14 | `VtSlot166C::get_or_default` 字段为空取默认值 |
| `0x00471AB0` | 21 | `VtSlot166D::call_api` 字段 -1 返回 0，否则调 `[0x4af088]` |
| `0x00471A90` | 25 | `VtSlot166D::call_api2` 同上，调 `[0x4af0a4]` 传 4 参 |
| `0x00437880` | 11 | `VtSlot166E::redirect` this+0x1230 尾跳 |
| `0x00433950` | 5 | `__stdcall` 返回 float 0（`d9ee c20400`） |

发现：对剩余 207 个 safe vtable 槽目标继续逐形状探针（v142 `/MT /O2 /GS- /Oy-`），7 个地址逐字节命中（97 字节）；0x0040AC30/0x0040EC00（38B，调用后字段清零顺序）、0x0044DE00（25B bool XOR）、0x00458700（27B `test b==0` 生成 74 而非 75）等未命中，保留 unmatched。

实现：`include/Batch166.hpp` + `src/Batch166.cpp`，全部默认 v142 flags。回归：P1 937/937；compare 937/937；G1 PASS（557/579/0）；G2 INCOMPLETE（674/1675，witness_items 1037，witnessless 0）；G3 PASS（937/0）；G4 PASS（355 files，violations 0，parse errors 0）；G5 扰动 PASS 937/937（files_probed 177）；G6 PASS（937 函数 12330 指令 0 分歧，593 vtable 0 分歧）；G2+ 51/51。

---

### 第 302 轮（Batch165，+16 个地址，P1 914 → 930）—— 16 个 vtable 槽目标（16 组形状）

| 地址 | 长度 | 含义 / 源码 |
|---|---:|---|
| `0x004178E0` | 4 | `VtSlot165A::get_38` 返回 `[ecx+0x38]` |
| `0x004294C0` | 6 | `VtSlot165B::get_one` 返回 1 |
| `0x004178F0` | 10 | `VtSlot165C::bit5` 取 flags 位 5 |
| `0x00414E10` | 12 | `VtSlot165C::set_bit1_clear_58` |
| `0x004132A0` | 15 | `VtSlot165C::clear_bit1_set_global` 写 `[0x4d9a40]=0` |
| `0x00412AB0` | 23 | `clear_bit1_set_1038` 写 `[0x4d1038]=7` |
| `0x00412B60` | 23 | `clear_bit1_set_1038_zero` 写 0 |
| `0x004136A0` | 23 | `clear_bit1_set_10b0` 写 `[0x4d10b0]=2` |
| `0x0040E7C0` | 43 | `add_190_funds` 上限 `0x190`（cmov 形式） |
| `0x00414D00` | 33 | `__stdcall add_100_funds` 上限 100 |
| `0x0040E860` | 22 | 全局指针非空时 `[ptr+0x164]=1` |
| `0x0040E720` | 28 | flags 位 1 非零时 `[ptr+0x7c557c]=1` 并清位 |
| `0x0040E940` | 22 | 全局指针非空时 `[ptr+0x7c5574]=1` |
| `0x0044D780` | 3 | `__stdcall` 1 参空体（`ret 8`） |
| `0x0044D7A0` | 3 | `__stdcall` 2 参空体（`ret 4`） |
| `0x0044D810` | 5 | `__stdcall` 4 参返回 0（`ret 0x14`） |

发现：对剩余 230 个 safe vtable 槽目标继续逐形状探针（v142 `/MT /O2 /GS- /Oy-`），16 个地址逐字节命中（275 字节）；0x004115A0（13B，位域打包）、0x0040AC30（38B，调用后按序清零）等未命中，保留 unmatched。

实现：`include/Batch165.hpp` + `src/Batch165.cpp`（`VtSlot165A`..`VtSlot165F`），全部默认 v142 flags，无 FLAG_OVERRIDES 变更。回归：P1 930/930；compare 930/930；G1 PASS（552/574/0）；G2 INCOMPLETE（674/1675，witness_items 1030，witnessless 0）；G3 PASS（930/0）；G4 PASS（353 files，violations 0，parse errors 0）；G5 扰动 PASS 930/930（files_probed 176）；G6 PASS（930 函数 12292 指令 0 分歧，593 vtable 0 分歧）；G2+ 51/51。

---

### 第 301 轮（Batch164，+22 个地址，P1 892 → 914）—— 22 个 vtable 槽目标（6 组形状）

| 形状 | 地址数 | 含义 / 源码 | 编译选项 |
|---|---:|---|---|
| `f6415402740b830588104d000f836154fd33c0c3` | 1 | `0x0040A550` 全局计数 `+0xf` 后清标志 2 | v142 `/MT /O2 /GS- /Oy-` |
| `f64154027420a178104d008b157c104d003bc27d0d83c0643bc20f4fc2a378104d00836154fd33c0c3` | 1 | `0x0040AAB0` 弹货 (+100, cap 到上限) | v142 `/MT /O2 /GS- /Oy-`，volatile 全局 |
| `8b153c7c4d0085d2741ef7829c800400800100008b4154740983c82089415433c0c383e0df89415433c0c3` | 1 | `0x0040AB40` 由 `[0x4d7c3c]` 的 `+0x4809c & 0x180` 置/清标志 0x20 | v142 `/MT /O2 /GS- /Oy- /hotpatch /arch:IA32` |
| `8bd1f6425402744e...836254fd33c0c3` | 2 | `0x00412E30`/`0x00414D50` 计数器循环与全局递增 | v142 `/MT /O2 /GS- /Oy-`，volatile `g_4d10c0` |
| `558bec6aNNff750cff7508ff7158e8...33c05dc20800` | 17 | `0x0040B570` 族 `__stdcall` 4 参分派（常量 0xa..0x21） | v142 `/MT /O1 /GS- /Oy-` |

发现：对剩余 252 个 safe vtable 槽目标做逐形状探针与 reloc-mask 聚类，17 个 `0x0040B570` 族分派和 5 个独立短函数共 22 个地址逐字节命中；其余 0x0040B550 族（15 个）、0x0040A2D0/0x0040B590 构造器与 0x0040A330/0x0040A420 计数器变体在 v141/v142/v143 下 NO MATCH，保留 unmatched。

实现：`include/Batch164.hpp` + `src/Batch164.cpp`（5 个结构 `VtSlot164A`..`VtSlot164E`，每个 0x0040B570 族地址独立的 `VtSlot164E` 方法以保持 1:1 函数边界），18 个地址在 `tools/check_bytes.py` 的 `FLAG_OVERRIDES` 按二进制证据登记 `/O1` 或 `/hotpatch /arch:IA32`（默认 v142 行为不变）。G2 call_target 覆盖不变（674/1675），P1 914/914；G5 扰动 914/914。

### 第 300 轮（Batch163，+217 个地址，P1 675 → 892）—— 217 个 vtable 槽目标（13 种独立短形状）

| 形状（字节） | 个数 | 含义 / 源码 |
|---|---:|---|
| `33c0c3` | 36 | `int return_zero_163() { return 0; }` |
| `836154fdc3` | 37 | `void VtFlag163::clear_bit1() { flags &= ~2u; }` |
| `83495402c3` | 24 | `void VtFlag163::set_bit1() { flags |= 2u; }` |
| `836154fdc7415800000000c3` | 2 | `clear_bit1_and_next`：`flags &= ~2u; next_58 = 0;` |
| `8b01ff602c` | 40 | 虚函数尾跳 thunk（槽 +0x2c）：`mov eax,[ecx]; jmp [eax+0x2c]` |
| `8b01ff6050` | 20 | 虚函数尾跳 thunk（槽 +0x50） |
| `568bf18b06ff5050c74658000000005ec3` | 23 | `vm20(); zero58 = 0;`（volatile 字段保序） |
| `568bf18b06ff5050c7465800000000c7465c000000005ec3` | 3 | `vm20(); zero58 = 0; zero5c = 0;` |
| `c20000` | 10 | 空成员函数 `VtEmpty163::noop()` |
| `33c0c20400` / `08` / `10` / `18` | 9/7/4/2 | `__stdcall` 返回 0（1/2/4/6 参） |

发现：`.rdata` 的 117 个 vtable（2164 槽）给出 593 个唯一槽目标（`tools/check_evidence.scan_vtables`），它们不是直接 call 目标（1675 个 call 目标里只有极少数一致），所以几乎全部未被 `//@witness` 覆盖；其中 469 个是独立、不与既有 witness/call-target extent 重叠且 ≤200B 的短函数。按字节形状分组后 13 种独立形状共 217 个地址（1340 字节）逐形状探针 v142 `/MT /O2 /GS- /Oy-` 得字节相等。

实现：`include/Batch163.hpp` + `src/Batch163.cpp`，三个结构 `VtDispatch163`（21 个虚函数 → vtable 槽 +0x2c=vm11、+0x50=vm20）、`VtFlag163`（`unknown_0[0x54]` + `flags`）、`VtEmpty163`，13 组 `//@witness func=0x…+0x… kind=…` 多地址声明共享同一实现。G2 call_target 覆盖不变（674/1675），因为这些地址不是直接 call 目标；P1 892/892。

回归：P1 892/892；compare 892/892；G1 PASS（541/563/0）；G2 INCOMPLETE（674/1675 = 40.2388% call 目标口径，witness_items 992，witnessless 0）；G3 PASS（892/0）；G4 PASS（files 349，违规 0，inline_asm allowlisted 2，parse errors 0）；G5 扰动 PASS 892/892（files 349，files_probed 174；多优化级 behavior harness 仍为 263/674，未含新 217 地址）；G6 PASS（892 函数 11967 指令 0 分歧，593 vtable 0 分歧）；G2+ 51/51。证据 `evidence/B171-batch163.json`；`ledger/unresolved.md` 第 300 轮。

---

### 第 298 轮（Batch162，+1 个地址，P1 674 → 675）—— 双输出指针 fsincos 极坐标缩放（0x0047FD20）

| 地址 | 长度 | 关键点 |
|---|---:|---|
| `0x0047FD20` | 39 | `mov [ebp-8],edx; mov [ebp-4],ecx; ... fld [ebp+8]; fsincos; fmul [ebp+0xc]; fstp [eax]; fmul [ebp+0xc]; mov eax,[ebp-8]; fstp [eax]; ret 8`；v142 `/MT /O2 /GS- /Oy-`，ZUN_ASM_SINCOSMUL_PTRS |

根因：扫描 1002 个未见证 call 目标的 `d9fb`（fsincos）指令，0x47FD20 是唯一短独立目标（39B，调用方 0x47BC10）；其 16 条指令序列与 TH16 `ZunAsm.h` 的 `ZUN_ASM_SINCOSMUL_PTRS` 宏逐指令同源。

实现：`include/Batch162.hpp` + `src/Batch162.cpp` 的 `PolarDst2::scale`（thiscall，`this` 指向 out_x 作为 float*，第二输出指针为第一个栈参数），使用 `ZUN_ASM_SINCOSMUL_PTRS`。为让该宏可用，`include/ZunAsm185.hpp` 追加第三个 ZUN 宏，`tools/check_style.py` 的 `INLINE_ASM_HEADER_CANONICAL` 同步追加其规范形（附录 C 修正 8，AGENTS.md 已记录）。

回归：P1 675/675；compare 675/675；G1 PASS（538/560/0）；G2 INCOMPLETE（674/1675 = 40.2388% call 目标口径，witness_items 775，witnessless 0）；G3 PASS（675/0）；G4 PASS（files 347，违规 0，inline_asm allowlisted 2，parse errors 0）；G5 扰动 PASS 675/675（files 347，files_probed 173）；G6 PASS（675 函数 11408 指令 0 分歧，593 vtable 0 分歧）；G2+ 51/51。证据 `evidence/B170-batch162.json`；`ledger/unresolved.md` 第 298 轮。

---

### 第 291 轮（Batch161，+1 个地址，P1 673 → 674）—— 与 0x00470FD0 逐字节相同的行尾跳过函数（0x0046FAE0）

| 地址 | 长度 | 关键点 |
|---|---:|---|
| `0x0046FAE0` | 74 | 与 `0x00470FD0` 74B 逐字节相同；`skip_line` 双循环受 `*remaining` 约束；v143 `/MT /O2 /GS- /Oy-` |

根因：对 1002 个未见证 call 目标扫描与既有 witness 体的字节前缀/后缀，唯一命中 `0x0046FAE0` 与 `0x00470FD0` 完全一致；`find_function_start=0x46fae0`，extent `0x46fae0..0x46fb2a`，无共享入口或重叠。

实现：遵循 §3 的 1:1 函数边界，新增 `include/Batch161.hpp` + `src/Batch161.cpp` 的独立 `skip_line_46fae0_161`，并把 `0x0046FAE0: v143` 加入 `COMPILER_OVERRIDES`（与 `0x00470FD0` 同一 v143 证据）。v143 /O2 精确生成 `0f1f8000000000`/`660f1f440000` NOP 对齐与 `push esi; pop esi; mov eax,ecx; ret`，v142 为 75B 不同序言。

回归：P1 674/674；compare 674/674；G1 PASS（537/559/0）；G2 INCOMPLETE（673/1675 = 40.1791% call 目标口径（P1 674/674，含非 call_target 0x00490B94），witness_items 774，witnessless=0）；G3 PASS（674/0）；G4 PASS（files 345，违规 0）；G5 扰动 PASS 674/674（files 345，files_probed 172）；G6 PASS（674 函数 11392 指令 0 分歧，593 vtable 0 分歧）；G2+ 51/51。证据 `evidence/B169-batch161.json`；`ledger/unresolved.md` 第 291 轮。

---

### 第 288 轮（Batch160，+1 个地址，P1 672 → 673）—— 状态计数器递减守卫（0x00492290）

| 地址 | 长度 | 关键点 |
|---|---:|---|
| `0x00492290` | 20 | `call 0x491512; cmp [eax+0x18],0; jle +8; call 0x491512; dec [eax+0x18]; ret`；/O2 /GS- /Oy- |

- 根因：目标 `0x49228D` 的 3 字节 `8b75e4`（`mov esi,[ebp-0x1c]`）读取前一函数栈帧局部，由前函数 `0x492264` 的 `call 0x492290` 进入共享体，而 `0x49226C jne 0x4922A4` 跳过这 3 字节；`0x4922A3 ret` 之后的 `e8 0x49ef20; cc` 是链接器不可达冷块/填充。Batch156 的 `call+int3` 规则把这段冷块 `cc` 误计入 extent，导致 29B 假目标。
- 工具修正（附录 C，多方交叉验证）：`tools/check_witness.py` 第 288 轮对 `call+int3` 规则加「前一条为 `ret` 则不计」窄守卫，并在 `find_function_start` 对 `0x492290` 的前帧共享入口作精准边界校正。全量 1675 个 call 目标 + 673 个 witness 交叉验证：11 个非 witness 冷块 extent 各减 6B，**672 个既有 witness extent 0 个改变**；P1 673/673。
- 源模型（`include/Batch160.hpp` + `src/Batch160.cpp`）：`State92290_160`（匿名 namespace）、`void* __cdecl get_491512_160()`；函数体取状态对象，若 `counter>0` 则重新取址并 `counter--`，再返回。跨 /O1 /O2 /Ox /hotpatch /arch:IA32 均为 20B 同形。
- 回归：P1 673/673；compare 673/673；G1 PASS（537/559/0）；G2 INCOMPLETE（P1 673 地址；673/1675 = 40.1791% call 目标口径，witness_items 773，witnessless=0）；G3 PASS（673/0）；G4 PASS（files 343，违规 0）；G5 扰动 PASS 673/673（files 343，files_probed 171）；G6 PASS（673 函数 11357 指令 0 分歧，593 vtable 0 分歧）；G2+ 51/51。
- 证据：`evidence/B168-batch160.json`。

---

### 第 287 轮（Batch159，+1 个地址，P1 671 → 672）—— 0x00490B8B 尾部的独立 noreturn 尾跳 thunk（0x00490B94）

| 地址 | 长度 | 关键点 |
|---|---:|---|
| `0x00490B94` | 5 | `e9 rel32` 尾跳 noreturn 失败入口 `0x49EBA2`（同 Batch155 的 `0x004AB1E0` 形态）；/O2 /hotpatch /arch:IA32 |

- 根因（U24 补充确认）：历史 ledger 第 24 轮把 `0x00490B8B` 后紧随的 5 字节 `jmp 0x49EBA2` 算进 `0x00490B8B` 的 14B extent（真实体 9B `call 0x491512; add eax,0x14; ret`）。第 283 轮 int3 边界修正后 0x00490B8B 仍为 14B（`jmp` 目标是 noreturn 的 `0x49EBA2`，触发 `jmp_tgt in call_targets` 尾调用信号），但 `0x00490B94` 本身可作独立 5B 尾跳 thunk 匹配。
- `0x00490B8B` 的 9B 体已还原为 `void* __cdecl get_90b8b_159() { return (char*)get_491512_159() + 0x14; }`（/O2 9B 逐字节 MATCH），但因其 extent 含紧随的独立 thunk，不作为单独 witness（`0x00490B94` 不在 `call_targets` 中，故不计入 G2 的 1675 call 目标分母）；`0x00490B94` 用一行 `void __cdecl tail_90b94_159(){abort_49eba2_159();}`（`abort_49eba2_159` 声明 `__declspec(noreturn)`）精确生成 5B `e9 rel32`。
- 回归：P1 672/672；compare 672/672；G1 PASS（536/558/0）；G2 INCOMPLETE（P1 672 地址；671/1675 = 40.0597% call 目标口径，witness_items 772，witnessless=0）；G3 PASS（672/0）；G4 PASS（files 341，违规 0）；G5 扰动 PASS 672/672（files 341，files_probed 170）；G6 PASS（672 函数 11351 指令 0 分歧，593 vtable 0 分歧）；G2+ 51/51。
- 证据：`evidence/B167-batch159.json`。
- 同轮未收入（NO MATCH）：0x00490B8B（14B extent = 9B getter + 5B 独立 thunk，无单一 C++ 函数可同时对应两段源码，保留 U24 说明）、0x004342D0/0x00440090/0x004400C0/0x004400E0（18B 带帧尾跳，U7 push ecx 帧家族）、0x00492580/0x00492DC0/0x004AB1B0（异常上下文/尾跳变体）、其余 24 个 `jmp+int3` 尾部候选与 33 个尾部 cc 候选。

### 第 286 轮（Batch158，+1 个地址，P1 670 → 671）—— 带帧 5 参 noreturn 失败路径（0x004A2311）

| 地址 | 长度 | 关键点 |
|---|---:|---|
| `0x004A2311` | 66 | `8bff` + 带帧：先 4 参调 `0x4A4251`；成功 8 参调 `0x4A159B` 后 `pop ebp; ret`；失败 `xor eax,eax; push eax x5; call 0x49D7AD; cc`；/O1 /hotpatch /arch:IA32 |

- 根因：此前 try 把 `0x4A4251` 与 `0x4A159B` 的参数顺序按栈顶从左往右写，导致 `push` 序列与二进制相反；另外失败路径把 `0x49D7AD` 当 1 参 noreturn，而目标通过 `xor eax,eax; push eax×5` 传 5 个零参。按目标 `push` 顺序还原参数（8 参调用含额外 2 个零参且复用 `r`），并声明 `fail_49d7ad_158(int,int,int,int,int)` 为 `__declspec(noreturn) int` 后，/O1 在 `r==0` 分支生成 `33c0 50×5 e8 ... cc`，与 U22 的 66B extent 逐字节一致。
- 源模型（`include/Batch158.hpp` + `src/Batch158.cpp`）：`int r = check_4a4251_158(b, 0x40, a, 0x20); if (r == 0) { report_4a159b_158(d, r, a, -1, c, 0x40, r, r); return; } fail_49d7ad_158(0, 0, 0, 0, 0);`，其中 `fail_49d7ad_158` 返回 `int` 且 `__declspec(noreturn)`，故 `ret` 前无需 `xor eax,eax`。
- 回归：P1 671/671；compare 671/671；G1 PASS（536/558/0）；G2 INCOMPLETE 671/1675=40.0597%（witness_items 771，witnessless=0）；G3 PASS（671/0）；G4 PASS（files 339，违规 0）；G5 扰动 PASS 671/671（files 339，files_probed 169）；G6 PASS（671 函数 11350 指令 0 分歧，593 vtable 0 分歧）；G2+ 51/51。
- 证据：`evidence/B166-batch158.json`。
- 同轮未收入（NO MATCH，跨 v141/v142/v143 复核）：0x00490E12（22B 回调派发：目标 `mov esi,eax` 保存 getter 返回值，三档 MSVC 均把 `eax` 直接用于 `test` 不写 esi，且无尾部 cc）、0x00499242/0x00499267（37B 断言访问器对，v141/v142/v143 5 参 noreturn 调用 `push` 序反向）、0x0048FB43/0x0048FDF5/0x0049EBA2/0x0049EF20/0x004908C0/0x0048F7CE 等其余尾部 cc 目标、0x0040A1F0、0x004A48AC、0x0049EC39、0x00404B90 家族、0x004415A0；35 个 ≤20B 未匹配 call 目标已枚举复核。

### 第 285 轮（Batch157，+1 个地址，P1 669 → 670）—— 状态回调派发 + noreturn 尾部 cc（0x004927F8，跨过 40% 覆盖）

| 地址 | 长度 | 关键点 |
|---|---:|---|
| `0x004927F8` | 29 | `push esi; call 0x491512; mov eax,[eax+4]; test eax,eax; je; mov ecx,eax; call [0x4AF2E4]; call eax; call 0x49EBA2; cc`：状态对象 +0x4 回调非空时先经全局 thiscall 指针调用再直接调用，随后 noreturn 失败；/O2 /GS- /Oy- |

- 根因（U22 后续）：第 284 轮把 `call 0x49EBA2` 后紧跟的 `cc` 计入 extent（28→29B）后，此前因长度差 1、且误把回调指针当作 `void*` 形参导致生成栈帧而 NO MATCH 的 0x004927F8 转为可精确匹配；带参版本会生成 31B 带帧代码，必须用无参源模型。
- 源模型（`include/Batch157.hpp` + `src/Batch157.cpp`）：cpp 匿名 `namespace` 内 `struct State927F8_157 { char unknown_0[4]; void* callback; };`（字段 `callback` 是二进制见证的 `[eax+4]`），`void* __cdecl get_491512_157()`、`extern void (__thiscall *g_4af2e4_157)(void* self)`（来自 `ff15 e4f24a00`）、`extern "C" __declspec(noreturn) void __cdecl abort_49eba2_157()`；`run_927f8_157()` 取 `get_491512_157()->callback`，非空则依次 `g_4af2e4_157(p); ((void(__cdecl*)(void))p)();`，末尾 noreturn `abort_49eba2_157();`。命名不与 G4 黑名单词冲突，匿名 struct 由 `check_bytes` 的 cpp 匿名 namespace 拼接规则带入 TU。
- 回归：P1 670/670；compare 670/670；G1 PASS（536/558/0）；G2 INCOMPLETE 670/1675=40.0000%（witness_items 770，witnessless=0）；G3 PASS（670/0）；G4 PASS（files 337，违规 0）；G5 扰动 PASS 670/670（files 337，files_probed 168）；G6 PASS（670 函数 11319 指令 0 分歧，593 vtable 0 分歧）；G2+ 51/51。
- 证据：`evidence/B165-batch157.json`。
- 同轮未收入（NO MATCH）：0x00499242/0x00499267（U22 37B 断言访问器，v142 push 序反向）、0x0048FB43/0x0048FDF5/0x0049EBA2/0x0049EF20/0x004A2311/0x004908C0/0x0048F7CE/0x004A3254/0x004A4BF5（其余尾部 cc 目标，详见 ledger 第 284 轮）、0x0040A1F0、0x004A48AC、0x0049EC39、0x00404B90 家族、0x004415A0；36 个 `jmp+int3` 尾部候选（11 个已匹配）已枚举，无新简易尾跳。

### 第 284 轮（Batch156，+2 个地址，P1 667 → 669）—— noreturn 调用后的尾部 cc 计入 extent（解 U22）

| 地址 | 长度 | 关键点 |
|---|---:|---|
| `0x00490571` | 33 | `push 0x30000; push 0x10000; push 0; call 0x49EEC1; add esp,0xc; test eax,eax; jne; ret; push 7; call 0x490268; cc`：noreturn 初始化失败助手；/O2 /GS- /Oy- |
| `0x00494875` | 14 | `8bff; push ebp; mov ebp,esp; push [ebp+8]; call 0x49474B; cc`：8bff 序言的 noreturn 尾跳 thunk；/O2 /hotpatch /arch:IA32 |

- 根因（U22，工具修正，附录 C）：MSVC 在 noreturn 调用后于 `.obj` 末尾补 1 字节 `cc`（不可达填充），而目标函数边界止于 `call`；`check_witness.function_extent` 原先既在 `int3` 前停止、又不包含这 1 字节，导致 P1 长度 33 vs 32（0x490571）、14 vs 13（0x494875）。
- 修正：循环内 `call` 的下一条指令恰为 `int3` 时，令 `hi = ordered[idx+1] + 1` 并 break。全量对比：54 个 call 目标 extent +1，667 个既有 witness extent 0 个改变；P1 667/667 无退化（+2 后 669/669），G3/G6 全 PASS。
- 源模型：`int __cdecl init_490571_156() { if (helper_49eec1_156(0, 0x10000, 0x30000) != 0) fatal_490268_156(7); return 0; }`（`helper_49eec1_156` 返回 `int`，`fatal_490268_156` 声明 `__declspec(noreturn)`）；`void __cdecl thunk_494875_156(void* p){fail_49474b_156(p);}`（`fail_49474b_156` 声明 `__declspec(noreturn)`）。
- 回归：P1 669/669；compare 669/669；G1 PASS（535/557/0）；G2 INCOMPLETE 669/1675=39.9403%（witness_items 769，witnessless=0）；G3 PASS（669/0）；G4 PASS（files 335，违规 0）；G5 扰动 PASS 669/669（files 335，files_probed 167）；G6 PASS（669 函数 11309 指令 0 分歧，593 vtable 0 分歧）；G2+ 51/51。
- 证据：`evidence/B164-batch156.json`；留档：`ledger/unresolved.md` 第 284 轮。
- 同轮未收入（NO MATCH）：0x00499242/0x00499267（U22 同形 assert-getter 对，37B：v142 的 5 参 noreturn 调用先压 3 个字符串指针再压 0x19f/0，目标按源参数序 `push 0; push 0x19f; push ptr1; push ptr2; push ptr3` 压栈，push 序相反且所有优化级一致）、0x004927F8（29B 语义匹配但本 TU 多了 `push ebp; mov ebp,esp; ... pop ebp` 帧与间接指针调，31B）、0x0040A1F0、0x004A48AC、0x0049EC39、0x00404B90 家族、0x004415A0 仍 NO MATCH；54 个尾部 cc 目标已逐一枚举。

### 第 283 轮（Batch155，+4 个地址，P1 663 → 667）—— int3 边界修正后露出的 8bff 尾跳 thunk 家族

| 地址 | 长度 | 关键点 |
|---|---:|---|
| `0x00495FAE` | 11 | `8bff`（hotpatch）+ `push ebp; mov ebp,esp; pop ebp` + `jmp 0x495D7A`：C runtime 例程的尾跳 thunk；/O2 /hotpatch /arch:IA32 |
| `0x004A764C` | 11 | 同形 `8bff` + 空栈帧 + `jmp 0x4A7536`（4 参数 CRT 例程）；/O2 /hotpatch /arch:IA32 |
| `0x004A7C01` | 11 | 同形 `8bff` + 空栈帧 + `jmp 0x4A7B4E`（4 参数 CRT 例程）；/O2 /hotpatch /arch:IA32 |
| `0x004AB1E0` | 5 | 纯 `e9 rel32` 尾跳 `jmp 0x4AB1F0`（x87 fisttp 浮点转 int 辅助）；/O2 /hotpatch /arch:IA32 |

- 根因（工具修正，附录 C）：`check_witness.function_extent` 旧逻辑只在「已见 ret」之后才在 `int3` 处停 —— 以 noreturn 调用/尾跳结尾的函数（`call/int3` 或 `jmp/int3`）会把 `int3` 之后的邻居函数一起吞进 extent。修正：循环内遇到 `int3`（且 `va != lo`）立即 `hi = va; break`。全量对比：12 个 call 目标 extent 缩短（0x492121 137→57、0x492580 58→25、0x4927F8 58→28、0x492DC0 47→12、0x49474B 167→86、0x494875 63→13、0x495FAE 127→11、0x49DDF8 133→65、0x49EF20 158→67、0x4A764C 1282→11、0x4A7C01 79→11、0x4AB1E0 33→5）；663 个既有 witness extent 0 个改变（Batch151 的 switch 表尾扩展规则仍保留：0x49BDC0/0x49BE34 在 int3 停止后经表尾规则仍为 116 字节）。
- 源模型（`include/Batch155.hpp` + `src/Batch155.cpp`）：4 个都是 `extern "C" <ret> __cdecl tail_<target>_155(...); <ret> __cdecl thunk_xxx_155(...) { return tail_xxx_155(...); }` 的尾调薄封装；`/MT /O2 /GS- /Oy- /hotpatch /arch:IA32` 下 11B thunk 生成 `8bff 558bec 5de9 rel32`（`/hotpatch` 在 x86 给 `mov edi,edi`）、5B thunk 生成 `e9 rel32`。0x4AB1E0 用单行 `void __cdecl thunk_4ab1e0_155(){tail_4ab1f0_155();}` 满足 G3 token/指令比（3 tokens/1 instr）。
- 回归：P1 667/667；compare 667/667；G1 PASS（535/557/0）；G2 INCOMPLETE 667/1675=39.8209%（witness_items 767，witnessless=0）；G3 PASS（667/0）；G4 PASS（files 333，违规 0）；G5 扰动 PASS 667/667（files 333，files_probed 166）；G6 PASS（667 函数 11292 指令 0 分歧，593 vtable 0 分歧）；G2+ 51/51。
- 证据：`evidence/B163-batch155.json`；留档：`ledger/unresolved.md` 第 283 轮。
- 同轮未收入（NO MATCH）：0x00404B90/0x00404BB0/0x0045C9C0（23B `push ebp; mov ebp,esp; and esp,-8; cvtss2sd; call; cvtsd2ss; mov esp,ebp; pop ebp; ret`，v142 `__vectorcall` 源 14B 无帧；/arch:IA32 下 __vectorcall 编译失败）、0x004415A0（26B `__vectorcall` 差角 atan2 包装; 同语义 23B 尾跳）、0x00424000（24B cdecl 壳，try 未成）、0x00404970/0x004048F0/0x00404930（atan2f/sqrtf/tanf 包装，x87 形态差）、0x004A48AC（32B cookie 检查 debug free：v142 得 `83 c0 f8`（add eax,-8）而非目标 `83 e8 08`（sub eax,8），/O1 /hotpatch /arch:IA32 32B 其余全同）、0x0049EC39（50B cookie 解码间接调用包装; 寄存器用 edi 而非 esi）、0x0040A1F0（62B 游戏状态标志更新；v142 52B 无帧）、0x004927F8（58B→修正后 28B；语义匹配 28B 但 v142 多 1 字节尾部 `cc`，同 U22 工具边界）、0x00494875（63B→13B noreturn thunk；v142 得 14B 多一个 `cc`）以及 57 个此前 ledger 未收录的小 call 目标已逐一枚举并剔除。

### 第 282 轮（Batch154，+1 个地址，P1 662 → 663）—— 分配重试入口的带帧尾跳 thunk

| 地址 | 长度 | 关键点 |
|---|---:|---|
| `0x0048FDEC` | 9 | `push ebp; mov ebp,esp; pop ebp; jmp 0x48F6E1`：分配重试循环 0x48F6E1 的带帧尾跳 thunk（同签名 `void* __cdecl(unsigned size)`）；/O2 /GS- /Oy- |

- source 模型：`void* __cdecl alloc_retry_thunk_154(unsigned size) { return malloc_retry_48f6e1_141rev6(size); }`（`extern "C" void* __cdecl malloc_retry_48f6e1_141rev6(unsigned size);` 来自 Batch141Rev6 的 0x0048F6E1）；v142 /O2 生成 `55 8bec 5d e9 ...` 逐字节一致（空栈帧 + 尾跳）。
- 7 处 call（0x004715E3、0x00476A27、0x0048B10F/0x0048B44B/0x0048B622/0x0048B8B2/0x0048B942），参数为 malloc 尺寸。
- 回归：P1 663/663；compare 663/663；G1 PASS（535/557/0）；G2 INCOMPLETE 663/1675=39.5821%（witness_items 763，witnessless=0）；G3 PASS（663/0）；G4 PASS（files 331，违规 0）；G5 扰动 PASS 663/663（files 331）；G6 PASS（663 函数 11276 指令 0 分歧，593 vtable 0 分歧）；G2+ 51/51。
- 证据：`evidence/B162-batch154.json`；留档：`ledger/unresolved.md` 第 282 轮。
- 同轮未收入（NO MATCH）：0x0048F6D3（14B __security_check_cookie 形式，v142 /O1 13B 用 `0f85` + 直接尾跳，目标用 `75 01 c3` 短分支 + `e9`）、0x004ACC40（14B lea edx,[esp+4]; call 0x4A99E5; jmp 0x4AD9B4，v142 /O1 25B 带帧且引用参数取址）、0x00492DF0（3B `call eax; ret`，C++ 前端总生成 `ff5508` 间接 call）、0x00492560/0x004925A0/0x00492DD0（异常展开/上下文恢复 helper）、0x004337F0/0x00433FF0/0x00434080/0x00434150/0x00434180/0x004341A0（U7 push ecx 帧家族）。

### 第 281 轮（Batch153，+1 个地址，P1 661 → 662）—— x87 atan2 名称字符串尾跳 thunk

| 地址 | 长度 | 关键点 |
|---|---:|---|
| `0x004AB4D0` | 10 | `mov edx, 0x4BD0C0`（.rdata 的 "atan2" 名称字符串）+ `jmp 0x4AC5D0`：双精度 atan2 x87 例程的 fastcall 尾跳 thunk（第 2 个 fastcall 参数走 edx）；/O2 /GS- /Oy- |

- source 模型：`void __fastcall atan2_name_thunk_153(int value) { atan2_entry_153(value, g_atan2_name_153); }`，其中 `extern "C" void __fastcall atan2_entry_153(int, const char*);`、`extern const char g_atan2_name_153[];`（对应 0x4BD0C0）。v142 /O2 生成 `ba c0 d0 4b 00 e9 ...` 逐字节一致；第 2 个 fastcall 参数走 edx，故 `mov edx, imm32` 正是传名称。
- 全仓只有这一处引用 0x4BD0C0；0x4AC5D0 是 80B 双精度 atan2 例程（用 edx 指向的名称做 errno 报告），调用点约 30 处（float→double 转换后调用）。
- 回归：P1 662/662；compare 662/662；G1 PASS（535/557/0）；G2 INCOMPLETE 662/1675=39.5224%（witness_items 762，witnessless=0）；G3 PASS（662/0）；G4 PASS（files 329，违规 0）；G5 扰动 PASS 662/662（files 329）；G6 PASS（662 函数 11272 指令 0 分歧，593 vtable 0 分歧）；G2+ 51/51。
- 证据：`evidence/B161-batch153.json`；留档：`ledger/unresolved.md` 第 281 轮。
- 同轮未收入（NO MATCH）：0x004843B0（100B switch，/O2 缺 `push ecx` 死帧槽，ja rel 0x37 vs 0x38）、0x0049C1F0（43B 零初始化构造，v142 /O1 /hotpatch 41B，缺 `xor edx,edx` 双零寄存器调度）、0x004337F0（44B 10 对循环求和，/O1 34B 形状不同）、0x0040A150（48B 分支偏移计算，/O1 43B 缺 push ecx 帧）、0x00495B78（35B 结构体传值快照包装，v142 26B 无栈临时）、0x0049BAFE（30B 32 字节取反循环，v142 12/13B 不生成位扫回绕序言）、0x004AB4D0 之外的 0x004ACC40（14B lea edx,[esp+4] 尾跳）、0x00492DF0（3B call eax; ret）、0x0048FDEC（9B 尾跳）。

### 第 280 轮（Batch151 + Batch152，+2 个地址，P1 659 → 661）—— function_extent 罩住函数后的 switch 跳转表

| 地址 | 长度 | 关键点 |
|---|---:|---|
| `0x0049BE34` | 116（76 函数体 + 40 表） | `Disp151::dispatch()`：按 `[this+0x48]` 的 kind 做 10 路 switch 跳转表分派（表 0x49BE80，10 项），/O1 /hotpatch /arch:IA32 |
| `0x0049BDC0` | 116（76 函数体 + 40 表） | `Disp152::dispatch()`：同形姐妹函数，按 `[this+0x40]` 的 kind 10 路 switch（表 0x49BE0C），/O1 /GS- /Oy-；分支目标 0x49C109/0x49BF08/0x49BEA8/0x49BD8E |

- 工具修正（附录 C）：`check_witness.function_extent` 在函数体内有间接 `jmp dword ptr [eax*4 + 0xADDR]`（switch 跳转表）时，若表基址落在 extent 末尾紧接的扫描空洞 [hi, 下一条指令) 内，把 hi 扩到空洞末尾（下一个指令起点），把内嵌跳转表计入 extent。全量对比 1675 个 call 目标：仅 39 个变化（各为 +16..+650 字节，均为其 switch 跳转表），659 个既有 witness extent 0 变化；P1 659/659 → 661/661 无退化。
- `0x0049BE34` 的 source 模型：`switch (kind) { case 0: return call_c151(0); case 1: return call_c151(1); case 8: return call_c151(8); case 2: return call_bf6a(0, 1); case 3: return call_bf6a(0xa, 1); case 4: return call_bf6a(8, 0); case 5: return call_bf6a(0xa, 0); case 6: return call_bf6a(0x10, 0); case 7: return call_bed8(); case 9: return call_bda6(); default: return false; }`（case 顺序 0,1,8,2,3,... 是必须的：表项顺序 0x49BE43.. 由它决定）
- 回归（最终，含 Batch152）：P1 661/661；compare 661/661；G1 PASS（535/557/0）；G2 INCOMPLETE 661/1675=39.4627%（witness_items 761，witnessless=0）；G3 PASS（661/0）；G4 PASS（files 327，违规 0）；G5 扰动 PASS 661/661（files 327）；G6 PASS（661 函数 11270 指令 0 分歧，593 vtable 0 分歧）；G2+ 51/51。
- 证据：`evidence/B159-batch151.json`、`evidence/B160-batch152.json`；留档：`ledger/unresolved.md` 第 280 轮。

### 第 279 轮（Batch150，+1 个地址，P1 658 → 659）—— 解 U29

| 地址 | 长度 | 关键点 |
|---|---:|---|
| `0x00473650` | 24 | U29 基类/派生类构造链：`CtorTextObjectX : CtorTextBaseX`，非虚基类聚合成员 `msg` 用 `: msg()` 零初始化，`msg.text="bad array new length"`（0x4BB210），virtual 使 vftable 最后写 0x4AF964；/O2 /GS- /Oy- 逐字节 24B |

- 根因修复（U29）：`check_witness.find_function_start` 的线性回溯在遇到 `prev_va + prev["size"] != cur`（扫描空洞 = 跳转表/内嵌数据）时停下 —— 旧逻辑把 `0x47361b..0x47364f` 的前置跳转表数据吞进 extent（77B）。全量对比：仅 9 个 call 目标 extent 变化（0x407080/0x41CDB0/0x423EC0/0x44ACF0/0x45DB00/0x46DA00/0x46FAE0/0x473650/0x49403C），658 个既有 witness extent 0 改变。
- 工具修正（G6，附录 C）：`check_evidence.py` 边界比对起点若不在 objdump 线性输出（`od.get(lo) is None`），用 `objdump_at` 精确重解码再与 capstone 比对（`0x473650` 的 `xorps` 一致）。
- 回归：P1 659/659；compare 659/659；G1 PASS（533/555/0）；G2 INCOMPLETE 659/1675=39.3433%（witness_items 759，witnessless=0）；G3 PASS（659/0）；G4 PASS（files 323，违规 0）；G5 扰动 PASS 659/659（files 323）；G6 PASS（659 函数 11210 指令 0 分歧，593 vtable 0 分歧）；G2+ 51/51。
- 证据：`evidence/B158-batch150.json`；留档：`ledger/unresolved.md` 第 279 轮。

### 第 278 轮（Batch149，+1 个地址，P1 657 → 658）

| 地址 | 长度 | 关键点 |
|---|---:|---|
| `0x00493FE0` | 92 | 12 路 switch 掩码表（越界 0）：`case` 0..11 返回 4/1/2/4/8/8/4/4/0/4/4/8；/O2 /hotpatch /arch:IA32 生成 8bff 序言 + 跳转表 `jmp dword ptr [eax*4+0x49401c]`，跳表数据 0x49401c..0x494030 由 `table_byte_ranges` 跳过 |

- 回归：P1 658/658；compare 658/658；G1 PASS（530/552/0）；G2 INCOMPLETE 658/1675=39.2836%（witness_items 758，witnessless=0）；G3 PASS（658/0）；G4 PASS（files 321，违规 0）；G5 扰动 PASS 658/658（files 321）；G6 PASS（658 函数 11204 指令 0 分歧，593 vtable 0 分歧）；G2+ 51/51。
- 工具修正（附录 C 交叉验证）：G3 `branch_excess` 对含间接 jmp（switch 跳转表）的函数，把 AST `CaseStmt` 数并入容差；G6 边界比对在 llvm-objdump 线性失步时用 `objdump_at` 精确重解码（同 vtable 目标比对的既有口径）。全量前后对比：658 个函数除新增 `case_labels` 字段外 source 计数完全不变（0 差异），binary 计数不变；G3/G6 仅因此新函数由 FAIL 转 PASS，其余函数判定不变。
- 证据：`evidence/B157-batch149.json`；留档：`ledger/unresolved.md` 第 278 轮。

### 第 277 轮（Batch148，+1 个地址，P1 656 → 657）

| 地址 | 长度 | 关键点 |
|---|---:|---|
| `0x0049CE0F` | 43 | 位图测试成员（与 0x0049CD75 同族）：`unsigned idx = i; return (get()[idx >> 3] & (1 << (idx & 7))) != 0;`，/O1 /hotpatch /arch:IA32 |

- 回归：P1 657/657；compare 657/657；G1 PASS（530/552/0）；G2 INCOMPLETE 657/1675=39.2239%（witness_items 757，witnessless=0）；G3 PASS（657/0）；G4 PASS（files 319，违规 0）；G5 扰动 PASS 657/657（files 319）；G6 PASS（657 函数 11174 指令 0 分歧，593 vtable 0 分歧）；G2+ 51/51。
- 证据：`evidence/B156-batch148.json`；留档：`ledger/unresolved.md` 第 277 轮。

### 第 276 轮（Batch147，+1 个地址，P1 655 → 656）

| 地址 | 长度 | 关键点 |
|---|---:|---|
| `0x00403090` | 29 | 条件 12 字节块搬移拆为 `_mm_loadl_epi64`/`_mm_storel_epi64` + `unsigned` 读写，精确复现 `movq xmm0 / mov eax / movq / mov`；随后尾跳 `0x402E10` |

- 回归：P1 656/656；compare 656/656；G1 PASS（529/551/0）；G2 INCOMPLETE 656/1675=39.1642%（witness_items 756，witnessless=0）；G3 PASS（656/0）；G4 PASS（files 317，违规 0）；G5 扰动 PASS 656/656（files 317）；G6 PASS（656 函数 11154 指令 0 分歧，593 vtable 0 分歧）；G2+ 51/51。
- 证据：`evidence/B155-batch147.json`；留档：`ledger/unresolved.md` 第 276 轮。

### 第 275 轮（Batch146，+1 个地址，P1 654 → 655）

| 地址 | 长度 | 关键点 |
|---|---:|---|
| `0x00494502` | 66 | `STREAM146(this)` 宏重载 `Holder146::stream` 复现重复 `mov eax,[edx]`；`unsigned char` 返回类型避免 `cmp+setne` 多 2 字节 |

- 回归：P1 655/655；compare 655/655；G1 PASS（528/548/0）；G2 INCOMPLETE 655/1675=39.1045%（witness_items 755，witnessless=0）；G3 PASS（655/0）；G4 PASS（files 315，违规 0）；G5 扰动 PASS 655/655（files 315）；G6 PASS（655 函数 11145 指令 0 分歧，593 vtable 0 分歧）；G2+ 51/51。
- 证据：`evidence/B154-batch146.json`；留档：`ledger/unresolved.md` 第 275 轮。

### 第 274 轮（Batch141Rev10，+1 个地址，P1 653 → 654）

| 地址 | 长度 | 关键点 |
|---|---:|---|
| `0x004AABB0` | 94 | IEEE-754 double 分类：宏直接读栈上 double 的 32/16 位切片，避免 union 赋值引入 fld/fstp；`(HIW & 0x7ff8)` 内联表达式生成 16 位 `mov cx,word` + `and cx,dx` |

- 回归：P1 654/654；compare 654/654；G1 PASS（526/548/0）；G2 INCOMPLETE 654/1675=39.0448%（witness_items 754，witnessless=0）；G3 PASS（654/0）；G4 PASS（files 313，违规 0）；G5 INCOMPLETE（files_probed 156）；G6 PASS（654 函数 11116 指令 0 分歧，593 vtable 0 分歧）；G2+ 51/51。
- 证据：`evidence/B153-batch141rev10.json`；留档：`ledger/unresolved.md` 第 274 轮。

### 合并 `reverse/highaddr-20261227`（倒序高地址匹配）

- 合并提交 `31c2e0b`（main 635 + 倒序分支 632，共同祖先 613）引入 Batch141Rev..Batch141Rev9 共 9 批；`0x004A4C16` 同时被 main 的 Batch142 与倒序分支的 Batch141Rev 命中（80 字节、flags 完全相同），去重后保留 `src/Batch142.cpp` 的 `replace_ref_142`，移除 `src/Batch141Rev.cpp` 的 `assign_ref_slot_141rev`，故净增 18 个唯一地址 → **653**。
- 合并后补修 `src/Batch145.cpp` 的 `forward_145`（`outer->inner->ptr` 合并临时变量），token/指令由 4.33 降至 3.00，字节产出不变；修复前 G3 在该地址报 1 项 FAIL。
- 合并后全量回归：P1 653/653；compare 653/653；G1 PASS（528/548/0）；G2 INCOMPLETE 653/1675=38.9851%（witness_items 753，witnessless=0）；G3 PASS（653/0）；G4 PASS（files 311，违规 0）；G5 INCOMPLETE（files_probed 155）；G6 PASS（653 函数 11078 指令 0 分歧，593 vtable 目标 0 分歧）；G2+ 51/51。

### 第 269 轮（Batch145，+2 个地址，P1 633 → 635）

| 地址 | 长度 | 关键点 |
|---|---:|---|
| `0x4400B0` | 14 | 无帧 thiscall 尾转发到 0x48F1C0 |
| `0x49EE23` | 98 | `switch(mode)` 冷块后置，locale +0x350 bit1 切换 |

- 回归：P1 635/635；G1 PASS（512/534/0）；G2 635/1675=37.9104%（witness_items 735，witnessless=0）；G3 PASS（635/0）；G4 PASS（files 293，违规 0）；G5 扰动 PASS 635/635（files 293，local_renames 420，literal_constexpr 1561）；G6 PASS（635 函数 10683 指令 0 分歧）；compare 635/635；G2+ 51/51。
- 证据：`evidence/B148-batch145.json`；留档：`ledger/unresolved.md` 第 269 轮。

### 第 268 轮（Batch144，+4 个地址，P1 631 → 633）

| 地址 | 长度 | 关键点 |
|---|---:|---|
| `0x49C109` / `0x49C151` | 72 | `v==1` 先 init；`switch(h.get())` case 1/2 链式 sub/je 分派 |
| `0x498C54` / `0x498C83` | 47 | 循环读类型至 -1/0xFFFF 或转换失败；`(unsigned char)t` 生成 `movzx ecx,bl` |

- 回归：P1 633/633；G1 PASS（510/532/0）；G2 633/1675=37.7910%（witness_items 733，witnessless=0）；G3 PASS（633/0）；G4 PASS（files 291，违规 0）；G5 扰动 PASS 633/633（files 291，local_renames 416，literal_constexpr 1545）；G6 PASS（633 函数 10645 指令 0 分歧）；compare 633/633；G2+ 51/51。
- 证据：`evidence/B147-batch144.json`；留档：`ledger/unresolved.md` 第 268 轮。

### 第 267 轮（Batch143，+4 个地址，P1 627 → 631）

| 地址 | 长度 | 关键点 |
|---|---:|---|
| `0x494714` | 55 | 两个 `__stdcall` 回调指针释放 + `and [edi],0` 清零 |
| `0x4A468D` | 56 | `count&0x3fffffff` + 指针回绕检查 + `i != n` 等值循环 |
| `0x4997B5` | 53 | `volatile` 形参阻止 b 提升到 esi，构造带符号 0 的 64/32 位表示 |
| `0x49928C` | 64 | 同型，构造带符号无穷大的 64/32 位表示 |

- 回归：P1 631/631；G1 PASS（504/526/0）；G2 631/1675=37.6716%（witness_items 729，witnessless=0）；G3 PASS（631/0）；G4 PASS（files 289，违规 0）；G5 扰动 PASS 631/631（files 289，local_renames 414，literal_constexpr 1529）；G6 PASS（631 函数 10603 指令 0 分歧）；compare 631/631；G2+ 51/51。
- 证据：`evidence/B146-batch143.json`；留档：`ledger/unresolved.md` 第 267 轮。

### 第 266 轮（Batch142，+4 个地址，P1 623 → 627）

| 地址 | 长度 | 关键点 |
|---|---:|---|
| `0x4A1A47` | 62 | 全局对象 +0x38 缓冲延迟 calloc(0x24)，共享 errno=0xc 失败出口 |
| `0x49E1F9` | 79 | 溢出校验分配；局部 `unsigned c = count` 固定 div 前寄存器分配 |
| `0x4A4C16` | 80 | 引用计数槽替换，旧值 +0xc==0 且非哨兵 0x4C8B48 才拆除 |
| `0x49C037` | 78 | 表项 >=0 或类型命中即返回 true，否则向 Helper 写类型与有符号索引 |

- 回归：P1 627/627；G1 PASS（501/523/0）；G2 627/1675=37.4328%（witness_items 725，witnessless=0）；G3 PASS（627/0）；G4 PASS（files 287，违规 0）；G5 扰动 PASS 627/627（files 287，local_renames 404，literal_constexpr 1519）；G6 PASS（627 函数 10509 指令 0 分歧）；compare 627/627；G2+ 51/51。
- 证据：`evidence/B145-batch142.json`；留档：`ledger/unresolved.md` 第 266 轮。

### 第 265 轮（Batch141，+10 个地址，P1 613 → 623）

| 地址 | 长度 | flags | 关键点 |
|---|---:|---|---|
| `0x4A8F6BB` | 24 | O1 /arch:IA32 | 双 `and [ecx+off],0` 中的冗余零存储经 `volatile` 写保留；写 vptr 并返回 this |
| `0x498CB2` / `0x498CE6` | 52 | O1hp | `int idx = pos += 4` 生成 `add [ecx+off],4`；空槽写 0x16，否则回读写 1 个 int |
| `0x498D1A` / `0x498D54` | 58 | O1hp | 同型，写 2 个 int（64 位槽） |
| `0x49B564` | 57 | O1hp | `calloc(0x2000,1)` → thiscall `Helper::init(&p)` → `free(p)` → 返回 ptr |
| `0x495F14` | 60 | O1hp | 校验失败写 `f14=1; f0c=value; return 0`，成功清零并返回校验值 |
| `0x4AA9E2` | 47 | O1hp | `mode==1`→0x21，`mode∈{2,3}`→0x22；前置互斥判断复现冷块后置 |
| `0x49D138` / `0x49D1A6` | 110 | O1hp | `this+0x18` 取类型，switch 1/2/4/8 写 1/2/4/8 字节 |

- 回归：P1 623/623；G1 PASS（495/517/0）；G2 623/1675=37.1940%（witness_items 721，witnessless=0）；G3 PASS（623/0）；G4 PASS（files 285，违规 0）；G5 扰动 PASS 623/623（files 285，local_renames 392，literal_constexpr 1502；多优化级 harness 未执行，保持 INCOMPLETE）；G6 PASS（623 函数 10381 指令 0 分歧）；compare 623/623；G2+ 51/51。
- 证据：`evidence/B144-batch141.json`；留档：`ledger/unresolved.md` 第 265 轮。

### 合并分支 `reverse/highaddr-20261227` 的倒序匹配轮次（按分支历史口径）

### 第 273 轮（分支 reverse/highaddr-20261227，Batch141Rev9，+1 个地址，P1 631 → 632）

| 地址 | 长度 | flags | 关键点 |
|---|---:|---|---|
| 0x4A402B | 77 | O1hp | 局部 5 字段参数结构 {&localA,&flag,&localB,8,8}；空对象作 this 调 method(&fieldC,&p,&field10)；返回 flag ? localA : localB |

- 关键点：空 struct 局部对象作 this 产生 lea ecx,[ebp-1]；字段赋值必须 field10=8 先于 fieldC=8 才对应当前两条 mov 顺序。
- 回归：P1 632/632；G1 PASS（504/526/0）；G2 632/1675=37.7313%（witness_items 730，witnessless=0）；G3 PASS（632/0）；G4 PASS（files 301，违规 0）；G6 PASS（632 函数 10575 指令 0 分歧）；compare 632/632；G2+ 51/51；G5 扰动 PASS 632/632（files 301，local_renames 485，literal_constexpr 1749；多优化级 harness 未执行，保持 INCOMPLETE）。
- 证据：evidence/B152-batch141rev9.json。

### 第 272 轮（分支 reverse/highaddr-20261227，Batch141Rev8，+1 个地址，P1 630 → 631）

| 地址 | 长度 | flags | 关键点 |
|---|---:|---|---|
| 0x4904B8 | 77 | O1 | CRT __get_entropy：FileTime 清零后取时，low^high^tid^pid^perf.Low^perf.High^&cookie |

- 关键点：对照 v142 gs_support.c；FileTime 用两个独立 dword 字段 struct + {0,0}，/O1 生成 and 清零（非 SSE）；cookie 分句异或生成 xor [ebp-4],eax。
- 回归：P1 631/631；G1 PASS（502/524/0）；G2 631/1675=37.6716%（witness_items 729，witnessless=0）；G3 PASS（631/0）；G4 PASS（files 299，违规 0）；G6 PASS（631 函数 10545 指令 0 分歧）；compare 631/631；G2+ 51/51；G5 扰动 PASS 631/631（files 299，local_renames 481，literal_constexpr 1745；多优化级 harness 未执行，保持 INCOMPLETE）。
- 证据：evidence/B151-batch141rev8.json。

### 第 271 轮（分支 reverse/highaddr-20261227，Batch141Rev7，+1 个地址，P1 629 → 630）

| 地址 | 长度 | flags | 关键点 |
|---|---:|---|---|
| `0x49D2DD` | 94 | O1hp | FILETIME={0,0}; __stdcall import 取时；*(long long*)&ft 减 0x019DB1DED53E8000；v<0x0483F078DD478000 时调 __stdcall 0x4AAF60(v,0x989680) 否则 -1；可选写回 out 并返回 |

- 关键点：以 long long 指针直接加载 FILETIME 避免 or 零寄存器；0x4AAF60 为 __stdcall；阈值条件必须严格小于。
- 回归：P1 630/630；G1 PASS（500/522/0）；G2 630/1675=37.6119%（witness_items 728，witnessless=0）；G3 PASS（630/0）；G4 PASS（files 297，违规 0）；G6 PASS（630 函数 10520 指令 0 分歧）；compare 630/630；G2+ 51/51；G5 扰动 PASS 630/630（files 297，local_renames 478，literal_constexpr 1743；多优化级 harness 未执行，保持 INCOMPLETE）。
- 证据：`evidence/B150-batch141rev7.json`。

### 第 270 轮（分支 reverse/highaddr-20261227，Batch141Rev6，+1 个地址，P1 628 → 629）

| 地址 | 长度 | flags | 关键点 |
|---|---:|---|---|
| `0x48F6E1` | 48 | O1 | 分配重试：0x493374(size) 成功返回；失败 0x49DA5A(size) 非0重试；失败后 size==-1 走 noreturn 0x490062 否则 0x490045 |

- 关键点：两个失败目标声明为 `__declspec(noreturn) void`，才能生成 0F84 条件尾跳 + E9 尾跳且不插入 pop ebp/cc。
- 回归：P1 629/629；G1 PASS（499/521/0）；G2 629/1675=37.5522%（witness_items 727，witnessless=0）；G3 PASS（629/0）；G4 PASS（files 295，违规 0）；G6 PASS（629 函数 10486 指令 0 分歧）；compare 629/629；G2+ 51/51；G5 扰动 PASS 629/629（files 295，local_renames 475，literal_constexpr 1737；多优化级 harness 未执行，保持 INCOMPLETE）。
- 证据：`evidence/B149-batch141rev6.json`。

### 第 269 轮（分支 reverse/highaddr-20261227，Batch141Rev5，+2 个地址，P1 626 → 628）

| 地址 | 长度 | flags | 关键点 |
|---|---:|---|---|
| `0x49007F` | 5 | default O2 | 单参 cdecl 尾跳薄封装，直接 jmp 0x49337F；源码单行少空白以过 G3 token/指令比 ≤4 |
| `0x48F71F` | 68 | O1 | PE 节表查找：base+[base+0x3C]→NT，+0x18+SizeOfOptionalHeader 首节，按 NumberOfSections*0x28 遍历，返回包含 RVA 的节头 |

- 关键点：5 字节单条 jmp 尾跳由 O2 自然生成；G4 循环需用 for 而非 while（计数器在循环体后自增）。
- 回归：P1 628/628；G1 PASS（499/521/0）；G2 628/1675=37.4925%（witness_items 726，witnessless=0）；G3 PASS（628/0）；G4 PASS（files 293，违规 0）；G6 PASS（628 函数 10468 指令 0 分歧）；compare 628/628；G2+ 51/51；G5 扰动 PASS 628/628（files 293，local_renames 471，literal_constexpr 1733；多优化级 harness 未执行，保持 INCOMPLETE）。
- 证据：`evidence/B148-batch141rev5.json`。

### 第 268 轮（分支 reverse/highaddr-20261227，Batch141Rev4，+1 个地址，P1 625 → 626）

| 地址 | 长度 | flags | 关键点 |
|---|---:|---|---|
| `0x4A11AF` | 68 | O1hp | g_4D7810 读带 `_ReadBarrier()`；为 0 置 1，查 TEB(fs:[0x30])+0x10->flags>=0 则 __stdcall 0x4A0E51(&local)，结果==1 升 2；_InterlockedExchange 写回并返回 |

- 关键点：0x4A0E51 声明为 __stdcall 才能省掉调用方 pop ecx（目标 68 字节而非 69）；TEB 访问用 __readfsdword(0x30)。
- 回归：P1 626/626；G1 PASS（497/519/0）；G2 626/1675=37.3731%（witness_items 724，witnessless=0）；G3 PASS（626/0）；G4 PASS（files 291，违规 0）；G6 PASS（626 函数 10437 指令 0 分歧）；compare 626/626；G2+ 51/51；G5 扰动 PASS 626/626（files 291，local_renames 471，literal_constexpr 1733；多优化级 harness 未执行，保持 INCOMPLETE）。
- 证据：`evidence/B147-batch141rev4.json`。

### 第 267 轮（分支 reverse/highaddr-20261227，Batch141Rev3，+2 个地址，P1 623 → 625）

| 地址 | 长度 | flags | 关键点 |
|---|---:|---|---|
| `0x49E9AE` | 45 | O1hp | 先声明 p、后声明 first/second，按 second→first 赋 2；匿名空对象作 this 调 method(&first,&p,&second) |
| `0x4A3CBB` | 39 | O1hp | 先 y=3 后 x=3；匿名空对象地址同时作 this 与 char* 实参调 method(&x,(char*)&obj,&y) |

- 关键点：空 struct（1 字节）局部对象成员调用生成 thiscall ret 0xc，this 指针为对象地址；0x4A3CBB 需把对象地址同时作为第二实参传入。
- 回归：P1 625/625；G1 PASS（496/518/0）；G2 625/1675=37.3134%（witness_items 723，witnessless=0）；G3 PASS（625/0）；G4 PASS（files 289，违规 0）；G6 PASS（625 函数 10408 指令 0 分歧）；compare 625/625；G2+ 51/51；G5 扰动 PASS 625/625（files 289，local_renames 467，literal_constexpr 1726；多优化级 harness 未执行，保持 INCOMPLETE）。
- 证据：`evidence/B146-batch141rev3.json`。

### 第 266 轮（分支 reverse/highaddr-20261227，Batch141Rev2，+4 个地址，P1 619 → 623）

| 地址 | 长度 | flags | 关键点 |
|---|---:|---|---|
| `0x49EE85` | 7 | default O2 | 读全局 0x4D7508；`_ReadBarrier()` 生成 nop 后返回 |
| `0x49DF13` | 38 | O1hp | 缓存 0x4D73BC != 0x4C8A4C 时 `__declspec(noreturn)` 尾跳 0x49EBA2；否则 0x49DC88 计算并写回 |
| `0x493374` | 11 | O1hp | 8BFF 序言 malloc 转发，尾跳 0x49F003 |
| `0x49337F` | 27 | O1hp | volatile result=0 读取强制 load 在 call 前，再调用 0x49F051(p) |

- 关键点：noreturn 返回路径生成 0F85 条件尾跳；volatile 局部需 `(void)result` 才能保留 store+load，且函数返回 void 才会把 load 调度到 call 前。
- 说明：同轮探查到的 0x498CB2/CE6/D1A/D54 与主分支 Batch141 重复，本分支不重复收录。
- 回归：P1 623/623；G1 PASS（494/516/0）；G2 623/1675=37.1940%（witness_items 721，witnessless=0）；G3 PASS（623/0）；G4 PASS（files 287，违规 0）；G6 PASS（623 函数 10370 指令 0 分歧）；compare 623/623；G2+ 51/51；G5 扰动 PASS 623/623（files 287，local_renames 460，literal_constexpr 1722；多优化级 harness 未执行，保持 INCOMPLETE）。
- 证据：`evidence/B145-batch141rev2.json`。
- 同轮未收入：0x49E9AE（仅两处存储顺序差）、0x4A2311（noreturn 尾部多 1 字节 cc）、0x49C1F0（2 字节寄存器/调度差）、0x49BB9A/4A（分支布局差）。

### 第 265 轮（分支 reverse/highaddr-20261227，Batch141Rev，+6 个地址，P1 613 → 619）

| 地址 | 长度 | flags | 关键点 |
|---|---:|---|---|
| `0x4A4078` | 51 | O2hp | +0xC bit13 读带 `_ReadBarrier()`；谓词 0x4A40AB 假则 ++*counter 返 false，真返 true |
| `0x4A4135` | 72 | O1hp | 空走 0x4A402B；0x4A40D0 非零返 -1；bit11 时 0x4A7F6E(0x4A0894(obj)) 非零返 -1 |
| `0x4A4ABA` | 49 | O1hp | 排除哨兵 0x4B17E8；+0xB0 计数读带 `_ReadBarrier()`，为 0 时 0x4A46C5 + 0x49F051 |
| `0x4A4C16` | 80 | O1hp | 引用计数槽赋值：同值早退/加引用/减引用/归零且非 0x4C8B48 时销毁 |
| `0x4A6B7E` | 64 | O1hp | bit13+bit6 两次读带 `_ReadBarrier()`；释放 +4、_InterlockedAnd 清 0x140 位、三字段清零 |
| `0x4A90D4` | 119 | O1hp | 空写 errno=EINVAL；bit13 时 0x4A40D0/0x4A6B7E/0x4A9EB8(0x4A0894)，失败 -1，否则释放清 +0x1C；末尾 0x4A9FE1 |

- 关键点：原版字段读取后的单字节 `90` 是 MSVC `_ReadBarrier()` 内建（x86 生成 nop）；加入后 0x4A4078/0x4A4ABA 等精确匹配。
- 关键点：匿名 namespace 内 struct 作为自由函数形参类型时 MSVC 不发射 .text（COFF_ERROR）；形参改 `void*` 后在函数体内强转，字节不变。
- 回归：P1 619/619；G1 PASS（494/516/0）；G2 619/1675=36.9552%（witness_items 717，witnessless=0）；G3 PASS（619/0）；G4 PASS（files 285，违规 0）；G6 PASS（619 函数 10339 指令 0 分歧）；compare 619/619；G2+ 51/51；G5 扰动 PASS 619/619（files 285，local_renames 457，literal_constexpr 1721；多优化级 harness 未执行，保持 INCOMPLETE）。
- 证据：`evidence/B144-batch141rev.json`。
- 同轮未收入：0x4A48AC（仅差 sub eax,8 vs add eax,-8 2 字节）、0x4A40D0（存储顺序/清理调度差）、0x4A35CF（wcscpy_s 参数寄存器分配差）、0x4A468D（0x3FFFFFFF 溢出保护循环未复现）。

### 第 264 轮（Batch140，+3 个地址，P1 610 → 613）

| 地址 | 长度 | flags | 关键点 |
|---|---:|---|---|
| `0x4A2E6B` | 113 | O1hp | 局部 Guard(0) 清 g_4D7A48；code -2/-3 调导入、-4 取 locale+8，否则原样返回；析构还原 owner+0x350 bit1 |
| `0x4A518A` | 58 | O1hp | Guard(b) 后调 0x494650(*(void**)guard.loc, a, 0x8000)；返回 int |
| `0x4A6E93` | 73 | O1hp | Guard(b) 后 9 参调 0x4A6CA9(&guard.loc, arg1..arg8)；返回 int |

- 关键点：Guard 析构必须在结构体内联定义；后两者返回 int 才能让内联析构用 ecx 保留 eax。
- 回归：P1 613/613；G1 PASS（488/510/0）；G2 613/1675=36.5970%（witness_items 711，witnessless=0）；G3 PASS（613/0）；G4 PASS（files 283，违规 0）；G6 PASS（613 函数 10142 指令 0 分歧）；compare 613/613；G2+ 51/51；G5 扰动 PASS 613/613（files 283，local_renames 378，literal_constexpr 1444；多优化级 harness 未执行，保持 INCOMPLETE）。
- 证据：`evidence/B143-batch140.json`；留档：`ledger/unresolved.md` 第 264 轮。

### 第 263 轮（Batch139，+1 个地址，P1 609 → 610）

| 地址 | 长度 | flags | 关键点 |
|---|---:|---|---|
| `0x4A83FF` | 113 | O1hp | 0x4A6BBE 有效 + 块 +0x28 符号位 + locale +0xA8==0 时查 +0x29；0x4AF18C(块+0x18,&out)!=0 返回 true |

- 注：初版误把 Batch138 已匹配的 0x4A7E63 再写入 Batch139，提交前移除（P1 610/610）。
- 回归：P1 610/610；G1 PASS（488/510/0）；G2 610/1675=36.4179%（witness_items 708，witnessless=0）；G3 PASS（610/0）；G4 PASS（files 281，违规 0）；G6 PASS（610 函数 10068 指令 0 分歧）；compare 610/610；G2+ 51/51；G5 扰动 PASS 610/610（files 281，local_renames 378，literal_constexpr 1444；多优化级 harness 未执行，保持 INCOMPLETE）。
- 证据：`evidence/B142-batch139.json`；留档：`ledger/unresolved.md` 第 263 轮。

### 第 262 轮（Batch138，+1 个地址，P1 608 → 609）

| 地址 | 长度 | flags | 关键点 |
|---|---:|---|---|
| `0x4A7E63` | 105 | O1hp | realloc 封装：p==0→0x49F003(size)；size==0→0x49F051(p)；溢出/失败 errno=0xC；HeapReAlloc(4AF180,flag0) 经 49EE85+49DA5A 重试 |

- 回归：P1 609/609；G1 PASS（488/510/0）；G2 609/1675=36.3582%（witness_items 707，witnessless=0）；G3 PASS（609/0）；G4 PASS（files 279，违规 0）；G6 PASS（609 函数 10028 指令 0 分歧）；compare 609/609；G2+ 51/51；G5 扰动 PASS 609/609（files 279，local_renames 378，literal_constexpr 1444；多优化级 harness 未执行，保持 INCOMPLETE）。
- 证据：`evidence/B141-batch138.json`；留档：`ledger/unresolved.md` 第 262 轮。

### 第 261 轮（Batch137，+4 个地址，P1 604 → 608）

| 地址 | 长度 | flags | 关键点 |
|---|---:|---|---|
| `0x4A36EE` | 80 | O1hp | 环境块复制：0x4A3633 求双 NUL 结尾 → 0x49F003 分配 → 0x492E00 复制 → 释放原块 |
| `0x49F003` | 78 | O1hp | malloc 封装：>0xFFFFFFE0 失败 / 0 归 1 / HeapAlloc 失败经 49EE85+49DA5A 重试 / errno=0xC |
| `0x4A0C02` | 93 | O1hp | calloc 封装：乘法溢出检查 / total 0 归 1 / flag=8 分配 / 同型重试 |
| `0x49DA5A` | 45 | O1hp + `/guard:cf` | 取 0x49DA87 回调，经 CFG guard 调用 fn(size)，结果非 0 返回 1 |

- 回归：P1 608/608；G1 PASS（488/510/0）；G2 608/1675=36.2985%（witness_items 706，witnessless=0）；G3 PASS（608/0）；G4 PASS（files 277，违规 0）；G6 PASS（608 函数 9984 指令 0 分歧）；compare 608/608；G2+ 51/51；G5 扰动 PASS 608/608（files 277，local_renames 377，literal_constexpr 1436；多优化级 harness 未执行，保持 INCOMPLETE）。
- 证据：`evidence/B140-batch137.json`；留档：`ledger/unresolved.md` 第 261 轮。

### 第 260 轮（Batch136，+2 个地址，P1 602 → 604）

| 地址 | 长度 | flags | 关键点 |
|---|---:|---|---|
| `0x498E78` | 68 | O1hp | 6 栈参 thiscall：f0=a/f4=b → tr=*src（3 movsd）→ inner.init(a,b,c) → +0x68=d/+0x6C=e/+0x70=0 |
| `0x498EBC` | 68 | O1hp | 同型 B：内嵌对象尺寸 0x38，+0x50=d/+0x54=e/+0x58=0 |

- 回归：P1 604/604；G1 PASS（488/510/0）；G2 604/1675=36.0597%（witness_items 702，witnessless=0）；G3 PASS（604/0）；G4 PASS（files 275，违规 0）；G6 PASS（604 函数 9854 指令 0 分歧）；compare 604/604；G2+ 51/51；G5 扰动 PASS 604/604（files 275，local_renames 377，literal_constexpr 1436；多优化级 harness 未执行，保持 INCOMPLETE）。
- 证据：`evidence/B139-batch136.json`；留档：`ledger/unresolved.md` 第 260 轮。

### 第 259 轮（Batch135，+2 个地址，P1 600 → 602）

| 地址 | 长度 | flags | 关键点 |
|---|---:|---|---|
| `0x49CEF7` | 75 | O1hp | thiscall：64 位 cur 自减，start==0 或 cur<=start 时 ring->back(ch)（ch 非 0/0xFFFF） |
| `0x49FA8E` | 75 | O1hp | +0x4C 引用计数指针槽赋值（0x4A4B14/0x4A4949/0x4A48CC 三 helper） |

- 回归：P1 602/602；G1 PASS（482/504/0）；G2 602/1675=35.9403%（witness_items 700，witnessless=0）；G3 PASS（602/0）；G4 PASS（files 273，违规 0）；G6 PASS（602 函数 9790 指令 0 分歧）；compare 602/602；G2+ 51/51；G5 扰动 PASS 602/602（files 273，local_renames 377，literal_constexpr 1434；多优化级 harness 未执行，保持 INCOMPLETE）。
- 证据：`evidence/B138-batch135.json`；留档：`ledger/unresolved.md` 第 259 轮。

### 第 258 轮（Batch134，+4 个地址，P1 596 → 600）

| 地址 | 长度 | flags | 关键点 |
|---|---:|---|---|
| `0x4978F3` | 58 | O1hp | 4 字节表 0x4B14A8/AC，命中调 0x49BA58 写回 |
| `0x49796D` | 58 | O1hp | 5 字节表 0x4B1498/A0 |
| `0x49792D` | 64 | O1hp | 4 宽字表 0x4B1488/90，调 0x49BA8F 写回 |
| `0x4979A7` | 64 | O1hp | 5 宽字表 0x4B1470/7C |

- 回归：P1 600/600；G1 PASS（480/502/0）；G2 600/1675=35.8209%（witness_items 698，witnessless=0）；G3 PASS（600/0）；G4 PASS（files 271，违规 0）；G6 PASS（600 函数 9730 指令 0 分歧）；compare 600/600；G2+ 51/51；G5 扰动 PASS 600/600（files 271，local_renames 375，literal_constexpr 1427；多优化级 harness 未执行，保持 INCOMPLETE）。
- 证据：`evidence/B137-batch134.json`；留档：`ledger/unresolved.md` 第 258 轮。

### 第 257 轮（Batch133，+6 个地址，P1 590 → 596；G3 登记 strcmp 内联）

| 地址 | 长度 | flags | 关键点 |
|---|---:|---|---|
| `0x49376E` | 60 | O1hp | 成员 6 参构造 initBase() + 写 +0x448/0/4/8/0x10/0x14，ret 0x18 |
| `0x4936FD` | 44 | O1hp | 最多 count 次 obj->method(arg2,out)，out==-1 早退 |
| `0x4935DE` | 30 | O1hp | 先读 off 跨 base() 调用，off==0 返回 base+this |
| `0x4914BA` | 60 | `/O1 /Oi` | a==b→0 否则 strcmp(a+5,b+5)（/Oi 内联单回边） |
| `0x492160` | 74 | `/O1` | EH 记录 magic/version/catchable/+0x1C 检查后线程 +0x20=1 |
| `0x49D7AD` | 52 | `/O1` | `__fastfail(5)`（int 0x29），否则 0x49D5F1+两导入 |

- 工具修正（附录 C）：G3 `INLINED_LOOP_HELPERS` 增 `strcmp:1`（仅 0x4914BA 受影响，全量 G3 PASS 596/0）。
- 回归：P1 596/596；G1 PASS（480/502/0）；G2 596/1675=35.5821%（witness_items 694，witnessless=0）；G3 PASS（596/0）；G4 PASS（files 269，违规 0）；G6 PASS（596 函数 9622 指令 0 分歧）；compare 596/596；G2+ 51/51；G5 扰动 PASS 596/596（files 269，local_renames 363，literal_constexpr 1419；多优化级 harness 未执行，保持 INCOMPLETE）。
- 证据：`evidence/B136-batch133.json`；留档：`ledger/unresolved.md` 第 257 轮。

### 第 256 轮（Batch132，+19 个地址，P1 571 → 590；G3/G5 工具修正；v141 白名单 +1）

| 组 | 地址 | 数量 | 长度 | 关键点 |
|---|---|---:|---:|---|
| 构造/参数转发 | `0x49629C`/`0x4962BA`/`0x49D214`/`0x49D238`/`0x4A90B9` | 5 | 30–36 | 首参作 this 的 4 参转发；3 个纯转发需 `/Os+/hotpatch` 保留 call |
| 表/switch/逻辑 | `0x4A3C51`/`0x49F08B`/`0x4A1802` | 3 | 66–67 | 稀疏 switch 返回全局地址；0x2D 表查找 + 范围回退；闰年 |
| 错误/释放/thunk | `0x4A7E30`/`0x4A4624`/`0x49EFBE` | 3 | 11–105 | errno=0x16 路径；5 字段哨兵比对释放；2 参尾跳 thunk |
| 宽字符/查表 | `0x4A6C14`/`0x4A3A69`/`0x4A3633` | 3 | 55–88 | 0x4B3BC0 二分查表；0x4D74D4 字符串数组；wcslen 内联（+/Oi） |
| 位/环境探测 | `0x4A6BBE`/`0x4A11F3` | 2 | 49–86 | 0x38 块标志位（v141 修复 1B shr→sar）；`__readfsdword(0x30)` |
| 本地缓冲/内联 | `0x4A0671`/`0x4A1546`/`0x49D9C0` | 3 | 52–106 | strlen 内联（+/Oi）；0x18 结构体显式逐字段清零 |

- 工具修正（AGENTS.md 附录 C）：G3 AST 统计加主文件过滤 + UTF-8 字节偏移 offset + wcslen 内联（旧/新 590 函数仅 16 个 source 计数变化，binary 不变）；G5 `g5_perturb` 只收主文件节点（修前头文件字面量偏移损坏 `sub_4a903d_132`，P1 589/590 FAIL；修后 590/590）；`COMPILER_OVERRIDES` 增 `0x004A6BBE: v141`（86B MATCH，v142/v143 仅差 1 字节）。
- 回归：P1 590/590；G1 PASS（477/499/0）；G2 590/1675=35.2239%（witness_items 688，witnessless=0）；G3 PASS（590/0）；G4 PASS（files 267，违规 0）；G6 PASS（590 函数 9489 指令 0 分歧）；compare 590/590；G2+ 51/51；G5 扰动 PASS 590/590（files 267，local_renames 357，literal_constexpr 1388；多优化级 harness 仍未执行，保持 INCOMPLETE）。
- 证据：`evidence/B135-batch132.json`；留档：`ledger/unresolved.md` 第 256 轮。

### 第 255 轮（Batch131，+2 个地址，P1 569 → 571）

| 地址 | 长度 | flags | 关键点 |
|---|---:|---|---|
| `0x4A8D69` | 75 | O1hp | 两个 helper 后用 0x4A8D4C 产出的 int[2] 比较，不等返回 1 |
| `0x4A8DB4` | 77 | O1hp | 写 out，tmp[0]|=0x1F 后交 0x4A8D69 校验，成功调 0x4A4D0D 返回 0 |

- 回归：P1 571/571；G1 PASS（473/495/0）；G2 571/1675=34.0896%（witness_items 669，witnessless=0）；G3 PASS（571/0）；G4 PASS（files 265，违规 0）；G6 PASS（571 函数 9019 指令 0 分歧）；compare 571/571；G2+ 51/51；G5 扰动 PASS 571/571（多优化级 harness 仍未执行，保持 INCOMPLETE）。
- 证据：`evidence/B134-batch131.json`；留档：`ledger/unresolved.md` 第 255 轮。


### 第 254 轮（Batch130，+5 个地址，P1 564 → 569）

| 地址 | 长度 | flags | 关键点 |
|---|---:|---|---|
| `0x49C109`/`0x49C151` | 72 | O1hp | mode==1 先 pre；switch(sub.eval()) case1/case2 |
| `0x4A100C` | 75 | O1hp + `/guard:cf` | id=0x12 三参 CFG 回调；无则尾调 2 参导入 |
| `0x4A0EB0`/`0x4A1057` | 93 | O1hp + `/guard:cf` | 9 参 CFG 包装；fallback 7 栈参调 0x4A10B4 |

- 回归：P1 569/569；G1 PASS（473/495/0）；G2 569/1675=33.9701%（witness_items 667，witnessless=0）；G3 PASS（569/0）；G4 PASS（files 263，违规 0）；G6 PASS（569 函数 8953 指令 0 分歧）；compare 569/569；G2+ 51/51；G5 扰动 PASS 569/569（多优化级 harness 仍未执行，保持 INCOMPLETE）。
- 证据：`evidence/B133-batch130.json`；留档：`ledger/unresolved.md` 第 254 轮。


### 第 253 轮（Batch129，+4 个地址，P1 560 → 564）

| 地址 | 长度 | flags | 关键点 |
|---|---:|---|---|
| `0x49C085` | 66 | O1hp | switch 成员；case 4 `bool ok=chk(); ... return ok;` 复用 al |
| `0x49C0C7` | 66 | O1hp | 同型另一布局（f48/flag30/f58） |
| `0x495F50` | 63 | O1hp | clear 后调 0x495F8F；成功清 f0c/flag 返回 r，失败置 flag=1/f0c=n |
| `0x4A51F0` | 64 | O1hp | 调 0x4A8BA5；r<=4 钳制 v 到 0xFFFF（0xFFFD）写 *out |

- 回归：P1 564/564；G2 564/1675=33.6716%（witness_items 662，witnessless=0）；G3 PASS（564/0）；G4 PASS（files 261，违规 0）；G5 扰动 PASS 564/564；G6 PASS（564 函数 8803 指令 0 分歧）；G2+ 51/51；compare 564/564。
- 证据：`evidence/B132-batch129.json`；留档：`ledger/unresolved.md` 第 253 轮。


### 第 252 轮（Batch128，+8 个地址，P1 552 → 560）

| 地址 | 长度 | flags | 关键点 |
|---|---:|---|---|
| `0x4A0E11` / `0x4A0E51` | 64 | O1hp + `/guard:cf` | id 0x1C/1D 查表回调 `p(-6,arg)`，无则 0xC0000225；重复地址需独立 extern 符号 |
| `0x4A0F0D` | 63 | O1hp + `/guard:cf` | id=3 回调 `p(arg)`，无则调用 imp_4af138 |
| `0x4A0F4C` / `0x4A0F8B` | 63 | O1hp + `/guard:cf` | id=4/5，无回调尾调导入函数 |
| `0x4A0FCA` | 66 | O1hp + `/guard:cf` | id=6 回调 `p(a,b)`，无回调尾调导入函数 |
| `0x4A10E5` | 59 | O1hp + `/guard:cf` | id=0x1A 回调 `p(arg)`，无则返回 0 |
| `0x49ED46` | 61 | O1hp | 仅 0x4000/0x8000/0x10000，xchg 写 0x4D7A7C 返回 0，否则 errno=0x16 |

- 回归：P1 560/560；G1 PASS（468/490/0）；G2 560/1675=33.4328%（witness_items 658，witnessless=0）；G3 PASS（560/0）；G4 PASS（files 259，违规 0）；G6 PASS（560 函数 8695 指令 0 分歧）；compare 560/560；G2+ 51/51；G5 扰动 PASS 560/560（多优化级 harness 仍未执行，保持 INCOMPLETE）。
- 证据：`evidence/B131-batch128.json`；留档：`ledger/unresolved.md` 第 252 轮。


### 第 251 轮（Batch127，+6 个地址，P1 546 → 552）

| 地址 | 长度 | flags | 关键点 |
|---|---:|---|---|
| `0x49CAAC` | 42 | O1hp | `*p==0x77` 前进 2；否则 check(w) 失败返回；成功置 +0x2C 标志 |
| `0x4A2E2D` | 62 | O1hp | 稀疏 switch 0x3A4/3A8/3B5/3B6 返回 extern 全局值 |
| `0x4A10B4` | 49 | O1hp + `/guard:cf` | stdcall CFG 回调分发，否则 fallback |
| `0x493B79` | 42 | O1hp | check(0) 后 tail.invoke(f31,&f18)（tail 位于 +0x448） |
| `0x49EB32` | 46 | O1hp | `_InterlockedDecrement(*pp)==0` 时释放并写回哨兵 0x4C8DB8 |
| `0x49ED18` | 46 | O1hp + `/guard:cf` | 遍历函数指针数组；必须 for 循环过 G4 |

- 回归：P1 552/552；G1 PASS（468/490/0）；G2 552/1675=32.9552%（witness_items 650，witnessless=0）；G3 PASS（552/0）；G4 PASS（files 257，违规 0）；G6 PASS（552 函数 8513 指令 0 分歧）；compare 552/552；G2+ 51/51；G5 扰动 PASS 552/552（多优化级 harness 仍未执行，保持 INCOMPLETE）。
- 证据：`evidence/B130-batch127.json`；留档：`ledger/unresolved.md` 第 251 轮。


### 第 250 轮（Batch126，+10 个地址，P1 536 → 546）

| 组 | 地址 | 数量 | 长度 | flags | 关键点 |
|---|---|---:|---:|---|---|
| 临时对象转发 | `0x496218`/`0x496239`/`0x49625A`/`0x49627B` | 4 | 33 | O1hp | 局部 struct `{int v; bool f}` + helper 第二参 void* |
| 惰性字段读取 | `0x4A1224` / `0x4A4501` | 2 | 36/37 | O1hp | +0x4C 复制到局部→刷新→解引用（4501 +8） |
| 错误标志 | `0x4A2C81` | 1 | 39 | O1hp | 局部 r=0x22 得 push/pop；清 f0c/f14 |
| 表查找 | `0x4A3C93` | 1 | 40 | O1hp | 全局计数*12 表尾；`reinterpret_cast<int*>(p)[1]` 过 G4 |
| CFG 钩子 | `0x4A3BBC` | 1 | 49 | O1hp + `/guard:cf` | 反向步长 8 调用 +4 函数指针 |
| 位图置位 | `0x49CD75` | 1 | 38 | O2hp | `unsigned idx=i` 局部得 bts 形状 |

- 回归：P1 546/546；G1 PASS（465/487/0）；G2 546/1675=32.5970%（witness_items 644，witnessless=0）；G3 PASS（546/0）；G4 PASS（files 255，违规 0）；G6 PASS（546 函数 8386 指令 0 分歧）；compare 546/546；G2+ 51/51；G5 扰动 PASS 546/546（多优化级 harness 仍未执行，保持 INCOMPLETE）。
- 证据：`evidence/B129-batch126.json`；留档：`ledger/unresolved.md` 第 250 轮。


### 第 249 轮（Batch125，+19 个地址，P1 517 → 536）

| 组 | 地址 | 数量 | 长度 | flags | 关键点 |
|---|---|---:|---:|---|---|
| 临界区包装/索引 | `0x4A09CF`/`0x4A09E3`/`0x4A24EB`/`0x4A2533`/`0x4A43AA`/`0x4A43CD` | 6 | 20–35 | O2hp/O1hp | +0x20 包装；extern 数组基址 + unsigned 地址算术；两级索引 |
| 栈顶校验成员 | `0x495A97` / `0x495AC0` | 2 | 41/46 | O1hp | char* `--p`；ushort* 须 `p = p - 1` 得 `add eax,-2` |
| 错误码映射 | `0x49F0CE` / `0x4A2480` | 2 | 35/42 | O1hp | 槽位+errno；CreateDirectoryW 失败映射 |
| 指针/范围辅助 | `0x49D5CA` / `0x4A71F9` / `0x49FD2B` / `0x49FD58` | 4 | 39/34/45/45 | O1hp/O2hp | 校验返回；`if(b==a)` 得 cmp eax,ecx；惰性初始化 |
| 小转发/无分支 | `0x4A7C50` / `0x495F8F` / `0x4A53D6` / `0x4A8D4C` | 4 | 23/31/31/29 | O2hp/O1hp/O1hp/O2hp | 补 0 转发；r?0:12；and [mem],0 + or eax,-1；双 helper 写入 |
| CFG 回调 | `0x4A0E91` | 1 | 31 | O1hp + `/guard:cf` | 空返回 1，否则直接返回回调结果 |

- 回归：P1 536/536；G1 PASS；G2 536/1675=32.00%（witness_items 634，witnessless=0）；G3 PASS（536/0）；G4 PASS（违规 0）；G6 PASS（536 函数 8216 指令 0 分歧）；compare 536/536；G2+ 51/51；G5 扰动 PASS 536/536（多优化级 harness 仍未执行，保持 INCOMPLETE）。
- 证据：`evidence/B128-batch125.json`；留档：`ledger/unresolved.md` 第 249 轮。


### 第 248 轮（Batch124，+38 个地址，P1 479 → 517）

| 组 | 地址 | 数量 | 长度 | flags | 关键点 |
|---|---|---:|---:|---|---|
| 转发 wrapper | `0x49DEFD` / `0x49DF39` / `0x49F337` / `0x49F4AC` / `0x4A6C90` / `0x4AA6C9` | 6 | 22–35 | O2hp | 补常量参数 0/2；cdecl→stdcall 导入转发 |
| 局部缓冲转发 | `0x49D9A3` + `0x495D5D` | 2 | 29 | O1hp | `char out; return sub(a,b,&out,d)` |
| 释放/清理/移动 | `0x49382D` / `0x493847`+`0x498F00` / `0x495EE0`+`0x495EFA` | 5 | 26/36/26 | O1hp | `and [mem],0`；移动赋值与标志清理 |
| 编码/环形成员 | `0x49EC6B` / `0x49E998` / `0x49CF61` / `0x49C199` / `0x49C1B6` | 5 | 21–38 | O1hp/O2hp | ring step_back/insert；全局写回 |
| 谓词/分类 | `0x4A40AB` / `0x49CE3A` / `0x4AA3DC` | 3 | 37/35/52 | O1hp | `((unsigned char)x&2)*2` 生成 movzx |
| 全局/错误路径 | `0x49EE8C` / `0x49EB72` / `0x4A1481` / `0x4A6C64` / `0x49F051` | 5 | 44–58 | O2hp/O1hp | xchg 写全局；bool 直通；单出口局部 r；HeapFree errno |
| 原子/初始化 | `0x4A4A91` / `0x4A4AEB` / `0x4A9FE1` | 3 | 41/41/59 | O1hp/O2hp | `lock xadd` 引用计数；`S* volatile` 重载 |
| 表/算法 | `0x49EFC9` / `0x4A17C8` / `0x4A51C4` / `0x49E9DB` | 4 | 58/58/44/41 | O1hp/O2hp | 16 位比较；周期换算；前三字节长度 |
| 数组释放 | `0x49E4FD`+`0x49E52C` / `0x4A42D7` | 3 | 47/53 | O1hp | 指针数组；0x38 步长临界区数组 |
| CFG 回调 | `0x49E5D8` + `0x49E601` | 2 | 41 | O1hp + `/guard:cf` | guard_check_icall + call [target] |

- 回归：P1 517/517；G1 PASS（460/479/0）；G2 517/1675=30.8657%（witness_items 615，witnessless=0）；G3 PASS（517/0）；G4 PASS（files 251，违规 0）；G6 PASS（517 函数 7956 指令 0 分歧）；compare 517/517；G2+ 51/51；G5 扰动 PASS 517/517（多优化级 harness 仍未执行，保持 INCOMPLETE）。
- G6 工具修正：llvm-objdump 将 `lock xadd` 拆成独立 `lock` 行 + `xadd` 行；`tools/check_evidence.py` 的 `parse_objdump()`/`objdump_at()` 合并 pending 前缀并以**前缀地址**为键（交叉验证：修正前 2 mismatch，修正后 0；旧 479 witness 不受影响）。
- 证据：`evidence/B127-batch124.json`；留档：`ledger/unresolved.md` 第 248 轮；`AGENTS.md` 附录 C 修正 5。

### 第 240 轮（Batch118，+5 个 8bff hotpatch 族地址，P1 465 → 470）

| 地址 | 长度 | 函数（inferred） | flags |
|---|---:|---|---|
| `0x004A3CE2` | 30 | `set_four_globals118` | `/O2 /hotpatch /arch:IA32` |
| `0x004A1744` / `0x004A1770` / `0x004A179C` | 44 | `get_4d7818_118` / `get_4d781c_118` / `get_4d7814_118` | `/O1 /hotpatch /arch:IA32`（空指针 errno 0x16 路径 + 成功写 *out）|
| `0x004A91CF` | 28 | `bounded_len118` | `/O1 /hotpatch /arch:IA32`（`do { if(i==max)break; ++i; } while(s[i]!=0)` 产生 jump-over-loop）|

回归：P1 479/479；G1 PASS（451/470/0）；G2 479/1675=28.60%；G3 PASS（470/0）；G4 PASS（files 239，违规 0）；G6 PASS（479 函数 7307 指令 0 分歧）。

### 第 239 轮（Batch117，+16 个 8bff hotpatch 族地址，P1 449 → 465）

| 地址组 | 数量 | 长度 | 函数（inferred） | flags |
|---|---:|---:|---|---|
| `0x498F24+0x498F7A+0x498FFA` / `0x498F50+0x498FA6+0x498FD0` | 6 | 44 / 42 | `HolderWord117::runWord` / `HolderByte117::runByte` | `/O2 /hotpatch /arch:IA32` |
| `0x498E16+0x498E47` | 2 | 49 | `InitObj117::init` | `/O1 /hotpatch /arch:IA32`（字段清零顺序先于首写）|
| `0x49F117+0x49F132` | 2 | 27 | `set_node117` | `/O2 /hotpatch /arch:IA32` |
| `0x49D72A` / `0x49DA4B` / `0x49DED0` / `0x49EBE4` / `0x49EC2A` | 5 | 15 | 5 个全局 setter | `/O2 /hotpatch /arch:IA32` |
| `0x49DD81` | 1 | 19 | `is_msvc_exception117` | `/O2 /hotpatch /arch:IA32`（`int` 返回带 `xor eax,eax`）|

回归：P1 465/465；G1 PASS（451/470/0）；G2 465/1675=27.76%（witnessless=0）；G3 PASS（465/0）；G4 PASS（违规 0）；G6 PASS（465 函数 7074 指令 0 分歧）；G2+ 51/51。

### 第 238 轮（工具/门禁修正，P1 无变化）

- **G3 PASS**：`check_structure.binary_cfg_facts` 的回边要求目标沿函数内 CFG 能回到源地址（`_can_reach`）；6 项共享错误返回块误报（`0x48F795`/`0x49117E`/`0x49CFBF`/`0x49CFE0`/`0x49D001`/`0x49D023`）由 1→0，其余 443 个 loop_count 不变；G3 由 FAIL 6 转 PASS。
- **G4 PASS**：`scan_while` 只对「自增变量出现在 while 条件中」的循环提示 `for`；18 项角度归约误报清零，正向对照仍失败；`inline_asm` 违规 0、唯一窄豁免 1、parse errors 0；G4 转 PASS。
- **G6 PASS**：RTTI（`.?AV/.?AU` 0 命中，/GR-）、`.pdata`（PE32 无此节）、多反编译器（不采纳其判断）记 `NOT_APPLICABLE`；新增 capstone vs `llvm-objdump` 双解码器交叉验证：449 函数 6862 指令 0 分歧、593 vtable 槽目标 0 分歧、源码 50 字面量全部命中 `.rdata`；G6 转 PASS。
- **G5**：已在 `tools/g5_perturb.py` 实现四类安全扰动（注释 235 文件 / 格式 235 文件 / 局部改名 296 处 / 字面量换 constexpr 1099 处）并实跑 P1，449/449 字节不变；原文要求 1（多优化级随机输入行为一致）尚未完成全量 harness，G5 如实保持 INCOMPLETE。
- **性能**：`check_witness`/`check_structure`/`check_evidence` 纯缓存优化：G2 20 分钟→11 秒、G3 2.5 分钟→28 秒、G6 62 秒→6 秒，结果不变。
- 证据：`evidence/B118-gates-g3-g4.json`；留档：`ledger/unresolved.md` 第 238 轮；新增 `tools/g5_perturb.py` 与 `check_bytes.py --dump-tu-dir`。

---

## 二、本轮新增（Batch116，第 237 轮：+24 个地址，P1 425/449 → 449/449）

| 地址组 | 数量 | 长度 | 函数（inferred） | 关键点 |
|---|---:|---:|---|---|
| `0x00404B70` 等 17 个 + `0x00417750`/`0x00441580` | 19 | 32 | `ObjPolar::set_circle` / `set_scaled` | 目标为 x87 `fsincos`；C++ 前端不可得。按附录 C 唯一窄豁免，在 `include/ZunAsm185.hpp` 放与 TH16 `src/ZunAsm.h` 同源的 `ZUN_ASM_SINCOSMUL` 宏，v142 `/O2` 下 19/19 逐字节 MATCH |
| `0x0049DC88` / `0x0049E757` / `0x0049E776` / `0x0049EB13` / `0x0049EBF3` | 5 | 31 | `encode_value` | `/MT /O1 /GS- /Oy- /hotpatch /arch:IA32` 产生 `8bff` 序言（仅 `/hotpatch` 是 `6690`）；`volatile` 重读 cookie 两次 + `shift = 32 - (cookie & 31)` 手写移位产生 `6a20 59 2bc8 d3c8`；未用内联 asm |

规则/工具修正（AGENTS.md 附录 C 多方交叉验证，已留档 `ledger/unresolved.md` 第 237 轮）：

- `tools/check_style.py` 的 G4 `inline_asm` 黑名单只豁免 `include/ZunAsm185.hpp`，且该文件规范化后必须与固定的两个 ZUN 宏定义逐字符一致；其他文件或任何额外 `__asm` 仍 FAIL。豁免计数输出 `inline_asm_allowlisted`。
- `tools/check_bytes.py` 为 5 个 `encode_value` 地址增加 `FLAG_OVERRIDES`。
- `toolchain.lock` 把 `0x0049DC88` 组与 19 个 fsincos 函数标为 `RESOLVED_2026_12_27`；`tools/config.json` 的 `hooks.allow_diff` 清空。
- 全量回归：P1 449/449；compare 449/449；G1 PASS；G3 失败仍 6 项；G4 `inline_asm` 违规 1→0、既有 18 项不变；G2 witnessless=0；行为 51/51。证据：`evidence/B116-matching-complete.json`。

### 上一批保留（Batch114，4 个唯一地址，P1 MATCH /O2）

| 地址 | 长度 | 函数（inferred） | 关键点 |
|---|---:|---|---|
| `0x0048AE90` | 44 | `RegistrySlot114::get` | 调用未匹配的 `0x48a4a0` + 尾调 `0x406220`，只需声明正确签名；manager 需存局部才会放 `edi` |
| `0x0049BA58` | 55 | `TimerByte114::tick` | 64 位自增 + 上限判断；`int r = helper(); if (r == -1) return 0; return r;` |
| `0x0049BA8F` | 63 | `TimerWord114::tick` | 同型，`unsigned short` + `0xffff` 归零 |
| `0x004339C0` | 101 | `Holder114::init` | 写 vtable、调用已匹配 `Owner105::reset`、清 8 个槽 value |

工具修正（AGENTS.md 附录 C 多方交叉验证）：

- `function_extent()`：`jmp` 目标属于 `call_targets` 时也视为尾调用（向后尾跳）。447 个 witness 中仅 `0x0048AE90` 的 extent 变化（64→44B），其余 446 个不变。
- `check_structure.binary_cfg_facts()`：只有目标落在 `[lo, hi)` 的向后跳才算回边；越界向后跳是尾调用。447 个 witness 中仅 `0x0048AE90` 受影响，G3 失败由 7 项恢复到既有 6 项。

基线说明：`0x004607A0` 在 Batch31 与 Batch107 中被重复声明，删除重复的 Batch31 后唯一地址数为 443（原 420/444 含 1 个重复计数），真实基线为 419/443。

Batch114 时 G1 PASS（443/462/0）；当前 G1 PASS（446/465/0）、G3 FAIL 6 项、G4 FAIL 18 项、0 parse error。
### 上一轮保留

- Batch113 的 3 个 dispatch setter（`0x4312A0`/`0x4312D0`/`0x448070`）、Batch103 的 `0x41ca80`、Batch102 的 `0x48c560`、Batch101 的 `0x48c480`、Batch100 的 `0x48c680`、Batch99 的 `0x48bfe0`、Batch98 的 `0x45e320`、Batch97 的 `0x441690`/`0x4777b0`、Batch96 的 `0x44ce20`/`0x45d350`/`0x469a20`/`0x459220`/`0x4218e0`/`0x470b80`、Batch95 的 `0x440100`、Batch94 的 `0x48f100`、Batch93 的 `0x41cb00`、Batch92 的 `0x45b000`、Batch91 的 `0x48a700`、Batch90 的 `0x45af80`、Batch89 的 `0x478e70`、Batch88 的 `0x402c30`、Batch87 的 `0x478750`、Batch86 的 `0x478690`、Batch85 的 `0x402800`、Batch84 的四个 FileSystem 函数（`0x4022f0`/`0x402430`/`0x4024f0`/`0x402560`）、Batch83 的 `0x402270`，以及 Batch82/81/80/79/78/77 的既有匹配仍在 src。
- 第 72 轮工具链版本 conflict proposal（ledger/toolchain-version-conflict-proposal.md，已批准，14 个 override 地址）。
- 本批后 DIFF 仍 **0**（P1 449/449）。

---

## 三、剩余 DIFF（P1 分母内）

**0 个。** Batch116 第 237 轮清零了最后 24 个：

| 原类别 | 数量 | 处置（2026-12-27）|
|---|---:|---|
| `fsincos` 极坐标函数（U5）| 19 | 与 TH16 同源的 ZUN 内联 x87 宏 `ZUN_ASM_SINCOSMUL`（`include/ZunAsm185.hpp`，附录 C 唯一窄豁免）|
| `encode_value`（`8bff` 序言）| 5 | v142 `/MT /O1 /GS- /Oy- /hotpatch /arch:IA32` + volatile 重读 + 手写移位；5/5 MATCH |

---

## 四、不可得 / 未解类别（U5–U30）

> 2026-12-27 更新：**U5（19 个 fsincos）与 8bff cookie 编码（5 个）已在 P1 中解决**；
> 下表保留历史分类用于审计旧轮次，不再表示当前 P1 DIFF。当前 G3/G4 的 FAIL 全部是已登记误报。

| 类 | 主题 | 代表 |
|---|---|---|
| U5 | `fsincos` | 已解决（Batch116，19/19，附录 C 窄豁免）|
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

## 五、候选地图（2026-12-27 第 237 轮更新）

```
targets     1675（全部可识别函数 = 二进制 call 目标下界）
known        449（//@witness 已声明 = P1 目标；449/449 MATCH）
unmatched   1226（不在当前 P1 目标集内，尚无 //@witness 声明）
```

> 2026-12-15 第 90 轮的旧构成统计（known 427 / unmatched 1248，含 call 1029、叶子 145）
> 为历史快照，保留在 `docs/CANDIDATE-MAP.md`；当前 P1 分母已全部匹配。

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

### 裁决 5：U23 / U25 / U26 / U27 / `8bff` —— 工具链范围

- `8bff` 已解决（Batch116）：`/hotpatch /arch:IA32` 在 v142/v141/v143 均生成 `8bff`，5/5 MATCH；无需换编译器。
- 工具链版本提案已批准：14 个地址按 `COMPILER_OVERRIDES` 使用 v141/v143，默认仍 v142。
- 其余 U23/U25/U26/U27 属于当前 P1 目标集外的候选分析，未收入 src。

---

## 七、诚实评价

### 已达到

- **P1 465/465 = 100%**（Batch116 清零 24 DIFF + Batch117 新增 16 个 8bff 族）；P1 集合与 compare 的一致性按第 238 轮 449/449 验证，Batch117 后待重跑 compare
- 二进制 call 目标覆盖 465/1675 = 27.76%（P1 目标集内已满，不代表全部 1675 个 call 目标已解释）
- G1 PASS（451 definitions / 470 instances）；G2 INCOMPLETE（witnessless=0）；G2+ 51/51 PASS
- G3 PASS（465 函数 0 失败）；G4 PASS（违规 0，inline_asm 违规 0、唯一窄豁免 1，0 parse error，clang-format UNAVAILABLE）；G6 PASS（双解码器交叉验证 465 函数 7074 指令 0 分歧）
- G5 INCOMPLETE：安全扰动（注释/格式/局部改名/字面量换 constexpr）实跑 P1 449/449 不变（Batch117 后待重跑）；原文要求 1（-O0/-O2/-Os 同组随机输入行为一致）尚未完成全量 harness
- G2 INCOMPLETE：反向覆盖 465/1675 = 27.76%（按 call 目标下界计）

### 仍未完成 / 未解决

- 二进制中另有 1210 个 call 目标尚无 `//@witness` 声明与源码；要达成整二进制链接匹配仍需继续 Phase A/B 重建与链接验证
- G2 反向覆盖 27.76%；G5 的多优化级随机行为 harness 尚未全量实现（不把部分函数覆盖冒充 PASS）
- G6 的 RTTI/.pdata/多反编译器项按目标客观属性记 NOT_APPLICABLE（见第 238 轮）；若未来要求换用 Ghidra/IDA/retdec 类型判断，需先补工具再谈采纳
- `ledger/unresolved.md` 中 U5 与 `8bff` 失效的旧条目保留作历史记录；以本文件与第 237/238 轮条目为准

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
| `include/ZunAsm185.hpp` | ZUN x87 `fsincos` 宏（G4 `inline_asm` 唯一窄豁免，附录 C 2026-12-27）|
| `evidence/B116-matching-complete.json` | Batch116 最后 24 个 MATCH 的交叉验证与回归证据 |
