# th185-matching 的配方入口（Cirno Labs common.just 的本仓库适配）。
# 与 Cirno Labs 不同：编译在 Windows 原生 MSVC 上跑，不需要 Wine / Xvfb。

# 列出全部配方
[default]
default:
    @just --list

# P1 逐字节硬门（check_bytes.py）
p1:
    python tools/check_bytes.py

# 全量符号感知比对；compare 0xADDR 显示反汇编 diff
[positional-arguments]
compare *args:
    python tools/compare.py "$@"

# 渲染 docs/progress.svg（按地址/按大小 treemap）
progress:
    python tools/compare.py --json build/_compare_just.json
    python tools/render_progress.py --p1-json build/_compare_just.json

# 启用提交钩子：git config core.hooksPath tools/hooks
hooks:
    git config core.hooksPath tools/hooks

# 提交钩子入口（pre-commit 调用）
gate:
    python tools/gate.py pre-commit

# README 路径存在性校验
readme:
    python tools/readme_paths.py

# G1-G6 六门（G2/G5/G6 当前 INCOMPLETE，见 docs/STATUS.md）
gates:
    python tools/check_types.py
    python tools/check_witness.py
    python tools/check_structure.py
    python tools/check_style.py
    python tools/check_stability.py
    python tools/check_evidence.py

# G2+ 行为等价（unicorn 执行原版机器码）
behavior:
    python tools/check_behavior.py
