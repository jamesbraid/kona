# Decoding the microcode tables

[formats.toml](formats.toml) holds the layouts and `retools/tools/kona/ucode_decode.py` applies them, writing [decoded.tsv](decoded.tsv) (one line per decoded checklist row, with any gap named) and [arm1_data.txt](arm1_data.txt) (the read-write records, field by field). Run `retools/tools/kona/ucode_decode.py` again after changing either input; `--check` compares without writing.

A row is credited only when every bit of its word or record is accounted for, each pointer lands on a symbol of the expected kind, each record it points at decodes in turn, and each geometry-engine handler it names is itself documented. A field nobody has explained keeps the row open and appears in the gaps column. What the layouts say about meaning is no stronger than the pages below.

## ge-command-index

The 1024 halfwords of `geif.u`: odd ones are handler addresses, even ones the zero upper half of the command word. [ge.md](ge.md#command-dispatch-table-geifu) gives the evidence.

## ged-word

The distributor's word, from the packer in the IR diagnostic: [ged.md](ged.md#word-format). A table B entry is followed until it closes on itself; only the unconditional jump, with its one delay slot, is followed.

## converter-list

Output component fields, one per word: [arm1_pixel_tables.md](arm1_pixel_tables.md#converter-lists). **Unknown:** what bits 7-0 mean. Where they are nonzero and equal the width they add nothing; other lists put a different value there (16, 32 or 8 beside an empty or half-width field, 1 in the float lists), and the word stays open. **Unknown:** bit 25 (the raster-board page infers integer input, but float lists set it too). What would settle both: the geometry engine's use of the list at control memory 0x1c4 in the output modules, or the netlist.

## converter-group

A word count and a pointer to a list: [arm1_pixel_tables.md](arm1_pixel_tables.md#converter-groups).

## output-module

Seven words: two engine slots, the parameter writer, two tag tables, the converter group and a flag: [arm1_pixel_tables.md](arm1_pixel_tables.md#output-module-records).

## scan-chip-type

Twenty words of scan-chain description for one chip: [arm1_scan_tables.md](arm1_scan_tables.md#chip-types).

## scan-element-list

One sixteen-byte entry per chip in chain order: [arm1_scan_tables.md](arm1_scan_tables.md#element-lists).

## scan-chain

Five words: [arm1_scan_tables.md](arm1_scan_tables.md#chain-records).

## texture-env

Five raster function bytes per GL texture-environment mode, colour in bits 4-7 and alpha in bits 0-3: [arm1_functions.md](arm1_functions.md#texture-management). Code 6 (add, then subtract a half) is left open because its sign is not established.

## bad-command-stub

A token handler that is one branch to the bad-command routine: [arm1_param_handlers.md](arm1_param_handlers.md#token-stubs-that-branch-to-the-bad-command-routine).

## empty-routine

A handler whose only instruction returns.

## Engines and their listings

| Image | Runs on | Listing |
|---|---|---|
| `ge.hex`, `ge.u`, `ge11.u`, `ge_kpm.hex` | geometry engine | [ge_listing/](ge_listing/), [ge_isa.md](ge_isa.md) |
| `ged1b.u` | distributor | [ged_listing.txt](ged_listing.txt), [ged.md](ged.md) |
| `geif.u` | geometry engine's command index | [geif_entries.md](geif_entries.md) |
| `arm1.u`, `arm1_kpm.u` | the host interface's ARM | [arm1.s](arm1.s), [arm1_data.txt](arm1_data.txt) |
| `tport.bin` | the display generator's ARM | [tport.s](tport.s) |

The raster manager's chips take no program from this directory.
