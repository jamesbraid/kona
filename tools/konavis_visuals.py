#!/usr/bin/env -S uv run --script
# /// script
# requires-python = ">=3.9"
# dependencies = ["pyelftools"]
# ///
"""Decode the visual tables of konavis.so into one TSV row per visual.

Reads konVisualInfo_imp8, _imp8c and _imp9 from usr/lib/X11/dyDDX/konavis.so (IRIX 6.5.30m). Each
symbol is four 40-byte entries, one per pixel-depth class (Small, Medium, Large, Extra-Large). An
entry names a table of 36-byte X visual records, a table of 20-byte private records, nine depth
records of {depth, count} and a capability table: per visual, 16-byte {name, atom slot, value,
flag} items closed by an item with no name. Capability names come from the dynamic relocations.

Row order is the file's. Every table is checked: the depth records add up to the visual count, the
capability lists number one per visual and add up to the entry's byte size, and each visual's plane
count matches the depth record that lists it.

usage: konavis_visuals.py [--root root] [--set imp9] [--out DIR]
       with --out, writes DIR/konavis-<set>.tsv for the chosen sets (all three by default)
"""
import argparse
import struct
import sys

from elftools.elf.elffile import ELFFile

SYMS = {'imp8': 'konVisualInfo_imp8', 'imp8c': 'konVisualInfo_imp8c', 'imp9': 'konVisualInfo_imp9'}
DEPTHS = ['Small', 'Medium', 'Large', 'XLarge']
CLASSES = {0: 'StaticGray', 1: 'GrayScale', 2: 'StaticColor', 3: 'PseudoColor', 4: 'TrueColor',
           5: 'DirectColor'}
HEADER = ['set', 'depth_class', 'row', 'class', 'planes', 'bits_per_rgb', 'cmap_entries',
          'red_mask', 'green_mask', 'blue_mask', 'priv_kind', 'priv_flags', 'caps']


class Konavis:
    def __init__(self, path):
        self.data = open(path, 'rb').read()
        elf = ELFFile(open(path, 'rb'))
        self.segs = [(s['p_vaddr'], s['p_offset'], s['p_filesz'])
                     for s in elf.iter_segments() if s['p_type'] == 'PT_LOAD']
        dynsym = elf.get_section_by_name('.dynsym')
        self.names = {}
        for r in elf.get_section_by_name('.rel.dyn').iter_relocations():
            if r['r_info_sym']:
                self.names[r['r_offset']] = dynsym.get_symbol(r['r_info_sym']).name
        self.syms = {s.name: s['st_value'] for s in dynsym.iter_symbols()
                     if s.name.startswith('konVisualInfo_')}

    def off(self, va):
        for base, fo, size in self.segs:
            if base <= va < base + size:
                return fo + va - base
        raise ValueError(hex(va))

    def u32(self, va):
        return struct.unpack('>I', self.data[self.off(va):self.off(va) + 4])[0]

    def u16(self, va):
        return struct.unpack('>H', self.data[self.off(va):self.off(va) + 2])[0]

    def u8(self, va):
        return self.data[self.off(va)]

    def cap_name(self, va):
        n = self.names.get(va)
        if n is None:
            return None
        n = n[4:] if n.startswith('nmbx') else n
        return n[:-6] if n.endswith('String') else n


def entry_rows(k, setname, depth, va):
    count, vis, priv, _, ndep, dep, capsize, caps = (k.u32(va + 4 * i) for i in range(8))
    rows = []
    lists = 0
    pos = caps
    for i in range(count):
        items = []
        while True:
            name = k.cap_name(pos)
            val = k.u32(pos + 8)
            pos += 16
            if name is None:
                break
            items.append('%s=%d' % (name, val))
        lists += 1
        v = vis + 36 * i
        p = priv + 20 * i
        rows.append([setname, DEPTHS[depth], i, CLASSES.get(k.u16(v + 4), str(k.u16(v + 4))),
                     k.u16(v + 10), k.u16(v + 6), k.u16(v + 8),
                     '0x%x' % k.u32(v + 12), '0x%x' % k.u32(v + 16), '0x%x' % k.u32(v + 20),
                     '0x%x' % k.u32(p), '0x%08x' % k.u32(p + 8), ';'.join(items)])
    assert pos - caps == capsize, (setname, depth, pos - caps, capsize)
    assert lists == count
    # depth records: byte depth, pad, halfword visual count, then a pointer (relocated)
    per_depth = {}
    for j in range(ndep):
        d = dep + 8 * j
        per_depth[k.u8(d)] = k.u16(d + 2)
    assert sum(per_depth.values()) == count, (setname, depth, per_depth, count)
    seen = {}
    for r in rows:
        seen[r[4]] = seen.get(r[4], 0) + 1
    for planes, n in seen.items():
        assert per_depth.get(planes) == n, (setname, depth, planes, n, per_depth)
    return rows, per_depth


def decode(k, setname):
    base = k.syms[SYMS[setname]]
    out = []
    depth_counts = {}
    for d in range(4):
        va = base + 40 * d
        if k.u32(va) == 0:
            depth_counts[DEPTHS[d]] = {}
            continue
        rows, per_depth = entry_rows(k, setname, d, va)
        out += rows
        depth_counts[DEPTHS[d]] = per_depth
    return out, depth_counts


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--root', default='root')
    ap.add_argument('--set', action='append', choices=sorted(SYMS))
    ap.add_argument('--out')
    a = ap.parse_args()
    k = Konavis(a.root + '/usr/lib/X11/dyDDX/konavis.so')
    for s in a.set or sorted(SYMS):
        rows, counts = decode(k, s)
        if a.out:
            with open('%s/konavis-%s.tsv' % (a.out, s), 'w') as f:
                f.write('\t'.join(HEADER) + '\n')
                for r in rows:
                    f.write('\t'.join(str(c) for c in r) + '\n')
        print(s, len(rows), 'rows', {d: sum(c.values()) for d, c in counts.items()})
        for d, c in counts.items():
            print('  ', d, dict(sorted(c.items())))
    return 0


if __name__ == '__main__':
    sys.exit(main())
