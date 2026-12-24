# Raster manager boards

What the IR diagnostics say about the raster manager (RM) and texture memory (TM): which chips a board carries, how they connect and what bus widths bound the per-pixel arithmetic. Facts are labelled **established** (read from the file named), **inferred** (with the reasoning) or **unknown**. What a shipped program does is established as a reading of that program; where a fact fixes only what drivers rely on, not what the chips do, the companion pages call it **established**. Register-level facts are in [RM.h](RM.h).

Other names for this unit: the raster manager (RM), the RM/TM board or "RM plus TM" in the manuals, the Raster Memory board (one fragment generator and 80 image engines, in the SIGGRAPH 1997 paper), texture memory (TM, "TM7-64", "TM8-256", "TM9-1024" on the board labels), the raster boards or raster side of the pipe, and "RM boards" in `gfxinfo` output. Board names are RM6 to RM11 (`rm6` to `rm11` in the netlists) and the texture boards TM7 to TM9. The software calls the chips `pg`, `tg`, `tf` and `tm` (`PG_`, `TG_`, `TFP_`, `TFT_`, `TM_` registers) and the framebuffer chips `imp`, `imp9` and `imp8dc`; the driver symbols are `numrms`, `init_rm_board`, `reset_imps` and `tbRegWrite`. In `hinv` the board shows only as part of the graphics pipe.

Companion pages: [behaviour.md](behaviour.md) (register map, bring-up, byte order, timing, revisions, errata, wiring), [memory-layout.md](memory-layout.md) (frame buffer and texture memory across one, two and four RMs), [raster-rules.md](raster-rules.md) and [raster-reference.md](raster-reference.md) (arithmetic), [curve-quantiser.md](curve-quantiser.md) (the sharpen and detail quantiser).

The source is the diagnostic netlists in `usr/diags/IR/data/*.netmap.Z` (IRIX 6.5.30m). [retools/tools/kona/netmap_summary.py](../../retools/tools/kona/netmap_summary.py) reduces them to [software/diags/netmap_chips.tsv](../../software/diags/netmap_chips.tsv): per netlist, each chip type, its instance count and every pin group with its width. Pin names are SGI's; what each bus carries is inferred from the names and the connections.

## No raster microcode

