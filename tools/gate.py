#!/usr/bin/env python3
r"""Cirno Labs 式提交门槛：按 tools/config.json 的 hooks 开关执行。

配置（tools/config.json 的 "hooks" 段）：
  compare       : true 时跑 tools/compare.py，要求全部已编译函数匹配；
                  24 个已知不可得地址列在 allow_diff（相当于 decomp-tools 的
                  hooks.allow_diff）；DECOMP_ALLOW_DIFF=0xADDR,... 可临时豁免。
  readme        : true 时跑 tools/readme_paths.py。
  progress      : true 时跑 tools/render_progress.py 并 git add docs/progress.svg。
  commit_style  : true 时启用 tools/hooks/commit-msg（50/72，无 type 前缀/trailer）。

与 AGENTS.md §10 的 match: 提交格式一致：默认 compare/readme/progress/commit_style
均为 false，不阻塞既有流程；人类显式打开后生效。绝不改任何既有门槛脚本。
"""
import json
import os
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
CONFIG = os.path.join(ROOT, 'tools', 'config.json')
DEFAULTS = {'compare': False, 'readme': False, 'progress': False, 'commit_style': False,
            'allow_diff': []}


def git(*args):
    return subprocess.run(['git', *args], cwd=ROOT, capture_output=True, text=True)


def hooks_config():
    cfg = json.load(open(CONFIG, encoding='utf-8')).get('hooks', {})
    out = dict(DEFAULTS)
    out.update(cfg)
    return out


def pre_commit():
    cfg = hooks_config()
    if cfg['compare']:
        if git('diff', '--quiet', '--', 'src', 'config').returncode:
            print('pre-commit: src/ or config/ has unstaged changes; stage them or stash them')
            return 1
        out = subprocess.run([sys.executable, os.path.join(ROOT, 'tools', 'compare.py'),
                              '--json', os.path.join(ROOT, 'build', '_compare_hook.json')],
                             cwd=ROOT, capture_output=True, text=True)
        print(out.stdout[-2000:])
        if out.returncode:
            data = json.load(open(os.path.join(ROOT, 'build', '_compare_hook.json'), encoding='utf-8'))
            allowed = set(cfg['allow_diff']) | set(
                os.environ.get('DECOMP_ALLOW_DIFF', '').replace(',', ' ').split())
            bad = [r['addr'] for r in data['results'] if r['status'] != 'OK' and r['addr'] not in allowed]
            if bad:
                print('pre-commit: these functions differ from the original:')
                for a in bad:
                    print('  ' + a)
                return 1
    if cfg['readme']:
        r = subprocess.run([sys.executable, os.path.join(ROOT, 'tools', 'readme_paths.py')], cwd=ROOT)
        if r.returncode:
            print('pre-commit: README.md names missing paths')
            return 1
    if cfg['progress']:
        r = subprocess.run([sys.executable, os.path.join(ROOT, 'tools', 'render_progress.py'),
                            '--p1-json', os.path.join(ROOT, 'build', '_compare_hook.json')], cwd=ROOT)
        if r.returncode:
            print('pre-commit: progress failed')
            return 1
        git('add', 'docs/progress.svg')
    return 0


def main():
    if sys.argv[1:] == ['pre-commit']:
        return pre_commit()
    print(__doc__)
    return 0


if __name__ == '__main__':
    sys.exit(main())
