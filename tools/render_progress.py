#!/usr/bin/env python3
r"""Cirno Labs 式进度图渲染：docs/progress.svg（按地址/按大小 treemap）。

状态由 420/444 的 P1 比对结果 + check_witness.function_extent 给出：
- named          : 已匹配且函数名不含地址占位
- decompiled     : 已匹配但仍是占位名（Func43be50 / xxx_401150）
- nonmatching    : 有源码但未匹配（24 DIFF）
- todo           : 其余可识别函数（1675 call targets 的下界）

参考 Cirno Labs/decomp-tools/render_progress.py；不依赖其任何代码。
"""
import argparse
import html
import json
import os
import re
import sys
from decimal import Decimal

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import pe_common
import check_witness as CW

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
W, H = Decimal(1200), Decimal(900)
MARGIN = Decimal(20)
COLORS = {'named': '#2e7d32', 'decompiled': '#7cb342', 'nonmatching': '#ef6c00', 'todo': '#e0e0e0'}
LABELS = {'named': 'Matching, named', 'decompiled': 'Matching, unnamed',
          'nonmatching': 'Not matching yet', 'todo': 'Not decompiled yet'}
PLACEHOLDER = re.compile(r'[A-Za-z]+[0-9a-fA-F]{6}\b')


def squarify(items, box):
    """简化 squarify：按大小降序横/纵交替切分。"""
    total = sum(i[1] for i in items) or 1
    x1, y1, x2, y2 = box
    bw, bh = x2 - x1, y2 - y1
    out = []
    remaining = list(items)
    horiz = bw >= bh
    while remaining:
        row = []
        area = 0
        # 每次取面积接近当前短边的一条带
        for it in remaining:
            if row and abs((area + it[1]) / (bw if horiz else bh) - (bw if horiz else bh) / (bh if horiz else bw)) > abs(area / (bw if horiz else bh) - (bw if horiz else bh) / (bh if horiz else bw)):
                break
            row.append(it)
            area += it[1]
        band = (Decimal(area) / Decimal(total)) * (bh if horiz else bw)
        pos = x1 if horiz else y1
        for it in row:
            span = (Decimal(it[1]) / Decimal(area)) * (bw if horiz else bh)
            if horiz:
                out.append((it, (pos, y1, pos + span, y1 + band)))
                pos += span
            else:
                out.append((it, (x1, pos, x1 + band, pos + span)))
                pos += span
        if horiz:
            y1 += band
        else:
            x1 += band
        remaining = remaining[len(row):]
        horiz = (x2 - x1) >= (y2 - y1)
    return out


def main():
    ap = argparse.ArgumentParser(description='render docs/progress.svg')
    ap.add_argument('--p1-json', default=None, help='compare.py --json output')
    ap.add_argument('--output', default=os.path.join(ROOT, 'docs', 'progress.svg'))
    args = ap.parse_args()
    exe = pe_common.find_exe(ROOT)
    if not exe:
        print('[FAIL] 找不到原版 th185.exe')
        return 2
    pe, sections = pe_common.load_pe(exe)
    image_base = pe.OPTIONAL_HEADER.ImageBase
    insns = pe_common.scan_text(sections, image_base, pe_common.make_disassembler())
    witnesses = CW.parse_witnesses(os.path.join(ROOT, 'src'))
    func_rows = []
    for addr, items in sorted(witnesses.items(), key=lambda kv: int(kv[0], 16)):
        it = next((x for x in items if x['kind'] == 'func'), None)
        if it is None or addr.startswith('<file:'):
            continue
        lo, hi = CW.function_extent(addr, insns)
        if lo is None:
            continue
        func_rows.append((int(addr, 16), max(hi - lo, 1), os.path.basename(it['file']).replace('.cpp', '')))
    status = {}
    if args.p1_json and os.path.isfile(args.p1_json):
        d = json.load(open(args.p1_json, encoding='utf-8'))
        for r in d['results']:
            status[r['addr'].upper()] = 'named' if r['status'] == 'OK' else 'nonmatching'
    else:
        # fallback: parse check_bytes.py output
        p1 = os.path.join(ROOT, 'build', '_p1_baseline.txt')
        if os.path.isfile(p1):
            txt = open(p1, encoding='utf-8', errors='replace').read()
            for m in re.finditer(r'^  (0x[0-9A-Fa-f]{8})\s+(MATCH|DIFF)', txt, re.M):
                status[m.group(1).upper()] = 'named' if m.group(2) == 'MATCH' else 'nonmatching'
    items = []
    for va, size, name in func_rows:
        addr = '0x%08X' % va
        st = status.get(addr.upper(), 'nonmatching')
        if st == 'named' and PLACEHOLDER.search(name):
            st = 'decompiled'
        items.append((addr, size, name, st))
    items.sort(key=lambda x: x[1], reverse=True)
    counts = {k: sum(1 for i in items if i[3] == k) for k in COLORS}
    total = len(items) or 1
    # 头部统计 + 两幅 treemap（按地址顺序 / 按大小）
    parts = ['<svg xmlns="http://www.w3.org/2000/svg" viewBox="0 0 1200 900" width="1200" height="900">',
             '<style>text{font-family:sans-serif;font-size:13px}rect{stroke:#fff;stroke-width:0.5}</style>',
             '<rect width="1200" height="900" fill="#fafafa"/>',
             '<text x="20" y="30" font-size="20" font-weight="bold">th185.exe — matching progress</text>',
             '<text x="20" y="55">%d/%d witness functions verified (%.1f%%); 1675 binary call targets total</text>' % (
                 counts['named'] + counts['decompiled'], total, 100.0 * (counts['named'] + counts['decompiled']) / total),
             '<text x="20" y="75">By address</text>',
             '<text x="620" y="75">By size</text>']
    # 按地址顺序条带
    by_addr = sorted(items, key=lambda x: x[0])
    total_bytes = sum(i[1] for i in by_addr) or 1
    x = MARGIN
    for addr, size, name, st in by_addr:
        w = Decimal(size) / Decimal(total_bytes) * Decimal(1160)
        parts.append('<rect x="%s" y="85" width="%s" height="40" class="%s" fill="%s"><title>%s %s (%d bytes)</title></rect>' % (
                     x, w, st, COLORS[st], html.escape(addr), html.escape(name), size))
        x += w
    # 两幅 squarify
    for label, box, data in [('By address', (MARGIN, Decimal(150), Decimal(590), Decimal(750)), by_addr),
                             ('By size', (Decimal(610), Decimal(150), Decimal(1180), Decimal(750)), items)]:
        for (addr, size, name, st), (x1, y1, x2, y2) in squarify(data, box):
            parts.append('<rect x="%s" y="%s" width="%s" height="%s" fill="%s"><title>%s %s (%d bytes)</title></rect>' % (
                         round(x1, 2), round(y1, 2), round(x2 - x1, 2), round(y2 - y1, 2),
                         COLORS[st], html.escape(addr), html.escape(name), size))
    lx = MARGIN
    for k, label in LABELS.items():
        parts.append('<rect x="%s" y="840" width="14" height="14" fill="%s"/>' % (lx, COLORS[k]))
        parts.append('<text x="%s" y="852">%s: %d</text>' % (lx + 20, label, counts[k]))
        lx += 285
    parts.append('</svg>')
    with open(args.output, 'w', encoding='utf-8') as fh:
        fh.write('\n'.join(parts) + '\n')
    print('[OK] progress: %s (%d functions, %d matched)' % (
          args.output, total, counts['named'] + counts['decompiled']))
    return 0


if __name__ == '__main__':
    sys.exit(main())
