# 工具链/工作流冲突提案 3：Cirno Labs decomp 工作流适配（2026-12-26）

> 状态：已实现（默认关闭，未放宽任何既有门槛）。
> 人类请求：「根据 Cirno Labs 的工作流修订优化 AGENTS.md」；依据附录 C 授权记录如下。

## 改了什么

- AGENTS.md 新增 **附录 D**，只补充流程与工具接口，不改 §0–§13 任何门槛。
- 新增 `tools/compare.py`（Cirno Labs `compare.py` 角色）：COFF 符号表函数边界、
  重定位解析、匿名数据比对、反汇编 diff。
- 新增 `tools/render_progress.py` → `docs/progress.svg`（按地址/按大小 treemap）。
- 新增 `tools/gate.py`、`tools/hooks/commit-msg`、`tools/hooks/pre-commit`、
  `tools/readme_paths.py`、`justfile`；`.gitignore` 放行 `tools/hooks/` 与 `justfile`。
- `tools/config.json` 新增 `hooks` 段（compare/readme/progress/commit_style 默认全 false，
  `allow_diff` = 24 个已知不可得地址）。

## 为什么

Cirno Labs 的 `decomp-tools`（README / common.just / gate.py / hooks / compare.py /
`render_progress.py`）与 `th07` 提供了「一套共用工具 + 每游戏一份配置 + 全程无头 +
提交钩子保证所提交即所匹配」的可迁移流程。本仓库已在 Windows 原生 MSVC 上完成
等价的 P1 逐字节比对（420/444），因此按 AGENTS.md 附录 D 只移植流程与工具接口，
不切换工具链、不放宽 §0–§13 任何门槛，也不改变既有 `match:` 提交格式。

## 支持证据（实跑，2026-12-26）

- 基线 P1：`python tools/check_bytes.py` → 420/444 MATCH，24 DIFF（与 docs/STATUS.md 一致）。
- 新增 `python tools/compare.py --json build/_compare_round1.json` → 420/444 OK，
  与 P1 的 MATCH 集合逐地址相同（`p1-not-compare = 0`，`compare-not-p1 = 0`）。
- `python tools/check_types.py` → PASS（436 definitions / 453 instances，0 conflicts）。
- `python tools/check_bootstrap.py` → PASS（六门脚本齐备）。
- `python tools/render_progress.py --p1-json build/_compare_round1.json` →
  `docs/progress.svg`（444 functions，420 matched）。
- `python tools/readme_paths.py` → 0，`python tools/gate.py pre-commit` → 0。
- `tools/hooks/commit-msg` 对 `tools: add compare` 正确拒绝（type 前缀），对
  `Add full symbol-aware compare` 正确放行。

## 未采纳项与理由

- Wine + MSVC 7.0 + DirectX 8 SDK：本作 2022 年 PE32，实测 v142/v141/v143 已匹配 420 函数；换工具链会破坏匹配。
- hook DLL / thunk / replay：本作无 Replay，行为等价由 G2+ unicorn 承担。
- `/GL` + `/LTCG` 整 exe：见 ledger/ltcg-full-build-conflict-proposal.md，待人类裁决。
- permute / farm / Ghidra seeding：需新增独立工具且先经 conflict proposal。
