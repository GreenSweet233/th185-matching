# 工具链冲突提案：按函数选择编译器版本（v141 / v143）

> 状态：**已批准并实施（2026-12-17 人类授权，AGENTS.md 附录 C 多方交叉验证修正条款）。** `tools/check_bytes.py` 已加 `COMPILER_OVERRIDES`（默认仍 v142）；P1 403/427 → **417/441**。
> 依据 AGENTS.md §2（禁止为凑匹配改编译器/flags；认为必须改 → 停下写 conflict proposal）。

## 提案

保持默认编译器为当前 `D:\MSVC142\14.29.30133`（v142，`cl.exe 19.29.30159`），
**仅对少数已由实测证明只能在其他版本复现的目标函数**，允许 `tools/check_bytes.py` 按地址选择编译器：

- v141：`D:\Windows\GreenSweet\Game\Tasks\thvip\th16\prefix\vs\VC\Tools\MSVC\14.10.25017\bin\Hostx86\x86\cl.exe`
- v143：`C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Tools\MSVC\14.44.35207\bin\Hostx86\x86\cl.exe`

即新增一个与现有 `FLAG_OVERRIDES` 平行的 `COMPILER_OVERRIDES`（默认值仍是 v142）。
**不修改全局编译器、不改变 18 个数量级以上的默认匹配行为**。

## 支持证据

### 1. v141 精确匹配、v142 差 1 字节

`0x0049CD9B` / `0x0049CDBB`（各 32B）：

```cpp
if (kind == 2) flag = 0;
if (kind == 3 || kind == 4 || kind == 8) flag = 1;
```

| 编译器版本 | flags | 结果 |
|---|---|---|
| v141（14.10.25017）| `/MT /O2 /GS- /Oy-` | **32B MATCH** |
| v141 | `/MT /O1 /GS- /Oy-` | **32B MATCH** |
| v142（14.29.30133）| `/MT /O2/O1/Ox/arch:IA32` | 33B（多一个早退 `c3`） |
| v142 | `/Os` | 59B |
| v142 | switch 源 | 55B（跳转表） |

目标首部（`0x49CD9B`）：`8b4120 83f802 7504 c6412400 83f803 740a 83f804 7405 83f808 7504 c6412401 c3`。

`0x0048C780`（133B，`CWaveFile::open_bgm`）：

- 按目标重建 `Outer93::open_bgm`：读取 `wave = this->wave`；检查 is_reading_from_memory；file 无效时 `Open(filename, track, this)`；设置 `looped=0`、`track`，调用 `debug_log_48c910`、`ResetFile(0,offset)`、复制 `ck_size` 到 `dwSize`；
- v141 `/MT /O2 /GS- /Oy-`：**133B MATCH**（`push edi` 在首个早退检查之后，shrink-wrap 与目标一致）；
- v142/v143 同源：123B（`push edi` 被提前到函数入口，两处早退都需 pop edi）。

### 2. v143 精确匹配、v142 少 2 字节

`0x00404CE0`（43B，双向链表 unlink）：

```cpp
if (next) next->prev = prev;
if (prev) prev->next = next;
next = 0; prev = 0;
```

- v143 `/MT /O2 /GS- /Oy-`：**43B MATCH**（目标使用 esi 保存 next/prev，含 `push esi/pop esi`）；
- v142：41B（使用 edx、无 push/pop）；
- v142 的 `/O1`、`/arch`、局部变量、调用约定、`volatile` 字段等写法均未复现 43B。

`0x0045DE30`（65B，interval/advance 除法方法）：

```cpp
if (field74 <= 0) return 0;
field74 -= delta;
if (field74 < 0) field74 = field7c;
return (field74 + delta) / field7c != field74 / field7c;
```

- v143 `/MT /O2 /GS- /Oy-`：**65B MATCH**；
- v142 同源：69B（把 `field7c` 提到 `ecx`，并多出分支）；
- v141 同源：71B；
- v142 尝试 `/O1`、局部变量、直接字段/局部 cur、`volatile field7c` 等写法，仍为 68–71B，无法得到目标的 65B。

`0x0045DE80`（62B，计数器推进/钳位方法）：

```cpp
if (cur >= limit) zeroed = 0;
++counter;
++cur;
if (cur > limit) { cur = limit; zeroed = 0; }
```

- v143 `/MT /O2 /GS- /Oy-`：**62B MATCH**（含 `push/pop esi`，`limit` 放 `esi`）；
- v142：60B（`limit` 放 `edx`，无 `push/pop esi`）；
- v141：60B；
- v142 尝试 `unsigned`、局部 `cur/limit`、直接字段等写法仍为 60–62B，但寄存器角色不对。

`0x00470FD0`（74B，`skip_line(char* p, int* remaining)`）：

