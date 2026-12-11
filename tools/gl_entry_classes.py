#!/usr/bin/env python3
"""Classify every public GL entry point of the N32 libGLcore by what its immediate-mode sender does.

For each sender in software/opengl/gl-command-map.tsv the script walks the code the sender can
reach inside libGLcore (branches, fall-through and direct calls, three calls deep) and records:

  begin_test  the code loads the in-Begin flag at absolute address 0x1018; the host side
              refuses the call (error 0x502, or a zero result) between glBegin and glEnd.
              A sender with no such load leaves the decision to the pipe, which tracks the
              begin and end state itself
  begin_set   the code stores that flag
  tokens      stores to the command port (absolute 0x4000) in the sender itself
  reach_tok   stores to the command port anywhere in the reachable code
  read        the code reaches the pipe read-back routines (__glkon_get_special or
              __glkona_wait_rdata): the call waits for data the pipe returns
  seterror    the code calls __glSetError

in_begin is tests-begin-flag, no-test, or no-test-seen-indirect-call (an indirect call was not
followed, so a test behind it would be missed). effect is sends-tokens, pipe-read or host-only.

The flag address and the port are read from the sender code, not assumed: 0x1018 is where
__glkonim_GetError, __glim_GetString and the shared glGet prologue test for the value 1, and
__glkonim_Begin stores 1 there.

usage: gl_entry_classes.py [--binary FILE] [--map FILE] [--objdump PROG] [--out FILE]
Run it inside the toolchain container (retools/tools/re-run python3 tools/gl_entry_classes.py).
"""
import argparse
import csv
import os
import re
import subprocess
import sys

FLAG = '4120(zero)'
PORT = '16384(zero)'
CALLS = ('jal', 'bal', 'bgezal', 'bgezall', 'bltzal', 'bltzall')
READ_ROUTINES = ('__glkon_get_special', '__glkona_wait_rdata')
DEPTH = 3


def disassemble(objdump, binary):
    out = subprocess.run([objdump, '-d', '--no-show-raw-insn', '-j', '.text', binary],
                         check=True, capture_output=True, text=True,
                         env=dict(os.environ, LC_ALL='C')).stdout
    insns, names = {}, {}
    for line in out.splitlines():
        m = re.match(r'^([0-9a-f]+) <([^>]+)>:$', line)
        if m:
            names[int(m.group(1), 16)] = m.group(2)
            continue
        m = re.match(r'^\s*([0-9a-f]+):\t(\S+)\s*(.*)$', line)
        if m:
            insns[int(m.group(1), 16)] = (m.group(2), m.group(3).split('\t')[0].strip())
    return insns, names


def target(ops):
    m = re.search(r'\b([0-9a-f]{6,8}) <', ops)
    return int(m.group(1), 16) if m else None


def walk(insns, names, start, depth, seen_funcs, acc):
    """Flood-fill from start; add flags for every instruction reached to acc."""
    work, seen = [start], set()
    while work:
        a = work.pop()
        while a in insns and a not in seen:
            seen.add(a)
            mn, ops = insns[a]
            if FLAG in ops:
                acc['begin_test' if mn.startswith('l') else 'begin_set'] = True
            if PORT in ops and mn.startswith('s'):
                acc['reach_tok'] += 1
                if depth == 0:
                    acc['tokens'] += 1
            if mn in CALLS or (mn.startswith('b') and mn.endswith('al') and 'zero,' in ops):
                t = target(ops)
                if t is not None:
                    nm = names.get(t, '')
                    if nm == '__glSetError':
                        acc['seterror'] = True
                    elif nm in READ_ROUTINES:
                        acc['read'] = True
                    elif depth < DEPTH and t not in seen_funcs:
                        seen_funcs.add(t)
                        walk(insns, names, t, depth + 1, seen_funcs, acc)
                if mn in ('bgezall', 'bal') or mn.startswith('jal'):
                    a += 8
                    continue
            elif mn == 'jalr':
                acc['indirect'] = True
                a += 8
                continue
            if mn == 'jr':
                if 'ra' in ops:
                    break
                acc['indirect'] = True
                break
            if mn in ('j', 'b') or mn.startswith('b') or mn.startswith('beq') or mn.startswith('bne'):
                t = target(ops)
                if t is not None:
                    work.append(t)
                if mn in ('j', 'b') or (mn == 'beq' and ops.startswith('zero,zero')):
                    a += 4
                    if a in insns:
                        seen.add(a)
                        d_mn, d_ops = insns[a]
                        if FLAG in d_ops:
                            acc['begin_test' if d_mn.startswith('l') else 'begin_set'] = True
                    break
            a += 4


def classify(acc):
    if acc['begin_test']:
        who = 'tests-begin-flag'
    elif acc['indirect']:
        who = 'no-test-seen-indirect-call'
    else:
        who = 'no-test'
    if acc['read']:
        what = 'pipe-read'
    elif acc['tokens'] or acc['reach_tok']:
        what = 'sends-tokens'
    else:
        what = 'host-only'
    return who, what


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--binary', default='root/usr/gfx/arch/IP27KONA32/libGLcore.so')
    ap.add_argument('--map', default='software/opengl/gl-command-map.tsv')
    ap.add_argument('--objdump', default=os.environ.get('MIPS_OBJDUMP', 'mips64-linux-gnuabi64-objdump'))
    ap.add_argument('--out')
    a = ap.parse_args()
    insns, names = disassemble(a.objdump, a.binary)
    by_name = {n: ad for ad, n in names.items()}
    rows = list(csv.DictReader(open(a.map), delimiter='\t'))
    out = []
    for r in rows:
        ad = int(r['sender_address'], 16)
        acc = dict(begin_test=False, begin_set=False, tokens=0, reach_tok=0, read=False,
                   seterror=False, indirect=False)
        assert names.get(ad) == r['sender'] or r['sender'] in by_name, r['sender']
        walk(insns, names, ad, 0, {ad}, acc)
        who, what = classify(acc)
        out.append([r['entry'], r['sender'], r['sender_address'], who, what, acc['tokens'],
                    acc['reach_tok'], int(acc['begin_set']), int(acc['seterror']),
                    int(acc['indirect'])])
    hdr = ['entry', 'sender', 'sender_address', 'in_begin', 'effect', 'port_stores',
           'port_stores_reachable', 'sets_begin_flag', 'calls_seterror', 'indirect_call']
    f = open(a.out, 'w') if a.out else sys.stdout
    f.write('\t'.join(hdr) + '\n')
    for o in out:
        f.write('\t'.join(str(c) for c in o) + '\n')
    counts = {}
    for o in out:
        counts[(o[3], o[4])] = counts.get((o[3], o[4]), 0) + 1
    for k, v in sorted(counts.items()):
        print(k, v, file=sys.stderr)
    return 0


if __name__ == '__main__':
    sys.exit(main())
