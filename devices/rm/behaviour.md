# Raster manager boards: behaviour reference

The parts of the raster manager (RM) and texture memory (TM) contract that [README.md](README.md) does not put under their own heading: how the register space is laid out, start-up order, byte order, ordering rules, board generations, what software expects, driver workarounds and board wiring. Grades are the repository's: **established**, **observed**, **software expectation**, **inferred**, **approximation** and **unknown**. **Established** means read in full from the file named: a netlist or pin list, a published manual, paper or data sheet, or a shipped program. **Software expectation** means what shipped software (kernel, firmware, X server, microcode, diagnostics, headers, IRIX source) does or assumes, taken as the contract drivers rely on; it is not a statement about the chips, and the same reading is established as to what the program does ([README](README.md)). Memory layout across several RM boards is in [memory-layout.md](memory-layout.md).

## Register map

Registers are named by a 15-bit index on the raster bus, which the host never addresses directly. The definitions are in [RM.h](RM.h) (851 records from the pipe-manager tool's decode table, `usr/gfx/KONA/bin/kpm` 6.5.30m). There is no `registers.toml` for this unit; the header is the reference.

### Index blocks

**Software expectation** (kpm table; the chip binding of each prefix is **inferred**, see [chips on each board](README.md#chips-on-each-board)). Values are up to 48 bits wide ([the register-write word](README.md#the-register-write-word)); some registers are several words long, named `_1` to `_7` ([names for the unnamed indexes](README.md#names-for-the-unnamed-indexes)).

| Prefix | Index range | Chip(s) | Holds |
|---|---|---|---|
| `PG_` | 0x800-0x880 | pixel generator | flat shading, quad colour, bloat, z offset, point, line and triangle masks, window offset, sample mask, stipple (three more words), line width and PRU words, parameter RAM (0x880-0x8ff in the diagnostic's vector files) |
| `PGTG_` | 0x3fc2-0x3fd3 | pixel and texture generator | scissor, z and draw rectangles, size words, enables |
| `PGTFPIMP_` | 0x3be0-0x3be1 | pixel generator, filters, image processors | multisample sample locations |
| `TG_` | 0xc00-0xc06 | texture generator | map levels, LOD scale for s and t, LOD scale for r |
| `TGTMTFT` | 0x3fd4 | generator, memories, filters | texture mode word |
| `TGTM_` | 0x3fd5-0x3fd8 | texture generator and memory | texture size, centre, clip size |
| `TM_` | 0x1000-0x13d5 | texture memory | memory configuration, base words of two-map and 3D-mip levels, cube-map and detail-map words, global offset, clip offset and break point, read-back range, load and draw ids |
| `TML_`, `TGTML_` | 0x5000-0x53ff, 0x7fc0-0x7fc5 | texture memory, texture generator | download base address, size, start and end, miscellany word with the load-scissor enable |
| `TFP_` | 0x1401-0x153f | texture filters, pixel half | texture environment, constant colours, fog mode and table, alpha function and mask, alpha-to-mask tables, pixel and colour format, read-back range |
| `TFT_` | 0x1800-0x1858 | texture filters, texture half | sharpen and detail curves, bicubic weights, texture look-up table, scale and bias |
| `IMP_` | 0x1c00-0x1c3f | image processors | pixel configuration, operation word, multisample, clip, stencil, depth, depth clear, bank bases, blend and logic op, clear colours, write masks |
| `COMMON_` | 0x3ff0-0x3ff8 | common block | debug, flush, start, stop, framebuffer-enable, primitive-id and stall registers, and `COMMON_IFMT`, host pixel packing |
| `BEF_` | 0x1-0x300 | geometry board back-end chip | register shadow, byte mask, performance counters (below) |
| board registers | 0x400-0x477 | host interface | pack mode and output DMA ([host-interface registers](README.md#host-interface-registers-on-the-raster-bus)) |

Which chip answers each combined index beyond what its letters name is **unknown: no shipped software or published source depends on it** ([README](README.md#chips-on-each-board)). One value is not a register of this space at all: the retrace sequence number, which the firmware sends to board index 0x420 ([swap and retrace completion](../../platforms/ir/swap-and-retrace-completion.md)).

### Fields by function

**Software expectation** as the kpm table's data; that they describe the physical chips is **inferred**. Where the host library builds the same bits, the right column says whether it agrees.

| Quantity | Field in the raster table | Host library encoding |
|---|---|---|
| Texture mode, storage | bits 0-1: 2D, 3D, 3D mipmapped, bicubic | none |
| Minification filter | bits 2-4: nearest, linear, bicubic, then the four nearest/linear mipmap combinations | none |
| Magnification filter | bits 5-7: nearest, linear, bicubic, detail add, detail modulate, sharpen | sharpen is native selector 5; agrees |
| Shadow compare | bits 10-11: off, greater-or-equal, less-or-equal | comparison code 1 or 2; agrees |
| Texel format | bits 14-20, codes below | none |
| Filter components | bits 26-27: all, colour, alpha, LOD zero | filter bits 26-27; agrees |
| LOD scale per axis | three 8-bit fields | one byte per axis, 16 is one; agrees |
| Minimum and maximum level | two 10-bit fields | none |
| Bicubic taps | four 8-bit fields per word | signed bytes; agrees |
| Sharpen and detail samples | four 10-bit fields over 40 bits | ten-bit codes, four per word pair; agrees |
| Texture scale and bias | four 8-bit fields each, red highest | four bytes, red most significant; agrees |
| Shadow ambient | 6 bits | 0 to 63; agrees |
| Texture look-up table entry | four 12-bit components, 10-bit address, 1 to 3 components | none |
| Environment and fog constant colours | 12 bits per component | none |
| Texture-memory address | 24 bits (21 + 3) per map or level; 20-bit load and draw ids | none |
| Download box | 16-bit s and t start and end, 11-bit r start, 4-bit log2 sizes, 2-bit texel size, load scissor, 2-bit target bank, tiling kind | header words, see [RM.h](RM.h) |
| Clip-map centre | 15 bits per axis; clip size 4 bits, LOD offset 10 bits | none |
| Frame-buffer colour | 12 bits per component; pixel sizes small to extra large; depth 16, 20, 24 or 32 bits; stencil 1 or 8 bits | none |

**Texel format codes** (texture mode word bits 14-20; **software expectation** as kpm's named values): luminance, alpha and intensity at 4, 8, 12 and 16 bits take codes 0-2, 4-6, 9-11 and 13-15; luminance-alpha 4+4 is 3, 8+8 is 8, 12+4 is 12, 12+12 is 0x20 and 16+16 is 0x28; RGBA 4444 is 0x10, 5551 is 0x14, 565 is 0x18, 8888 is 0x30, 10-10-10-2 is 0x38, RGB 12 is 0x40 and RGBA 12 is 0x50. The code-to-bus-format map is in [pixel and texel data words](README.md#pixel-and-texel-data-words).

### Back-end chip bus indexes

**Software expectation** from the engine program's context code (`ge.u` 6.5.30m, [software/ucode/ge_handlers.md](../../software/ucode/ge_handlers.md)). The geometry board's back-end chip answers these indexes on the raster bus; they sit beside the raster registers but belong to that chip.

| Index | Role | Context switch |
|---|---|---|
| 1 | dump | |
| 2 | performance count, all | read, not restored |
| 3 | performance count, drawing | saved and restored |
| 6 | mailbox | saved and restored |
| 7 | shadow bit mask | |
| 0x100 + s | shadow slot s | |
| 0x200 + s | read shadow slot s | |
| 0x300 + s | write shadow slot s | |

The shadow RAM is 256 words in the diagnostic's test; production code uses 89 slots from 0x110 ([the 89-word register shadow](README.md#the-89-word-register-shadow)).

### Shadow word roles

The name, index and start-up value of each of the 89 shadow words are in [the 89-word register shadow](README.md#the-89-word-register-shadow); the role of each word, its fields and the host tokens that write it are in [the shadow word map](../ge/ge-shadow-words.md). Points that need stating once (field encodings from the kpm table; roles **inferred** unless said):

- Word 42 is **software expectation** as the depth clear value: the clear-depth handler stores it after converting to the compressed depth format, depth pop and the accumulation clear reload it, and the clear-stencil handler writes the stencil clear value into the same word, shifted up ([clear-depth word](memory-layout.md#clear-depth-word)).
- Words 3 and 4 start with the minimum at 0 and the maximum at 0x7fff, the full 15-bit range. Words 5-12 are rectangle set-up: six 32-bit words and two 28-bit slopes; only the slopes start non-zero (0x100000), and their fixed-point format is **unknown: no shipped software or published source depends on it**.
- Words 21 and 22 hold the sample positions: samples 0-3 are (0, 0), (1, 3), (3, 1), (2, 6) (the diagnostic's own values, also the start-up value of word 21) and samples 4-7 are (7, 5), (5, 7), (6, 2), (4, 4) in 3-bit units, which appear only as the start-up value of word 22. `init_pg` then writes word 21 as (0, 0), (2, 1), (6, 6), (7, 3) ([sub-pixel position](README.md#set-up-arithmetic-what-the-software-fixes)).
- Word 44 starts with the logic-op field at 9 and the enable off; the table gives that value no meaning, so the field encoding is **unknown**. Word 38 starts with optimisation field 1; the table names values 0, 2 and 3 only, so value 1 is **unknown**. Both would be settled by a diagnostic write of those values read against the kpm field names.
- A host token is attributed to a word only where its ARM handler loads the word's address constant; a word reached by passing operands to an engine routine (the alpha function, word 75) shows no token although a host token drives it.

## Bring-up sequence

**Software expectation** (`arm1.u` 6.5.30m, [arm1_firmware.md](../../software/ucode/arm1_firmware.md), [arm1_functions.md](../../software/ucode/arm1_functions.md); the register values are in [how the ARM firmware writes raster registers](README.md#how-the-arm-firmware-writes-raster-registers)). The ARM firmware brings the raster boards up once, after the geometry board and before the display board:

1. The geometry-board set-up has already loaded the back-end chip's shadow with its start-up values (`init_bef`, `init_befshadow`).
2. `init_rm_board` runs only when the simulator bit is clear; in a simulator it prints a skip message and returns. It first calls `init_rm_jtag` to configure the boards over the scan chains: it prints that a configuration without texture memory is unsupported, picks the image-processor routine from the board type (shortest for type 2, the 0x39-chip variant for type 6, the longest otherwise), writes four support chips per board and then every image-processor chip (10 or 20 per board).
3. It then sets each chip type in a fixed order: `init_pg`, `init_tf`, `init_tg`, `init_tm`, `init_imp`.
   - `init_pg` writes `PG_` 0x800, 0x80f and 0x806, then `PGTFPIMP_MSLOC` and its second word, and finishes with a write of 1 to `COMMON_PRIMID` (0x3ff6).
   - `init_tf` writes `TFP_PIX_FMT` (0x1410) = 0 and `TFP_AC` (0x140e) = 0x4000, then the alpha-to-mask tables `TFP_A2M_LUT0` (0x1409) and `TFP_A2M_LUT1` (0x140a).
   - `init_tg` writes 0x3fcf-0x3fd3.
   - `init_tm` reads the identification words of the eight texture-memory chips on each board. If all share one generation and the board type is 1 or 3 to 5, it writes `TM_TM1A_COMPAT` (0x1023) = 1 and `TML_TM1A_COMPAT` (0x5004) = 0; if the generations are mixed it prints a down-revision warning. The firmware prints "got _old_ TF's" when the filter chips are an old revision.
   - `init_imp` writes `TFP_AMASK` (0x1408), writes about a dozen `IMP_` registers, derives a small mode number from the image-processor generation count and board type and stores it in state byte 0xcf1 ([what the byte means](README.md#pixel-ownership-and-plane-layout-with-several-rm-boards)), and, when every chip matches, writes 0x30000000 to `IMP_BL`.
4. The image processors' own reset (`reset_imps`) is separate and is described under [reset of the raster boards](README.md#reset-of-the-raster-boards).
5. `init_dg_board` and the pipe-sync handshake (`check_pipe_sync`) follow.

Per window and per context, set-up repeats through the buffer-configuration handler, which writes the plane bases and sizes ([planes in a pixel](memory-layout.md#planes-in-a-pixel)). **Unknown:** whether a chip other than the image processors holds its start-up values after power-on, before these writes; no shipped software reads one back. It would be settled by a published register description of the pixel generator, texture generator or filter.

## Byte order

- The raster bus carries 64-bit words with a 2-bit mode ([data path](README.md#data-path)). **Software expectation** ([the register-write word](README.md#the-register-write-word)): the register index is bits 62-48 and a 48-bit value bits 47-0.
- **Software expectation** (`irsaudit` 6.5.30m): the diagnostic's register write sends three 32-bit FIFO words: the code 5, then the index and the high 16 value bits, then the low 32 value bits. Its vector-file player sends the 64-bit word with bits 31-0 before bits 63-32, because the host is big-endian and it loads the two halves from the stack in memory order ([bus modes 2 and 3](README.md#bus-modes-2-and-3)).
- **Established** (read-back bus, netlist `rm11`): each filter chip drives 16 bits of the 64-bit read-back bus, the last filter on bits 48-63 and the one before it on 32-47; the other two follow in order (**inferred**). What the bytes of a reply mean on that bus is **unknown: no shipped software or published source depends on it** ([the readback path](README.md#moving-data-in-and-out-of-the-raster-boards)).
- **Software expectation**: pixel and texel words on the bus put the first pixel in the highest bits and the colour components high to low in R, G, B, A order ([pixel and texel data words](README.md#pixel-and-texel-data-words)). Texture scale and bias are four bytes with red most significant; filter and format tables in `libGLcore` are big-endian words.
- The host sees pixels only as a packed image the host interface writes, under the pack-mode, line-length and stride registers; byte order of that image on a non-big-endian host is the host interface's lane and `SYS_END` rule ([xg byte order](../xg/README.md#byte-order-lanes-and-sys_end)).

## Timing and ordering

**Established, negative.** No clock rate or latency of a raster chip is given by any shipped software, the netlists or the held papers and technical reports, which give fill rates instead (last bullet below). **Unknown:** the bus and chip clocks; they would be settled by a published timing figure for the raster chips. What is fixed is order.

- **Stream order.** Raster-register writes and primitive words travel on one 64-bit bus and are taken in the order sent. A register write is two bus words: the shadow bit mask to index 7, then the register word ([the shadow bit mask](README.md#the-shadow-bit-mask)). Runs of primitive data alternate mode 3 and mode 2 ([bus modes 2 and 3](README.md#bus-modes-2-and-3)).
- **Flow control.** Chips talk by ready and valid lines only (`tbus_rdy`, `tfpg_rdy`, `tftg_rdy`, `tftm0_rdy` to `tftm7_rdy`, `tgpg_scrdy_l`, `rbus_rdy`; **software expectation**, [interrupts](README.md#interrupts)). No raster chip has an error pin (negative over the six raster netlists, [interrupts](README.md#interrupts)).
- **Texture load against draw.** Loads and draws carry 20-bit ids: `TML_SYNC_IDLOAD` with `TM_SYNC_WAITLOAD`, and `TM_SYNC_IDDRAW` with `TML_SYNC_WAITDRAW` ([RM.h](RM.h)). **Software expectation:** a draw waits for the load whose id it names, and a load waits for the last draw id. The registers are in the diagnostic's table (software expectation); the intent is from the published papers.
- **Sample order.** The stencil and depth tests precede blend, which precedes the logic op (**inferred**, from a first-generation slide set; [raster-reference.md](raster-reference.md), row D6).
- **Read-back order (software expectation).** `TEST_texread` sets `TM_DRAW_REDUNDANCY`, then `TFP_TEXRB` and `TFT_TEXRB` to 1, then the start and end positions, two `TM_DNOP` writes, and finishes with `TM_RDBK_END` ([data movement](README.md#moving-data-in-and-out-of-the-raster-boards)). A pixel read first programs the output DMA (board registers 0x440-0x477), then the draw commands produce the data, then the finish command posts the remaining byte count.
- **Drain.** `glFinish` reaches the raster boards through the engine handler `mgesi_FlushRM` (`ge.u` 0x380b), which the finish and flush handlers and `reset_imps` all send. The whole routine was read; that it drains the raster chips by pushing words through the image processors, filters and pixel generator, waiting after each, is **inferred** ([ge_compute.md](../../software/ucode/ge_compute.md)).
- **Reset timing.** The image-processor reset waits on the engine mailbox with a bounded poll, then delays 2000 units between chips and 1,000,000 units before the read-back; the unit is one host-interface counter tick, about 33-44 microseconds and 17-22 milliseconds at its nominal 45-60 MHz (**inferred**; [reset of the raster boards](README.md#reset-of-the-raster-boards)).
- **Throughput (published).** Scan conversion produces up to four fragments (a 2 x 2 block) per clock; bicubic and a few other filters run at half rate (SIGGRAPH 1997 paper section 2.6; Onyx2 technical report sections 7.9.2-7.9.3). Fill rates: 830 Mpixel/s non-depth-buffered and 710 Mpixel/s depth-buffered, textured and antialiased, with four RMs (SIGGRAPH 1997 paper, Table 2); a 960 Mpixel/s peak (Hot Chips 8, the texture-memory slide); 1.29 G pixels/s of 8-subsample fill per IR4 pipe (IR4 datasheet). These are first-generation or marketing figures and do not give a chip clock.
- **Swap.** The retrace sequence number goes down the raster bus in stream order, so it is reached after earlier raster work ([swap and retrace completion](../../platforms/ir/swap-and-retrace-completion.md)).

## Revision differences

**Software expectation** (board set numbers from `gfxinit` and the start-up screen of `tport.bin`, 6.5.30m; chip counts are established from the diagnostic netlists; [chips on each board](README.md#chips-on-each-board), [IR4 against IR3](../../platforms/ir/ir4-against-ir3.md), [IR2E and IR3 products](../../platforms/ir/ir2e-ir3-products.md)). Board set 0 is InfiniteReality, 1 and 3 InfiniteReality2, 2 Reality, 4 InfiniteReality2E, 5 InfiniteReality3, 6 InfiniteReality4; set 3 is never stored.

| | IR (set 0) | Reality (set 2) | IR2 (set 1) | IR3 (set 5) | IR4 (set 6) | IR2E (set 4) |
|---|---|---|---|---|---|---|
| RM board | RM6 | RM8 | RM7 (or RM9) | RM9 board with a TM8 (`gfxinfo` prints RM10) | RM10 board with a TM9 (printed RM11) | RM9 (030-1402) |
| Image processors per RM | 20 `imp` | 10 `imp9` | 20 `imp` | 20 | 10 `imp8dc` | 20 (inferred) |
| Image-processor ports | 4 x 32-bit, 10-bit address | 2 x 16-bit, 12-bit | as IR | not held | 8 x 32-bit, 15-bit | as IR (inferred) |
| Texture chips | 8 `tm` | 8 `tm1c` | 8 `tm` (netlist `tm7`) | TM8, no netlist held | 8 `tm1cc` (netlist `tm9`) | 8 `tm` (TM7-64, inferred) |
| Texture DRAM address | 14 bits | 14 bits | 14 bits | not held | 15 bits | 14 bits (inferred) |
| Texture memory per RM | 16 or 64 MB | 16 or 64 MB | 64 MB | 256 MB | 1024 MB | 64 MB (RM9-64) |
| Frame buffer per RM | 80 MB | 40 MB (inferred) | 80 MB | 80 MB | up to 2.5 GB | 80 MB (inferred) |
| Raster-memory budget per RM, 32-bit words | 5 x 2^22 | half of that | 5 x 2^22 | 5 x 2^22 | 5 x 2^27 | 5 x 2^22 (same class as IR2) |
| Texture size code in the slot word | 1 or 2 | 1 or 2 | 2 | 4 | 6 | 2 (inferred) |
| Kernel board name | `KONA` (IP19), `KONAT` (IP21), `KONAS` (IP25) | `KONAL` | `KONAL` | `KONAL` or `KONAD` | `KONAD` | not held |

The IR2E column rests on the board-set decode and a product table and `hinv` capture, with no IR2E `gfxinfo` or netlist ([IR2E and IR3 products](../../platforms/ir/ir2e-ir3-products.md#124-product-rows)): the set, RM9 part number and 64 MB are established, the rest **inferred**; its RM identity word differs from IR3's, so the firmware does not map it to set 5. The grades: chip counts and netlists established; the board-set-to-product mapping, the 80 MB per RM unit and the 32-bit word unit **inferred** from published figures; the IR3 chip counts come from a published capture, not a netlist; Reality's 40 MB is **inferred** from its halved budget and the published 80 MB limit of a two-RM Reality deskside ([what the published manuals add](README.md#what-the-published-manuals-add)). No netlist is held for the IR3 board: `rm10` (10 `imp8dc`) is the IR4 board's, and IR3 has twenty image processors.

**What does not differ (software expectation, negative, over the 6.5.30m kernel, `gfxinit`, X modules and GL libraries):** one register set serves every board set; the only host-visible IR4 difference found is a probe value at attach. The firmware is one `arm1.u` for all. **Unknown:** register-level differences between RM7, RM9, RM10 and RM11 and between the two image-processor generations (field widths of `IMP_` registers on `imp8dc`, 14 against 15 texture address bits). They would be settled by an IRIX release built for IR3 and IR4 (6.5.7 or 6.5.17) read for its raster register writes, or by a published register description. **Observed** (the 6.5.0 base-media `arm1.u` disassembled and compared with the 6.5.30m one): `init_pg`, `init_tf`, `init_tg` and the `IMP_` constants are identical. `init_tm`, `init_imp` and `reset_imps` differ only in the board types they accept: 6.5.30m adds types 4 and 5 for the texture memory, types 3-5 and 3-6 for the image processors, and type 6 in the reset; the `config_imp8d_jtag` routine exists only in 6.5.30m. The comparison still to make is against a 6.5.7 or 6.5.17 `arm1.u`, which is not held (the reference install is 6.5.30m, which knows sets 4 to 6 and shows no register difference among them, [IR2E and IR3 products](../../platforms/ir/ir2e-ir3-products.md#q7-register-or-rendering-differences-between-ir2-ir2e-and-ir3)); a Library search for them found no IRIX 6.5.7 or 6.5.17 media.

The scan-chain registers of chip types 0x35 to 0x39 (`pg2b`, `tg2`, `tm1c`, `tf1c`, `imp8d`) are behind the ARM ([IR4 against IR3](../../platforms/ir/ir4-against-ir3.md)). Board sets and the RM counts allowed per pipe: [board sets and pipe configurations](README.md#board-sets-and-pipe-configurations). Mixing Reality and InfiniteReality RM boards malfunctions (published, 007-3454-005).

## Software expectations

What each shipped program does with the raster boards, for anyone writing a host driver or implementing a board:

- **The host never touches the raster bus.** The kernel driver sees raster progress only as `HH_TBUS_STATUS` bit 2 and a configuration record with the RM count ([interrupts](README.md#interrupts), [kernel.md](../../software/kernel/kernel.md)). The driver turns any RM count other than 1, 2 or 4 into 1 (`numrms`). Everything else reaches the raster chips as FIFO tokens that the ARM firmware and the engine program turn into raster-bus writes ([software/ucode/arm1.md](../../software/ucode/arm1.md)).
- **`libGLcore` and the X modules** build the texture mode word, texture-load headers (token 0x174, 20 header words; pixel draws token 0x3a, 8 words), filter tables (token 0x17e, 33 words) and the plane layout request, with the encodings in [RM.h](RM.h) and [host-side texture routines](README.md#host-side-texture-routines). The pixel-depth class comes from the RM count and managed-area size ([capacity](memory-layout.md#capacity-and-the-per-pixel-budget)). The GL dither switch only sets a flag that no raster register receives ([raster-reference.md](raster-reference.md), row G1).
- **The ARM firmware** sets the registers listed under [bring-up](#bring-up-sequence), keeps the 89-word shadow and does not save raster state in a context ([context save and restore](README.md#context-save-and-restore)).
- **`irsaudit`** writes any raster register through `tbRegWrite`, plays vector files and compares chip CRC signatures ([raster-rules.md](raster-rules.md)); its restore values are its own, not reset state.
- **The pipe-manager tool kpm** decodes raster registers by name and field.
- **Linux, OpenBSD, GXemul and the node PROMs** do not drive the raster boards; the PROM's rectangle fill sends four corners ([non-IRIX driver](../../platforms/ir/non-irix-driver.md)).

## Errata and driver workarounds

No published or shipped errata list for the RM boards is held: the published errata sheet (007-3784-001) covers the IR3 upgrade, not chip faults. The driver-side adaptations the shipped software shows:

- **Rectangle fill.** The kernel decrements the left x and bottom y of every filled rectangle, clamped at 0, before sending it; read as an adaptation to a board that leaves out the left column and bottom row (**inferred**, [fill rule](README.md#set-up-arithmetic-what-the-software-fixes)).
- **Down-revision parts.** The firmware prints a warning for old texture-filter chips and for mixed texture-memory generations, and writes the texture-memory board registers only when the generations match.
- **Sharpen without a table slot.** The host falls back from sharpen to linear magnification when no filter-table slot is free ([host-side texture routines](README.md#host-side-texture-routines)).
- **Clear depth.** The firmware's fraction conversion subtracts one, so a clear depth of 0.5 becomes 0x7fffffff, not 0x80000000 ([clear-depth word](memory-layout.md#clear-depth-word)).
- **Token 0x175** (texture-load set-up) is a bare return in the firmware: the pipe ignores whatever a library sends (`arm1.u` 0x0c025134, **software expectation**).
- **Extra word.** The 33rd word of a filter-table record is never sent to the chips (`sendTexTable`, 0x0c02539c, **software expectation**).
- **Polygon offset in line and point modes.** A newsgroup note says `GL_POLYGON_OFFSET_LINE` and `_POINT` are not implemented on InfiniteReality. The 6.5.30m firmware and engine program contradict it for polygons drawn in line or point mode: each has its own enable and the non-fill triangle module sends the depth offset when it is set (**established**, [polygon offset in line and point modes](../../formats/token/fog-polymode-smoothing.md#polygon-offset-in-line-and-point-modes)). Line and point primitives take no offset, which is what the GL capability means. The note is therefore **rejected** for this release; whether an earlier release or board lacked it is **unknown** (no earlier firmware is held).
- **Wide draw-pixels.** An engineer's newsgroup statement says `glDrawPixels` wider than 4K draws wrongly with no GL error, from a pixel counter in the RM. **Inferred** to fit: the destination-rectangle width and start fields of `PGTG_DRECT` are 12 bits, so 4095 is the largest width that register can carry ([RM.h](RM.h)). Whether the driver splits wider images is **unknown**; what would settle it is a draw of a 4097-pixel-wide image on a real pipe, or the draw-pixels path in `libGLcore` read for a width split.
- **Firmware debug path.** One case of `arm_slop` writes all 89 shadow registers through index 0x100 + i; no restore path reads them back ([the 89-word register shadow](README.md#the-89-word-register-shadow)).

**Unknown:** chip-level errata and the reason for the debug path; they would be settled by an SGI field-service or hardware release-notes document for the RM6-RM11 boards.

## Board wiring

**Established** (diagnostic netlists, IRIX 6.5.30m, [software/diags/netmap_chips.tsv](../../software/diags/netmap_chips.tsv)). The pin groups between chips are in [data path](README.md#data-path); the scanout wires to the display board and how they are shared out by RM position are in [pixel ownership and plane layout](README.md#pixel-ownership-and-plane-layout-with-several-rm-boards). Beyond those:

- **Interrupt pins.** None. No raster chip has a pin named for an interrupt, error, parity or overflow ([interrupts](README.md#interrupts)); the host interface chip's status register has no raster bit.
- **GPIO and strap pins.** No general-purpose pin. The non-bus pins are clocks (`bclk`, `rclk`, `iclk`, DRAM and frame-buffer clocks), `pll_reset` and `pll_test` on the pixel and texture generators, image processors and texture memories, `io_off_l` on the pixel generator, and a 4-bit `bd_id` on the image processors and texture memories. What drives `bd_id` is **unknown**; it would be settled by a board schematic or by the diagnostic's pin-status report naming the net. Chips are configured through scan chains (`init_rm_jtag`; 10 or 20 image-processor chips per chain) and register writes.
- **Read-back bus.** Each filter chip has `rbus_data[16]`, `rbus_sel[2]`, `rbus_req`, `rbus_rdy` and two byte enables; on `rm11` the four chips share `rbrm_req` and `rbrm_sel` and together form the 64-bit `rmrb_data`.
- **Video.** Each `imp8dc` has two 8-bit video outputs and the display board returns a request to every image-processor and a shift enable from the first mapping chip; the image processors also take a video clock.
- **Calligraphic connector.** Each RM/TM assembly has a 68-pin connector near the top, reserved for calligraphic light support and not a SCSI port (published, 007-3454-005 PDF p. 46); no software read drives it.
- **Boards per slot.** A graphics module holds one pipe with up to four RM boards and a second with up to two; an Onyx2 deskside holds one pipe of one or two ([what the published manuals add](README.md#what-the-published-manuals-add)).