```cpp
char* __fastcall skip_line(char* p, int* remaining) {
    for (; *p != '\n' && *p != '\r'; ) {
        if (*remaining == 0) break;
        p++;
        (*remaining)--;
    }
    if (*remaining == 0) return p;
    for (; *p == '\n' || *p == '\r'; ) {
        if (*remaining == 0) return p;
        p++;
        (*remaining)--;
    }
    return p;
}
```

- v143 `/MT /O2 /GS- /Oy-`：**74B MATCH**（for-loop 写法可与 G4 兼容）；
- v142 同源：75B（寄存器 `ebx/esi` 分配不同）；
- v141 同源：57B；
- 目标逻辑与 TH16 `MainMenu.cpp` 的 `skip_line` 一致（`0x455330`）；TH185 版本只有 `\n` / `\r` 两种行尾。

`0x00402790`（103B，`Rng::rand_u16`）：

```cpp
unsigned short Rng::rand_u16() {
    if (g_CriticalSections85.enabled) {
        EnterCriticalSection(&g_CriticalSections85.cs[10]);
        g_CriticalSections85.depth[10]++;
    }
    generation_count++;
    unsigned short a = (seed ^ 0x9630) - 0x6553;
    seed = (((a & 0xc000) >> 14) + (unsigned int)a * 4) & 0xffff;
    if (g_CriticalSections85.enabled) {
        LeaveCriticalSection(&g_CriticalSections85.cs[10]);
        g_CriticalSections85.depth[10]--;
    }
    return seed;
}
```

- v143 `/MT /O2 /GS- /Oy-`：**103B MATCH**；
- v141 同样 **103B MATCH**；
- v142 同源：101B（末尾返回路径被寄存器化，缺少两条 `mov ax` 尾路径）。

`0x00401610`（164B，`UpdateFuncRegistry::unregister`）：

- 来源 TH16 `UpdateFunc.cpp` 的 `unregister`，两层链表搜索 + unlink + heap flag delete；用 for/break 结构替代 goto 后，v143 `/MT /O2 /GS- /Oy-` **164B MATCH**；
- v142 同源：162B（this 在 esi、无双 push esi 尾路径）；v141 同源：169B。
- 该函数仍在 `ledger/unresolved.md` 保留，未写入 `src/`，等待工具链裁决。

`0x00468AF0`（111B，`ReplayManager::free_chunks`）：

- 来源 TH16 `ReplayManager.cpp` 的 `free_chunks`；逐节点清理 chunk 并调用 sized delete；v143 `/MT /O2 /GS- /Oy-` **111B MATCH**（unlink 临时指针用 edi，带 push/pop edi）；
- v142 同源：109B（临时指针用 edx，无 edi）；v141 同源：109B。
- 未写入 `src/`，等待工具链裁决。

`0x00473810`（126B，`AnmManager::release_textures`）：

- 按 TH16 `AnmTextures.cpp` 重建：遍历 `g_AnmManager->loaded_anms`（0x3a 项），对每个 AnmLoaded 的 `entry_count`（+0x110）和 `d3d`（+0x124）项检查 `flags & 1`，对非空 texture 虚调用 `Release`（vtable +8）并置空；
- v141 与 v143 `/MT /O2 /GS- /Oy-` 均 **126B MATCH**（内层循环使用 eax 访问 d3d、ecx 访问 texture）；
- v142 同源：130B（内层循环把 d3d 放 edx、texture 放 edx/ecx，多出保留 anm 的 mov）。
- 未写入 `src/`，等待工具链裁决。

`0x0048F230`（135B，`EclRunContext::get_float_arg_ptr`）：

- 按 TH16 `get_float_arg_ptr` 重建（float arg + local_ptr / get_float_global_ptr）；
- v143 `/MT /O2 /GS- /Oy-`：**135B MATCH**（目标把 `ins` 指针直接构造成 `edi=bytecode+0x10+offset`）；
- v142 同源：135B 但指针顺序为 `lea edi,[edx+0x10]; ... add edi,bytecode`，字节序不同；v141 同源：139B。
- 未写入 `src/`，等待工具链裁决。

`0x00401150` / `0x00401200`（各 171B，`UpdateFuncRegistry::register_on_tick` / `register_on_draw`）：

- 按 TH16 `UpdateFunc.cpp` 重建（on_registration 回调、临界区、按 priority 遍历链表并插入）；
- v143 `/MT /O2 /GS- /Oy-`：两者均 **171B MATCH**（`f` 在 `edi`、`priority` 在 `esi`）；
- v142 同源：171B，但 `f`/`priority` 寄存器角色互换（esi=f、edi=priority）；v141 同源：172B。
- 未写入 `src/`，等待工具链裁决。