**Established.** `usr/gfx/ucode/KONA/` holds programs for the geometry engines (`ge.u`, `ge11.u`, `ge.hex`), the distributor (`ged1b.u`), the ARM (`arm1.u`), the textport (`tport.bin`) and display tables (`dg4/`, `vof/`, `dgo1/`). `usr/diags/IR/ucode/` holds diagnostic versions of the geometry-engine, ARM and display programs. Neither has a raster-manager or texture program, and no RM or TM chip in the netlists has a microcode address or data bus (the geometry engine's is `u_a[18]`, `u_d[72]`). **Inferred:** the RM and TM chips are fixed-function, configured through the registers kpm lists ([RM.h](RM.h)).

## Chips on each board

**Established** (chip type and instance count per netlist):

| Netlist | Chips | Grade |
|---|---|---|
| `rm6`, `rmtm7` | `imp` x20, `pg`, `tg`, `tfp`, `tfq`, `tfr`, `tfs`, `tm` x8 | established |
| `rm7` | `imp` x20 only | established |
| `rm8` | `imp9` x10, `pg`, `tg`, `tfp`-`tfs`, `tm1c` x8 | established |
| `rm10` | `imp8dc` x10 only | established |
| `rm11` | `imp8dc` x10, `pg`, `tg`, `tfp`-`tfs`, `tm1cc` x8 | established |
| `tm7` | `pg`, `tg`, `tfp`-`tfs`, `tm` x8 | established |
| `tm9` | `pg`, `tg`, `tfp`-`tfs`, `tm1cc` x8 | established |
| `ge12_*`, `ge14_*` | `hip`, `ged`, `bef`, `ge` (up to 8) | established |

**Inferred:** each RM revision has one `pg`, one `tg`, four `tf` chips (suffixes p, q, r, s) and eight texture-memory chips, plus image processors (`imp*`) that own the framebuffer. The `tm` netlists are the texture section alone and `rm7` and `rm10` the framebuffer section alone. The chip-name expansions are not written in the netlists or the firmware; the Graphics Hardware 1997 paper writes them out as Pixel Generator, Texture Generator, Texture Memory, Texture Fragment and Image Memory Processor (established, published: [published-sources.md](../../references/documents/published-sources.md), section 5). The SIGGRAPH 1997 paper names the fragment generator's blocks SC, TA, TM and TF (section 2.6; [published-sources.md](../../references/documents/published-sources.md), section 1). Matching `pg` to SC by role is **inferred**, since the paper's SC also evaluates the parameter plane equations; no source states the other mappings between the SIGGRAPH 1997 names and ours, so they stay **unknown**.

**Register prefixes and chips.** **Established** (firmware, [below](#how-the-arm-firmware-writes-raster-registers)): `init_pg` writes `PG_` indexes, `init_tf` writes `TFP_` indexes, `init_imp` writes `IMP_` indexes, and `init_tg` writes 0x3fcf-0x3fd3 in the combined range. **Inferred:** each register prefix of [RM.h](RM.h) names the netlist chip type of the same letters: `PG_` the `pg`, `TG_` the `tg`, `TM_` and `TML_` the `tm` chips, `IMP_` the `imp` chips, `TFP_` and `TFT_` the four `tf` chips, and a combined prefix (`PGTG_`, `TGTM_`, `TGTMTFT`, `PGTFPIMP_`) reaches every chip type its letters name with one write. **Inferred** (which chips answer `TFP_` and `TFT_`): all four `tf` chips answer both, `TFP_` through the pixel generator and `TFT_` through the texture generator. The evidence:

- The `tf` chips have no raster-bus pins. In every netlist only `pg` and `tg` take `tbus_data[64]`, and each drives a separate bus to each of the four filters (`pgtfp_dat[80]` to `pgtfs_dat[80]` from `pg`, `tgtfp_data[31]` to `tgtfs_data[31]` from `tg`, `rm11.netmap`, [software/diags/netmap_chips.tsv](../../software/diags/netmap_chips.tsv)). A filter register can only arrive over one of those buses.
- The filter's own BIST file splits the chip in two (`usr/diags/IR/data/tf1.tcbist`, 6.5.30m, RAM list): a `uib` half with the fog tables (`ufog.fog_lut.lut_01`, `lut_23`), the input FIFOs from the pixel generator (`upgfifo_ram_frag`, `upgfifo_ram_quad`) and the five image-processor interfaces, and a `utd` half with the texture lookup table (`utlut_ram` with R, G, B and A RAMs), the texture-generator FIFO (`utgfifo_ram`) and eight texture-memory FIFOs. The `TFP_` registers are the fog, texture-environment and alpha registers (`TFP_FOG*`, `TFP_TEV`, `TFP_AFUNC`) and the `TFT_` registers the lookup-table and filter registers (`TFT_TLUT_DATA_*`, `TFT_BICUBIC`, `TFT_EXTRAP`, `TFT_DETAILTEX`), so each prefix matches one half and the bus that feeds it.
- The combined names pair the same way: `PGTFPIMP_` is pixel generator, `TFP_` and image processor, the chain `pg` to `tf` to `imp`; `TGTMTFT` is texture generator, texture memory and `TFT_`.
- Each filter handles a fixed share of the pixels. `irsaudit`'s `pxid_to_tfnum` (0x100cf0ac) maps a pixel id to filter (id / 2) mod 4, called from `screenxy_to_all` (0x100cecdc). A fog or environment setting that reached only one filter would change one pixel pair in four (two pixels in every eight), and neither the firmware (`init_tf` writes 0x140e and 0x1410 once) nor the diagnostic (`init_tf` 0x100c06c8, `tbRegWrite` with no chip field) writes a filter register more than once per setting.

Which of the other combined indexes each chip answers follows the same letters; no shipped software writes one combined index and reads it back from one chip, so the per-chip decode beyond the names is **unknown: no shipped software or published source depends on it**. What would settle it: a published register description of the `pg`, `tg`, `tm`, `tf` and `imp` chips, or a test that writes one combined index and reads it back from each chip separately (the scan-chain readers cannot, since they reach scan and CRC registers only). Routes tried: the netlists, the BIST RAM lists, the firmware's `init_*` writers, `irsaudit` `init_tf`, `tbRegWrite`, `tbuRegReset` and the scan-chain routines (`jt_extract_chip_register`, `jt_insert_chip_register`, the `jtcrc_*` readers), which move scan and CRC registers, not raster registers by index (no routine named `jt_reg_read` exists in this build), and the 6.5.5 `sys/kona*.h` headers (no raster register names).

## Register index blocks by unit

Raster state is addressed by a 15-bit register index on the raster bus; software reaches it only through the geometry board
(routed write commands 128 and 159, [below](#how-the-arm-firmware-writes-raster-registers)), and every write is mirrored in
the back-end chip's shadow. The blocks below are the kpm table's prefixes with the ranges in [RM.h](RM.h). **Established**
for the ranges and names (kpm table); the role of each block is **inferred** from its field names and from which firmware
routine writes it. Splitting the state by unit is a reading aid, not a hardware statement.

| Unit | Index block | What the names show it holds | Written by |
|---|---|---|---|
| HIP (host interface, board side) | `0x440`-`0x477`; host window `0x200`-`0x3f8`; kpm also names `HTL_LOAD_STALL` `0x44a8`, which no software writes | pack mode, output DMA channel 0 and 1 state (page number, offset, length, total), data port and end marker (`0x476`, `0x477`, inferred), FIFO marks, interrupt mask and status | kernel, firmware, diagnostics |
| BEF (back-end chip on the geometry board) | `0x1`-`0x300` named entries; shadow base `BEF_REGSHADOW` `0x100`, 89 words at slots 0x10-0x68; `BEF_REGSHADOW_BMASK` index `0x7` | copy of the last written raster registers, performance counters, dump and mailbox words | automatic on a raster register write |
| PG | `0x800`-`0x880` (`PG_`) | flat shading, quad colour, bloat, z offset, line, point and triangle masks, window offset, sample mask, stipple (three words), line width, parameter RAM | `init_pg` and GL state handlers |
| PG and TG | `0x3fc2`-`0x3fd3` (`PGTG_`) | scissor, z and depth rectangles, size words, enables | register writes |
| PG, TF and IMP | `0x3be0`-`0x3be1` (`PGTFPIMP_`) | multisample sample locations | register writes |
| TG | `0xc00`-`0xc06` (`TG_`) | map level, LOD scale (s and t in one word, r in another) | register writes |
| TG and TM | `0x3fd5`-`0x3fd8` (`TGTM_`) | texture size, centre, clip size | register writes |
| TM | `0x1000`-`0x13d5` (`TM_`) | memory configuration, 16 two-map base words, 10 3D-mip words, cube map, detail map, global offset, clip offset and breakpoint, read-back range, sync ids | texture bind and draw |
| TML and TG | `0x5000`-`0x53ff` (`TML_`), `0x7fc0`-`0x7fc5` (`TGTML_`, `0x7fc0` a no-op) | texture download base address, size, start and end, load-scissor enable and other miscellany | texture download |
| TF pixel half | `0x1401`-`0x153f` (`TFP_`) | texture environment (alpha and colour function), constant colours, fog mode and table, alpha function and mask, A2M tables, pixel and colour format, read-back range | `init_tf` and draw state |
| TF texture half | `0x1800`-`0x1858` (`TFT_`) | sharpen and detail curves (sixteen registers of four codes each, 64 samples per curve), bicubic weights, texture lookup table, scale and bias | texture bind |
| IMP | `0x1c00`-`0x1c3f` (`IMP_`) | pixel config, operation word, multisample, clip, stencil, depth, depth clear, bank bases, blend and logic op, clear colours, write masks | `init_imp`, draw and buffer configuration |
| Common | `0x3ff0`-`0x3ff8` (`COMMON_`) | debug, flush, start, stop, framebuffer-enable, primitive-id and stall registers (`COMMON_VERBOSE` to `COMMON_STALL`), and `COMMON_IFMT` `0x3ff8`, the input pixel format, the host-side pixel packing code | image commands, `init_pg` (`COMMON_PRIMID`) |
| DG (display bus, not raster bus) | `0x80`-`0xffff` | XMAP, video output controller, DAC and fm blocks | the HIP indirect port and display tokens ([dg](../dg/README.md)) |

Four notes on the table. A combined prefix addresses several blocks at once; which chips answer a combined-prefix write is
decoded only by name, and the four filters are all written by both `TFP_` and `TFT_` writes (inferred from the netlist, the
filter self-test RAM split and the pixel-id to filter mapping). The reset contents of the raster registers are given by no
shipped software: the diagnostic's restore values (for example `IMP_CONFIG` `0x3c2` and `IMP_ADDR` `0x32212301`) are its own
choice, not reset values. Raster-chip internals (iterator and weight widths in PG, TG and TF) are unknown; only the bus widths
bound them. The distributor (GED) keeps 255 registers and the engines keep code, data and work RAM, on the
[geometry-engine page](../ge/README.md#context-save-and-restore).

## Data path

**Established** pin groups and widths (`rm11`; `rm6` and `rm8` agree except where noted):

- Geometry board to raster: `pg` and `tg` both take `tbus_data[64]` with `tbus_mode[2]`. The geometry board's `bef` and `hip` also carry `tbus_data[64]`.
- `pg` to `tg`: `pgtg_scx[11]`, `pgtg_scy[11]`, `pgtg_scvquad_l`, `pgtg_scvlast_l`.
- `pg` to each `tf`: `pgtf_dat[80]` with a valid strobe.
- `tg` to each `tf`: `tgtf_data[31]`, `tgtf_type[2]`.
- `tg` to the texture memories: two 73-bit buses `tgtm_b0data[73]`, `tgtm_b1data[73]` with 2-bit types.
- Each texture memory to each `tf`: `tmtf_data[16]` and `tmtf_mode[3]`. Each `tf` has eight such inputs (`tm0tf_data` to `tm7tf_data`).
- Texture-memory DRAM: four 16-bit banks (`drama` to `dramd`) per chip, with a 14-bit address on `tm` and `tm1c` and 15-bit on `tm1cc`.
- `tf` to image processors: five 16-bit outputs (`tfimp0_data` to `tfimp4_data`); a 20-bit return `imptf_data[20]`.
- Image processor framebuffer: `imp` has four 32-bit SDRAM ports with 10-bit addresses; `imp9` two 16-bit ports with 12-bit addresses; `imp8dc` eight 32-bit ports with 15-bit addresses. Each `imp` sends one 8-bit video output to the display board (`impdg_data[8]`); each `imp9` and `imp8dc` sends two.
- **Established** (`software/diags/netmap_chips.tsv`): an RM netlist with `imp` has 20 of them, so 80 SDRAM ports and 80 framebuffer processors per RM and 320 on four RMs; the `imp9` netlists have 10 chips and the `imp8dc` netlists (`rm10`, `rm11`) have 10. Each texture memory chip has four 16-bit DRAM ports and a board has 8 of them, 32 ports per RM.

**Inferred** from the connections: `pg` walks primitives into fragments, giving their screen position to `tg` and per-fragment data to the filters; `tg` turns texture coordinates into texture-memory addresses; each filter receives 16 bits from every one of the eight texture memories, combines them and passes the result to the image processors that write the framebuffer.

## Precision bounds

**Inferred** from the widths above, as upper or lower bounds only:

- Screen position reaches the texture generator as 11-bit x and y, so one RM addresses at most 2048 x 2048 positions on that path.
- A texel arrives at a filter 16 bits at a time from each memory. A filtered colour leaves a filter 16 bits at a time.
- Everything the texture generator tells a filter about one fragment fits a 31-bit word plus a 2-bit type per transfer. The per-pixel level of detail, the sub-texel fractions and the filter weights are computed in `tg` or `tf` and travel on that bus or stay inside the chip.
- Colour and depth iteration happen in `pg`, whose per-fragment output to each filter is 80 bits wide.

The host-visible precisions already found (filter4 weights in S1.7, the 4.4 LOD bias, sharpen and detail codes) are in [RM.h](RM.h). The bit widths of per-pixel LOD, sub-texel position, filter weights and colour and depth iterators inside `pg`, `tg` and `tf` are **unknown: no shipped software or published source depends on them**. What would settle them: a published description of the chips' arithmetic, or pixel captures of drawings with known gradients and texture coordinates. No microcode computes them, and the netlists bound only the buses between chips. Routes tried: the netlists (bus widths above), the BIST files `tf1.tcbist`, `tg2.qtcbist` and `pg2.tcbist` (6.5.30m; they list RAMs by instance path and give no widths), and the `irsaudit` 6.5.30m texture and raster tests: `TEST_texmem`, `TEST_texread`, `TEST_rmcrctex`, `TEST_rmcrctex1` and `TEST_rmcrctri*` draw with `tbuGenPattern`, `tbuLoadBicubic` and `crc_tex1_draw` and then call `run_crc_testlist`, which compares chip CRC signatures with the gold files `irsaudit.*.gold`. No test computes an expected pixel in host code, so none carries the chips' arithmetic.

## How the ARM firmware writes raster registers

The ARM firmware ([software/ucode/arm1_firmware.md](../../software/ucode/arm1_firmware.md)) programs the raster boards at start-up (`init_pg`, `init_tg`, `init_tf`, `init_tm`, `init_imp` in `arm1.u`, IRIX 6.5.30m) and again whenever it sets up a pixel path. Facts are labelled **established** (read from the firmware), **inferred** (with the reasoning) or **unknown**.

**Established.** One register write is four stores to the host-interface window: the descriptor word 0x58404800 at r9 + 0x400, then three words at r9 + 0x840, r9 + 0x840 and r9 + 0x8c0. In `init_pg`: the first word is 0xffffffff, the second is 0x01270800, the third is the value 1. The descriptor decodes as routed command 128 ([software/ucode/arm1.md](../../software/ucode/arm1.md)), whose engine handler is `mgesi_BshRegisterWrite`. Descriptor 0x584fc800 (command 159, handler `mgesi_IMPbshRegisterWrite`) carries the same three words.

**Established** (which descriptor writes the `IMP_` registers). The choice does not follow the chip. `init_imp` writes every `IMP_` register it sets (0x1c00-0x1c15) through 0x58404800. So does `arm_colormask` at 0x0c012cf0 (0x1c00 with mask 0x3c0).
`arm_buffer_config` also uses 0x58404800 for `IMP_BL` (0x1c0d) at 0x0c0140fc. The GL state handlers write the same `IMP_` registers through 0x584fc800, among them `e_depth_test` (0x1c08) and `arm_stencilop` (0x1c08).
Read from a scan of `arm1.u` 6.5.30m pairing each descriptor store at r9 + 0x400 with the address word that follows: 76 `IMP_` writes use 0x58404800 (initialisation, clears, colour and stencil pops) and 51 use 0x584fc800 (state handlers, `SetupRM`, `CommonPixEnd`). **Inferred:** the two engine handlers differ in what they send around the write (`mgesi_IMPbshRegisterWrite` sends eight raster-bus words against five, [software/ucode/ge_handlers.md](../../software/ucode/ge_handlers.md)), not in which chip they reach.

**Established** (register indexes). The low 16 bits of the second word are register indexes in the kpm index space of [RM.h](RM.h): `init_pg` writes 0x0800, 0x080f and 0x0806 (`PG_`), `init_tf` 0x140e and 0x1410 (`TFP_`), `init_imp` 0x1c00, 0x1c02, 0x1c03, 0x1c06-0x1c09, 0x1c0b, 0x1c0d, 0x1c14 and 0x1c15 (`IMP_`). `init_tg` writes 0x3fcf-0x3fd3, which kpm's table names `PGTG_SIZE` and its continuation words and `PGTG_ENABLES`. `init_pg` also writes 0x3be0 and 0x3be1 with descriptor 0x584fc800.

**Established** (the high half; [below](#the-register-write-word)). The high half of the address word is 0x110 + i, where i is the word of the 89-word register shadow that mirrors the register in the low half: all 64 address-word constants in the image whose low half is a shadow register satisfy it (`0x01270800` is `PG_GENERAL`, shadow word 23). The first word is the shadow's bit mask; [The shadow bit mask](#the-shadow-bit-mask) below gives the evidence.

A second writer, `tbus_regwrite` (with `tbus_regwritenoincr` and `tbus_write_word`, [arm1_functions.md](../../software/ucode/arm1_functions.md)), sends a register number and a value with no shadow address word. Its callers write the board-side registers numbered 0x400-0x477 (`init_hip_tbus`, `start_rdata`, `finish_rdata`, `check_pipe_sync` and the select-feedback and pixel read-back handlers), which are not in the `RM.h` index space; [below](#host-interface-registers-on-the-raster-bus) identifies the ones the firmware's value flow names. They also write a few `RM.h` registers that have no shadow word: `init_pg` `COMMON_PRIMID` (0x3ff6) = 1, `init_tf` `TFP_A2M_LUT0` (0x1409) and `TFP_A2M_LUT1` (0x140a), and `init_tm` `TM_TM1A_COMPAT` (0x1023) = 1 and `TML_TM1A_COMPAT` (0x5004) = 0 (none of these indexes is in `befsh_addrs`).

## The register-write word

Sources: `arm1.u` (IRIX 6.5.30m, [software/ucode/arm1.s](../../software/ucode/arm1.s)), the IR diagnostic `usr/diags/IR/bin/irsaudit` (6.5.30m, N32, stripped, 1280 exported function names) and its raster-bus vector files `usr/diags/IR/data/aaspoke.tbus` and `tbusdata.Z` (260489 lines between them). Labels as above.

**Established (the vector files).** Each line of the vector files is `0 m W`, with m one of 1, 2 or 3 and W a 64-bit word in hex. The raster chips' input is `tbus_data[64]` with `tbus_mode[2]` ([above](#data-path)), so **inferred:** m is the bus mode and W the bus word. In most mode-1 words the top 16 bits are a register index from the [RM.h](RM.h) space or the 0x400-0x477 board range; the exceptions are listed below. For an ordinary register write the next 16 bits repeat the index and the low 32 bits are the value: `1c0d1c0d00011006` writes 0x00011006 to `IMP_BL`. In `tbusdata.Z`, 12,714 of the 100,403 mode-1 words repeat the index in bits 47-32 (the 32-bit form) and 87,689 do not. Two groups carry another register number there: words whose top half is `PG_PRAM` + n (0x880-0x8ff, 1,152 words; `08c1140600000004` in `aaspoke.tbus` is `PG_PRAM` entry 0x41, `TFP_FOG_OFFSET`, value 4), and words with top half 0x0440, 0x0460 or 0x0477 (63 in all), which carry 0x1408, 0x3fc3 or 0. Others use bits 47-32 as value, among them `PG_QCOLOR_2` (0x0803), `PG_MSK` (0x0806), `PGTG_ENABLES` (0x3fd3; 4,753 such words each) and `TFP_FOG_DATA` (0x1405, 129). Not decoded: index 0x001e (51,499 words, see [bus modes 2 and 3](#bus-modes-2-and-3)), index 0x001f (124) and top halves 0xff85 to 0xff94 (19,012 words). **Unknown:** which registers or ports these reach; a published register description, or a diagnostic that reads back each index, would settle them.

**Established (the host diagnostic's writer).** `tbRegWrite` in `irsaudit` (0x1013eb3c) is the routine every register test calls with an index and a 64-bit value. It sends three words to the graphics FIFO: 5, then (index & 0x7fff) << 16 | (value >> 32) & 0xffff, then the low 32 bits of the value. The bus word is therefore the index in bits 62-48 and a 48-bit value in bits 47-0. The registers whose kpm fields reach above bit 31 use bits 47-32 as value: `TFP_FOG_DATA` words in `tbusdata.Z` read `1405ffaffaffaffa` (four 12-bit fog entries), `TFP_A2M_LUT1` reads `140a00ff7f773733` (five bytes). The engine program builds the same high word. `mGL_EX_Initialize` (ge.u 0xb0cf-0xb0e4) stores 0x10040000 to 0x100b0000 in engine memory as templates, and `mgebi_Bind2dMipmapTexture` (0x430b, 0x4328, 0x4343, 0x434c) ORs the high bits of the level addresses into them.

**Inferred (the second half).** For a 32-bit register, bits 47-32 carry no value bits; the vector files' writers fill them with the index again, or with 0 (`TM_TEXBIND_START`, `TM_DRAW_TEXMAP_*`). A word for the pixel generator's parameter RAM stores a register write for later, so its value's high bits hold that register's index. The upper halves of the words for 0x440, 0x460 and 0x477 are not register numbers. A nonzero upper half on those words, and on the 0x461 to 0x464 words of the same read-back bracket, repeats the upper half of the word written just before. Counted in `tbusdata.Z`: 19 of 19 nonzero upper halves on 0x477, 13 of 13 on 0x440, 13 of 13 on 0x460, 19 of 19 on 0x461 to 0x463. In `aaspoke.tbus` 1 of 1 on each of 0x440, 0x460 and 0x477. The carry is not unconditional: 3 of the 8 zero upper halves on 0x477 in `tbusdata.Z` follow a nonzero one. 0x461 to 0x463 take addresses and lengths, so the carried bits are not an operand. **Inferred:** the bus keeps bits 47-32 between words and the reply port ignores them. What would settle it: a read-back with the 0x477 upper half changed on purpose and the reply compared with the unchanged run.

**Established (the diagnostic's restore values).** `tbuRegReset` (0x10154cb4) walks a per-register changed flag. For each register the diagnostic has written, it clears the flag and writes a fixed value. Most values are 0. The exceptions are `TFP_TEV` 0x22, `TFP_FOG` 0x80000, `TFP_AFUNC` 0x7000, `TFP_AC` 0x8000, `IMP_CONFIG` 0x3c2, `IMP_OP` 1, `IMP_MS` 0x17f8, `IMP_ADDR` 0x32212301, `IMP_BL` 0x11012, `IMP_FAKE_SIMPLE_FB_SIZE` 0x028001e0, `PGTFPIMP_MSLOC` 0xc8b640 and `_1` 0x916f6f, `PGTG_SCIS` and `_1` 0x3fff8000, `PGTG_ZRECT_6`/`_7` 0x100000, `PGTG_DRECT` 0xc010010, `PGTG_DRECT_1` 0x10, `PGTG_SIZE` and `_1` 0x10, `_2` 0xf, `_3` 0xf00f, `PGTG_ENABLES` 0xf, `TGTMTFT` 0x30, `PG_MSK` 0x55, `PG_SMASK` 0xffffffff, `PG_STIPPLE_1`-`_3` 0x55, 0x55, 0xff and `PG_PSPEC` 0x100100. Several match the firmware's start-up shadow values (`befsh_init`: `IMP_ADDR`, `TFP_AFUNC`, `TFP_FOG`, `PG_SMASK`). The routine skips `TM_TEXBIND_START`, the `TM_RDBK_*` registers, the `*_NOP` registers, `TFP_TEXRB_CLR`, `TFT_TEXRB`, `IMP_RAMSYNC` and `TML_RAMSYNC`. **Inferred:** those hold no state; a write is an action. These are the diagnostic's chosen values, not measured power-on contents.

**Established (the geometry-engine side).** The ARM does not write bus words directly. It sends routed command 128 or 159 (`mgesi_BshRegisterWrite` or `mgesi_IMPbshRegisterWrite`, [software/ucode/arm1.md](../../software/ucode/arm1.md)) with a select word, an address word and the value. The address word is (0x110 + i) << 16 | register. Here i is the word of the 89-word shadow whose `befsh_addrs` entry is that register. This holds for all 64 address-word constants in the image whose low half is in `befsh_addrs` (0x01100441 to 0x01681408). One constant, 0x010f087f (`PG_NOP`), uses 0x10f, the slot below the shadow.

**Inferred.** The geometry board's back-end chip (`bef`, which carries `tbus_data[64]` in the `ge12`/`ge14` netlists) keeps the shadow at `BEF_REGSHADOW` (0x100) + slot. On a write it records the register and value in slot (high half - 0x100) and puts an ordinary register-write word (register, register, value) on the bus. The basis is the 64-for-64 match, the `BEF_REGSHADOW` index 0x100 in the kpm table, and the vector files, which hold bus-side words whose top half is the register itself. Whether the chip rewrites the top half to (register, register) or forwards the shadow index to the raster chips is **unknown: no shipped software or published source depends on it**: every raster chip ignores indexes outside its own block, so both readings give the same register contents. Routes tried: the firmware's writers (`init_pg`, `init_imp`, `arm_slop`), `mgesi_BshRegisterWrite` and `mges_ContextReloadFromBEF` in `ge.u` (they send the address word unchanged as the high half), `irsaudit` 6.5.30m `tbRegWrite` and `TEST_befshadow` (which address the shadow directly, below), and the two vector files (bus-side words only, no geometry-board input to compare).

### The shadow bit mask

**Established** (`ge.u` 6.5.30m, `mgesi_BshRegisterWrite` 0x3991-0x399d, [raster.S listing](../../software/ucode/ge_listing/raster.S.lst)). The engine handler for the ARM's four-store write reads its three operand words by offset (source A = 0x1f, D = 0, 1, 2; [software/ucode/ge_ops.md](../../software/ucode/ge_ops.md#input-and-output-fifo-operations)) and sends two bus words. First it puts the constant 0x00070000 on the bus-output address 0x1f8 and operand 0 (the first word) on 0x1f5; then operand 1 (the address word) on 0x1f8 and operand 2 (the value) on 0x1f5. The address word is the high half of a bus word ([above](#the-register-write-word)), so 0x1f8 takes the high half and 0x1f5 the low half. The first bus word is therefore a write of the first word to raster-bus index 7. kpm's raster table names index 7 `BEF_REGSHADOW_BMASK`. `mges_ContextReloadFromBEF` (0x6736-0x673b) also loads 0x00070000 and sends it through 0x1f8 before its 89-word loop.

**Inferred:** the first word is the bit mask the back-end chip applies when it updates the shadow slot, so a write of part of a register keeps the shadow's other bits. The values agree: `init_pg`, `init_tg` and most of `init_imp` send all ones with a whole-register value; `init_imp` (0x0c003c4c-0x0c003c58) sends mask 0x30000000 with value 0x30000000 to `IMP_BL` after an earlier full write of 0x11012, so only bits 28-29 change; the pixel paths send 0x7 with `IMP_` index 0x1c08 (0x0c034144) and `TFP_` 0x1408 (0x0c015750) and 0x7f with board register 0x441 (0x0c026be4, 0x0c028d7c). Whether the mask also limits which bits of the raster chip's own register change is **unknown: no shipped software or published source depends on it**. What would settle it: a write to a raster register with a partial mask over a known earlier value, followed by a read-back of the register or of the pixels it controls (for `IMP_BL`, a draw after the 0x30000000 write above), or a published description of the back-end chip. Routes tried: the firmware writers above, the two engine handlers, `irsaudit` 6.5.30m (only the back-end RAM stress `TEST_befintram` writes index 7, at 0x1005ce68, with random patterns; its shadow test, below, writes slots directly), kpm's field table (no fields under `BEF_REGSHADOW_BMASK`) and the vector files (no index-7 words).

### Bus modes 2 and 3

**Established (the diagnostic's vector-file player).** `TEST_tbusfile` (0x1010a75c) reads a `.tbus` file line by line into (mode, word) pairs, skipping lines that start with `#`, and plays them through `fcTbusWrite` (0x1013e81c). That routine sends the routed token 0xe2 (`HP_TBUS_1`, three payload words, engine handler `mgesi_TBUS_1`, [GE.h](../ge/GE.h)), then (mode XOR 1) << 1, then the 64-bit word low half first: it stores the word to its stack frame at +0 and loads +4 (bits 31-0 on this big-endian machine) before +0 (bits 63-32). The firmware's `tbus_write_word` (`arm1.u` +0x36408) uses the same order after its mode word: the data word, then the register number << 16 ORed with data bits 32 and up. So file mode 1 travels as code 0, mode 3 as 4 and mode 2 as 6. `mgesi_TBUS_1` (`ge.u` 0x39ab) loads that first operand into address register 0x13 (0x39ac), sends the high half to the engine's bus-output address 0x1f8 (0x39b3) and the low half to 0x1f5 in a store that names register 0x13 (C = 0x13, `r176` = 2, E = 0x3f; 0x39b6). `mgesi_TbusRegWrite`, the production register write, starts with 0x1f7 and sends no mode. **Inferred:** the mode code reaches the bus with the low-half store, and a write without one defaults to the register-write mode. (The listing shows operand 2 at 0x1f8, not the mode word.)

**Established (the files' structure).** In `tbusdata.Z` (100403 mode-1, 105362 mode-3 and 53599 mode-2 words) and `aaspoke.tbus` (500, 304, 304) every run of non-register words starts with mode 3 and alternates 3, 2, 3, 2. In `tbusdata.Z` 46746 of the runs follow a register write to index 0x001e and 4753 each follow `PG_QCOLOR_2` (0x0803) or `PG_MSK` (0x0806); a typical run is 3, 2, 3, 2, 3 after a 0x001e word, and paired 3 and 2 words often share their top 12 bits (`e74f3f77db500000`, `e7400077db500000`). Index 0x001e has no kind-1 record in kpm's [raster table](../../software/diags/kpm/raster_registers.tsv), so this page cannot name it. Its 51,499 mode-1 words carry 48-bit values, and in the first five the low 32 bits all begin `0x3f2`. **Unknown:** which register these writes reach and what the values are; a published register description that lists index 0x1e would settle it. **Inferred:** modes 2 and 3 carry primitive data to the pixel generator rather than register writes, as words of a multi-word packet. Which of the two marks the first, middle or last word of a packet: **inferred** from the engine program, mode 3 closes a vertex's first 64-bit word (command, x, y and the high depth bits) and mode 2 its second (the rest of depth and the colour). Every drawing module puts output offset 4, mode 3's code, on the store of the high depth part and 6 or 7, mode 2's, on the last colour store ([software/ucode/ge_compute.md](../../software/ucode/ge_compute.md#triangle-output-udrawtris)). That matches the files' mode-3 words, whose high halves carry the command nibble. Other routes read for this: `fcTbusWrite`, `TEST_tbusfile` and its line parser (0x1010b9b4), the two vector files, `mgesi_TBUS_1` and `mgesi_TbusRegWrite` in `ge.u`. The pixel and texel paths set the mode per stored word themselves ([below](#pixel-and-texel-data-words)).

### Pixel and texel data words

Sources: `arm1.u` 6.5.30m (the output-module records in read-write data, read with the image mapping of [software/ucode/arm1.md](../../software/ucode/arm1.md)) and the `ge.u` 6.5.30m listings [mpixout.S](../../software/ucode/ge_listing/mpixout.S.lst) and [the engine pixel-output listing](../../software/ucode/ge_listing/upixout.s.lst). An output module is the last engine stage of a pixel path; its seven-word record is described in [software/ucode/arm1_functions.md](../../software/ucode/arm1_functions.md).

**Established (what the ARM writes to engine control memory 0x166-0x169).** Every path that ends in an output module (`AddOutput`, `AddOutput1Cmpnt`, `AddOutputI`, `loadShortCircuitPath`, `loadBitmapPath`) writes four words to control memory 0x166 with `WriteCram`. They are the record's pixel tag table (record word 3) when bit 0x80 of the caller's flag word is clear and its texel tag table (word 4) when it is set (`AddOutput` 0x0c0301d8-0x0c0301e4, `AddOutput1Cmpnt` 0x0c030320-0x0c03032c, `loadShortCircuitPath` 0x0c02e428-0x0c02e434). That flag word is the operation word at pixel state +8 (r8 + 0x908; `SetupGE_ShortCircuit` loads it at 0x0c02d59c). The command handlers set it as follows:

| Command | Store | Operation word | Tag table | Grade |
|---|---|---|---|---|
| draw pixels | `arm_drawpixels` 0x0c02ba74 | 0x41 | pixel | established |
| copy pixels | `arm_copypixels` 0x0c02bbf8 (video source: 0x50, 0x0c02bd88) | 0x42 | pixel | established |
| read pixels | `arm_readpixels` 0x0c02c454 (video source: 0x30) | 0x22 | pixel | established |
| draw texels | `drawtexels` 0x0c02b900 | 0x81 | texel | established |
| copy pixels to a texture | `arm_copyteximage` 0x0c02c028 (video source: 0x90) | 0x82 | texel | established |

The operation word is a firmware state value, not a host token number: 0x41 and 0x42 here are unrelated to the query and token tables ([formats/query/format.toml](../../formats/query/format.toml) uses 0x041 for a different token). Each value is a `mov` immediate stored to pixel state +8 at the address in the second column, read in the `arm1.u` listing ([software/ucode/arm1.s](../../software/ucode/arm1.s)).

**Inferred** from those values: bit 0x80 means the destination is texture memory, 0x40 the framebuffer and 0x20 the host; the low bits name the source (1 host, 2 framebuffer, 0x10 video). The four tables, read from the image:

| Table | Address | Words for 0x166, 0x167, 0x168, 0x169 | Records that use it |
|---|---|---|---|
| `ptagBig` | 0x0404c038 | 0x30006, 0x30000, 0x30006, 0x30000 | pixel paths, records with flag 1 |
| `ttagBig` | 0x0404c058 | 0x30006, 0x30004, 0x30006, 0x30004 | texel paths, records with flag 1 |
| `ptagSmall` | 0x0404c048 | 0x30000, 0x30006, 0x30000, 0x30000 | pixel paths, records with flag 0 |
| `ttagSmall` | 0x0404c068 | 0x30000, 0x30006, 0x30000, 0x30004 | texel paths, records with flag 0 |

So word 0x167 is 0x30000 on a pixel path whose record has flag 1, 0x30004 on a texel path whose record has flag 1, and 0x30006 on every path whose record has flag 0 (the `Big` and `Small` table names). The X server's pixel set-up `X_PixSetupGE` writes its own copies of the two pixel tables (0x0404da88, 0x0404da98) to 0x166 (0x0c035468-0x0c035478). The colour-table output is the one path whose word 0x167 is not a tag: `U_uLutOutput` writes eight words from 0x161, and its seventh, 16 or 12 (12 for format 7, 0x0c031620-0x0c031628), is a width for the `mmo_Lutout*` modules.

**Established (where the engine program uses them).** `mmo_Pixout_8_16` (0xa4b5-0xa4c8) reads control memory 0x161-0x169 into staging words, copies 0x166-0x169 into registers 0-3 (0xa4c3, 0xa4c5, 0xa4c6, 0xa4c7) and 0x164 into register 0x12 (0xa4c2), and starts the packing loop `uPO_8_16C` (0x284a-0x2882). Each pass of that loop reads 26 input words through address register 0x10 (D = 4 to 0x1d) and stores a result per word. Every eighth store names B = 0, 1, 2 or 3 in turn (D = 0xb, 0x13, 0x1b, then 3 after the loop), and the others name B = 0x1e. The X server's `mmo_X_pixout_8_16` loads the same four words into registers 0xf, 0xe, 0xd and 0xc (0x9cde-0x9ced) and stores its pixel pairs through B = 0xf, 0xe, 0xd, 0xc in turn (0x9d02, 0x9d0e, 0x9d1a, 0x9d26, then again). In that module register 0x12 is loaded from staging word 2 (0x9ce6), which holds word 0x164; the G = 0x12 of the form-3 word at 0x9ce0 lies outside form 3's wired fields ([ge_isa.md](../../software/ucode/ge_isa.md#fields)), so the module does not put word 0x167 in register 0x12.

**Inferred (the tag words are output addresses that carry the bus mode).** In a store, B names the address register ([ge_ops.md](../../software/ucode/ge_ops.md#input-and-output-fifo-operations)), and what makes the IR diagnostic's stores leave the engine is an address beyond its 12-bit data memory. 0x30000-0x30006 lie beyond it too. Their low bits are the three mode codes `mgesi_TBUS_1` takes ([Bus modes 2 and 3](#bus-modes-2-and-3)): 0 for mode 1, 4 for mode 3, 6 for mode 2. A texel stream through a flag-1 record therefore alternates mode 2 and mode 3, the alternation of every non-register run in the vector files, and a pixel stream alternates mode 2 and mode 1. Engine register 0x1e reads as zero ([ge_isa.md](../../software/ucode/ge_isa.md)), so a B = 0x1e store has base zero and an address inside the engine's own data memory, not a tag address: **inferred:** those are the packing loop's working stores, and only the stores through registers 0-3 (the tag words) leave on the bus. What bits 16-17 (the 3) select, what the B = 0x1e words hold, and how the four tags of a flag-0 table fall on 64-bit bus words are **unknown: no shipped software or published source depends on them** beyond the shipped engine program, which runs as read. What would settle them: a published description of the engine's bus-output port, or a bus capture of a draw-pixels command that pairs the engine's stores with the words the back-end chip receives. Routes tried: the four tables and their users in `arm1.u`, the `mpixout.S` listing and the engine pixel-output listing, `mgesi_TBUS_1`, the two vector files (no record of which engine word produced which bus word) and the `irsaudit` texture and pixel tests (CRC comparison only).

**Inferred (the data layout, from the converter words).** The record's sixth word points at a converter group (`cvmg_*`): a count and a list of words that the set-up writes to control memory 0x1c4 with `WriteCram` (for example 0x0c0301f8-0x0c030204, 0x0c03033c-0x0c030348). `U_mPixout_8_16` puts 0x1c4 in word 0x164, so register 0x12 holds the list's address, and every packing store of `uPO_8_16C` names C = 0x12 with operation M = 0x47c, unit 2's multiply paired with unit 1's clamp at zero ([ge_ops.md](../../software/ucode/ge_ops.md#operation-table)). Read as one field per input component, every list gives a consistent layout: bits 23-16 are the field width, bits 15-8 the field's lowest bit in a 64-bit word, bit 30 marks the field that completes a word, and a width of 0 drops the component. Bits 7-0 sometimes repeat the width but often do not (for example width 0x10 with 0x20, or width 32 with 1), and what they hold is **unknown** ([formats.md](../../software/ucode/formats.md)). Bit 25 is set in the short-circuit, colour-index and bitmap records and also in the float records (`RGB32_F`, `Z32_F`, `LA32_F`, `RGBA32_F`), so it does not mark integer input; its meaning is **unknown**. `cvmg_8_16_RGBA8` shows the reading: eight fields of width 8 at bits 56, 48, ..., 0 with bit 30 on the eighth, two RGBA8 pixels per word, red highest.

`AddOutput` and `AddOutput1Cmpnt` index their record tables by word +4 of the record that word +0x5c of their first argument points at (0x0c02fff4-0x0c030004). For a texel draw `commonResolve` stores the raster-bus format code from `TexFmt2TbusTableA/B` into word +4 of the record it fills (0x0c027a70-0x0c027a78, then 0x0c027d14-0x0c027d18). **Established** (the two records are the same): the path-resolve routines pass the address 0xbc bytes into their path state to `commonResolve` (`ResolveDrawPath` 0x0c0285a8, 0x0c0287c8), and the routine that fills the output stage's path state stores that same address, state + 0xbc, at word +0x5c (0x0c029e30-0x0c029e34). So word +4 of the record the output module reads is the table row `commonResolve` stored, and the row is the bus format code of [devices/ge/README.md](../ge/README.md#the-texel-format-id). The six texel-only rows 0x12-0x17 carry the names `TEX_L4`, `TEX_A4`, `TEX_LA4`, `TEX_L8`, `TEX_L12A4` and `TEX_A16`, the formats of the texel ids that map to those codes. `RGBAoutputModuleTable` (0x0404c28c) gives:

| Bus code | Converter | One 64-bit word, high bits first | Texel ids ([devices/ge/README.md](../ge/README.md#the-texel-format-id)) |
|---|---|---|---|
| 0x0 | `cvmg_2_4_RGBA12` | one pixel: R 63-52, G 51-40, B 39-28, A 27-16; bits 15-0 unused | 64, 80 |
| 0x1 | `cvmg_8_16_RGBA8` | two pixels of 8-bit R, G, B, A | 48 |
| 0x2 | `cvmg_8_16_RGB10A2` | two pixels: R 63-54, G 53-44, B 43-34, A 33-32, then the same in 31-0 | 56 |
| 0x3 | `cvmg_8_16_LA16` | two pixels of 16-bit L then 16-bit A | 32, 40 |
| 0x4 | `cvmg_8_16_Z32_1st` (three more records pick other components) | two 32-bit values | none |
| 0x5 | `cvmg_8_16_RGBA4` | four pixels of 4-bit R, G, B, A | 16 |
| 0x6 | `cvmg_8_16_RGB5A1` | four 16-bit pixels: R 15-11, G 10-6, B 5-1, A 0 of each lane | 20 |
| 0x7 | `cvmg_8_16_R5G6B5` | four 16-bit pixels: R 5, G 6, B 5 bits; alpha dropped | 24 |
| 0x8 | `cvmg_8_16_LA8` | four 16-bit lanes, L in the high byte, A in the low byte | 5, 8 |
| 0x9 | `cvmg_8_16_L16_1st` (three more records) | four 16-bit values | 13, 15 |
| 0xa | `cvmg_2_4_RGBA32` | two 32-bit components | none |
| 0xb | `cvmg_2_4_RGBA16` | one pixel of four 16-bit components | none |
| 0xc | `cvmg_2_4_RGB16` | one pixel of three 16-bit components; bits 15-0 unused | none |
| 0xe | `cvmg_8_16_RGB8` | two pixels of 8-bit R, G, B in bits 63-40 and 39-16; bits 15-0 unused | none |
| 0xf | `cvmg_32_L8_1st` (`mmo_Pixout_32`, 32 fields) | eight 8-bit values, red component only | none |
| 0x12 | `cvmg_8_16_TEX_L4` | four 16-bit lanes, L in bits 3-0 of each | 0, 2 |
| 0x13 | `cvmg_8_16_TEX_A4` | four lanes, A in bits 3-0 | 1 |
| 0x14 | `cvmg_8_16_TEX_LA4` | four lanes, L in bits 7-4, A in bits 3-0 | 3 |
| 0x15 | `cvmg_8_16_TEX_L8` | four lanes, L in bits 7-0 | 4, 6 |
| 0x16 | `cvmg_8_16_TEX_L12A4` | four lanes, L in bits 15-4, A in bits 3-0 | 12 |
| 0x17 | `cvmg_8_16_TEX_A16` | four lanes of 16-bit A | 14 |

Rows 0xd, 0x10, 0x11 and 0x18-0x19 have no module (both slots `mges_TBUS_1`, other words zero). `OneCmpntoutputModuleTable` (0x0404c564) uses the same rows for a one-component source and swaps in a four-component converter where one value fills every component (rows 4, 9, 15, 18, 19, 21 and 23). The row names match the `COMMON_IFMT` packings in [RM.h](RM.h) by name (RGBA4, RGB5A1, R5G6B5, LA8, L16, RGBA8, RGB10A2, LA16, Z32, RGBA16, RGBA12), not by number.

### Host-interface registers on the raster bus

**Established (value flow).** `arm_start_selectfeed` (0x0c022a50) reads the six `START_SELECTFEED` payload words (`A_hi`, `A_lo`, `len`, `llen`, `stride`, `snapshot`, [hip page](../hip/README.md)). It writes 0x450 = `A_hi`, 0x451 = `A_lo`, 0x453 = `len`, 0x454 = 0, 0x452 = `llen`, 0x455 = `llen` and 0x456 = `stride`. `__glkonSendPixelsToHost` writes 0x450 and 0x451 from `mem_mgr_pnum` and `mem_mgr_poff`, sets 0x452 and 0x453 to the same byte count, and zeroes 0x454, 0x455 and 0x456. `start_rdata` (0x0c0224d4) writes 0x477 = 0, 0x440 = 1, 0x463 = length, 0x464 = 0x400, 0x460 = address high, 0x461 = address low, 0x462 = length, then 0x476 = 0. `__glkonSetupPacker` (0x0c028d20) writes 0x441 through shadow slot 0x110 with a value assembled from four small fields: bits 0-1, bit 2, bits 3-5 and bit 6.

**Inferred (the names).** These are the host interface's output-DMA registers ([HIP.h](../hip/HIP.h), kpm `hip_registers.tsv`), reached by bus index rather than host offset:

| Bus index | Register | Basis |
|---|---|---|
| 0x440 | `HH_ODMA_CHANNEL` (1 bit) | set to 1 before a read-back that uses the second channel, cleared otherwise |
| 0x441 | `HH_PACK_MODE` (7 bits) | the packer setup routine writes a 7-bit value; the host register mask is 0x7f |
| 0x450-0x456 | `HH_ODMA_PNUM`, `_POFF`, `_LEN`, `_TOTAL`, `_OVER`, `_LLEN`, `_STRIDE` | the select-feedback payload lands in the order the host registers have the same fields; `OVER` is cleared |
| 0x460-0x464 | `HH_ODMA2_PNUM`, `_POFF`, `_LEN`, `_TOTAL`, `_OVER` | the read-back setup loads address, length and total, and the second channel has exactly these five registers |
| 0x476, 0x477 | 0x476: the data port of the second output-DMA channel, where a query's reply words are written (**established**, firmware routines and the client's wait; [command-table.md](../../formats/token/command-table.md)); 0x477: ends or flushes that output path (**inferred**); what a 0x477 write of 0 does, and its relation to the host flush register at host offset 0x298, is **unknown**. What would settle it: a published register description of the host interface, or a capture that reads the second channel's total and the return buffer after no 0x477 write, after 0x477 = 1 and after 0x477 = 0 | `start_rdata`, `arm_getconfig` |

The bus numbering is not the host offset divided by 8 (`HH_ODMA_PNUM` is at host offset 0x260). The order within each group follows the host order. So the first three shadow words are pack mode, output line length and output stride, which a context switch must keep for a pixel read in progress. **Established** since: kpm names shadow words 0-2 `HT_PACK_MODE`, `HT_ODMA_LLEN` and `HT_ODMA_STRIDE` ([Shadow word names](#shadow-word-names)).

### Names for the unnamed indexes

**Established.** `irsaudit` holds the raster register names as a string pool in index order (rodata around 0x101c3340). Next to each multi-word register it lists suffixed names that the kpm table lacks: `PGTFPIMP_MSLOC_1`, `PGTG_SCIS_1`, `PGTG_ZRECT_1` to `_7`, `PGTG_DRECT_1` and `_2`, `PGTG_SIZE_1` to `_3`, `PG_QCOLOR_1` and `_2`, `PG_STIPPLE_1` to `_3`, `IMP_USER_COLOR_1`, `IMP_CLEAR_COLOR_1` and `IMP_WMASK_BIT_1`. **Inferred:** suffix n is the base index + n. In seven of the ten cases the suffixed names exactly fill the gap between the base register and the next kpm-named register (`PGTG_ZRECT` 0x3fc4 plus seven reaches `PGTG_DRECT` 0x3fcc). In the other three (`PGTFPIMP_MSLOC`, `PG_STIPPLE`, `IMP_WMASK_BIT`) they stay inside the gap, which leaves 0x80e unnamed. That gives the table below. **Established** for 18 of these 22 suffixed names (all but `PG_QCOLOR_1`, `PG_QCOLOR_2`, `IMP_USER_COLOR_1` and `IMP_CLEAR_COLOR_1`, which no shadow word holds): kpm's command-name table names the shadow words with the same suffixed names, and the ARM table puts each at the base index plus the number ([Shadow word names](#shadow-word-names)). The other four stay inferred.

| Index | Name |
|---|---|
| 0x3be1 | `PGTFPIMP_MSLOC_1` |
| 0x3fc3 | `PGTG_SCIS_1` |
| 0x3fc5-0x3fcb | `PGTG_ZRECT_1`-`_7` |
| 0x3fcd, 0x3fce | `PGTG_DRECT_1`, `_2` |
| 0x3fd0-0x3fd2 | `PGTG_SIZE_1`-`_3` |
| 0x802, 0x803 | `PG_QCOLOR_1`, `_2` (4753 writes in `tbusdata.Z`; `PG_MSK` 0x806 has 9678 and `PGTG_ENABLES` 0x3fd3 has 9579, and unnamed index 0x001e has 51,499) |
| 0x80b-0x80d | `PG_STIPPLE_1`-`_3` (start-up values 0x55, 0x55, 0xff) |
| 0x1c11, 0x1c13, 0x1c15 | `IMP_USER_COLOR_1`, `IMP_CLEAR_COLOR_1`, `IMP_WMASK_BIT_1` |

The string pool is not referenced through absolute pointers in the file, so the index binding rests on order and gap counts, not on a table entry.

**Established** (the mode-1 words of `aaspoke.tbus` and `tbusdata.Z`, 6.5.30m, read for this page; the forms below do not cover every word, see the bus words paragraph above). The vector files only write: each line is a zero, the mode and the word, and none is a read or a compare (the `#crcmask` header line sets CRC compare masks, not register read-backs). A register word is the index in bits 63-48, then either the index again and a 32-bit value (the form of every suffixed register below except two) or a 48-bit value in bits 47-0. What the files send each suffixed register:

| Register | Form | Values sent |
|---|---|---|
| `PGTFPIMP_MSLOC_1` (0x3be1) | 32-bit | three values, bits set up to 0xdfefef |
| `PGTG_SCIS_1` (0x3fc3) | 32-bit | four values, up to 0x3fffbff8 |
| `PGTG_ZRECT_1`-`_5` (0x3fc5-0x3fc9) | 32-bit | 0 |
| `PGTG_ZRECT_6`, `_7` (0x3fca, 0x3fcb) | 32-bit | 0x100000 |
| `PGTG_DRECT_1`, `_2` (0x3fcd, 0x3fce) | 32-bit | 0x10 and 0 |
| `PGTG_SIZE_1`-`_3` (0x3fd0-0x3fd2) | 32-bit | up to 0x3f, 0xf and 0xf00f |
| `PG_QCOLOR_2` (0x803) | 48-bit | 0xfff000000fff, 0xfff000fff000 and 0xffffff000000 (4753 writes) |
| `PG_STIPPLE_1`-`_3` (0x80b-0x80d) | 32-bit | 0x55, 0x55, 0xff |
| `IMP_CLEAR_COLOR_1` (0x1c13) | 48-bit | 0 (twice) |
| `IMP_WMASK_BIT_1` (0x1c15) | 32-bit | 0 and 0xffffffff |

**Inferred:** the 48-bit form marks a register wider than 32 bits, so `PG_QCOLOR_2` and `IMP_CLEAR_COLOR_1` are colour words of four 12-bit fields like the base registers (the three values above fill fields at bits 0, 12, 24 and 36 with 0xfff, as `tbuRoundPoint`'s packing does), and the 32-bit-form registers hold at most 32 live bits. That raises the 0x803 and 0x1c13 bindings, which no other source names, to a fit of both width and use; `PG_QCOLOR_1` (0x802) and `IMP_USER_COLOR_1` (0x1c11) are never written in these files, so their bindings and widths stay inferred from the gap count alone. The bit boundaries inside the 32-bit registers are **unknown: no shipped software or published source depends on them**. What would settle them: a diagnostic that writes a marked pattern and reads the register back (none ships), or a published register description of the pixel generator and image processors. The index binding is settled by any register that a vector write addresses by number and a diagnostic message names in the same routine.

## The 89-word register shadow

Facts are labelled **established** (read from `arm1.u`, IRIX 6.5.30m, by [retools/tools/kona/befshadow.py](../../retools/tools/kona/befshadow.py)), **inferred** (with the reasoning) or **unknown**. The full table is [software/ucode/befshadow.tsv](../../software/ucode/befshadow.tsv).

**Established.** The ARM image holds two 89-word tables in its data, `befsh_addrs` (0x04067c0c) and `befsh_init` (0x04067d70). `init_geBefAddrs` (0x0c01fc38) sends `befsh_addrs` to the engines' data port (r9 + 0x840) one word at a time; `init_befshadow` (0x0c01fc80) does the same with `befsh_init`; both loop to count 0x59. **Inferred** from that pairing: `befsh_addrs[i]` names the raster register that shadow word i mirrors and `befsh_init[i]` is the value the table loads before the firmware's `init_*` writes. **Inferred** (the back-end chip records each routed write, [the register-write word](#the-register-write-word)): after bring-up a word holds the last value written, not its table entry, since `init_pg` writes 1 to `PG_GENERAL` (word 23) and `init_tf` writes 0x4000 to `TFP_AC` (word 80). The word sits in back-end slot 0x10 + i, index `BEF_REGSHADOW` + 0x10 + i, the address-word high half 0x110 + i ([the register-write word](#the-register-write-word)); the `shadow_reg` column of the tsv counts from 0x100 + i, the first reading of the pairing, before the high half was decoded.

**Established** (layout, word order; names where the kpm raster table has a register at that index).

| Words | Registers mirrored |
|---|---|
| 0-2 | 0x441, 0x455, 0x456: host-interface pack mode, output-DMA line length and stride (kpm names, [below](#shadow-word-names)) |
| 3-20 | 0x3fc2-0x3fd3, the combined pixel-generator and texture-generator range (`PGTG_SCIS` and `_1`, `PGTG_ZRECT` and `_1`-`_7`, `PGTG_DRECT` and `_1`-`_2`, `PGTG_SIZE` and `_1`-`_3`, `PGTG_ENABLES`; suffix names from the diagnostic, [below](#names-for-the-unnamed-indexes)) |
| 21-22 | 0x3be0, 0x3be1 (`PGTFPIMP_MSLOC`, `PGTFPIMP_MSLOC_1`) |
| 23-35 | `PG_GENERAL`, `PG_PSPEC`, `PG_BLOAT`, `PG_Z_OFF`, `PG_MSK`, `PG_WIN_OFFSET_X/Y`, `PG_SMASK`, `PG_STIPPLE`, `PG_STIPPLE_1`-`_3` (0x80b-0x80d), `PG_PRU` |
| 36-46 | `IMP_CONFIG`, `IMP_OP`, `IMP_MS`, `IMP_CLIP`, `IMP_SZ0`, `IMP_SZ1`, `IMP_DEPTH_CLEAR`, `IMP_ADDR`, `IMP_BL`, `IMP_WMASK_BIT`, `IMP_WMASK_BIT_1` (0x1c15) |
| 47 | `COMMON_IFMT` (0x3ff8) |
| 48-53 | `TGTML_TEXLD_*` and `TML_TEXLD_GLOBALOFFSET`, stored with bit 30 set (0x40007fc1-0x40007fc5, 0x40005001) |
| 54-74 | texture-memory draw registers (`TM_*`), `TGTM_*`, `TG_*` and `TFT_*` |
| 75-88 | `TFP_*`: alpha function, texture, texture environment, fog, pixel and colour format, alpha mask |

### Shadow word names

**Established** (kpm, IRIX 6.5.30m, `usr/gfx/KONA/bin/kpm`). kpm's command-name table (vaddr 0x100ba838, [software/diags/kpm/hp_commands.tsv](../../software/diags/kpm/hp_commands.tsv)) runs past the 512 tokens. Its rows 0x210-0x268 name the shadow words: row 0x210 + i is the register `befsh_addrs[i]` holds. All 89 rows agree with the ARM table. 68 names are registers of kpm's raster table at exactly that index, 18 are numbered extensions (`PGTG_SCIS_1`, `PGTG_ZRECT_1` to `_7`, `PGTG_DRECT_1` and `_2`, `PGTG_SIZE_1` to `_3`, `PGTFPIMP_MSLOC_1`, `PG_STIPPLE_1` to `_3`, `IMP_WMASK_BIT_1`) whose base is a kpm raster register and whose index is that register plus the number, and rows 0x210-0x212 name the three host-interface registers of words 0-2 (counted from the two tables with a script: 68 + 18 + 3 = 89, no row left over). Those three names (`HT_PACK_MODE`, `HT_ODMA_LLEN`, `HT_ODMA_STRIDE`) settle the reading of bus indexes 0x441, 0x455 and 0x456 [above](#host-interface-registers-on-the-raster-bus). Row 0x210 + i is also 0x100 plus the address-word high half 0x110 + i. **Inferred:** kpm indexes this table by that high half plus 0x100, so its rows 0x200-0x20f stand for slots 0x00-0x0f (indexes 0x100-0x10f); it names only slot 0x0f, as `PIXELS_STARTGEID`, the slot the `PG_NOP` address constant 0x010f087f uses.

| Shadow word | Address-word high half | kpm row | Name in kpm | Raster index | Start-up value |
|---:|---|---|---|---|---|
| 0 | 0x110 | 0x210 | `HT_PACK_MODE` | 0x0441 | 0x0 |
| 1 | 0x111 | 0x211 | `HT_ODMA_LLEN` | 0x0455 | 0x0 |
| 2 | 0x112 | 0x212 | `HT_ODMA_STRIDE` | 0x0456 | 0x0 |
| 3 | 0x113 | 0x213 | `PGTG_SCIS` | 0x3fc2 | 0x3fff8000 |
| 4 | 0x114 | 0x214 | `PGTG_SCIS_1` | 0x3fc3 | 0x3fff8000 |
| 5 | 0x115 | 0x215 | `PGTG_ZRECT` | 0x3fc4 | 0x0 |
| 6 | 0x116 | 0x216 | `PGTG_ZRECT_1` | 0x3fc5 | 0x0 |
| 7 | 0x117 | 0x217 | `PGTG_ZRECT_2` | 0x3fc6 | 0x0 |
| 8 | 0x118 | 0x218 | `PGTG_ZRECT_3` | 0x3fc7 | 0x0 |
| 9 | 0x119 | 0x219 | `PGTG_ZRECT_4` | 0x3fc8 | 0x0 |
| 10 | 0x11a | 0x21a | `PGTG_ZRECT_5` | 0x3fc9 | 0x0 |
| 11 | 0x11b | 0x21b | `PGTG_ZRECT_6` | 0x3fca | 0x100000 |
| 12 | 0x11c | 0x21c | `PGTG_ZRECT_7` | 0x3fcb | 0x100000 |
| 13 | 0x11d | 0x21d | `PGTG_DRECT` | 0x3fcc | 0xc010010 |
| 14 | 0x11e | 0x21e | `PGTG_DRECT_1` | 0x3fcd | 0x10 |
| 15 | 0x11f | 0x21f | `PGTG_DRECT_2` | 0x3fce | 0x0 |
| 16 | 0x120 | 0x220 | `PGTG_SIZE` | 0x3fcf | 0x10 |
| 17 | 0x121 | 0x221 | `PGTG_SIZE_1` | 0x3fd0 | 0x10 |
| 18 | 0x122 | 0x222 | `PGTG_SIZE_2` | 0x3fd1 | 0xf |
| 19 | 0x123 | 0x223 | `PGTG_SIZE_3` | 0x3fd2 | 0xf00f |
| 20 | 0x124 | 0x224 | `PGTG_ENABLES` | 0x3fd3 | 0xf |
| 21 | 0x125 | 0x225 | `PGTFPIMP_MSLOC` | 0x3be0 | 0xc8b640 |
| 22 | 0x126 | 0x226 | `PGTFPIMP_MSLOC_1` | 0x3be1 | 0x916f6f |
| 23 | 0x127 | 0x227 | `PG_GENERAL` | 0x0800 | 0x0 |
| 24 | 0x128 | 0x228 | `PG_PSPEC` | 0x080f | 0x100100 |
| 25 | 0x129 | 0x229 | `PG_BLOAT` | 0x0804 | 0x0 |
| 26 | 0x12a | 0x22a | `PG_Z_OFF` | 0x0805 | 0x0 |
| 27 | 0x12b | 0x22b | `PG_MSK` | 0x0806 | 0x55 |
| 28 | 0x12c | 0x22c | `PG_WIN_OFFSET_X` | 0x0807 | 0x0 |
| 29 | 0x12d | 0x22d | `PG_WIN_OFFSET_Y` | 0x0808 | 0x0 |
| 30 | 0x12e | 0x22e | `PG_SMASK` | 0x0809 | 0xffffffff |
| 31 | 0x12f | 0x22f | `PG_STIPPLE` | 0x080a | 0x0 |
| 32 | 0x130 | 0x230 | `PG_STIPPLE_1` | 0x080b | 0x55 |
| 33 | 0x131 | 0x231 | `PG_STIPPLE_2` | 0x080c | 0x55 |
| 34 | 0x132 | 0x232 | `PG_STIPPLE_3` | 0x080d | 0xff |
| 35 | 0x133 | 0x233 | `PG_PRU` | 0x0810 | 0x0 |
| 36 | 0x134 | 0x234 | `IMP_CONFIG` | 0x1c00 | 0x3c2 |
| 37 | 0x135 | 0x235 | `IMP_OP` | 0x1c02 | 0x1 |
| 38 | 0x136 | 0x236 | `IMP_MS` | 0x1c03 | 0x17f8 |
| 39 | 0x137 | 0x237 | `IMP_CLIP` | 0x1c06 | 0x0 |
| 40 | 0x138 | 0x238 | `IMP_SZ0` | 0x1c07 | 0x0 |
| 41 | 0x139 | 0x239 | `IMP_SZ1` | 0x1c08 | 0x0 |
| 42 | 0x13a | 0x23a | `IMP_DEPTH_CLEAR` | 0x1c09 | 0x0 |
| 43 | 0x13b | 0x23b | `IMP_ADDR` | 0x1c0b | 0x32212301 |
| 44 | 0x13c | 0x23c | `IMP_BL` | 0x1c0d | 0x11012 |
| 45 | 0x13d | 0x23d | `IMP_WMASK_BIT` | 0x1c14 | 0x0 |
| 46 | 0x13e | 0x23e | `IMP_WMASK_BIT_1` | 0x1c15 | 0x0 |
| 47 | 0x13f | 0x23f | `COMMON_IFMT` | 0x3ff8 | 0x0 |
| 48 | 0x140 | 0x240 | `TGTML_TEXLD_MISC` | 0x7fc5 | 0x0 |
| 49 | 0x141 | 0x241 | `TGTML_TEXLD_S1ST_RSTART` | 0x7fc3 | 0x0 |
| 50 | 0x142 | 0x242 | `TGTML_TEXLD_STSTART` | 0x7fc2 | 0x0 |
| 51 | 0x143 | 0x243 | `TGTML_TEXLD_SIZE` | 0x7fc1 | 0x0 |
| 52 | 0x144 | 0x244 | `TGTML_TEXLD_STEND` | 0x7fc4 | 0x0 |
| 53 | 0x145 | 0x245 | `TML_TEXLD_GLOBALOFFSET` | 0x5001 | 0x0 |
| 54 | 0x146 | 0x246 | `TM_DRAW_GLOBALOFFSET` | 0x101a | 0x0 |
| 55 | 0x147 | 0x247 | `TM_MEMCONF` | 0x1000 | 0x0 |
| 56 | 0x148 | 0x248 | `TGTM_TEX_SIZE` | 0x3fd5 | 0x0 |
| 57 | 0x149 | 0x249 | `TGTMTFT` | 0x3fd4 | 0x30 |
| 58 | 0x14a | 0x24a | `TG_MAP_LEVEL` | 0x0c04 | 0x0 |
| 59 | 0x14b | 0x24b | `TG_LOD_SCALEST` | 0x0c05 | 0x0 |
| 60 | 0x14c | 0x24c | `TG_LOD_SCALER` | 0x0c06 | 0x0 |
| 61 | 0x14d | 0x24d | `TGTM_DCTEX_SIZE` | 0x3fd6 | 0x0 |
| 62 | 0x14e | 0x24e | `TM_DRAW_DETAILMAP` | 0x1019 | 0x0 |
| 63 | 0x14f | 0x24f | `TM_TEX_SIZE` | 0x13d5 | 0x0 |
| 64 | 0x150 | 0x250 | `TM_DRAW_CLIP_OFFSET` | 0x1020 | 0x0 |
| 65 | 0x151 | 0x251 | `TM_DRAW_CLIP_BKPT` | 0x1021 | 0x0 |
| 66 | 0x152 | 0x252 | `TGTM_TEX_SCENTER` | 0x3fd7 | 0x0 |
| 67 | 0x153 | 0x253 | `TGTM_TEX_TCENTER` | 0x3fd8 | 0x0 |
| 68 | 0x154 | 0x254 | `TFT_SBIAS_EN` | 0x1850 | 0x0 |
| 69 | 0x155 | 0x255 | `TFT_SCALE` | 0x1851 | 0x0 |
| 70 | 0x156 | 0x256 | `TFT_BIAS` | 0x1852 | 0x0 |
| 71 | 0x157 | 0x257 | `TFT_TLUT` | 0x1853 | 0x0 |
| 72 | 0x158 | 0x258 | `TM_DRAW_SHA_AMBIENT` | 0x101e | 0x0 |
| 73 | 0x159 | 0x259 | `TM_DRAW_REDUNDANCY` | 0x101f | 0x0 |
| 74 | 0x15a | 0x25a | `TG_MISC` | 0x0c02 | 0x0 |
| 75 | 0x15b | 0x25b | `TFP_AFUNC` | 0x1407 | 0x7000 |
| 76 | 0x15c | 0x25c | `TFP_TEX` | 0x1500 | 0x0 |
| 77 | 0x15d | 0x25d | `TFP_TEV` | 0x1401 | 0x22 |
| 78 | 0x15e | 0x25e | `TFP_TEV_CC` | 0x1402 | 0x0 |
| 79 | 0x15f | 0x25f | `TFP_TEV_CC1` | 0x1413 | 0x0 |
| 80 | 0x160 | 0x260 | `TFP_AC` | 0x140e | 0x8000 |
| 81 | 0x161 | 0x261 | `TFP_FADE_MASK_LUT` | 0x140b | 0x0 |
| 82 | 0x162 | 0x262 | `TFP_FOG` | 0x1403 | 0x80000 |
| 83 | 0x163 | 0x263 | `TFP_FOG_CC` | 0x1404 | 0x0 |
| 84 | 0x164 | 0x264 | `TFP_FOG_CC1` | 0x1414 | 0x0 |
| 85 | 0x165 | 0x265 | `TFP_FOG_OFFSET` | 0x1406 | 0x0 |
| 86 | 0x166 | 0x266 | `TFP_PIX_FMT` | 0x1410 | 0x0 |
| 87 | 0x167 | 0x267 | `TFP_COLOR_FMT` | 0x140f | 0x0 |
| 88 | 0x168 | 0x268 | `TFP_AMASK` | 0x1408 | 0x0 |

**Established** (start-up values, `befsh_init`). Non-zero for words 3-4 (0x3fff8000), 11-14, 16-22, 24, 27, 30, 32-34, 36-38, 43-44, 57, 75, 77, 80 and 82; all others are zero. Examples: `PG_SMASK` 0xffffffff, `IMP_ADDR` 0x32212301, `TFP_AFUNC` 0x7000, `TFP_FOG` 0x80000. **Inferred:** a context with no saved shadow keeps these values, because `init_befshadow` runs once in `init_bef` and the load handler (tag 0x20) replaces the same 89 words.

**Established** (a bulk write form). One case of `arm_slop` (the code at 0x0c038ee4, after the "slop[1].sync gembox" test) writes all 89 registers in a loop: descriptor 0x58404800, then through the data port a word (the same one sent as the final value), then an address word of `befsh_addrs[i]` with (0x100 + i) in the high half. This is the four-store raster register write [above](#how-the-arm-firmware-writes-raster-registers).

**Inferred.** Bit 30 on words 48-53 marks registers reached by the texture-load path; the kpm table has them at the low 15 bits. The saved image's word order equals table order because the load handler checks the length 0x59 and nothing in the loader reorders words.

**Settled since.** The high half of the address word and the registers behind the unnamed indexes are read in [The register-write word](#the-register-write-word), and the first word of the write is the shadow bit mask ([The shadow bit mask](#the-shadow-bit-mask)).

**Established** (the shadow RAM, `irsaudit` 6.5.30m `TEST_befshadow` 0x1005da64 and its helpers at 0x1005e444-0x1005f110). The diagnostic tests the shadow as a 256-word RAM, with no engine in the path. For each slot s from 0 to 255 it writes the bus word (index 0x300 + s, `BEF_REGSHADOW_WRITE`) with 0x0476 in bits 47-32 and a test pattern in bits 31-0, then (0x200 + s, `BEF_REGSHADOW_READ`) with 0x0476 in bits 47-32 and zero below. After the last slot it writes 1 to board register 0x477 and waits for the output DMA (`wait_for_odma`). It then compares each returned 64-bit word, both halves, with the pattern, printing the slot, the expected and the received value. Its patterns include all ones, 0x55555555, 0xaaaaaaaa, 0xcccccccc, 0x33333333 and 0xa5a5a5a5, and separate passes walk a one and a zero through all 32 bits; one write pass puts 0x0c00 rather than 0x0476 in bits 47-32. **Inferred:** a read of slot s sends the slot's 32-bit value as a write to the register named in bits 47-32 of the read word, here 0x476, the reply port the firmware's read-back uses (`start_rdata`, [above](#host-interface-registers-on-the-raster-bus)), and 0x477 flushes the replies to the host. All 256 slots hold 32 bits. The production shadow uses slots 0x10-0x68 (index 0x110 + i for the 89 words); the slots below are plain RAM to the diagnostic.

What production software keeps in slots 0x00-0x0e is **unknown: no shipped software or published source depends on it**: the only writer of an index in 0x100-0x10f is the address word 0x010f087f (`PG_NOP` through slot 0x0f, which kpm names `PIXELS_STARTGEID`) and the `arm_slop` loop, which writes all 89 registers through index 0x100 + i (slots 0-0x58) instead of 0x110 + i. Why that one loop uses the lower base is **unknown: no shipped software or published source depends on it**: it is a debug case of the firmware's `arm_slop` handler ("slop[1].sync gembox"), and no reader restores from those slots. Routes tried: every 32-bit constant of the form 0x010NXXXX in `arm1.u` 6.5.30m (one, 0x010f087f), the immediates of `ge.u` (one, 0x10f087f), kpm's raster table (names `BEF_REGSHADOW`, `_READ`, `_WRITE`, `_BMASK` and slot 0x10f only), `irsaudit` `TEST_befshadow` (tests the RAM, not its use) and `tbuRegReset`.

The engine side of a context reload (`mges_ContextReloadFromBEF`, `ge.u` 0x6730-0x675e, [ctx_load.S listing](../../software/ucode/ge_listing/ctx_load.S.lst)) sends the mask word (index 7, 0x6736/0x673a) and `TFP_` 0x1408 (0x6737/0x6738), loads the loop count 0x59 (0x673c) and the base 0x01100000 (0x6735), and steps the address with the integer add 0x6c0 (0x6742, 0x6752) once per pass of the loop that ends at 0x6753; so it walks the 89 slots in table order. Its one sender is the ARM's `reset_imps`, which stores engine slot 188 (`gepc` + 0x2f0) to port 0x4f0 at the end of the reset (0x0c01cd1c-0x0c01cd24; [software/ucode/ge_handlers.md](../../software/ucode/ge_handlers.md)), so it reloads the raster registers after the image-processor reset, not on a context switch.

**Established** (one pass, `ge.u` 6.5.30m). The loop body is 0x6744-0x6752 and the transfer at 0x6753 (relative -0xf, condition 0x11 in group 7). Its words are six form-14 reads through register 1, which 0x6740 loads with 0x1233, with `r95` = 0x14, 0x15, 0x16 twice and F = 0x1f down to 0x1a; one move (0x6750); the count step (0x6751); and the address-word adds at 0x6752 and 0x6754 (0x6742, before the loop, makes the first). 0x6757 updates register 1 with F = 0x19. No word from 0x6744 to 0x6757, the delay slots included, names 0x1a-0x1f in A, B, C or as the sent register of the output form (`r148` bits 9-5, [ge_ops.md](../../software/ucode/ge_ops.md#the-diagnostic-programs-instruction-test)), and none stores to 0x1f4-0x1f8. The bus words come after it: an OR stored to 0x1f8 (0x6758), a form-10 store (0x6759), a register to 0x1f5 (0x675a), a form-12 store (0x675b), the closing word (0x675c) and two more stores to 0x1f5 (0x675d, 0x675e). `mges_ContextLoadBEF` (0x6775-0x6793) has the same body with base 0x03100000, except that its 0x1f8 store (0x678c) shares a word with a group-31 transfer and sits four addresses after its loop transfer (0x6788), counting the zero word at 0x678a. `mgesi_FlushRM` (0x3814-0x3816) shows the same shape: a two-word loop with its 0x1f5 stores placed after it in address order but before it in source order (lines 1164-1165 against 1167-1168).

What each pass sends besides the stepped index, and what reads registers 0x1a-0x1f, is **unknown: no shipped software or published source depends on it** beyond the shipped engine program, which runs as read. The two loops differ in where the 0x1f8 store falls against the delay slots, and the listings do not settle whether zero words count as slots, so whether that store runs once per pass or once per loop cannot be decided from the code. Routes tried: the loop body and its delay slots 0x6754-0x6757; the words after them (0x6758-0x675e); the dispatch (one caller, `reset_imps`); `mges_ContextLoadBEF` and `mgesi_FlushRM` for the same shape; the output form of [ge_isa.md](../../software/ucode/ge_isa.md#fields), whose address-register reading would need registers 0x1a-0x1f in B, which no word of either routine names; and a store elsewhere through an address register holding a bus-output address (no production word with `r219` = 3 carries an immediate in 0x1f4-0x1f8).

## Reset of the raster boards

From the ARM firmware ([software/ucode/arm1_firmware.md](../../software/ucode/arm1_firmware.md), IRIX 6.5.30m). Labels as above.

**Established** (`init_rm_board` 0x0c003de8, `reset_imps` 0x0c01cba8, `DoDGRqstResetRMBoards` 0x0c006064). At start-up `init_rm_board` configures the boards through the boundary-scan chain (`init_rm_jtag`, 939 instructions, a long list of chip register writes), then sets up the five chip types in turn: `init_pg`, `init_tf`, `init_tg`, `init_tm`, `init_imp` ([register write format above](#how-the-arm-firmware-writes-raster-registers)). It skips all of this when running in a simulator, and prints "init_rm: WARNING: got _old_ TF's" if the texture-filter chips are an old revision.

`reset_imps` resets the pixel (IMP) chips and is the only chip reset in the firmware. It acts on 10 chips per scan chain when the board type word is 2 or 6, and on 20 otherwise, which matches the netlists (`imp9` x10 on `rm8`; `imp8dc` x10 on `rm10` and `rm11`; `imp` x20 on `rm6`, `rm7` and `rmtm7`, [above](#chips-on-each-board)). Sequence: send engine handler `gepc[399]` and set bus register 0x434 to 1 without incrementing the address; wait (a bounded poll) for the engine mailbox valid flag; then for each scan chain select it, send a scan-chain soft reset (`jt_soft_reset`; it writes 0x1f to a bit-bang register, **inferred** to be five clocks of the test-mode-select line), and for each chip write the value 7 and then 0xf into chip register 0x34 with a flush after each and a delay of 2000 units between chips; delay 1,000,000 units; then read each chip back. **Inferred:** 7 asserts and 0xf releases a reset field of the chip register, because the writes come in that order with the delay between them and the whole is named `reset_imps`; the delay unit is one tick of the free-running host-interface counter that `sleep` (0x0c00437c) watches ([arm1_firmware.md](../../software/ucode/arm1_firmware.md)), **established** from the `sleep` body, so the delays are about 33-44 microseconds between chips and 17-22 milliseconds before the read-back at the counter's nominal 45-60 MHz (**inferred**: the counter's frequency is not stated anywhere read). If the mailbox flag never rises it prints "reset_imps() NO acknowledge via HA_GE_MBOX_VALID, continuing...".

`DoDGRqstResetRMBoards` is the display-generator request (command number in [software/ucode/dg_dispatch.tsv](../../software/ucode/dg_dispatch.tsv)) that does this at run time: it blanks all channels, shuts down the video requesters on each present VOC, clears two low bits of a display register, waits, calls `reset_imps`, and restarts the master VOC. What a reset does to the contents of pixel memory and to the registers of `pg`, `tg`, `tf` and `tm`, and the power-on contents of those registers, are **unknown: no shipped software or published source depends on them**. What would settle them: a published register description of the `pg`, `tg` or `tf` chips, or a read of the registers after power-on and before the firmware's `init_*` writes; no firmware path resets those four chip types, and every reader writes the registers it uses before relying on them. Routes tried: `arm1.u` 6.5.30m (`init_rm_board`, `reset_imps`, `DoDGRqstResetRMBoards`), `irsaudit` 6.5.30m `tbuRegReset` (the diagnostic's own restore values, listed above, not a power-on state), and the BIST files in `usr/diags/IR/data/` (`pg2*.tcbist`, `tg*.tcbist`, `tf1*.tcbist`, `tm1c*.tcbist`, `*.sdbist`). The BIST files are scan-chain programs: RAM and pin lists, control words, hardware and software reset steps (`tcbist_hw_rst`, `tcbist_sw_rst`), polls and pass masks. They hold no register contents.

## Primitive set-up happens in the pixel generator

The geometry engines send each primitive as per-vertex values: the triangle, line and point output modules subtract the
window origin, convert depth and scale colour, then store one vertex at a time to the bus ([software/ucode/ge_compute.md](../../software/ucode/ge_compute.md#triangle-output-udrawtris)),
with no reciprocal, edge or slope arithmetic. The diagnostic draws on the raster boards with the engines bypassed, and it
too sends only vertices. So edge and slope set-up is done by the chip that takes primitive words off the raster bus,
the pixel generator `pg` ([Data path](#data-path)). Sources: `irsaudit` (IRIX 6.5.30m, N32) and the vector file
`usr/diags/IR/data/tbusdata.Z` (same release).

- `tbVertex` (`irsaudit` 0x1013ebcc): **established**, the diagnostic's raster-bus vertex writer. It sends the code word 8
  and then four packed words through `fcGfxWrite32` (five calls at 0x1013ec54-0x1013eccc): word 1 holds a 4-bit command in bits 31-28 (its first argument,
  plus 1 << 28 when the second argument is set), x in bits 27-8 and the top 8 bits of y in bits 7-0; word 2 the low 12
  bits of y in bits 31-20 and the top 20 bits of z in bits 19-0; word 3 the low 12 bits of z, red (13 bits) in bits 19-7
  and the top 7 bits of green; word 4 the low 6 bits of green, then blue and alpha as 13-bit fields. A vertex therefore
  carries 20-bit x and y, 32-bit z and four 13-bit colour components.
- `draw_tri` (`irsaudit` 0x100cead8): **established**, draws one flat-coloured triangle through `tbVertex` from integer
  corners. Its three calls to `tbVertex` sit at 0x100cec28, 0x100cec5c and 0x100cec98. It multiplies each x and y by a global scale, adds a global x or y origin and shifts left by 8, so the 20-bit
  x and y fields are unsigned 12.8 fixed point. Depth is sent as 0xffffffff. Each colour argument is doubled before the
  call and alpha is 8191, so 8191 is full intensity in the 13-bit colour fields. The three calls carry commands 0, 0 and 6.
- `tbTextureCoord` (`irsaudit` 0x1013ecf0): **established**, sends code word 10 (loaded at 0x1013ed3c) and then four words: its three integer
  arguments in order and the bit pattern of its single-precision float argument, with no arithmetic on any of them.
- `tbTextureCoord1` (`irsaudit` 0x1013eda0): **established**, the twin of `tbTextureCoord` for the second
  texture-coordinate set (code 11 after 10): the code word it loads at 0x1013edec is 11, and the four argument words
  follow in the same order and unchanged.

**Established** (the command field, by caller): every frame-buffer write test (`myFrameBufferWriteTest2`,
`myFrameBufferWriteWords`, `smallwrite`, `TEST_imp_ie` and others) sends one vertex with command 2; every triangle
drawer (`draw_tri`, `my_draw_tri`, `draw_triz`, `TEST_tris`, `fog`, `init_tf`) sends three vertices with commands 0, 0
and 6; `tbuRoundPoint` sends 2, then 0, 0 and two vertices with command 6 and the second argument set; `TEST_rmstress`,
`draw_random_thing` and `test_prims` also use 14 and 4. In the vector file, reading each 64-bit word with its high half as
`tbVertex`'s first word, the mode-3 words of the six tests open with these command values only: `linesRus.tbus` 0, 14
and 4 (in the order 0, then 14 and 4 alternating), the triangle tests 0 and 6, `projtex.tbus` mostly 0 and 2. The fields
decode to values in range, for example 0x4751747cddcfd30a 0x100fff8000001fff: command 4, x 1873.45, y 1997.86,
red 8191, green and blue 0, alpha 8191. **Inferred:** command 2 is a one-vertex primitive, 0 a vertex that does not yet
complete one, 6 the vertex that completes a triangle, and 14 and 4 the line forms.

**Established** (the 14 packets): in `linesRus.tbus` each command-14 packet is two words that share their top byte
(0xe70ccd7395200000 then 0xe700007395200000), between the vertices of a line; they are not vertex packets in the layout
above, since their second word starts with the command nibble again.

### Set-up arithmetic: what the software fixes

No program on any release computes an edge equation or a slope for the pixel generator, so its set-up arithmetic can
only be bounded from what the drivers and the diagnostic send and from what they say they expect. The facts below are
that bound; each is labelled. Sources: `irsaudit` and `tport.bin` (IRIX 6.5.30m), `arm1.u` (6.5.30m) and the kernel
textport routines of `kona_tport.o` (6.5.30m).

**The command nibble and bit 28.** **Established:** `tbVertex` ORs its flag into bit 28, which is bit 0 of the 4-bit
command field, so the flagged forms are the odd commands: 6 with the flag set is command 7. **Established** (the three
drawers that send more than one triangle): `tp_draw_box` in `tport.bin` (+0xf0dc) sends the corners top-left,
top-right, bottom-left, bottom-right with commands 0, 0, 6 and 7; `tbuRoundPoint` (below, fan loop at 0x1015c43c-0x1015c4d0) sends the centre and the
first rim point with command 0 and every later rim point with command 7; `draw_tri` sends 0, 0, 6. **Inferred** from
requiring each drawing to cover its shape: the pixel generator keeps the two previous vertices, every 6 or 7 draws the
triangle of those two and the new vertex, command 6 then drops the older of the two (a strip) and command 7 drops the
newer (a fan). The box is covered only if its second triangle is top-right, bottom-left, bottom-right, which needs the
strip rule at the third vertex; the disc is covered only if every rim triangle keeps the centre, which needs the fan
rule at each 7. No other single rule draws both. **Established** (published, independent of the drivers): the
SIGGRAPH 97 paper *InfiniteReality: A Real-Time Graphics System* (proceedings pp. 293-302, sections 2.5 and 2.6) says
the geometry-to-raster bus carries only screen-space vertices, that its protocol "supports the OpenGL triangle strip and
triangle fan constructs", and that the fragment generator assembles the triangles and computes their parameter slopes
itself. So the pixel generator has both a strip and a fan rule on one vertex stream. That backs the reading above that
two of its triangle commands differ in which retained vertex they drop; which bit selects the fan still rests on the
two drawings, since the paper gives no encoding. What would settle it: a drawing of one triangle plus a fourth vertex sent first as command 6 and then as command 7 on the same corners, with the covered pixels read back, or a published bus-protocol description. **Inferred** (the engine program, a third witness): the multisample fan point `DrawMSTFanPnt` in `ge.u` writes the
command value per vertex, 0 for the centre and 7 in its rim loop, and the independent-triangle, point and line modules
produce 0, 0, 6 per triangle, 2 per point and 0 then 4 or 14 per line through separate command slots
([software/ucode/ge_compute.md](../../software/ucode/ge_compute.md#triangle-output-udrawtris)). GL strips and fans on that path reach the bus
as independent triangles, since the engine's decomposers split them first.

**Sub-pixel position.** **Established:** a vertex's x and y reach the bus as unsigned 12.8 fixed point (`draw_tri`,
`tp_draw_primitive` at `tport.bin` +0xef8c, which shifts integer coordinates left by 8). The multisample location
register `PGTFPIMP_MSLOC` gives each sample a 3-bit x and y ([RM.h](RM.h)); `init_pg` in `arm1.u` loads 0x007f6280,
samples at (0, 0), (2, 1), (6, 6) and (7, 3), and `irsaudit` `init_ms_loc` loads 0xc8b640, samples at (0, 0), (1, 3),
(3, 1) and (2, 6). **Established** (published): the *InfiniteReality Technical Report* (Silicon Graphics, section 7.7,
printed page 20) says every primitive is computed with 8 x 8 subpixel accuracy, 64 possible subpixel locations per
pixel, and that the raster system samples each primitive at one, four or eight of them; section 5.0 (page 11) repeats
that eight samples sit at eight of the 64 locations. That fixes the eighth-of-a-pixel grid the 3-bit `MSLOC` fields
address. **Inferred** from the two together: the vertex's 1/256 fraction is reduced to the 1/8 grid somewhere in the
pixel generator, since the report says primitives, not only samples, are computed at 8 x 8 accuracy; whether that step
truncates or rounds is not stated anywhere read. What would settle it: a capture of pixel output for two vertices whose x fractions straddle a rounding boundary of the 1/8 grid (for example 0x03 and 0x04 in 1/256 units, which truncation sends to the same eighth and rounding to different ones), or a published description of the pixel generator's set-up.

**The fill rule for rectangles.** **Established** (`kona_box` in `kona_tport.o`, 6.5.30m, +0x438; [kernel-functions.md](../../software/kernel/kernel-functions.md)): the kernel
decrements the left x and the bottom y of every filled rectangle, clamped at 0, before it sends the box to the textport.
Why it does so is **inferred**: its callers pass both corners as inclusive, which fits drawing on the pipe that leaves out
the left column and the bottom row. **Established** (`tport.bin` +0xeb70 and +0xf0dc): the textport only orders the two x and two y
values and sends the four corners unchanged, with zero fraction bits. So a strip of two triangles whose corners sit on
whole pixel coordinates x1 < x2, y1 < y2 lights columns x1 + 1 to x2 and rows y1 + 1 to y2. **Inferred:** a pixel whose
sample point lies exactly on a left or bottom edge is not drawn and one on a right or top edge is, with the sample point
at the pixel's integer coordinate; an equivalent reading puts the sample half a pixel lower and to the left with no
point ever on an edge, and the integer boxes the kernel draws cannot tell the two apart. The rounding of a start point
with nonzero fraction bits, and the rule for sloped edges, are **unknown: no shipped software or published source
depends on them**. What would settle them: a published description of the pixel generator's edge handling, or a capture of pixel output for a triangle whose corners carry nonzero fraction bits, read against the integer-corner result above. The published InfiniteReality papers and technical reports in [sources](../../references/documents/README.md) state 8 x 8 subpixel accuracy and direct plane-equation evaluation; a keyword search of their text (fraction, rounding, edge, gradient) found no rounding rule, so a settling source has to be new.

**What the diagnostic expects of lines.** Three `irsaudit` routines compute line set-up on the host. None has a call
site in this build: their addresses appear only in the symbol tables, not in the global offset table, the data or any
`jal`. They still state what the diagnostic's authors expected the pixel generator to need.

- `tbuLineWidth` (`irsaudit` at 0x1015b380, read in full): **established**, takes a float line width w and writes the 12-bit
  `PGTG_LBSIZE` field of index 0x3fd0 (the second word of `PGTG_SIZE`) as trunc(8 x (w + 2) + 1), keeping the word's
  other bits, and saves w for `tbuLineEdgePos`. The constants 2.0, 8.0 and 1.0 are read from the data at 0x101c3a20,
  0x101c3a24 and 0x101c17d0. **Inferred:** the field counts eighths of a pixel, which agrees with the sample grid above.
  The firmware never derives it from a line width: `init_tg`, `prim_init` and `x_initregs` in `arm1.u` store the
  constant 0x10 there, so whether the field is a width in eighths or a buffer size, as the `SIZE` name suggests, is
  inferred only.
- `tbuLineEdgePos` (`irsaudit` at 0x1015b478, read in full to 0x1015b590): **established**, takes a line's two end points and two
  result pointers, the end points written (x0, y0) and (x1, y1) here, and returns the point at the line's outer edge
  beside (x1, y1), using the width `tbuLineWidth` saved and the
  line mode `tbuLineStyle` saved. In mode 1 it computes the perpendicular offset: with length L = sqrt(dx² + dy²) it
  returns x1 - trunc(dy x 128w / L) and y1 + trunc(dx x 128w / L). In the other modes it offsets along the minor axis
  only: an x-major line (dy² < dx²) returns (x1, trunc(y1 + 128w)), a y-major line (trunc(x1 + 128w), y1). **Inferred:**
  since coordinates are in 1/256 pixel, 128w is half the width, so mode 1 is a line drawn as a true rectangle and the
  others are lines widened along their minor axis.
- `tbuLineStyle` (`irsaudit` at 0x1015ac48): **inferred** from its register writes and the value each debug print
  reports, checked against the masks and ORs of the `SLMASK`, `LSAMPLE` and `PRU` writes at 0x1015afd0-0x1015b07c but
  not instruction by instruction; it takes a style 0, 1 or 2 and writes the line fields of `PG_MSK`
  (0x806) and `PG_PRU` (0x810), printing each value as it goes. Style 2: line rules 105, `LMASK` 2, `SLMASK` 1,
  `LSAMPLE` 0, `PRU` 0, mode 2. Style 1: line rules 78, `LMASK` 1, `SLMASK` 0, `LSAMPLE` 2 (alpha), `PRU` 1 (line),
  mode 1, and on its first use it fills four 32-entry tables at indexes 0x880, 0x8a0, 0x8c0 and 0x8e0 with the
  same ramp, entry i = trunc((i + 0.5) x 256 / 32), 4 to 252 in steps of 8. Style 0: line rules 78, `LMASK` 2, `SLMASK`
  1, `LSAMPLE` 0, `PRU` 0, mode 0. **Inferred:** style 1 is the antialiased line, which samples coverage into alpha and
  reads the four ramps, so the `PG_PRAM` range also holds coverage tables; the line-rule codes 78 and 105 are the
  pixel generator's choice of which line ends and sides to draw, which no software spells out (**unknown**: what would settle it is a pixel capture of one line drawn under each code, or a published pixel-generator description).
- `tbuRoundPoint` (`irsaudit` at 0x1015bed8): **inferred** from the small-point path (0x1015bf54-0x1015c130), its colour write and the fan loop (0x1015c2fc-0x1015c540), which were all read.
  Every `tbRegWrite` call in the function was read too: the two enable writes, the two `PG_MSK` writes and one colour write, with no scissor write.
  Three helper calls after the colour write are not traced here. It takes a centre, a colour, an optional texture coordinate
  and a size s. In the small-point path the colour is four integers, each halved and packed into 12-bit fields at bits 0, 12, 24 and 36 of the third quad-colour word (`PG_QCOLOR_2`, index 0x803), written after the vertex (0x1015c134-0x1015c284). For s up to 3.5 it clears `PGTG_TG_ENABLE` and `PGTG_SCAN_ENABLE` in `PGTG_ENABLES` (0x3fd3) and
  `PG_MSK_TMASK`, sends one command-2 vertex and restores both registers, so with the scan converter off one vertex
  writes one pixel. Above 3.5 it draws a disc of radius r = s / 2 as a fan: the centre and the rim point
  (x + trunc(256r), y) with command 0, then rim points at angle steps of 2π / trunc(s + 3.5), each at
  (x + trunc(256r cos a), y + trunc(256r sin a)) with command 7, ending with the first rim point again. The radius is
  scaled by 256, the same 1/256 unit as the vertex fields. The disc path (size above 3.5) writes no register: it passes the colour to each `tbVertex` call.

**Why the arithmetic stays bounded, not derived.** The only expected outputs the diagnostic carries for drawing are
the gold files `irsaudit.*.gold` (6.5.30m). Each line there is a test name and the chips' running CRC signatures
(for example `r1P00` for the pixel generator, `r1I00` to `r1I0n` for the image processors), compared after a drawing by
`run_crc_testlist`. A signature can confirm a candidate rasteriser only if the signature register's polynomial, width
and the bits it samples are known; `irsaudit` reads the values through the scan chain (`collectCRC` at 0x1001eef8) and
never computes one itself, so none of them is.

**What published sources add.** **Established:** the SIGGRAPH 97 paper above (section 2.6) says scan conversion
evaluates each parameter's plane equation directly at every pixel rather than stepping an interpolating DDA as
RealityEngine did, producing up to four fragments, a 2 x 2 pixel block, per clock; with several raster boards each
fragment generator owns two-pixel-wide vertical strips of the screen (section 2.8). The technical report (section
7.6, printed pages 19-20) gives the depth buffer as 23-bit floating point or 16- and 15-bit compressed, chosen for more
uniform resolution across depth; **Inferred** from engineers' Usenet answers in comp.graphics.api.opengl (message ids
`<3281E7C3.41C6@reading.sgi.com>`, November 1996, and `<5v4cp6$11ae1@fido.asd.sgi.com>`, September 1997), which are not a manual: the
visuals offer 15, 16 and 23 depth bits because of that internal representation, and a 23-bit depth read back
reaches the host scaled to [0, 1] like any other. **Inferred:** direct plane evaluation means the set-up the pixel
generator does per triangle is three plane equations per parameter (value and x and y gradients at a reference point),
not per-edge DDA increments, and edge inclusion is a sign test of the edge functions at each sample point.

The per-edge and per-parameter coefficient widths, their rounding, the reference point and the depth and colour
gradient formats remain **unknown: no shipped software or published source depends on them**. What would settle them: a published description of the set-up arithmetic (coefficient widths, rounding and gradient formats), or a capture that pairs the raster-bus words of a triangle with the pixels the pipe produces; neither is in hand.
Routes tried: the engine output modules, `drawtri.S`, `drawlin.S` and `drawpnt.S` in `ge.u`; `tbVertex`,
`tbTextureCoord`, `draw_tri` and every `tbVertex` caller in `irsaudit`; the line and point helpers above; the six tests
in `tbusdata.Z` and `aaspoke.tbus`; the gold files; the `pg` pins and `pg2.tcbist`; the `PG_` and `PGTG_` register
comments of [RM.h](RM.h); the firmware's `init_pg`, `init_tg`, `prim_init` and `x_initregs`; the 6.5.5 headers
(`sys/kona.h` and `sys/kona_if.h`, which 6.5.30m does not install, and the Kona kernel driver header 1), which carry no raster set-up; and a search of
the SGI manuals and web mirrors for InfiniteReality sub-pixel and multisample text; the full text of
*OpenGL Performer Programmer's Guide* 007-1680-100 (its RealityEngine and InfiniteReality tuning notes and pfWindow
set-up say only that "subpixel vertex positioning" is enabled), of *OpenGL on Silicon Graphics Systems* 007-2392-003
(chapter 9 "Multisampled Lines" and "Multisampled Polygons", the InfiniteReality notes of chapter 18: lines are sampled as
rectangles centred on the segment with the line width and the segment's exact length, and a sample is written if and
only if it lies inside the exact polygon boundary, with no number format), of the SIGGRAPH 97 paper and of the
*InfiniteReality Technical Report*; the comp.sys.sgi.graphics and comp.graphics.api.opengl archives, searched for
InfiniteReality sub-pixel, rasterisation, triangle set-up, fill rule, polygon offset, depth precision, line
rasterisation, pixel centre, vertex bus and scan converter (the hits give performance figures, depth sizes and the
`glPolygonOffset` machine note that `GL_POLYGON_OFFSET_LINE` and `_POINT` are not implemented on InfiniteReality, and no
set-up arithmetic); and a second search of the 6.5.5 `sys/kona*.h` headers for sub-pixel,
slope, fraction, sample and scan terms (none). The next route is the image-processor CRC: a
signature of a clear (the gold file's `clearfb` lines), whose input is one known colour repeated, may fix the
register's polynomial, after which a one-triangle test's signature would discriminate between candidate edge rules. [raster-rules.md](raster-rules.md) records what the CRC registers cover, which gold tests carry known input, and the other raster rules.

## Moving data in and out of the raster boards

Facts are labelled as above. The raster-board connections below are from the IR diagnostic netlists (`usr/diags/IR/data/*.netmap.Z`, IRIX 6.5.30m; the net names are SGI's), read with `gzip -dc`: each line names a net and the chip pin it reaches.

**Established, negative (DMA).** No register in the kpm raster table ([RM.h](RM.h), 851 records) has "DMA" in its name, and no pin of `pg`, `tg`, `tf*`, `tm*` or `imp*` in any raster netlist is an address, a host-memory request or a bus master line. The raster chips take their commands and data from one 64-bit bus (`tbus_data[64]` with `tbus_mode[2]`) and answer on one 16-bit-per-filter readback bus; every host DMA is the host-interface chip's ([hip page](../hip/README.md)). **Inferred:** the raster boards have no DMA engine; "RM DMA" is the geometry side feeding the bus and draining the readback bus.

**Established (the readback path).** Each of the four filter chips (`tfp`..`tfs`) has `rbus_data[16]`, `rbus_sel[2]`, `rbus_req`, `rbus_rdy` and byte enables `rbus_enh_l`/`rbus_enl_l`. On `rm11` the nets are `rbrm_req` and `rbrm_sel[n]` into all four chips, and each chip's `rbus_data` lands on its own 16 bits of a 64-bit `rmrb_data` (tfs at bits 48-63, tfr 32-47, and so on). The image-processor results come back through the filters: `imptf_data[20]` carries them to each `tf` (`impa*tf_rdy`, `imp*tf_data`). The raster register that selects what is returned is `IMP_OP` bits 14-17, `READBACK` ([RM.h](RM.h)): colour index 16, red, green, blue, alpha, stencil and depth as 16-bit planes, packed RGBA8, RGB10A2, luminance-alpha 16, depth 32 and RGBA12. `TFP_TEXRB` with `FMT_B16/B32/B48` (16-, 32- and 48-bit units) and `TM_RDBK_*` do the same for texture memory. The geometry-board register path that moves the answer to the host is the "rdata" path of [arm1_firmware.md](../../software/ucode/arm1_firmware.md).

**Established (what the IR diagnostic does with a read-back).** `TEST_texread` (0x100c5d20), `TEST_readback` (0x10085fb4) and `TEST_rbstress` (0x1008459c) never unpack read-back words on the host. They set up the output DMA through the raster bus (`tbRegWrite`: `TEST_texread` writes 0x450 and 0x451 with the mapped address, 0x441 = 0x40, 0x440 = 0, 0x452 and 0x453 = 4096 bytes, `TFP_COLOR_FMT` = `TFP_PIX_FMT` = 0, and 0x477 = 1 to end), poll host-interface status with `fcPioRead32`, and judge the result by CRCs gathered over the raster chips' scan chains (`init_rm_jtag`, `set_decode_fcn`, `run_crc_testlist`). The host sees a read-back only as the image the host interface's packer writes, under `HT_PACK_MODE` (shadow word 0) and the line length and stride of shadow words 1 and 2.

The bytes of a reply on the internal read-back bus (`rbus_data`, 16 bits per filter chip, with `rbus_sel` and the byte enables) are unknown: no shipped software or published source depends on them, because every reader sees only the packed host image. What would settle it: a published description of the filter chips' read-back interface, or a logic-analyser capture of `rbus_data` against the packed image the host receives for a known frame-buffer pattern. Routes tried: the netlists (widths and byte enables only); the register names `IMP_OP`, `TFP_TEXRB`, `TM_RDBK_*`; the three `irsaudit` read-back tests above (CRC comparison, no host unpacking); the firmware's read-back paths `start_rdata`, `start_pixel_rdata` and `__glkonSendPixelsToHost` (they program the output DMA and the packer, [Host-interface registers on the raster bus](#host-interface-registers-on-the-raster-bus)); libGLcore's pixel-read path, which receives the packed image.

The four `irsaudit` tests that move data through the raster boards, each read from its own code (IRIX 6.5.30m):

- `TEST_texread` reads texture memory back through the filters and the host interface's output path.
  **Established:** it first points the output at a mapped buffer, writing board registers 0x450 and 0x451 with the address,
  register 0x441 to 0x40, register 0x440 to 0,
  both 0x452 and 0x453 to 4096 through `tbRegWrite` (calls at 0x100c6404 and 0x100c6414),
  and 0x477 = 1. After binding a generated pattern texture it sets the read-back registers in order:
  `TM_DRAW_REDUNDANCY`, then the two filter halves' `TFP_TEXRB` and `TFT_TEXRB`, all to 1,
  the start and end positions, two `TM_DNOP` writes, and last `TM_RDBK_END` = 1 at 0x100c68a8.
  It never unpacks the returned words; it compares chip CRCs with `run_crc_testlist`.
- `TEST_readback` reads the framebuffer back in each pixel format the image processors offer.
  **Established** (entry 0x10085fb4): its 63 raster writes set `IMP_CONFIG` seven times and `IMP_OP` five,
  each time with the filters' `TFP_COLOR_FMT` and `TFP_PIX_FMT` and, three times, `TFP_AE`,
  and it programs the geometry distributor with 26 writes through `arm_ged_write` before it draws.
  The result is judged by CRC, as in the texture test.
- `TEST_rbstress` loads the read-back path with a long run of pixel transfers.
  **Established** (entry 0x1008459c): it sets the pixel generator's stipple and mask words from 0x806 to 0x80d,
  the image processors' state from `IMP_CONFIG` up, the read-back rectangle `TFP_AE_RANGE` and the host packing `COMMON_IFMT`,
  then sends vertices and pixels with `tbVertex` and `tbPixel` and checks CRCs once at the end.
- `TEST_texmem` writes texture memory and draws with it, the texture-memory test of the diagnostic.
  **Established** (entry 0x1008db24): its 79 raster writes cover the load side,
  `TML_TEXLD_BASEADDR` and the four `TGTML_TEXLD_*` size and position words, the draw side
  (`TM_MEMCONF`, the base word of levels 0 and 1, `TM_DRAW_GLOBALOFFSET`,
  `TG_MAP_LEVEL`, `TGTMTFT` and the texture size),
  and the filter's texture enable `TFP_TEX`; texels go down through `tbTexel`,
  a quad is drawn with four `tbVertex` calls, and `run_crc_testlist` checks the chips.

**Established (texture and pixel loads).** Downloads are register-driven writes on the same 64-bit bus, not transfers the raster chips pull: `TGTML_TEXLD_SIZE`, `_STSTART`, `_STEND`, `_S1ST_RSTART`, `_MISC` and `TML_TEXLD_BASEADDR` describe the rectangle and address; `COMMON_IFMT` selects the host-side packing (RGBA4, BITMAP8, RGB5A1, R5G6B5, LA8, L16, I16, S16, ZC16, RGBA8, RGB10A2, LA16, Z32, RGBA16, RGBA12; [RM.h](RM.h) gives `BITMAP8` the code of RGBA4, and its bit depth is **unknown**). The host command that carries the header words is in [opengl.md](../../software/opengl/opengl.md#texel-download-header-word-7-and-the-load-scissor-bit).

## Interrupts

**Established, negative.** No pin on any raster chip in the six raster netlists (`rm6`, `rm7`, `rm8`, `rm10`, `rm11`, `tm9`) has a name containing `int`, `irq`, `err`, `fault`, `parity`, `alarm`, `ovf` or `trap`. Flow control between the chips is by ready and valid lines only: `tbus_rdy`, `tfpg_rdy` (filter to pixel generator), `tftg_rdy`, `tftm0_rdy`..`tftm7_rdy` (filter to the eight texture memories), `tgpg_scrdy_l`, `tbus_drdy`/`tbus_lrdy`, `imp*tf_rdy`, `rbus_rdy`. The kernel's raster-related events are its own: `HH_INTR_STATUS` has no raster bit ([hip page](../hip/README.md)), the GE event record covers select feedback and memory swap, and RM and kernel timeouts are software timers. **Inferred:** a raster board cannot raise an interrupt; an error (overflow, a lost token) is seen as a stall, a timeout, or in the geometry board's `BEF` counters (`BEF_PERF_COUNT*`, `BEF_DUMP`, [RM.h](RM.h)). The display interrupts come from the display-generator board ([dg page](../dg/README.md#interrupts)).

**How a raster fault shows to software.** **Established** from the readers: the kernel sees raster-bus progress only as `HH_TBUS_STATUS` bit 2 (`TBUS_ACTIVE`), which its half-second watchdog samples; with neither raster-bus nor ARM activity it reports "Pipe hung: no TBUS or ARM activity" and forces every timeout (only when `kona_full_timeouts` is 0; the shipped value is 1, see [hip](../hip/README.md#what-the-retrace-interrupt-writes-0x800228-and-0x8003a8)) ([kernel.md](../../software/kernel/kernel.md), `HH_TBUS_STATUS`). The IR diagnostic finds raster faults by comparing scan-chain CRCs (`run_crc_testlist`) and through its BIST tests (`TEST_rm_intbist`, `TEST_rm_extbist`), never by a status bit the chips raise. A finer report of what went wrong inside a raster chip is unknown: no shipped software or published source depends on it, so a model that reports nothing beyond the stall and timeout paths above matches every reader. What would settle it: a published description of the raster chips' fault handling, or an observation of a real pipe after an induced overflow. Routes tried: the six raster netlists (no error pin), the kernel interrupt and timeout code, `HH_INTR_STATUS` (no raster bit), the `irsaudit` read-back and CRC tests, the kpm register table (no raster status register).

## Context save and restore

**Established, negative.** The saved context image the ARM loads ([ge page](../ge/README.md#context-save-and-restore)) has records for the output-DMA registers, the `BEF` shadow, the engine code, external and work RAMs, ARM-side regions and the distributor registers. It has no record for the raster board: no tag stands for pixel-generator, texture or image-processor state, and the context packets the driver sends ([kona_kern.h](../../software/kernel/include/kona_kern.h)) carry no raster register. The raster side has one shadow facility, the `BEF` registers `BEF_REGSHADOW` (0x100), `_READ` (0x200), `_WRITE` (0x300) and the byte mask `BEF_REGSHADOW_BMASK` (0x7), which live on the geometry board's back-end chip, not on a raster chip; the context image holds that shadow as 89 words (tag 0x20). **Inferred:** a context load refills the shadow slots without rewriting the raster registers behind them (`mges_ContextLoadBEF`, [RM.h](RM.h) `BEF_REGSHADOW_WRITE`), and the only replay of the 89 registers to the raster chips that was found follows an image-processor reset ([the 89-word register shadow](#the-89-word-register-shadow)); whether anything else rewrites them after a context switch is **unknown: no shipped software or published source depends on it**. What would settle it: a capture of raster-bus writes across a context switch, or a read of the ARM's context-switch path for a send of the replay handler. The framebuffer and texture memory contents are not saved by the context switch but moved by the memory commands (`MEM_SWAPOUT`/`MEM_SWAPIN`, [kernel.md](../../software/kernel/kernel.md#commands-the-driver-sends)); the header's memory types are ARM, shared ARM (display lists), geometry-engine and texture memory, with no framebuffer type. The layout of the 89 words is in [the next section](#the-89-word-register-shadow).

## Host-side texture routines

The libGLcore routines behind the texture precisions and format codes of [RM.h](RM.h),
each read in the three builds of IRIX 6.5.30m that differ in code (o32, N32 and 64-bit;
the IP35 build of each ABI has the same code as the IP27 one).

- `getS0p7` turns one bicubic filter weight into the signed byte the filter table carries.
  **Established** in every build: it multiplies the float by 128, truncates toward zero,
  clamps the result to the range from -128 up to 127 and returns its low byte, with no rounding step,
  so a weight is a signed 1.7 fixed-point value.
  Read at address 0x0d965134 in IP27KONA/libGLcore.so,
  at address 0x0d9650a0 in IP27KONA32/libGLcore.so,
  and at address 0x02dc74a0 in IP27KONA64/libGLcore.so.
- `getS2p7` packs one sharpen or detail curve sample into a 10-bit mantissa and exponent code.
  **Established** in the N32 build, instruction by instruction ([curve-quantiser.md](curve-quantiser.md)); **inferred** the same in the o32 and 64-bit builds, whose routines were located but not re-read: it scales the float by 512, adds 2.0 in double precision,
  truncates and shifts right by two, clamps to plus or minus 1024 (1023 at the top),
  then halves the value while it lies outside -128 to 127, counting the halvings,
  and returns the low mantissa byte shifted left two with the count in the low two bits.
  At address 0x0d96518c in IP27KONA/libGLcore.so,
  at address 0x0d9650d0 in IP27KONA32/libGLcore.so (the one read),
  and at address 0x02dc74d0 in IP27KONA64/libGLcore.so.
- `lodBias2Scale` converts a GL level-of-detail bias into the 8-bit scale where 16 stands for one.
  **Established** in every build: for a bias b of zero or more it takes i = trunc(b) and returns (16 << i) times (1 + b - i);
  for a negative bias it takes i = trunc(1 - b) and returns (16 >> i) times (1 + b + i);
  the product is truncated, a zero result becomes 1 and anything from 256 up becomes 255.
  Read at address 0x0d967bec in IP27KONA/libGLcore.so,
  at address 0x0d967fe0 in IP27KONA32/libGLcore.so,
  and at address 0x02dca420 in IP27KONA64/libGLcore.so.
- `setSharpenFilter` switches a texture's magnification filter to sharpen in the texture mode word it keeps at +0x40.
  **Established** in every build: when the filter-table call it starts with fails, it clears bits 5-7 and writes 1 (linear);
  otherwise it writes 5 (sharpen) there and clears bits 26-27 for the mode held at +0x168,
  then sets 0x04000000 when that mode is 0x80af or 0x08000000 when it is 0x80ae,
  the colour-only or alpha-only component select of [RM.h](RM.h).
  Read at address 0x0d9665c4 in IP27KONA/libGLcore.so,
  at address 0x0d966290 in IP27KONA32/libGLcore.so,
  and at address 0x02dc86c0 in IP27KONA64/libGLcore.so.
- `__glKonGetFormatIndex` maps a GL pixel format to the format code the pipe's pixel headers carry.
  **Established** in every build: GL_COLOR_INDEX through GL_LUMINANCE_ALPHA give rows 0 to 10,
  GL_ABGR_EXT row 11 and the two CMYK formats rows 12 and 13 of a 14-word table it returns from
  (page offset 0x29f8 in the N32 build); any other format raises GL_INVALID_ENUM (0x500) and returns -1.
  Read at address 0x0d94e550 in IP27KONA/libGLcore.so,
  at address 0x0d9503d0 in IP27KONA32/libGLcore.so,
  and at address 0x02db24a0 in IP27KONA64/libGLcore.so.
- `__glKonGetTypeIndex` maps a GL pixel type to the type code, which goes to the pipe unchanged.
  **Established** in every build: GL_BYTE through GL_FLOAT give 0 to 6 by subtraction, GL_BITMAP gives 7,
  the packed types from 0x8032 to 0x8036 give 8 to 12 and those from 0x81bd to 0x81c3 give 14 to 20;
  every other type raises GL_INVALID_ENUM and returns -1, so code 13 is never produced.
  Read at address 0x0d94e600 in IP27KONA/libGLcore.so,
  at address 0x0d950480 in IP27KONA32/libGLcore.so,
  and at address 0x02db2550 in IP27KONA64/libGLcore.so.

## The diagnostic data files

Each file this page draws on, with what it holds. All are IRIX 6.5.30m, in usr/diags/IR/data.

`aaspoke.tbus` is a raster-bus vector file of 1108 lines in the form `0 m W`:
500 mode-1 register writes and 304 words each in modes 3 and 2.
**Established** from the file: its first word, 0x1c0d1c0d00011006, writes 0x00011006 to `IMP_BL`,
and its other words come in runs that open with mode 3 and then alternate.
This is the format `TEST_tbusfile` at 0x1010a75c parses, skipping comment lines.
**Inferred** from the shared name: these are the bus words of the antialiased-spoke drawing,
the test `TEST_aaspoke` at 0x101022b8 runs after looking up a data file.

`tbusdata.Z` is a compressed vector file in the same format, six test files run together.
**Established:** expanded, it holds 259364 vector lines,
with 100403 register writes in mode 1, 105362 words in mode 3
and 53599 in mode 2, and each test opens with a comment line naming its source file:
tex2d_detail.tbus, samplemask.tbus, msalpha.tbus, linesRus.tbus, projtex.tbus and fog1.tbus.
The player at 0x1010a75c skips those comment lines, so the bus sees only the words.

`rm11.netmap` is the uncompressed copy of the `rm11` netlist, byte for byte the expanded `rm11.netmap.Z`.
**Established:** 11591 lines, each a net number, a net name and one chip pin written as instance, chip type and pin bit.
Of those pins, 6600 belong to the `imp8dc` chips and 2536 to the `tm1cc` texture memories,
with the rest on the pixel generator, the texture generator and the four filters.
**Inferred** from its caller: `irsaudit` loads netlists with `read_netmap` at 0x101665d0,
called from `kt_report_pin_status`, to name the pins behind a failed test.

`pg2.tcbist` is the pixel generator's internal self-test script, 595 lines of keyword commands.
**Established:** it declares 8 RAMs by anonymous instance path with no widths,
then drives the test with 258 control writes of 36-bit patterns, 251 polls,
resets, sleeps and ten expected-result checks; its keywords are the strings `irsaudit` holds at 0x101740e0.
**Inferred** from that vocabulary and the reader's calls: `TEST_rm_intbist` at 0x100830b0
looks up a data file and parses it with `jt_read_internal_bist_info`, and this is one such file.

`tg2.qtcbist` is a short self-test script for the texture generator, 44 lines in the same keywords.
**Established:** it declares five RAMs, all in the generator's front end:
two FIFOs of the S group, two of the A group and one register FIFO.
**Inferred** from the q in its name and its size against the 8475-byte `tg2.tcbist`: the quick variant of the generator's test,
parsed like the others by the routine at 0x100160ec.

`tf1.tcbist` is the texture filter's self-test script, 387 lines.
**Established:** its 32 RAM lines fall in two halves:
17 under a `uib` block (fog tables, pixel-generator and image-processor FIFOs) and 15 under a `utd` block
(the four lookup-table RAMs, two coordinate tables, the texture-generator FIFO and eight texture-memory FIFOs).
**Inferred:** that split ties the fog registers to one half and the table registers to the other,
as [chips on each board](#chips-on-each-board) reads, and the file is parsed by the routine at 0x100160ec.

## Display and scanout from the raster boards

**Established** (`fpln_rm11_2voc_2rm_0` netmap; the other `fpln_*` netlists are the same wiring with different board counts). The framebuffer chips feed the display-generator board over a backplane bus of 160 wires: each `imp8dc` has two 8-bit video outputs `impadg_data[8]` and `impbdg_data[8]`, ten chips per `rm11` make 160 bits, and the 160 wires split into four sets of 40 that land on the four XMAP chips' `pixin[40]` (xmap0 gets wires 0-39, xmap1 40-79, xmap2 80-119, xmap3 120-159; for example `impp0_v[0]` is IMP 0's output A bit 0 and the first wire of xmap0). Display-to-framebuffer control goes back on two nets: a video request (`dgvreq`, from the display-generator board's XMAP and `fm0` to every IMP's `dgimp_data` pin, 10 chips) and a shift-enable (`dg.sact`, from `xmap0:sact` to every IMP's `dgimp_shift`). The IMP also has a video clock input `vclk`.

**Inferred:** the framebuffer chips stream pixels to the display board on request: the board asks for a line or tile, the IMPs shift out 8 bits per wire pair per clock, and the XMAPs (40 bits of pixel in, [DG netlist](../dg/README.md#the-far-side-of-the-video-controller-port)) do colour mapping and gamma. The `VOC_VDRC_*` registers of the VOC ([software/ucode/dg.md](../../software/ucode/dg.md#vof-sources-vof)) and the `vidreq` net suggest the video output chip is what issues the request. **Established** (register list): `irsaudit` (6.5.30m) carries the register table its XMAP and DAC register tests walk, `xmap_regs` (0x101ffdc0, 12 entries) and `vdac_regs` (0x101fffc0, 3 entries), each entry {name, register number, mask}. The names, numbers and masks are in [DG.h](../dg/DG.h); the four cursor registers among them match the kernel's video-controller addresses 0x100-0x103 one for one ([dg page](../dg/README.md)).

**Established** since, from the firmware's requester set-up and `irsaudit` ([dg page](../dg/README.md#the-video-requester)): the VOC reads its window in tiles of 160 pixels by 8 lines, counted in groupxels of four pixels. A line is asked for as up to three request words (START, a repeated MIDDLE, END), each holding a tile count, a groupxel count, a valid bit and, for MIDDLE, a repeat count. Each field also gets a first tile address (tile row x tiles per row + x / 160). The XMAP registers the diagnostic's table leaves out (4, 5, 8, 9, 0xa, 0x10 and the indirect ports 0x118-0x11f) are read in [dg page](../dg/README.md#xmap-registers-memories-and-the-fast-list). The transfer is 10 or 12 bits per component with optional alpha, and 12 only for RGB (`irsaudit`'s format checks). **Inferred:** each XMAP takes one 40-bit pixel per clock. A 10:10:10:10 pixel fills the 40 bits; a 12:12:12 pixel has 36 bits, and how it is packed is unknown. **Unknown: no shipped software or published source depends on it:** the bit order on the 160 wires, the packing of a 12:12:12 pixel, and how a request word on the `vidreq` net is serialised to the IMPs. Routes tried: the netlists, the firmware's requester code (`dgConfigureVideoRequester`), `irsaudit`'s video tests (which check CRC signatures, not wire values), its requester messages and the `.vof` register list.

## Pixel ownership and plane layout with several RM boards

A pipe has one, two or four RM boards; the driver turns any other count into one (`numrms` in [opengl.md](../../software/opengl/opengl.md)). This section says which board holds which pixel, what sits in each pixel's words, and how the scanout wires divide. Nothing here is read from a running board.

**Established** (published, the InfiniteReality architecture paper, sections 2.5 and 2.8; [published-sources.md](../../references/documents/published-sources.md)): each board's fragment generator owns two-pixel-wide vertical strips, and the vertex stream goes to every board, so each board sees every primitive and keeps only the fragments in its own strips.

**Established** (`usr/diags/IR/bin/irsaudit`, 6.5.30m, read in full: `screenx_to_rmx` at 0x100cef14-0x100cef50 and `screenxy_to_all` at 0x100cecdc-0x100cef10). For N boards, with integer division and the routine's signed remainder:

- owning board = (x / 2) mod N (the divide at 0x100cee58 by the board count argument);
- board-local column = (x mod 2) + ((2 * (x / (2N))) mod 80), which is exactly what `screenx_to_rmx` returns;
- row term = (y / 2) mod 40 (the divide at 0x100ced50).

**Established** (`irsaudit` 6.5.30m, `screenxy_to_all`, `pxid_permute` 0x100cef54, `pxid_to_impnum` 0x100cf050 and their tables at 0x1020a998, 0x1020a9d8 and 0x1020a9f0). With m the board-local column, row = (y / 2) mod 40, c = (m / 2) mod 8 and divisions truncating, the image engine e (0 to 79) is found as follows:

- P = {0, 2, 4, 6, 34, 32, 38, 36, 28, 30, 24, 26, 62, 60, 58, 56} and Q = {0, 3, 1, 4, 2};
- k = c mod 4, except that with one board and c >= 4 it is (c mod 4) xor 1;
- p = (P[4 (row mod 4) + k] + 40 ((row mod 8) / 4) + 8 (c / 4)) mod 80;
- t = p + (m mod 2) + 16 (m / 16) + 16 Q[row / 8];
- with one or two boards e = t mod 80; with four, start from e = t mod 40, add 40 when m >= 40, then take (e + 40) mod 80 when row mod 8 has an odd number of one bits.

The image-processor chip is B[2 (e / 8) + (e mod 2)], with B = {0, 1, 4, 5, 8, 9, 12, 13, 16, 17, 2, 3, 6, 7, 10, 11, 14, 15, 18, 19}, and the filter is (e / 2) mod 4. Evaluating this over 80 N screen columns by 80 rows gives every engine the same number of pixels for N = 1, 2 and 4. Whether a managed area or window origin shifts the phase is unknown. What would settle it: a pixel capture of one RM's output for a window at a known odd origin, or a published description of the strip decode.

**Inferred** consequence: with more than one board, ownership depends on the column alone, so a screen tile is not one board's territory. Each of a board's 80 image engines owns one 256K by 32 memory (published, the architecture paper section 2.7). That the diagnostic's engine numbering matches the chips' own is inferred.

**Established** (the plane sizes and their order, read in full from the buffer-configuration handler `arm_buffer_config`, `arm1.u` 0x0c0131a0-0x0c01364c; the layout bytes it writes are in the [arm1 functions](../../software/ucode/arm1_functions.md)). The meaning of the input flags (double buffering, stereo, overlay level, colour-index mode) is **inferred** from the sizes they select. Sizes are in words, S is the sample count, and planes follow each other in this order:

| Plane | Starts after | Words |
| --- | --- | --- |
| Colour buffers | state byte 0x1cc zero: the halfword at state offset 0x874 plus 1; 0x1cc nonzero: 0 (**inferred**: an overlay level) | one per buffer when the colour size is under 12 bits or exactly 16; otherwise (12 to 15, or above 16) buffers times 1.5, rounded up. Buffers: 1 single, 2 double, 3 single with stereo, 4 double with stereo |
| Depth | colour end | 0 without depth; 1 with no multisampling; otherwise S / 2 for 16-bit depth and 3S / 4 for 24 or 32 bits. A 1-bit stencil with no depth takes 1 |
| 8-bit stencil | depth end | max(1, S / 4) |
| 1-bit stencil | shares the depth word | 0 |
| Multisample colour | stencil end | 3S / 4 (colour under 12 bits or 16), 3S / 2 (size 12 to 15 or above 16); 0 without multisampling |
| Accumulation | multisample end | 0 without, and in colour-index mode; otherwise 3 for colour under 12 bits, 2 or 4 for 16 (by mode byte 0xcf1), 4 for sizes 12 to 15 or above 16 |
| Auxiliary | accumulation end (the end byte) | none are reserved: the layout bytes do not include them |

**Established** (`arm_buffer_config` 0x0c013470-0x0c013488): five of the six layout bytes go into the image-processor base register (`IMP_ADDR`, 0x1c0b), unmasked: the colour base at bit 0 (`CBASE`), the multisample colour base at bit 6 (`MBASE`), the stencil base at bit 13 (`SBASE`), the depth base at bit 19 (`ZBASE`) and the accumulation base at bit 25 (`ABASE`). Each field is six bits wide in kpm's list; bit 12, between `MBASE` and `SBASE`, is the mask tag select (`MTAG`). The end byte is not sent. A 1-bit stencil's base equals the depth base. The bases are word offsets within one pixel's record; the colour base includes the halfword at state offset 0x874, which lies in the window block that `arm_validate_clip` fills (**inferred**: a per-window offset). The physical address function from pixel and word offset to SDRAM row, column and bank is **unknown: no shipped software or published source depends on it**. What would settle it: a published description of the image processors' address decode, or the `imp` and `imp8dc` frame-buffer SDRAM signatures once the signature arithmetic is known ([raster-rules.md](raster-rules.md)).

**Established** (`arm_buffer_config` 0x0c0131dc-0x0c013228, `arm_drawbuffer` 0x0c013a60-0x0c013bf8, `color_pop` 0x0c014534-0x0c014620): the last of the ten payload words is read through offset 0x3c of the host-interface window (the other nine through offset 0) and stored at state byte 0x1d5, where only the draw-buffer selector reads it. **Inferred:** it is the auxiliary-buffer count, since the selector accepts enumerant 0x409 + n, n from 0 to 3, only while n is below it. For such a buffer the selector writes the colour base of `IMP_ADDR` (mask 0x3f) with the end byte and selects bank bit 1 << n, so auxiliary buffers lie after the accumulation plane. **Unknown: no shipped software or published source depends on it:** how many words an auxiliary buffer takes and where buffer n sits against buffer 0; the layout arithmetic reserves none. What would settle it: a published description of the image processors' address decode, or a read-back of an auxiliary buffer after a draw to it.

**Established** (`init_imp` 0x0c003bcc-0x0c003cb8): state byte 0xcf1, which the accumulation size above and the depth size ([raster-reference.md](raster-reference.md), row D3) test, is 2 exactly when the board-type word is 2 (Reality, `imp9`); 1 when the type is 3 to 5 and every image-processor slot of every RM reports generation 5; 3 when the type is 3 to 6 and more than ten slots per RM do; and 0 otherwise.

**Established** (the netmaps `usr/diags/IR/data/fpln_2voc.netmap.Z`, `fpln_2voc_2rm_0` and `_1`, `fpln_2voc_4rm_0` to `_3`, read for every net with an image-processor `impdg_data` pin: 160, 80 and 40 nets per board, named `fp[N]`). Scanout wires to the display boards by board count. The 160 video wires are shared out by board position, not by pixel:

| Boards | Board 0 | Board 1 | Board 2 | Board 3 |
| --- | --- | --- | --- | --- |
| 1 | wires 0-159 | | | |
| 2 | wires 0-79 | wires 80-159 | | |
| 4 | even wires 0-78 | even wires 80-158 | odd wires 1-79 | odd wires 81-159 |

Wire `fp[N]` meets pin `pixin[N mod 40]` of display mapping chip `xmap` number N / 40 (checked for all 160 wires in `fpln_2voc.netmap.Z`), so each group of 40 wires feeds one display mapping chip. The wire-to-pixel order within a board is unknown. The chip pin widths are in [software/diags/netmap_chips.tsv](../../software/diags/netmap_chips.tsv).

**Inferred:** the pixel budget that the driver computes ([opengl.md](../../software/opengl/opengl.md), `vfmtResolvePixelDepth`) is per-pixel memory in 32-bit words. A pixel holds 64, 32, 16, 8 or 4 words (2048, 1024, 512, 256 or 128 bits) for the five thresholds, which the firmware names Extra-Large, Large, Medium and Small for the first four and Extra-Small (board set 2 only) for 4 ([display channels](../dg/display-channels.md)). The area counted is the allocated size, whose width is rounded up to a multiple of 160 and height to a multiple of 8 ([framebuffer depth](../../platforms/ir/framebuffer-depth-and-visuals.md#what-a-combination-holds)). Worked case: one board at 1280 by 1024 gives 20,971,520 words over 1,310,720 pixels, which is 16 words or 512 bits per pixel, the figure the architecture paper gives (its section 2 overview). Two boards double the pixel count at the same depth, or double the words per pixel.

**Inferred:** a texture write or clip-map update reaches every board, so the boards' texture bytes stay equal, and a texture allocation fails at one board's capacity, not N times it. Texture memory is still one copy per board, so no texture rule depends on N.

**Unknown: no shipped software or published source depends on it:** which board a texture read-back comes from; the phase of the screen-to-board mapping under a managed area; the wire-to-pixel order on the scanout bus. What would settle them: a published description of the raster boards' strip and scanout decode, or a capture of the scanout wires against a known frame-buffer pattern.

## What the published manuals add

Board configurations, memory sizes and a few texture-memory rules from SGI's manuals and datasheets. Labels follow [published-sources.md](../../references/documents/published-sources.md); page numbers are PDF page indexes of the stored copies ([references/documents/](../../references/documents/README.md)). Display-side figures are in [dg page](../dg/README.md#what-the-published-manuals-add).

### Board sets and pipe configurations

- **Board set per product (established, published).** An InfiniteReality pipe is a GE board (one per pipe), one, two or four RM boards that carry the raster manager and the texture memory (called RM/TM or "RM plus TM" in the guides), and a DG5 (one per pipe) (007-4525-001 PDF p. 2). The Onyx2 Reality set is the cheaper alternative: its GE board is the basic version and it uses the RM8; installing an RM8 and an RM/TM in one system makes graphics malfunction (007-3454-005 PDF p. 46). This agrees with the netlist split above (`rm8` against `rm6`/`rm7`/`rmtm7`). The hardware developer handbook's hinv table lists InfiniteReality for Onyx as "4 GEs, RM6", InfiniteReality2 for Onyx as "4 GEs, RM7", the Onyx2 board set as GE14 with RM7/TM7 or RM8, and Reality for Onyx2 as "2 GEs, RM8" (hardware-developer-handbook-2.0 PDF p. 85, 274-275). The Onyx2 technical report (source 3 of the published-sources file) says the opposite assignment for RM7 and RM9; the two are compared under [open questions](../../questions/README.md).
- **Upgrade generations (established, published).** InfiniteReality3 on an Onyx2 needs IRIX 6.5.7 (007-3784-001 PDF p. 1). An InfiniteReality4 pipe is a GE16-4, a DG5 with at least two channels and the RM11; as an upgrade it needs IRIX 6.5.17, and it replaces the GE, DG and RM boards at the pipe-component level (007-4525-001 PDF p. 4). Against InfiniteReality3, texture memory goes from 256 MB to 1024 MB per pipe and raster memory (the frame buffer) from 80 MB to 2.5 GB per RM11 board (same page; the IR4 datasheet repeats 1 GB and 2.5 GB per RM, 10 GB per four-RM pipe). The netlists `rm10` and `rm11` carry the same ten `imp8dc` chips and belong to the IR4 board (set 6; `gfxinfo` prints RM11 for the RM10 board with a TM9); how ten image-processor chips hold 2.5 GB is not answered by either document. **Inferred** (the external-memory bit lists `imp8_256Kx16.sdbist` and `imp8d_16Mx16.sdbist`, [data-files.md](../../software/diags/data-files.md)): the first-generation image processor `imp` has four 32-bit memory groups with 10 address bits each on a part named 256Kx16, which is two 256K-word 16-bit parts, 1 MB, per group, so 4 MB per chip and 80 MB for the 20 chips of an `rm6` or `rm7`, the published 80 MB. Read the same way, `imp8dc` has eight 32-bit groups with 15 address bits each on a part named 16Mx16, which is 64 MB per group, 512 MB per chip and 5 GB for the ten chips of an `rm10` or `rm11`: twice the published 2.5 GB. The driver settles the capacity but not the chip arithmetic. `vfmtResolvePixelDepth` (`kona.so` 0x4278c0) divides RM count x 5 x 2^22 by the allocated pixel count for every board set except 2 and 6, half of that for set 2, and RM count x 5 x 2^27 for set 6; `vfmtActualHWToKonaTarget` (0x428070) maps the configuration record's board-set word (the word at stack 56) to that class (0 to 0, 2 to 2, 6 to 3, anything else to 1). Taking the budget as 32-bit words, 5 x 2^22 words is exactly 80 MiB, the published figure for the other sets, and the set-6 budget is 32 times that, exactly 2.5 GiB. So **established** that the driver budgets 2.5 GiB per RM for an RM11 pipe, not 5 GB and not a halved figure, and **inferred** (the 32-bit unit rests on the 80 MiB match) that this is the memory the board carries. Set 5 (IR3) is an RM9 board that `gfxinfo` prints as RM10; no netlist is held for it, its capture lists twenty image processors, and it gets the 80 MiB budget that twenty 4 MiB chips match ([board parts](../../platforms/ir/board-parts-by-generation.md)). The 5 GB from the test bit list is what ten `imp8dc` chips can address; the populated amount is a property of the board, **unknown** beyond the two figures. What would settle it: an RM10 board's populated SDRAM count from a `gfxinfo` or `hinv` capture of an IR4 pipe, or the board's parts list. No `imp` test-control script is shipped in `usr/diags/IR/data` to count populated groups.
- **How many RM boards (established, published).** A graphics module (rack, Onyx 3000 G-brick, Onyx 350 module) holds two pipes: the first with up to four RM boards (six slots: GE, four RM, DG), the second with up to two (four slots). The Onyx2 deskside holds one pipe of one or two RM boards. A Ktown2 board sits between the pipes in the 11 slots (007-4525-001 PDF p. 3, 007-4264-002 PDF p. 58-60, 007-4632-001 PDF p. 116-118, 007-3454-005 PDF p. 46, 3000 family reference guide PDF p. 13). The Onyx 3000 owner's guide reverses this in two sentences, its feature list (PDF p. 28) and the Onyx 3200 requirements (PDF p. 40): "the first pipe has one or two RMs, and the second pipe has one, two, or four." **Established** (published, slot arithmetic) that those sentences are an error. The same guide's slot text (PDF p. 57) counts six rightmost slots for pipe 0 (GE, one, two or four RM, DG) and four leftmost slots for pipe 1 (GE, one or two RM, DG). Every pipe has one GE and one DG (007-4525-001 PDF p. 2), so a four-slot pipe has room for two RM boards and cannot hold four. Five other statements say pipe 0, the one beside six slots, takes the four: the IR4 addendum to this guide (007-4525-001 PDF p. 3), the Onyx 300 guide twice (007-4509-002 PDF p. 37, 125), the family reference guide and the Onyx 350 guide (007-4632-001 PDF p. 118). The shipped `ircombine` (6.5.30) offers the three counts 1, 2 and 4 in one "Number of RMs" menu of its hardware form, with no pipe index: the callbacks `oneRM`, `twoRM` and `fourRM` (0x10056550, 0x10056640, 0x100563e0) store 1, 2 and 4 into the form's hardware description (the word at +4 of the record at +120 of the form), and no string in `ircombine`, `setmon` or `gfxinfo` names a per-pipe RM limit. The later revision of 007-4264 that would show whether the guide corrected the sentence is not among the manuals held, so the correction itself is **unknown**. Up to 16 pipes per system: Onyx2 multirack up to 16 pipes and 128 processors, Onyx 3000 up to two G-bricks of two pipes per graphics rack, 8 pipes on the Onyx 3400 and 16 on the Onyx 3800 (007-3457-005 and the product guide, specs/sgi-1073-onyx2-product-guide-1999-06.pdf PDF p. 3; 3000 family reference guide PDF p. 13).
- **Deskside enclosure (established, published; narrower than a general rule).** The Onyx2 deskside guide says the Reality and InfiniteReality2 graphics board sets are compatible only with Onyx2 product midplanes and may not be installed in any other SGI system (007-3454-005 PDF p. 25). The note names only Reality and IR2. The guide predates IR3 and IR4, so it says nothing about a deskside IR3 or IR4. PDF p. 26 says the graphics board set uses XIO slot 4 and that there is no functional XIO connection below slot 3. The IR4 addendum (007-4525-001 PDF pp. 1-3) does list the Onyx2 deskside among the systems its upgrade is for, with the deskside limit of one pipe of up to two RM boards, and describes the new pipe as the GE16-4, a DG5-2 or better and the RM11 (it does not name the RM10; the netlist table above has both). **So the answer to "may a GE16-4 and RM10 or RM11 set sit on the deskside 4P1G5 midplane, with the pipe in the graphics XIO slot and no Ktown" is: published yes for the IR4 set on the deskside in general (established, published); no software refuses it (established, below), and the node PROM accepts it (established for the IRIX 6.5.7 PROM source, inferred for the 6.5.30 images, which are binary only).** The RM10 as such is not named by a deskside document; no public deskside IR3 or IR4 inventory (a `hinv` of one) was found, so whether SGI shipped or validated that exact RM10 pairing on the deskside is **unknown**; a deskside `hinv -vm` or the revision of the deskside owner's guide that covers IR4 would settle it.
- **Enclosure in the software (established, string search; not repeated here).** A string search of the kernel objects (`usr/cpu/sysgen/IP27boot/kona.a` members, `gfx.o`, `rrm.o`) and of `usr/gfx/gfxinit`, `ircombine`, `setmon`, `startgfx`, `gfxtopology` and `usr/gfx/KONA/bin/ireeprom` finds none of "deskside", "midplane", "4P1G5", "chassis" or "rack". Nothing in that set refuses a pipe by enclosure. `gfxtopology` parses Ktown records but does not refuse on them. The search was run on the 6.5.30m files under `root/`, which are not checked in; with `root/` populated, `strings -a FILE | grep -i` repeats it. `gfxtopology` is a Perl script whose only refusal is "not supported on this platform".
- **Graphics classes in the node PROM (established for the IRIX 6.5.7 PROM source; strings only for 6.5.30).** The 6.5.30 node PROM images contain the strings `kona`, `mgras` and `odsy`, "unknown_gfx", "Warning: Unknown GFX board (0x%x) at Module %M Slot %d" and "Note: Found gfx widget with unknown subsystem" (IP27 image `ip27prom.img`, SHA-256 prefix `0dbd5d5f`; IP35 image `ip35prom.img`, prefix `d74b4b7e`). The IRIX 6.5.7 node PROM's discovery code gives the rule those strings belong to: the widget's part number picks the class (the XG part 0xc102 is the "kona" graphics class, the MGRAS host-interface part is "mgras", anything else is "unknown_gfx" with the warning), and an XG whose subsystem field is non-zero is not graphics (the "unknown subsystem" note). It reads no GE or RM board identity and no enclosure, so a GE16-4 with any RM is accepted as long as the XG widget answers with part 0xc102 and subsystem 0 ([PROM classifier](../xg/prom-classifier.md#what-the-prom-needs-to-make-a-pipes-record)). That code is **established** for 6.5.7; the 6.5.30 images were not read in code (**inferred** the same).
- **Calligraphic lights (established, published).** Each RM/TM assembly has a 68-pin connector near the top that is reserved for calligraphic light support and is not a SCSI port (007-3454-005 PDF p. 46, 007-4264-002 PDF p. 58). No software read here drives it.
- **Frame buffer per RM (established, published).** 80 MB per RM board in the Onyx2 InfiniteReality2: one RM gives 80 MB, two 160 MB, four 320 MB (product guide PDF p. 3). The deskside has one pipe with up to two RM boards and 64 MB of texture memory. The Reality deskside tops out at 80 MB. This agrees with the Kilgard paper's chip count (source 5: 20 image-processor chips of four 1 MB cores is 80 MB) and with `imp` x20 on `rm6` and `rm7` above.
- **Pixels and bits per pixel (established, published).** The image-quality paper gives 2.62, 5.24 and 10.48 million pixels for a pipe with one, two and four RM boards (specs/sgi-onyx2-image-quality-whitepaper-20000613.html); the Onyx2 specifications page gives 256 to 2048 bits per pixel for InfiniteReality2 (128 to 512 for Reality), 48-bit RGBA colour, 24-bit floating-point Z, 16 overlay planes and eight-sample anti-aliasing (four for Reality) (specs/sgidepot-onyx2-tech-specs.html); the InfiniteReality4 datasheet gives 8.3 million pixels per pipe, 4 or 8 samples chosen from a 64-element grid with per-pixel sample variation, up to 192 GB/s of internal bandwidth per pipe, a 1.6 GB/s XIO channel per pipe and a 336 MB/s texture download (specs/sgi-3353-infinitereality4-datasheet.pdf PDF p. 2). The first-generation report's 256 to 1024 bits per pixel (source 2) is the lower generation. The eight-of-64 sample statement is the same one as sources 2 and 3 and does not move the set-up questions. **Established** (`arm1.u` 6.5.30m, `arm_cleardepth` 0x0c01465c, read to the end at 0x0c014794): the raster's depth word for a pipe whose depth width (state-block byte 0x1d2) is nonzero and below 32 is a floating-point code of a fraction in [0, 1). The handler turns the clear depth (a double) into a 32-bit fraction, saturating to all ones at 1.0 and above, counts its leading one bits up to 14 (the loop at 0x0c01470c-0x0c014720 shifts left while the top bit is set and stops at 14, so a fraction near 1.0 has a large count and a saturated one has 14), shifts them out, and drops the zero bit that ended the run unless the count reached 14 (the `teq r2, #0xe` at 0x0c014724). The count goes in bits 31-28 of the word. The mantissa then comes from the top of the shifted fraction: with the multisample-capable byte (0x1d1) clear, 11 bits at 27-17 and 8 bits at 15-8 (0x0c014760-0x0c014778), taken from bits 31-21 and 20-13 of the shifted fraction, 19 contiguous mantissa bits; with it set, 12 bits at 27-16 and the same 8 bits at 7-0 (both fields hold bit 20 of the shifted fraction, so the distinct mantissa is again 19 bits) and 0xf000 set (0x0c01473c-0x0c014758). Either way the code is a 4-bit count of leading ones and 19 distinct mantissa bits, 23 bits, and in the first layout it fills bits 31-8 (24 bits, with bit 16 unused). The depth width byte at 0x1d2 is read from the configuration stream and rounded up to a multiple of 8 (0x0c01322c-0x0c013238), so 23 bits of depth is held in a 24-bit slot. That agrees with the 23-bit floating depth of the first-generation report (source 2) and the 15, 16 and 23 depth bits the visuals offer, and gives the sheet's "24-bit floating-point Z" its meaning: **inferred** that the sheet names the 24-bit storage word and not 24 significant bits. A 32-bit buffer takes the clear depth as a raw double pair instead (0x0c014694). **Unknown:** the conversion of window z to this code on the draw path (unit-1 operation 0x7e, which no test fixes) and the span converters' read-back of it. What would settle it: the engine netlist's definition of operation 0x7e, or the raster depth word read back for a window z whose fraction is known, compared with this code for the same fraction (hardware proposal first).

### Texture memory

- **Sizes (established, published).** Boards come with 16, 64, 256 or 1024 MB of texture memory per pipe (OpenGL Performer Programmer's Guide PDF p. 657); an Onyx2 InfiniteReality2 deskside has 64 MB and a 16-pipe multirack system 1 GB in total (product guide PDF p. 3).
- **Two banks (established, published).** Texture memory is divided into two equal banks and each adjacent MIP level, clip-mapped or not, is placed in opposite banks, which limits the memory clip-mapping can use (OpenGL Performer Programmer's Guide PDF p. 657). **Inferred:** this is the "two banks (B0, B1)" of the `TM_DRAW_TEXMAP_3DM_*` indexes in [RM.h](RM.h), whose comment already says the two carry the even and odd levels; the manual gives the rule, not the register. The eight-bank scheme of the patent in source 8 is the earlier design.
- **Texel size (established, published).** The smallest texel the hardware supports is 16 bits and formats take 16 or 32 bits, nothing between, so an 8-8-8 RGB texture takes 32 bits per texel; the texture-select extension packs several textures into one memory image to use the space (OpenGL on Silicon Graphics Systems, 007-2392-003 PDF p. 235; Performer guide PDF p. 657). Agrees with the 16-bit units (`FMT_B16`/`B32`/`B48`) of the texture read-back registers [above](#moving-data-in-and-out-of-the-raster-boards).
- **Texture colour tables (established, published).** A 4K-entry area of 12-bit entries is reserved for texture colour tables; applications can use four 1K-entry tables, two 2K-entry tables or one 4K-entry table, and only some combinations with texture formats are valid (007-2392-003 PDF p. 213). No register read here is labelled as the colour-table area; the manual gives the size, not the registers.
- **Clip-maps (established, published).** The hardware can address a region of at most 32K x 32K texels (16 levels) of a clip-map even though a virtual clip-map may reach 8M x 8M (24 levels); the maximum active area is therefore 32K x 32K, and a tile should be small enough to cover about 16K texels at its finest level so that a 32K x 32K good region remains (Performer guide PDF p. 643, 647). This bounds the 15-bit centre fields (`TGTM_TEX_SCENTER`, `TGTM_TEX_TCENTER`) and the 4-bit break point of `TM_DRAW_CLIP_BKPT` (16 levels) in [RM.h](RM.h). **Established** (`arm1.u` 6.5.30m): the four-bit size fields are base-2 logarithms. The two packers that build them, `PixRM_TextureLoadSetup` (loops at 0x0c036688-0x0c0366f8, for `TGTML_TEXLD_SIZE`) and `SetupRM_TextureBind` (0x0c036810-0x0c036884, for `TGTM_TEX_SIZE`), shift each dimension right until it is 1 or less and count the shifts: field = floor(log2(size)), with r only counted when the target word is 0x806f (the 3D texture target). So a field of 15 stands for an edge of 32768 texels, which is where the published 32K bound lands. **Inferred** for `TGTM_DCTEX_SIZE` clip size (bits 8-11, [RM.h](RM.h)): the host builds it in the N32 `libGLcore.so` from the texture object word at +408, which a file-local routine (0xd96ff70-0xd9700c8) sets to the same floor(log2) (the helper at 0xd96caa0, which halves its argument and counts) of the word at +8 of the first populated level record; that the word is the level's edge is not checked, so the clip-size field is log2 by the same convention but not by a read of the record layout.
- **Perspective and multisample extras (established, published).** InfiniteReality light points of up to 100 multisamples keep their sample count across pixels (Performer guide PDF p. 796); the image-quality paper lists 12-bit pipeline precision, 16-bit luminance through texture and a 12-bit gamma LUT input (specs/sgi-onyx2-image-quality-whitepaper-20000613.html).

### Host link

See [xg page](../xg/README.md#what-the-published-manuals-add) for the Ktown2 link, the N-brick and the bandwidth figures.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Register map](behaviour.md#register-map); definitions in [RM.h](RM.h); index names in [names for the unnamed indexes](#names-for-the-unnamed-indexes) |
| reset values | [Reset of the raster boards](#reset-of-the-raster-boards); start-up values in [the 89-word register shadow](#the-89-word-register-shadow) |
| bring-up sequence | [Bring-up sequence](behaviour.md#bring-up-sequence); chip resets in [Reset of the raster boards](#reset-of-the-raster-boards) |
| interrupts | [Interrupts](#interrupts) |
| DMA and descriptor formats | [Moving data in and out of the raster boards](#moving-data-in-and-out-of-the-raster-boards); formats in [the register-write word](#the-register-write-word) and [pixel and texel data words](#pixel-and-texel-data-words) |
| byte order | [Byte order](behaviour.md#byte-order) |
| error behaviour | [How a raster fault shows to software](#interrupts) |
| timing and ordering | [Timing and ordering](behaviour.md#timing-and-ordering) |
| revision differences | [Revision differences](behaviour.md#revision-differences); chips per board in [chips on each board](#chips-on-each-board) |
| software expectations | [Software expectations](behaviour.md#software-expectations); [host-side texture routines](#host-side-texture-routines) |
| pixel formats and arithmetic | [Pixel and texel data words](#pixel-and-texel-data-words); [planes in a pixel](memory-layout.md#planes-in-a-pixel); [raster-reference.md](raster-reference.md#the-table) |
| algorithms | [Primitive set-up happens in the pixel generator](#primitive-set-up-happens-in-the-pixel-generator); [pixel ownership](memory-layout.md#pixel-ownership); [clear-depth word](memory-layout.md#clear-depth-word); [raster-rules.md](raster-rules.md) |
| errata and driver workarounds | [Errata and driver workarounds](behaviour.md#errata-and-driver-workarounds) |
| board wiring | [Board wiring](behaviour.md#board-wiring); pin groups in [data path](#data-path) |

Checklist: complete

## Used by

- [InfiniteReality (KONA) architecture overview](../../platforms/ir/architecture.md)
- [Diagnostic data, format files and installed tools](../../software/diags/data-files.md)
- [The IR diagnostic: `irsaudit` function reference](../../software/diags/irsaudit.md)
- [`libGLcore`: function reference by source file](../../software/opengl/libglcore.md)
- [OpenGL driver: context, buffer configuration and display commands](../../software/opengl/opengl.md)
- [How the ARM firmware (arm1.u) is built and what each token handler does](../../software/ucode/arm1_firmware.md)
- [ARM firmware (arm1.u) functions and data, one entry per symbol](../../software/ucode/arm1_functions.md)
- [Geometry-engine microcode files](../../software/ucode/ge.md)
- [What the geometry-engine routines compute](../../software/ucode/ge_compute.md)
- [Operation codes of the geometry-engine program](../../software/ucode/ge_ops.md)
- [Geometry-engine commands read one by one](../../software/ucode/geif_commands.md)

## Cold read

Last read at e67353d017f2 on 2026-12-24: 14 gaps fixed, 20 hardware-only, 15 model approximations listed below. Partial: the guard-band bias for a real window; whether anything but the post-reset replay rewrites the raster registers after a context switch; how the exp and exp2 fog modes differ and the fog table's conversion constants; the float-to-12-bit step of the blend constant colour; whether libGLcore splits draw-pixels wider than 4095; whether the `fog`, `rm_crc_tri` and `rm_crc_pgtest` tests send fractional vertices; what the three untraced helper calls in `tbuRoundPoint` do.

- Vertices snap from 1/256 to 1/8 pixel to nearest, ties up.
- The single sample sits at the pixel's integer corner; left and bottom edges are out, right and top in.
- Depth is a 32-bit fixed-point fraction, not the board's leading-ones floating or compressed word.
- 13-bit colour narrows by rounding to nearest.
- Blend products round to nearest in 13-bit units.
- Raster dither is off.
- Stencil increment and decrement saturate.
- Fog is evaluated per fragment, not from the 12-bit table by depth.
- Fragment operations run in OpenGL's order, and blend and logic op both apply when both are on.
- Multisample colour is the mean of the samples, with no per-sample alpha.
- Alpha-to-mask covers the first round(alpha x samples) samples, not the fade table's fill order.
- Smoothed coverage is scaled into alpha from exact area (points from an 8 x 8 sample grid), not from the line ramps.
- Aliased lines are drawn as rectangles and wide points as squares or discs.
- Texture filtering uses 8-bit weights, LOD from the 2 x 2 quad, and q/w as the fourth word.
- An auxiliary buffer takes the words of one colour buffer.
