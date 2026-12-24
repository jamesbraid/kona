# xmap

XMAP direct registers, indirect-memory ports and the words written through them.

Source: back-end definitions table, formats/token/command-table.md sections 6.3, 6.4 and 7.1 to 7.5.

The values are in [registers.toml](registers.toml), each graded and sourced, and the generated reference page is [registers.md](registers.md).

Also called: the XMAP chips `xmap0` to `xmap3` of the display-generator board (netlist and boundary-scan name `xmap8_chip_type`), the display-generator mapping chip (kernel header field `id.dg.xmap[0]`), the colour-map, gamma and display-id chip. The diagnostic's register names are `XMAP_CURSOR_CHAN_ID`, `_GLYPH_BASE`, `_POS` and `_ENABLES` for registers 0-3. The cursor it draws is the "XMAP cursor" (the other is the DAC cursor, [dac](../dac/README.md)). Software reaches XMAP register n at display-bus address 0x100 + n ([display-bus window](../dg/README.md#the-firmwares-display-bus-window)).

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Registers and indirect memories](#registers-and-indirect-memories) |
| reset values | [Start-up values](#start-up-values) |
| bring-up sequence | [Load sequences and ordering](#load-sequences-and-ordering) |
| interrupts | Not applicable: the chip has no interrupt pin in the board netlist (the display interrupts come from the video output chips and the bridge, [dg interrupts](../dg/README.md#interrupts)) |
| DMA and descriptor formats | Not applicable: the chip is a register and memory slave on the display bus; its tables are loaded by register writes ([load sequences](#load-sequences-and-ordering)) |
| byte order | [Words and byte order](#words-and-byte-order) |
| error behaviour | [Error behaviour](#error-behaviour) |
| timing and ordering | [Load sequences and ordering](#load-sequences-and-ordering) |
| revision differences | [Revision differences](#revision-differences) |
| software expectations | [Software expectations](#software-expectations) |
| pixel formats and arithmetic | [Pixel formats and arithmetic](#pixel-formats-and-arithmetic) |
| algorithms | [Pixel formats](#pixel-formats-and-arithmetic) (the colour-map lookup, base-plus-index and bit selects); no hash or filter is programmed, and the firmware and X module program no CRC (the diagnostic's CRC harness only polls the done flag in [0x10a](#registers-and-indirect-memories)) |
| errata and driver workarounds | [Revision differences](#revision-differences) |
| board wiring | [Board wiring](#board-wiring) |

Checklist: complete

## Registers and indirect memories

The direct registers 0x100-0x112 and the indirect-memory ports 0x118-0x11f are in [registers.md](registers.md#registers) with every field and grade; [DG.h](../dg/DG.h) carries the evidence for each. The roles the software shows:

- 0x100-0x103: cursor channel (5 bits), cursor image base (17 bits), cursor position (x bits 12-0, y bits 25-13) and cursor mode (0 off, 1 crosshair, 2 glyph; the firmware sends 0, 1, 2). The kernel writes them from the video interrupt ([Cursor](../dg/README.md#cursor)).
- 0x104 copy strobe. **Established** (`dgForceXmapCopyBuffer` 0x0c010d4c, `irsaudit` `xmap_copybuffer` 0x1013b94c): the only value either program writes after a group of register writes is 1. **Established** (`irsaudit` `load_cursor_cntrs` 0x1013b5b8, from its call list): after writing the cursor position it writes 1, then 4. **Inferred**: bit 0 copies the double-buffered registers into use and bit 2 forces the cursor position, from the function name and the pin `xmap_force_curs_pos`; no software writes bit 2 on its own or reads the register. A published description of the part, or the part's netlist decode of register 4, would settle the bits. 0x105-0x107 are the substitute colour used by the diagnostic.
- 0x108, 0x110-0x112: diagnostic read-back. **Established** (`irsaudit` `TEST_xmapmem` 0x100adf24-0x100ae00c): for each bit n from 0 to 31 it writes 0 to 0x118 and 1 << n to 0x119, writes 1 to 0x110, then for each XMAP 0-3 writes 0 to 0x111, the number to 0x108 and 1 to 0x104, reads 0x112 and compares it with 1 << n; then it writes 0 to 0x110 and 1 to 0x104. **Inferred:** 0x111 addresses the colour-map memory being read, 0x112 returns its word, 0x110 turns read-back on and 0x108 picks the chip that answers. `DgSanityTest` (0x100642b4, from `TEST_dg_reg`) uses the same 0x108, 0x110 and 0x104 writes around reads of the cursor registers 0x102, 0x101 and 0x100 by their own numbers, not through 0x111-0x112, and ends with 0 to both 0x110 and 0x104. The XMAP's netlist decode of registers 0x10-0x12 would settle the roles.
- 0x10b raster-board count (code 0, 1, 2 for 1, 2, 4 boards); 0x10c display-id compare address; 0x10d image-processor delay; 0x10e pipe delay; 0x10f fast-list configuration (chunk size 25 at start-up).
- 0x10a is read by the diagnostic's `verify_xmap_crc_done` (`irsaudit` 0x1013a5c0, **established**): for each XMAP number 0-3 it writes the number to 0x108 and reads 0x10a up to 100 times until bit 1 is set. **Inferred** from the function name that bit 1 is a CRC-done flag; the other bits are **unknown** (nothing tests them). 0x109 takes 0 at start-up, 2 in the diagnostic and the X module's per-window configuration word (1 when a window is created, 0 when destroyed); its role is **unknown: no shipped software or published source depends on it** beyond those values, and nothing reads it. 0x11a is never addressed by any shipped code: **unknown**. Routes tried: both programs, the kernel, the X module, the pin list. What would settle 0x109, 0x10a and 0x11a: the XMAP netlist's decode of register addresses 9, 0xa and 0x1a, or a published description of the part; none is held.
- 0x118 indirect address; 0x119 colour-map and cursor data (consecutive words go to consecutive addresses); 0x11b gamma data; 0x11c display-id data; 0x11d channel set-up; 0x11e end of a load; 0x11f flush ([fast list](../dg/README.md#xmap-registers-memories-and-the-fast-list)).

The fast-list path: the diagnostic reaches 0x118-0x11f either by writing the host address port with the register number ORed with 0x10000 and then the data port, or by a raster-bus word (0x041 in bits 63-52, the bus address in bits 47-32, the data in bits 31-0). The firmware reaches them through the engine's display-bus write. **Inferred:** bit 16 selects the in-band path the XMAP calls the fast list, whose chunk size is register 0xf.

## Start-up values

**Established** (`dgMakeXmapFetal` `arm1.u` 0x0c0097d4, then a copy-buffer write; [DG.h](../dg/DG.h)): registers 0x0, 0x3, 0x5-0x9 and 0x10 are 0; 0xc is 2; 0xd and 0xe are 0xa5 and 6 when the board-type word is 2, else 0x64 and 3; 0xf is 0x339. The diagnostic's own initialiser differs in 0x9 (2) and 0xd (198 on board type 2). The firmware never writes 0xb at start-up (the raster-board count is written by `dgSetNumRMs` when the frame buffer is set up) and does not touch 0xa.

**Unknown: the chip's power-on state before the firmware's first write.** No shipped software or published source depends on it. A Library search for the part found no description; a published XMAP description would settle it.

## Load sequences and ordering

**Established** (`irsaudit` register helpers 0x1013afe4-0x1013c5xx, `vcWriteFastlist`, `arm_x_loadgamma` 0x0c03d6fc, `arm_x_loadcmap` 0x0c03d5e8, `arm_x_loadcursor` 0x0c03d9c4, `arm_x_loadxmap_did` 0x0c03db80, `arm_x_loadxmap_config` 0x0c03dc44).

1. Every group of register writes ends with a write of 1 to register 4; `irsaudit` also writes 4 after moving the cursor.
2. A table load writes the address to 0x118, the entries to the data port, then 0x11f three times, 0x11e once and 0x11f three times. **Established** (read in full): every firmware loader does this: `arm_x_loadcmap`, the internal form of `arm_x_loadgamma`, `arm_x_loadcursor`, `arm_x_loadcursorcolor` and `arm_x_loadxmap_did`. The external form of `arm_x_loadgamma` (first word 0xdeadfeed) never touches 0x118-0x11f; it writes the option-board gamma window. The diagnostic's own loaders differ: 0x11e once after a gamma load and 0x11f once after a colour-map or cursor load, and 0x11f three times before a new address. Which tail the chip needs is **inferred** (see below).
3. Colour map: data port 0x119, any count, pieces of 0x200 words. Cursor: one address word, then 260 data words per slot (256 image words and four colour words) to 0x119; a cursor colour load is an address word (the image address + 0x100) and four colour words. Gamma: port 0x11b; the XMAP form is four words per colour of each changed colour cell, the external form begins with the marker 0xdeadfeed and 1024 ([Colour maps and gamma tables](../dg/README.md#colour-maps-and-gamma-tables)). Display id: address (the id) to 0x118, the data word to 0x11c ([display-id table](#display-id-table-and-window-id-planes)).
4. Channel set-up: channel number to 0x118, the set-up word to 0x11d.
5. The kernel's cursor writes come once per video interrupt, in the order glyph address, mode, channel, mode, position ([Cursor](../dg/README.md#cursor)); an old XMAP revision clears bits 1-0 of the x coordinate.

**Inferred:** 0x11f moves earlier list entries through without storing anything, and 0x11e ends a load. The data written to both is not meaningful in any code read (the firmware sends whatever its register r8 holds). **Established** (`vcWriteFastlist` 0x10140868, from its call list): the diagnostic's fast-list writer ORs 0x10000 into the host address word, which the plain register writer does not; that this bit selects the in-band fast list is **inferred**. **Established** (`DoDGRqstFastlistChunksize` 0x0c012138): register 0xf is written 0x320 plus the request's low five bits, so bits 4-0 are the chunk size (25 at start-up). What the upper bits (0x320) do is **unknown**. Settled by a published description of the part's fast-list and flush behaviour; none is held.

## Words and byte order

**Established.** Every register is a 32-bit write on the display bus; fields are numbered by bit. A colour-map and cursor-colour word is 10:10:10 with red in bits 29-20, green 19-10, blue 9-0. A cursor row is four words: plane A as 64 bits (pixel 0 in bit 31 of the first word), then plane B. Gamma entries are 12-bit values in bits 11-0. Nothing on the board swaps bytes; the host side is the host-interface chip's `SYS_END` setting ([dg byte order](../dg/behaviour.md#byte-order)).

## Error behaviour

**Unknown:** what the chip does with an out-of-range address or an unwritten register. The firmware and the X module never send one: `make_gamma_addr_legal` in the diagnostic masks the gamma address to 19 bits and clears bit 13 when the colour field is 3 (giving green), which is what the diagnostic does to avoid the case. Would be settled by a published description of the part; none is held.

## Revision differences

- **Oldest revision.** When the top nibble of the first display-generator XMAP identity word is zero, the kernel clears bits 1-0 of the cursor x coordinate, so the XMAP cursor moves in steps of four pixels. The identity word is supplied by the configuring client (configuration ioctl 10006, offset 844 of the record), not read from the chip. **Established** (`kona_video_intr`, [kernel record layout](../../software/kernel/kernel.md)): the kernel's only read of an identity word loads the pipe-state word at +1088, which is record offset 844. **Inferred:** that offset 844 is the first of four XMAP identity words; only the 6.5.5 installed header names the field (a Library search finds no other release's copy), and a header or driver from another release that agrees would settle it.
- **Down-rev XMAP.** `init_dg_board` prints "Warning: external gamma forced to internal for down rev XMAP" and ignores a request for external gamma on a chip it detects as an old revision.
- **Board type.** Registers 0xd and 0xe take different values on board type 2; the diagnostic's differ again ([start-up values](#start-up-values)).
- **Workarounds.** The kernel's four-pixel cursor step and the firmware's internal-gamma fallback above are the only revision workarounds the software carries for this chip.

## Software expectations

The kernel writes only 0x100-0x103 (and 0x80 on the frame manager). The firmware writes the registers listed under start-up, the load ports, and 0x118/0x11c for display ids, 0x109 for window configuration. `irsaudit` writes the whole direct-register list, reads back through 0x108 and 0x111-0x112 and checks memories ([irsaudit](../../software/diags/irsaudit.md)). The X server sends cursor, colour-map, gamma and display-id loads as tokens 0x130, 0x131, 0x12e, 0x12f, 0x132 and 0x133 ([display tokens](../dg/README.md#display-tokens), [display-channels.md](../dg/display-channels.md)).

## Pixel formats and arithmetic

- **Pixel input.** Forty bits per XMAP per clock. The 160 wires from the ten image-processor chips of an `rm11` split into four groups of 40 (xmap0 gets wires 0-39, and so on), so a group does not follow one IMP's 16-bit output ([rm page](../rm/README.md)); **inferred** one 40-bit word per clock, enough for a 10:10:10:10 or a 12:12:12 pixel ([video requester](../dg/README.md#the-video-requester)). The bit order on the wires is **unknown: no shipped software or published source depends on it**. Routes tried: the requester code and `irsaudit`'s CRC tests, and every shipped boundary-scan netmap (`dg4_2voc*` and `dg4_8voc*`, 12 files): each lists the 40 `pixin` cells of each XMAP (160 cells) with no net name, so they give scan order, not wiring. The board schematic or a netlist that names the nets between the image-processor outputs and `pixin[40]` would settle it; none is held.
- **Colour map and gamma.** A 17-bit colour-map address with 32-bit data (10:10:10 entries, red 29:20) and three 16-bit gamma-RAM addresses with 12-bit outputs (12 bits per colour to the DAC). A gamma address is entry bits 11-0, colour bits 13-12 (0 red, 1 green, 2 blue), page bits 17-14 and a flag in bit 18. The X module sets bit 18 on every load into a multi-page map (kind 1, below) and never for the single map or the external form ([command table 7.3](../../formats/token/command-table.md#73-gamma-address-written-to-0x118-before-gamma-data)); what the chip does with it is **unknown** (see [Gamma pages](#gamma-pages)). Each 10-bit colour-map index fills two consecutive gamma entries in the X-colour form. **Inferred:** the colour-map output is widened to the 12-bit gamma index by replicating its top bits ([Display chain rounding](../dac/display-chain-rounding.md#1-widening-the-colour-map-output-to-the-gamma-index)).
- **Cursor memory.** Slot k is at word k x 260 (256 image words, then four colour words for pixel values 3, 2, 1, 0); 39 slots, so slot 38 is at 9880 with image words 9880-10135 and colours 10136-10139. The crosshair block is a separate image at 9884, four words after slot 38 and overlapping its image, with its four colour words at 10140-10143, just past the last slot; the module loads only the crosshair's colour words, never image words for it. A pixel's value is plane A shifted left one ORed with plane B; value 0 is **inferred** transparent because no sender sets colour word 259, and which of the four words the crosshair draws with is **unknown** (the module loads the same colour into all four; a sender loading four different colours would settle it) ([Cursor memory](../dg/README.md#cursor-memory), [dac cursor](../dac/dac-cursor.md)). The position word is x in bits 12-0 and y in bits 25-13, each as the pointer minus the hot spot minus the channel origin plus 32.
- **Substitute colour.** Two words packed in a layout chosen by a mode argument; used only by the diagnostics.
- **Channel set-up word.** Bits 3-0 gamma page, bit 4 external gamma, bit 5 no gamma, bit 6 alpha to blue.

## Gamma pages

**Established** (`dgResolveXMapChannelFormat`, `DoDGRqstChannelGammaMap`, `konReloadAllGammas`). Gamma pages are selected per video channel, not per pixel or display id. Display request 15 stores a map index 0-15 in the channel record (-2 means no gamma) and the channel's set-up word (channel number to 0x118, data to 0x11d) carries it in bits 3-0, with bit 4 external gamma, bit 5 no gamma, bit 6 alpha to blue. On the load side the gamma address is entry bits 11-0, colour bits 13-12 (red 0, green 1, blue 2; the module advances 0x1000 per colour), page bits 17-14 and flag bit 18. `konReloadAllGammas` uses start address 0 for a map of kind 0, (map << 14) + 0x40000 for kind 1 and the external 1024-entry form for kind 2. **Established** (command table 7.3): kind 0 is the single map; kind 1 is used for all 16 maps exactly when the fifth word of the board-configuration reply (display request 18) is non-zero; the firmware copies that reply word from its board block at +0x20 (`dgGetBoardConfig` 0x0c00d2f4) and puts bit 0 of the same block word into bit 4 of each channel's set-up word (`dgResolveXMapChannelFormat` 0x0c011c6c-0x0c011c78), so the reply word and the set-up bit come from one source word but are not the same word; a 17th map of kind 2 is added when the option-board mask has the external-gamma bit. A two-channel board uses one gamma table; an eight-channel board can have one per channel when the global gamma control is off (published, 007-3279-003 PDF p. 36-38). **Unknown:** what flag bit 18 does (a second RAM bank or a 16-page index mode), and what pages 1-15 hold at start-up (the firmware's loop touches only page 0 and no software reads another back). Either would be settled by a published description of the part's gamma RAM, its netlist decode of the address and select inputs, or a read-back of one page and index written under flag 0 and flag 1; none is held ([desktop start-up packets](../../platforms/ir/desktop-startup-packets.md#which-page-the-desktop-reads)).

## Display-id table and window-id planes

**Established** (`konChangeDIDCmap` `0x44f410`-`0x44f468`; the per-id table has 0x80 entries, the last doubling as the retrace sequence-number push slot). The map entry token 0x132 takes the id as its slot and one data word: bits 23-7 the colour map's start address (the visual's colour-map slot number shifted left 7), bits 6-3 a mode, bits 2 and 1 two flags (luminance and grey). **Inferred** from the visual tables: the mode is the pixel depth minus one (8-bit ids 7, 12-bit 11, 16-bit 15, the two-plane popup id 0x3f 1, the eight-plane overlay ids 0x40 and 0x41 7), so a colour-index pixel's index is its 16-bit value shifted right by 15 minus the mode; **inferred** at scanout each pixel's id selects a colour-map base and mode, and an indexed pixel's colour is the entry at base plus index. **Established** (`konChangeDIDCmap` 0x44f1d0, read in full; `konValidateMode` 0x4601e0 builds the same word): the sender takes the visual's plane count, caps it at 12 when the word at +32 of the module's screen private is non-zero (0x44f3d4, 0x460900), subtracts 1 and keeps four bits (mask 0x78 after a shift of 3). So a 24-plane visual sends mode 7, a 30-plane visual 13, and a 16-plane visual 15 when the cap is off. **Established** (`konInit`): the screen private is 192 bytes (allocated at 0x56eecc) and zeroed (`bzero` call at 0x56ef0c); the store to offset 32 at 0x56f7b0 goes to the server's own screen record, not to this private. **Inferred:** nothing sets the private's word, so the cap never applies and a 16-plane visual sends mode 15: no store to it was found in `konInit`, in `kon_initCursorCaches` (which `konInit` hands the private), or in any function of the module that fetches the private by its index. A store through a pointer passed further on would not have been seen; a watch on the word in a running X server would settle it. The id painting and plane layout are in [display-id painting](../../platforms/ir/display-id-painting.md); the map entry field list is [registers.md](registers.md#register-display_id_data). What each mode value selects in the chip is **unknown: no shipped software or published source depends on it** beyond the depth match; a published description of the part's display-id decode would settle it. A colour map nothing has loaded: what the chip's colour-map RAM holds before its first load is **unknown**; would be settled by a published description of the colour-map RAM.

## Board wiring

**Established** (netlist `dg4_2voc`, pin list): four XMAP chips (`xmap0`-`xmap3`) on the display-generator board, selected by `xmap_sel_l` from the bridge chip `fm0`. Each has a 40-bit pixel input `pixin[40]`, `addr[5]` and `Zdata[32]` on the local bus, a 17-bit colour-map address with 32-bit data and enables, three 16-bit gamma-RAM address buses with separate chip selects and write and output enables per colour, 12-bit red, green and blue outputs to the video output chips (`voc_red[12]`, `voc_green[12]`, `voc_blue[12]`), two chip-identity pins (`xmap_id0`, `xmap_id1`), the sync chain pins (`fsync`, `dtrsync`, `hldsync`) and DVP control and alpha pins. Pin widths for every variant are in [netmap_chips.tsv](../../software/diags/netmap_chips.tsv). **Established** (`fpln_rm11_2voc_2rm_0` netmap): the display board also sends two nets back to every image processor on the raster boards, the shift-enable `dg.sact` (from `xmap0`'s `sact`) and the video request `dgvreq` (net alias `dg.vreq_xmap`) ([rm page](../rm/README.md#display-and-scanout-from-the-raster-boards)). The full board account is in [dg far side of the port](../dg/README.md#the-far-side-of-the-video-controller-port) and [behaviour](../dg/behaviour.md#board-wiring).


## Used by

- [InfiniteReality (KONA) architecture overview](../../platforms/ir/architecture.md)
- [Diagnostic data, format files and installed tools](../../software/diags/data-files.md)
- [The IR diagnostic: `irsaudit` function reference](../../software/diags/irsaudit.md)
- [Diagnostic tools: `kpm` and the boundary-scan library](../../software/diags/kpm.md)
- [Kernel driver: one entry per function](../../software/kernel/kernel-functions.md)
- [Kernel driver: DMA ioctl structures](../../software/kernel/kernel.md)
- [OpenGL driver: context, buffer configuration and display commands](../../software/opengl/opengl.md)
- [The Kona X server module (`kona.so`): function reference](../../software/xsgi/kona-ddx.md)
- [How the ARM firmware (arm1.u) is built and what each token handler does](../../software/ucode/arm1_firmware.md)
- [ARM firmware (arm1.u) functions and data, one entry per symbol](../../software/ucode/arm1_functions.md)
- [Boundary-scan chip types, element lists and chain records](../../software/ucode/arm1_scan_tables.md)
- [Display-generator requests one by one](../../software/ucode/dg_requests.md)
- [tport.bin: a second ARM image with the display-generator code](../../software/ucode/tport.md)

## Cold read

Last read at 4b93c10808ba on 2026-12-24: 4 gaps fixed, 11 hardware-only, 6 model approximations listed below. Partial: whether anything stores the screen-private word at +32 that caps the display-id mode at 12 planes (no store found; a pointer passed beyond `kon_initCursorCaches` was not followed).

- Copy strobe and load tail: register writes and table loads take effect at once; the model ignores registers 0x104, 0x11e and 0x11f and has no read-back through 0x108 and 0x110-0x112.
- Channel set-up: only channel 0's word is kept, for its gamma page and no-gamma bit; external gamma and alpha to blue are not modelled.
- Gamma: only the flag-0 bank of the load address is read, and the RAM is the identity before the first load.
- Cursor: only channel 0's glyph is drawn; the crosshair and the cursor channel register 0x100 are ignored.
- Display ids: mode 13 is read as 30-bit colour, and mode 15 (16 planes) and other unhandled widths show black or nothing.
- Display-bus stores other than 0x101-0x103, 0x118, 0x11c and 0x11d are ignored by the XMAP model, including colour-map and gamma data at 0x119 and 0x11b; those tables load from the X server's tokens.
