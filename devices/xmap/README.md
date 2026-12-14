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
| algorithms | [Pixel formats](#pixel-formats-and-arithmetic) (the colour-map lookup, base-plus-index and bit selects); no hash, filter or CRC is programmed |
| errata and driver workarounds | [Revision differences](#revision-differences) |
| board wiring | [Board wiring](#board-wiring) |

Checklist: complete

## Registers and indirect memories

The direct registers 0x100-0x112 and the indirect-memory ports 0x118-0x11f are in [registers.md](registers.md#registers) with every field and grade; [DG.h](../dg/DG.h) carries the evidence for each. The roles the software shows:

- 0x100-0x103: cursor channel (5 bits), cursor image base (17 bits), cursor position (x bits 12-0, y bits 25-13) and cursor mode (0 off, 1 crosshair, 2 glyph; the firmware sends 0, 1, 2). The kernel writes them from the video interrupt ([Cursor](../dg/README.md#cursor)).
- 0x104 copy strobe (bit 0 copies the double-buffered registers into use, bit 2 forces the cursor position; **inferred** from the function name `xmap_copybuffer` and the pin `xmap_force_curs_pos`); 0x105-0x107 the substitute colour used by the diagnostic.
- 0x108 and 0x111-0x112: chip select (XMAP number 0-3) and address and data for a diagnostic read-back, in the sequence address to 0x111, chip to 0x108, 1 to 0x104, then read 0x112 (**software expectation** for the sequence; roles **inferred**).
- 0x10b raster-board count (code 0, 1, 2 for 1, 2, 4 boards); 0x10c display-id compare address; 0x10d image-processor delay; 0x10e pipe delay; 0x10f fast-list configuration (chunk size 25 at start-up).
- 0x109, 0x10a, 0x110, 0x11a: roles **unknown: no shipped software or published source depends on them** beyond the values written (0x109 takes 0 at start-up, 2 in the diagnostic and the X module's per-window configuration word, 1 when a window is created and 0 when destroyed; 0x110 is written 0). Routes tried: both programs, the kernel, the X module, the pin list.
- 0x118 indirect address; 0x119 colour-map and cursor data (consecutive words go to consecutive addresses); 0x11b gamma data; 0x11c display-id data; 0x11d channel set-up; 0x11e end of a load; 0x11f flush ([fast list](../dg/README.md#xmap-registers-memories-and-the-fast-list)).

The fast-list path: the diagnostic reaches 0x118-0x11f either by writing the host address port with the register number ORed with 0x10000 and then the data port, or by a raster-bus word (0x041 in bits 63-52, the bus address in bits 47-32, the data in bits 31-0). The firmware reaches them through the engine's display-bus write. **Inferred:** bit 16 selects the in-band path the XMAP calls the fast list, whose chunk size is register 0xf.

## Start-up values

**Software expectation** (`dgMakeXmapFetal` `arm1.u` 0x0c0097d4, then a copy-buffer write; [DG.h](../dg/DG.h)): registers 0x0, 0x3, 0x5-0x9 and 0x10 are 0; 0xc is 2; 0xd and 0xe are 0xa5 and 6 when the board-type word is 2, else 0x64 and 3; 0xf is 0x339. The diagnostic's own initialiser differs in 0x9 (2) and 0xd (198 on board type 2). The firmware never writes 0xb at start-up (the raster-board count is written by `dgSetNumRMs` when the frame buffer is set up) and does not touch 0xa.

**Unknown: the chip's power-on state before the firmware's first write.** No shipped software or published source depends on it. A Library search for the part found no description; a published XMAP description would settle it.

## Load sequences and ordering

**Software expectation** (`irsaudit` register helpers 0x1013afe4-0x1013c5xx, `vcWriteFastlist`, `arm_x_loadgamma` 0x0c03d6fc, `arm_x_loadcmap` 0x0c03d5e8, `arm_x_loadcursor` 0x0c03d9c4, `arm_x_loadxmap_did` 0x0c03db80, `arm_x_loadxmap_config` 0x0c03dc44).

1. Every group of register writes ends with a write of 1 to register 4; `irsaudit` also writes 4 after moving the cursor.
2. A table load writes the address to 0x118, the entries to the data port, then 0x11f three times, 0x11e once and 0x11f three times (the diagnostic's own loaders write 0x11e once after a gamma load and 0x11f once after a colour-map or cursor load; before a new address it writes 0x11f three times).
3. Colour map: data port 0x119, any count, pieces of 0x200 words. Cursor: 1 + 260 words per slot. Gamma: port 0x11b; the XMAP form is four words per colour of each changed colour cell, the external form begins with the marker 0xdeadfeed and 1024 ([Colour maps and gamma tables](../dg/README.md#colour-maps-and-gamma-tables)). Display id: address (the id) to 0x118, the data word to 0x11c ([display-id table](#display-id-table-and-window-id-planes)).
4. Channel set-up: channel number to 0x118, the set-up word to 0x11d.
5. The kernel's cursor writes come once per video interrupt, in the order glyph address, mode, channel, mode, position ([Cursor](../dg/README.md#cursor)); an old XMAP revision clears bits 1-0 of the x coordinate.

**Inferred:** 0x11f moves earlier list entries through without storing anything, and 0x11e ends a load. **Unknown: no shipped software or published source depends on it** beyond the order above.

## Words and byte order

**Software expectation.** Every register is a 32-bit write on the display bus; fields are numbered by bit. A colour-map and cursor-colour word is 10:10:10 with red in bits 29-20, green 19-10, blue 9-0. A cursor row is four words: plane A as 64 bits (pixel 0 in bit 31 of the first word), then plane B. Gamma entries are 12-bit values in bits 11-0. Nothing on the board swaps bytes; the host side is the host-interface chip's `SYS_END` setting ([dg byte order](../dg/behaviour.md#byte-order)).

## Error behaviour

**Unknown:** what the chip does with an out-of-range address or an unwritten register. The firmware and the X module never send one: `make_gamma_addr_legal` in the diagnostic masks the gamma address to 19 bits and clears bit 13 when the colour field is 3 (giving green), which is what the diagnostic does to avoid the case. Would be settled by a published description of the part; none is held.

## Revision differences

- **Oldest revision.** When the top nibble of the first display-generator XMAP identity word is zero, the kernel clears bits 1-0 of the cursor x coordinate, so the XMAP cursor moves in steps of four pixels. The identity word is supplied by the configuring client (configuration ioctl 10006, offset 844 of the record), not read from the chip. **Inferred:** offset 844 is the first of four identity words for the XMAP chips (from the 6.5.5 installed header's layout; only that header names the field).
- **Down-rev XMAP.** `init_dg_board` prints "Warning: external gamma forced to internal for down rev XMAP" and ignores a request for external gamma on a chip it detects as an old revision.
- **Board type.** Registers 0xd and 0xe take different values on board type 2; the diagnostic's differ again ([start-up values](#start-up-values)).
- **Workarounds.** The kernel's four-pixel cursor step and the firmware's internal-gamma fallback above are the only revision workarounds the software carries for this chip.

## Software expectations

The kernel writes only 0x100-0x103 (and 0x80 on the frame manager). The firmware writes the registers listed under start-up, the load ports, and 0x118/0x11c for display ids, 0x109 for window configuration. `irsaudit` writes the whole direct-register list, reads back through 0x108 and 0x111-0x112 and checks memories ([irsaudit](../../software/diags/irsaudit.md)). The X server sends cursor, colour-map, gamma and display-id loads as tokens 0x130, 0x131, 0x12e, 0x12f, 0x132 and 0x133 ([display tokens](../dg/README.md#display-tokens), [display-channels.md](../dg/display-channels.md)).

## Pixel formats and arithmetic

- **Pixel input.** Forty bits per XMAP per clock, from four 8-bit lanes of the image-processor outputs; **inferred** one 40-bit word per clock, enough for a 10:10:10:10 or a 12:12:12 pixel ([video requester](../dg/README.md#the-video-requester)). The bit order on the wires is **unknown: no shipped software or published source depends on it** (the netlists, the requester code and `irsaudit`'s CRC tests were read).
- **Colour map and gamma.** A 17-bit colour-map address with 32-bit data (10:10:10 entries, red 29:20) and three 16-bit gamma-RAM addresses with 12-bit outputs (12 bits per colour to the DAC). A gamma address is entry bits 11-0, colour bits 13-12 (0 red, 1 green, 2 blue), page bits 17-14 and a flag in bit 18 whose role is **unknown** (published sources: none; the module writes bit 18 only for its kind-1 maps). Each 10-bit colour-map index fills two consecutive gamma entries in the X-colour form. **Inferred:** the colour-map output is widened to the 12-bit gamma index by replicating its top bits ([Display chain rounding](../dac/display-chain-rounding.md#1-widening-the-colour-map-output-to-the-gamma-index)).
- **Cursor memory.** Slot k is at word k x 260 (256 image words, then four colour words for pixel values 3, 2, 1, 0); 39 slots, so the crosshair block is at 9884 with colours at +0x100 ([Cursor memory](../dg/README.md#cursor-memory), [dac cursor](../dac/dac-cursor.md)). The position word is x in bits 12-0 and y in bits 25-13, each as the pointer minus the hot spot minus the channel origin plus 32.
- **Substitute colour.** Two words packed in a layout chosen by a mode argument; used only by the diagnostics.
- **Channel set-up word.** Bits 3-0 gamma page, bit 4 external gamma, bit 5 no gamma, bit 6 alpha to blue.

## Gamma pages

**Software expectation** (`dgResolveXMapChannelFormat`, `DoDGRqstChannelGammaMap`, `konReloadAllGammas`). Gamma pages are selected per video channel, not per pixel or display id. Display request 15 stores a map index 0-15 in the channel record (-2 means no gamma) and the channel's set-up word (channel number to 0x118, data to 0x11d) carries it in bits 3-0, with bit 4 external gamma, bit 5 no gamma, bit 6 alpha to blue. On the load side the gamma address is entry bits 11-0, colour bits 13-12 (red 0, green 1, blue 2; the module advances 0x1000 per colour), page bits 17-14 and flag bit 18. `konReloadAllGammas` uses start address 0 for a map of kind 0, (map << 14) + 0x40000 for kind 1 and the external 1024-entry form for kind 2. A two-channel board uses one gamma table; an eight-channel board can have one per channel when the global gamma control is off (published, 007-3279-003 PDF p. 36-38). **Unknown:** what flag bit 18 does, which maps are kind 0 or kind 1, and what pages 1-15 hold at start-up (the firmware's loop touches only page 0 and no software reads another back); would be settled by a published description of the part's gamma RAM, none held ([desktop start-up packets](../../platforms/ir/desktop-startup-packets.md#which-page-the-desktop-reads)).

## Display-id table and window-id planes

**Software expectation** (`konChangeDIDCmap` `0x44f410`-`0x44f468`; the per-id table has 0x80 entries, the last doubling as the retrace sequence-number push slot). The map entry token 0x132 takes the id as its slot and one data word: bits 23-7 the colour map's start address (the visual's colour-map slot number shifted left 7), bits 6-3 a mode, bits 2 and 1 two flags (luminance and grey). **Inferred** from the visual tables: the mode is the pixel depth minus one (8-bit ids 7, 12-bit 11, 16-bit 15, the two-plane popup id 0x3f 1, the eight-plane overlay ids 0x40 and 0x41 7), so a colour-index pixel's index is its 16-bit value shifted right by 15 minus the mode; **inferred** at scanout each pixel's id selects a colour-map base and mode, and an indexed pixel's colour is the entry at base plus index. The sender writes at most 11 for the mode when the colour map's +0x20 word is non-zero; the value 15 comes from another sender. The id painting and plane layout are in [display-id painting](../../platforms/ir/display-id-painting.md); the map entry field list is [registers.md](registers.md#register-display_id_data). What each mode value selects in the chip is **unknown: no shipped software or published source depends on it** beyond the depth match. A colour map nothing has loaded: what the chip's colour-map RAM holds before its first load is **unknown**; would be settled by a published description of the colour-map RAM.

## Board wiring

**Established** (netlist `dg4_2voc`, pin list): four XMAP chips (`xmap0`-`xmap3`) on the display-generator board, selected by `xmap_sel_l` from the bridge chip `fm0`. Each has a 40-bit pixel input `pixin[40]`, `addr[5]` and `Zdata[32]` on the local bus, a 17-bit colour-map address with 32-bit data and enables, three 16-bit gamma-RAM address buses with separate chip selects and write and output enables per colour, 12-bit red, green and blue outputs to the video output chips (`voc_red[12]`, `voc_green[12]`, `voc_blue[12]`), two chip-identity pins (`xmap_id0`, `xmap_id1`), the sync chain pins (`fsync`, `dtrsync`, `hldsync`) and DVP control and alpha pins. Pin widths for every variant are in [netmap_chips.tsv](../../software/diags/netmap_chips.tsv). The full board account is in [dg far side of the port](../dg/README.md#the-far-side-of-the-video-controller-port) and [behaviour](../dg/behaviour.md#board-wiring).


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
