#!/usr/bin/env python3
r"""Cirno Labs 式 README 路径校验：README.md 提到的仓库路径必须存在。

参考 Cirno Labs/decomp-tools readme_paths.py。只检查被跟踪的顶层目录内的路径；
gitignored 位置（build/、orig/th185.exe 等）跳过。
"""
import os
import re
import subprocess
import sys

TOKEN = re.compile(r'`([^`\s]+)`|\]\(([^)\s]+)\)')
LAYOUT = re.compile(r'^## 仓库结构\s*\n```\n(.*?)\n```', re.M | re.S)
ENTRY = re.compile(r'(?<![\w./-])((?:[\w.-]+/)+[\w.-]*)')


def git(root, *args):
    return subprocess.run(['git', '-C', root, *args], capture_output=True, text=True).stdout


def candidates(text):
    found = []
    for n, line in enumerate(text.split('\n'), 1):
        for m in TOKEN.finditer(line):
            found.append((n, m.group(1) or m.group(2)))
    layout = LAYOUT.search(text)
    if layout:
        first = text[:layout.start(1)].count('\n') + 1
        for n, line in enumerate(layout.group(1).split('\n'), first):
            found += [(n, m.group(1)) for m in ENTRY.finditer(line)]
    out = []
    for n, path in found:
        path = path.split('#')[0].rstrip('.,:;')
        if ('/' not in path or '://' in path or path.startswith(('/', '~', '$', '-'))
                or any(c in path for c in '<>*{}\\|?=')):
            continue
        out.append((n, path))
    return out


def missing(root, readme):
    tracked = set(git(root, 'ls-files').split('\n')) - {''}
    tops = {p.split('/')[0] for p in tracked}
    out = []
    for n, path in dict.fromkeys(candidates(open(readme, encoding='utf-8').read())):
        rel = os.path.normpath(path)
        if rel.startswith('..') or rel.split(os.sep)[0] not in tops:
            continue
        if subprocess.run(['git', '-C', root, 'check-ignore', '-q', rel],
                          stderr=subprocess.DEVNULL).returncode == 0:
            continue
        if not os.path.exists(os.path.join(root, rel)):
            out.append((n, path))
    return out


def main():
    root = git('.', 'rev-parse', '--show-toplevel').strip() or '.'
    readme = sys.argv[1] if len(sys.argv) > 1 else os.path.join(root, 'README.md')
    if not os.path.exists(readme):
        return
    bad = missing(root, readme)
    for n, path in bad:
        print('%s:%d: names %s, which doesn\'t exist' % (os.path.relpath(readme), n, path))
    if bad:
        sys.exit(1)


if __name__ == '__main__':
    main()
