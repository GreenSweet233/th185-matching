# 工具链/门槛冲突提案 3：`finit` RNG 浮点包装是否允许原版式内联 x87 `__asm`

> 状态：**待人类裁决，未写入 `src/`，未改动 `tools/` 或 `toolchain.lock`**。
> 依据 AGENTS.md §6 G4（黑名单 `inline_asm`）、§7、§8 第 5 条。

## 发现（第 200 轮）

`Rng` 的三个浮点包装函数可以用与 TH16 `src/Rng.cpp` 相同的源码形态在 v142 `/MT /O2 /GS- /Oy-` 下**逐字节 MATCH**，
但唯一能生成目标前导 `9b dbe3`（`wait; fninit`）的写法是 MSVC 内联汇编 `__asm { finit }`，
而 G4 黑名单 `inline_asm` 明确将其判为 FAIL。

| 地址 | 目标长度 | 重建源 | v142 结果 | 关键字节 |
|---|---:|---|---|---|
| `0x00402890` | 56 | `Rng::randf_0_to_1` | **MATCH 56/56** | `9bdbe3 ... f30f5905 68c64b00`（`* (float)0xffffffff`）|
| `0x004028d0` | 64 | `Rng::randf_neg_1_to_1` | **MATCH 64/64** | `9bdbe3 ... f30f5905 6cc64b00; f30f5c05 74c74b00` |
| `0x00402910` | 64 | `Rng::randf_neg_pi_to_pi` | **MATCH 64/64** | `9bdbe3 ... f30f5e05 00ca4b00; f30f5c05 1cc84b00` |

三者都是 `Rng` thiscall 成员：先 `__asm { finit }`，再调用已匹配的 `Rng::rand_u32`（`0x00402800`，Batch85），
再走 MSVC 的 `unsigned -> float` 转换（`movd/cvtdq2pd/shr eax,31/addsd [eax*8+0x4bcb20]/cvtpd2ps`），最后按各自公式计算。
探针脚本：`build/try351c.py`（重建），`build/try351a.py`、`build/try351b.py`（先期试验）。

### 重建源码（仅记录于本提案，未写入 `src/`）

```cpp
struct Rng {
    unsigned short seed;
    unsigned int generation_count;
    unsigned int rand_u32();
    float randf_0_to_1();
    float randf_neg_1_to_1();
    float randf_neg_pi_to_pi();
};

float Rng::randf_0_to_1() {
    __asm { finit }
    return (float)rand_u32() / (float)0xffffffff;
}
float Rng::randf_neg_1_to_1() {
    __asm { finit }
    return (float)rand_u32() / (float)0x7fffffff - 1.0f;
}
float Rng::randf_neg_pi_to_pi() {
    __asm { finit }
    return (float)rand_u32() / ((float)0xffffffff / 6.28318530717958647692f) - 3.14159265358979323846f;
}
```

## 为什么必须裁决

- AGENTS §6 G4 黑名单：`inline_asm` 出现即 FAIL（`tools/check_style.py` 的 `BLACKLIST` 正则 `\b(__asm|asm)\b\s*(volatile\s*)?[({]`，实测命中 `__asm {`）。
- G4 的 clang `-fsyntax-only` 解析层对 `__asm { finit }` 实际返回 ok（不属 parse_error）；真正阻断的是 `scan_blacklist` 的 `inline_asm` 规则（实测命中：`[('inline_asm', '... __asm { finit } ...')]`，见 `build/check_finit_g4.py`）。
- 纯 C 写法不可得：已试 `_fpreset()`（64B，含两次 call）、`_clearfp()`（64B，含 call）、`_controlfp(...)`（77B，含 call），
  都在开头插入函数调用，无法生成目标的裸 `9b dbe3`（`wait; fninit`）；MSVC 头文件中也没有 `finit/fninit` intrinsic。
- 独立旁证：同工作区 TH16 匹配仓库的 `src/Rng.cpp` 对同三个函数使用 `ZUN_ASM_FINIT()`，
  其 `src/ZunAsm.h` 明确定义为 `#define ZUN_ASM_FINIT() __asm { __asm finit }`，并说明『`finit` at the start of a few functions ... these stay asm』。
  这是原版 ZUN 代码确实写过内联 x87 指令的独立证据；TH185 目标字节与之吻合。

## 同型扩展（尚未重建）

扫描全 1675 个函数，含连续字节 `9b dbe3` 的共 5 个，除上述 3 个外还有：
`0x00430d90`（1063B）与 `0x004446a0`（438B）。二者较大，未做完整重建；若裁决允许 `finit` 内联 asm，可一并作为后续候选。

## 请求裁决

1. 是否批准在 `src/` 中使用原版式 `__asm { finit }`（仅 `finit` 单条 x87 指令）来重建这三个 RNG 包装？
2. 若批准，请明确配套门槛口径（G4 `inline_asm` 白名单条目、G1/G4 clang 解析如何处理 MSVC `__asm`）；工具门槛由人类确认，不由 Agent 自改。
3. 若拒绝，则这三个函数保持 unmatched，继续登记为 U32。

## 当前状态（不改动任何门槛或计数）

- 未写入 `src/` / `include/`；未改 `tools/`、`toolchain.lock`。
- P1 仍为 **395 / 419**；上述 3 个新 P1 候选只在探针层面存在，不计入已匹配。