### 3. v143 不能作为全局编译器

用 v143 对当前 367 个 witness 全量重跑：**325 / 367 MATCH（42 DIFF）**；
当前 v142 基线为 **343 / 367 MATCH（24 DIFF）**。v143 在现有 witness 上**没有新增 GAIN**，并丢失：

`0x402A00 0x409F40 0x41C7B0 0x4243E0 0x428CF0 0x4299A0 0x431240 0x431570 0x433B70 0x490463 0x490E91 0x4915E5 0x493C07 0x493FAD 0x49443F 0x49F0F1 0x49F104 0x49FD11`

因此**不能**把全局 compiler 换成 v143；只建议按函数白名单扩展。

## 若获批的最小变更

1. `toolchain.lock` 记录 v141、v143 的路径/版本/hash（只读证据）；
2. `tools/check_bytes.py` 增加 `COMPILER_OVERRIDES`（地址 → 编译器路径/包含目录）；默认仍是 v142；
3. 只为已实测匹配的地址添加 override：
   - v141：`0x0049CD9B`、`0x0049CDBB`、`0x0048C780`
   - v143：`0x00404CE0`、`0x0045DE30`、`0x0045DE80`、`0x00470FD0`、`0x00402790`、`0x00401610`、`0x00468AF0`、`0x00473810`、`0x0048F230`、`0x00401150`、`0x00401200`
4. 以当前基线 403/427 计，获批后 P1 变为 **417/441**（十四个地址新增 witness），其余已有 witness 的编译器路径不变。

## 不实施的理由 / 当前风险

- 当前工具链锁定 v142；未经人类批准，不得改 `tools/check_bytes.py` / `toolchain.lock`。
- 该提案只增加 14 个已实测可匹配的函数；潜在收益有限，但能证明原版二进制混有不同 MSVC 版本产物。
- 在获批前，`0x49CD9B`、`0x49CDBB`、`0x48C780`、`0x404CE0`、`0x45DE30`、`0x45DE80`、`0x470FD0`、`0x402790`、`0x401610`、`0x468AF0`、`0x473810`、`0x48F230`、`0x401150`、`0x401200` 保持 unmatched，不写入 `src/`。

### 4. TH16 仓库的独立证据：`/GL` + `/LTCG` 会改变寄存器约定

同工作区的 `D:\Windows\GreenSweet\Game\Tasks\thvip\th16` 是已完成的 TH16 匹配反编译；其 README 明确记录：

- 编译器：**MSVC 19.10.25017（v141）**；
- 链接：**full `/LTCG`**、`/OPT:NOICF`；
- `docs/findings.md` 记录了 LTCG 的跨函数/自定义寄存器约定、帧重排、保留未用栈槽等现象。

这与 TH185 当前的残差高度一致：例如 `0x45E0A0` 目标在 `call` 之后继续使用 `edx`，
`0x48A7D0`/`0x48A810`/`0x417BB0` 目标在 `call` 后继续使用 `eax`；单函数 `extern` 编译（无 `/GL`、无链接期 LTCG）无法让编译器知道被调函数不破坏这些 volatile 寄存器。
`0x48A7D0`/`0x48A810`/`0x417B70` 能通过声明一个返回 `Node*` 的假接口绕过，但 `0x45E0A0`/`0x417BB0` 仍无法用单函数源复现。

因此更完整的工具链候选不只是按函数换 compiler，而是让 `check_bytes.py` 能对 **同一 TU / 链接期** 使用 `/GL` 并最终 `/LTCG` 链接后再提取字节；这需要工具链/门槛变更，当前未实施。TH16 的 `scripts/build.py` / `scripts/compare.py` / `docs/findings.md` 可作为实现参考。

### 5. 2026-12-27 扩展白名单：`0x004A6BBE`（v141，1 字节代码生成差异）

- 源码（`src/Batch132.cpp` `get_block_flag_132`）：`idx == -2` 与越界走 errno=9；否则 `hi = idx >> 6`、`lo = idx & 0x3f`，返回块 `+0x28` 字节的 `0x40` 位；`g_4d7730` 声明为 `unsigned int` 以产生 `js + jae` 范围检查。
- v141 `/MT /O1 /GS- /Oy- /hotpatch /arch:IA32`：**86B MATCH**。
- v142 同源同 flags：86B，仅偏移 44 一处不同（`shr eax,6`，目标为 `sar eax,6`）；v143 同源 86B 同样在偏移 44 处 DIFF；/O2/Ox/Os 长度均不等。
- 回归：加入 `COMPILER_OVERRIDES["0x004A6BBE"]="v141"` 后全量 P1 590/590，其他地址编译器不变；留档 `ledger/unresolved.md` 第 256 轮 + `evidence/B135-batch132.json`。
