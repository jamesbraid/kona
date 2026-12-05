#!/usr/bin/env python3
"""Compare the 20-byte private visual records of konavis.so's three tables.

Reads konVisualInfo_imp8, _imp8c and _imp9 from usr/lib/X11/dyDDX/konavis.so (IRIX 6.5.30m)
and prints, for each depth class, the flag word (+8 of the private record) of every main-plane
8-bit and 24-bit visual, plus a row-by-row diff of the whole record between the tables.

usage: visual_flag_words.py [--root root] [--diff]
"""
import argparse
import struct
import sys

SYMS = {'imp8': 0x42e228, 'imp8c': 0x444ed0, 'imp9': 0x450728}
DEPTHS = ['Small', 'Medium', 'Large', 'XLarge']


class Image:
    def __init__(self, path):
        self.d = open(path, 'rb').read()
        # LOAD segments of the shared object: file offset == vaddr - 0x400000 for the first
        # and vaddr - 0x400000 + 0x18000 - 0x18000 for the second (0x418000 at 0x18000).
        self.segs = [(0x400000, 0, 0x153b8), (0x418000, 0x18000, 0x38938)]

    def off(self, va):
        for base, fo, sz in self.segs:
            if base <= va < base + sz:
                return fo + va - base
        raise ValueError(hex(va))

    def u32(self, va):
        return struct.unpack('>I', self.d[self.off(va):self.off(va) + 4])[0]

    def u16(self, va):
        return struct.unpack('>H', self.d[self.off(va):self.off(va) + 2])[0]


def table(img, va):
    ents = []
    for k in range(4):
        e = va + 40 * k
        ents.append(dict(count=img.u32(e), vis=img.u32(e + 4), priv=img.u32(e + 8),
                         ndep=img.u32(e + 16), dep=img.u32(e + 20)))
    return ents


def rows(img, ent):
    out = []
    for i in range(ent['count']):
        v = ent['vis'] + 36 * i
        rec = dict(cls=img.u16(v + 4), bits=img.u16(v + 6), cmap=img.u16(v + 8),
                   planes=img.u16(v + 10), masks=(img.u32(v + 12), img.u32(v + 16), img.u32(v + 20)))
        p = ent['priv'] + 20 * i
        rec['priv'] = tuple(img.u32(p + 4 * j) for j in range(5))
        out.append(rec)
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--root', default='root')
    ap.add_argument('--diff', action='store_true')
    a = ap.parse_args()
    img = Image(a.root + '/usr/lib/X11/dyDDX/konavis.so')
    tabs = {n: table(img, va) for n, va in SYMS.items()}
    for n, t in tabs.items():
        print(n, [(DEPTHS[k], e['count'], hex(e['vis']), hex(e['priv'])) for k, e in enumerate(t)])
    flags = {}
    for n, t in tabs.items():
        for k in range(3):
            for r in rows(img, t[k]):
                flags.setdefault((n, k), []).append(r)
    for n in SYMS:
        for k in range(3):
            if (n, k) not in flags:
                continue
            seen = {}
            for r in flags[(n, k)]:
                key = (r['planes'], r['cls'], r['priv'][2])
                seen[key] = seen.get(key, 0) + 1
            print(n, DEPTHS[k], 'distinct (planes, class, flag word):')
            for (pl, cl, fw), c in sorted(seen.items()):
                print('   planes %2d class %d flag %08x  rows %d' % (pl, cl, fw, c))
    if a.diff:
        F20 = 0x100000
        stats = {}
        for n in SYMS:
            for k in range(4):
                for r in rows(img, tabs[n][k]):
                    st = stats.setdefault(n, [0, 0, set()])
                    st[0] += 1
                    st[1] += bool(r['priv'][2] & F20)
                    st[2].add((r['planes'], r['cls'], r['priv'][2] & ~F20))
        for n, (tot, with20, shapes) in stats.items():
            print(n, 'rows', tot, 'with flag bit 20 set', with20)
        base = stats['imp8c'][2] | stats['imp8'][2]
        print('imp9 (planes, class, flag without bit 20) shapes absent from imp8 and imp8c:',
              sorted((pl, cl, '%08x' % f) for pl, cl, f in stats['imp9'][2] - base))


if __name__ == '__main__':
    sys.exit(main())
