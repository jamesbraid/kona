# voc

Video-output chip registers of channel id 0 on the display bus.

Source: back-end definitions table, formats/token/command-table.md section 6.5.

The values are in [registers.toml](registers.toml), each graded and sourced (the Source column names the evidence column of the command table's section 6.5), and the generated reference page is [registers.md](registers.md).

Also called: VOC (video output chip, video output controller), the chips `voc00` and `voc01` of the netlists (eight on the 8-VOC board; `voc1_chip_type` in the firmware's boundary-scan tables), the video-display requester controller (VDRC) and its timing sequencer ("VOF" in the format-compiler files), the "video output format" sequencer that the `.vof` rule files and the `.vfo` video format files program. Register names follow the `.vof` comment list (`VOC_CONTROL`, `VOC_PFD_CONTROL`, `VOC_PFD_SEQUENCE_LO/HI`, and so on). Per channel id v, register r is at display-bus address 0x200 + 0x100 v + r; the master copy of the status register is at 0x300 (channel 1, the master VOC the firmware syncs the others to). Ids 0-7 are the base board's channels; larger ids are option-board VOCs ([option-board VOC ids](../dg/README.md#voc-registers)).

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Register map and roles](#register-map-and-roles) |
| reset values | [Start-up values](#start-up-values) |
| bring-up sequence | [Bring-up of a channel](#bring-up-of-a-channel) |
| interrupts | [Interrupts](#interrupts) |
| DMA and descriptor formats | [The requester's request words](../dg/README.md#the-video-requester) |
| byte order | [Words and byte order](#words-and-byte-order) |
| error behaviour | [Error behaviour](#error-behaviour) |
| timing and ordering | [Timing and ordering](#timing-and-ordering) |
| revision differences | [Revision differences](#revision-differences) |
| software expectations | [Software expectations](#software-expectations) |
| pixel formats and arithmetic | [Pixel formats and arithmetic](#pixel-formats-and-arithmetic) |
| algorithms | [Algorithms](#algorithms) |
| errata and driver workarounds | [Revision differences](#revision-differences) |
| board wiring | [Board wiring](#board-wiring) |

Checklist: complete

## Register map and roles

Every field and grade is in [registers.md](registers.md#registers); the role list with evidence is [command-table.md section 6.5](../../formats/token/command-table.md#65-video-output-chip-voc-registers-address-0x200--0x100-x-id--r), and [DG.h](../dg/DG.h) holds the routine and address behind each. The roles the software shows, **established** from the firmware writers unless marked:

| Register | Role |
|---|---|
| 0x00 | status (read): live sequencer signal levels in bits 15-0, field and colour-field bits, FIFO and sync interrupt flags in bits 24-18; bit 7 is the frame-start level the firmware waits on |
| 0x01 | control: double-buffer mode in bits 1-0 (0 immediate, 1 copy at the image-processor register load, 2 at swap, 3 at frame; **established** names from the diagnostic's field table), interrupt enables in bits 8-2, pixel multiplex in bits 11-9 |
| 0x02 | `DBL_BUF_EN`: written 0 then 1 around enabling a channel |
| 0x03-0x05 | requester input window. 0x03: width in groupxels minus 1 in bits 14-5 and, in bits 4-0, the low five bits of a per-channel record word (`channel` in the registers file). What the chip does with it is **unknown: no shipped software or published source depends on it**; the field is as wide as the chip's `chan_id[5]` pins ([Board wiring](#board-wiring)), which is **inferred** to be related and unproven. A published description of the requester window, or the chip's netlist decode of register 3, would settle it; none is held. 0x04: origin x / 4 in bits 21-12 and y in bits 11-0 (0 when the loader's two channel arguments are equal). 0x05: width in groupxels, rounded up, in bits 21-12 and height in lines in bits 11-0. **Established** (`dgLoadVocIwsc` 0x0c00e104, read in full) |
| 0x06 | sequencer control: enable, reset source, state-pointer clear (bit 3), line-type or signal select (bits 8-4) |
| 0x07 | initial levels of the 14 sequencer signals (bits 13-0); bits 16-18 tri-state CSYNC, HSYNC and VSYNC; bits 31-19 the vertical-phase count (`vphase_count`; how the chip uses it is **unknown: no shipped software or published source depends on it**, and a published description of the part or its netlist decode of register 7 would settle it; the genlock vertical-phase arithmetic that fills it is in [dg algorithms](../dg/behaviour.md#algorithms)) |
| 0x08 | genlock vertical phase and hysteresis |
| 0x09 | state-table port, two states a word |
| 0x0a, 0x0b | selected line type words A and B |
| 0x0c-0x13 | edge slots of the selected signal |
| 0x14 | pixel blank |
| 0x30-0x34, 0x43 | phase-frequency detector and external-sync detector |
| 0x44-0x4b | requester control, tiles per row, start, middle and end line requests, pan |
| 0x50 + f, 0x58 + f, 0x60 + f | per-field start words (two banks) and field request patterns |
| 0x70-0x73 | PLL control, address, read-back and data |
| 0x81-0x84 | genlock horizontal clock, line ratio and masks |
| 0x8a, 0x8b, 0x8d | FIFO control, FIFO pointers, scaler input control |
| 0x8f, 0x90-0x9d | 0x8f scaler control (bit 9 is the encoder field dominance, 0 even and 1 odd; the other bits are listed in [command-table.md](../../formats/token/command-table.md#65-video-output-chip-voc-registers-address-0x200--0x100-x-id--r)); 0x90-0x9d scaler coefficients, widths from the diagnostic's field table: 0x90 and 0x97 maximum 20 bits, 0x91 and 0x98 slope 21, 0x92 and 0x99 delta 24, 0x93-0x96 and 0x9a-0x9d segment starts 24; the firmware computes the values from source and destination sizes, and what the chip does with them is **inferred** from the names |

The `.vof` file's register-name list gives names without addresses; the firmware's access table settles the mapping to register numbers. The kernel has no VOC register access of its own (its video-option interrupt handler only calls the genlock notifier), so there is no kernel-side mapping to settle. The host's indirect address and data pair carries the same bus addresses; `irsaudit` uses it ([dg far side of the port](../dg/README.md#the-far-side-of-the-video-controller-port)).

Option-board VOCs: **established** ([GVO option](../dg/gvo-option.md), `OptVocAddress`): the GVO owns ids 0xc6 and 0xc7 (register files at 0xc800 and 0xc900) and 0xe6, and the TVO owns 0x5e, 0x5f and 0x60 ([TVO](../dg/tvo-option.md)); the other option ids are in [option-board VOC ids](../dg/README.md#voc-registers).

## Start-up values

**Established** (`dgMakeVocFetal` `arm1.u` 0x0c009cc0-0x0c009fd0, `dgResetVocFifo` 0x0c0110c8): register 7 (initial levels) and 0x8f (scaler control, which clears the encoder field dominance in bit 9 among its fields) are written 0, and the FIFO control register 0x8a is written 0x2301 (**inferred** the FIFO's reset state). The values the format load writes afterwards are the format's. [DG.h](../dg/DG.h) lists every start-up write.

**Unknown: the chip's power-on state before the first write.** No shipped software or published source depends on it. One Library search for the part found no description; a published description would settle it.

## Bring-up of a channel

**Established** ([LoadFormat](../dg/README.md#the-loadformat-request-383-words), `DoDGRqstEnableChannel` 0x0c00ba20, `DoDGRqstDisableChannel` 0x0c00bfb4):

1. DisableChannel: clear bits 1-0 of register 1 and bit 0 of register 6 on the channel's write VOC, with short delay loops between writes, then shut the requester down.
2. LoadFormat: program the clock (two eight-word parameter sets to register 0x73 through 0x71, wait for 0x70 bit 0, then start the VOC clock), write the state table to 0x09 after clearing the state pointer, the line types to 0x0a and 0x0b, the edge slots to 0x0c-0x13, the blanking register 0x14, the pixel multiplex into register 1 bits 11-9, the FIFO fields and the vertical registers; it does not enable the channel.
3. Resize and placement set the requester window (registers 0x03-0x05, 0x47-0x4a, 0x50-0x60).
4. EnableChannel: with the set-up flag set and bit 0 of register 6 set, write 0 to register 2, write a FIFO threshold to register 0x8a and start the requester, then write 1 to register 2. **Established** (0x0c00bb10-0x0c00bb40): the 0x8a word is the threshold in bits 11-0 plus bit 13, and the threshold is 0x370 for a record width up to 1024; for a wider record, with g = (width + 3) / 4 groupxels, it is 0x3ff minus (0x200 mod g); with the turn-on flag, sync to the master VOC, copy register 1 with its low two bits cleared and register 6 with bit 0 set to the write VOC.

Option-board VOCs are loaded by recursion on the partner ids. The order the software uses end to end is in [bring-up](../dg/behaviour.md#bring-up-sequence).

## Interrupts

**Established.** Status register 0x00 bits 24-18 are interrupt flags (host, requester, external frame, external sync detect, external sync loss, FIFO under, FIFO over) and control bits 8-2 are the matching enables. **Established** (`dgLoadChannelGenlockParams` 0x0c00533c-0x0c005368): the firmware's only change to the control register's interrupt enables is to set bits 5-4 and clear bit 6, in the genlock set-up. The diagnostic's field table names bit 4 external sync loss, bit 5 external sync detect and bit 6 external frame; that those names describe what the chip does is **inferred**. The chip's `int_out_l` pin reaches the bridge as `voc_intr_l`, and the kernel treats bit 9 of `HH_INTR_STATUS` as the video-option interrupt, `kona_voc_intr`, whose whole body calls `rrmGenlockNotify(-1)` ([Interrupts](../dg/README.md#interrupts)). **Established** (`dgSyncWithMasterVoc` 0x0c00b9a0, read in full): it polls bit 7 of the master status copy at 0x300, first until the bit is low and then until it rises, each wait bounded by 1,000,000 ticks, and returns the ticks used. **Established** that bit 7 is the live level of the sequencer's FRAME_START signal; **inferred** that it pulses once per frame, when the loaded format's line types assert that signal and the sequencer is enabled. A model that never raises it makes the wait time out, which the firmware tolerates. The per-frame video interrupt is bit 3 of the host-interface interrupt registers (`HH_INTR_STATUS` and `HH_INTR_ENABLE`), not a VOC register bit; its source is **unknown: no shipped software or published source depends on it**, and a published description of the host-interface chip or the display board's interrupt wiring would settle it.

## Words and byte order

**Established.** Registers are 32-bit words at word addresses; fields are numbered by bit. State-table words hold two states: even state in bits 10-0 (repeat) and 15-11 (line type), odd state in 26-16 and 31-27. A line-type word B has the length minus 3 in bits 30-18 and the edge mask for edges 32-49 in bits 17-0. An edge slot holds the position in bits 12-0, 0x1fff when unused. The `.vfo` container the words are built from is big-endian ([combination files](../dg/combination-files.md#1-file-structure-and-what-the-larger-set-adds)). No byte swap sits between the host and the chip ([dg byte order](../dg/behaviour.md#byte-order)).

## Error behaviour

**Established** for the flags, **inferred** for the interrupt: FIFO over and under and the sync-loss flag appear in status bits 18-20 and are paired with enable bits 2-4. On an old DG4 board revision the format load disables the horizontal and vertical sync outputs and logs it. The firmware logs two out-of-range format values and carries on: a clock-ratio denominator other than 1, 2 or 4 ("illegal mux ratio", `dgSetDacPixelMux` 0x0c006db4) and an eye code above 3 ("Illegal field stereo setting", `dgLoadFieldSequentialAndStereo` 0x0c00a7ac). It stores and loops over the field count unchecked (`DoDGRqstLoadFormat` 0x0c00aa74-0x0c00aafc); the message for fields per frame outside 1-8 is in the X module and setup tools, not in `arm1.u` ([LoadFormat words](../dg/README.md#the-loadformat-request-383-words)). A write the firmware makes to a nonexistent VOC id has no effect that software reads back: **unknown** (would be settled by a published description of the part).

## Timing and ordering

**Established.** The state pointer must be cleared (register 6 bit 3) before the state words are written; the line-type or signal select in register 6 bits 8-4 precedes each write to registers 0x0a-0x13; the PLL wait is on register 0x70 bit 0 (99 polls); a channel is synced to the master VOC's frame bit (1,000,000-tick bound) before it is turned on; register 0x43's enable bit is cleared, the firmware sleeps 0x32 ticks and sets it again. Double-buffered registers copy per register 1's mode (immediate, at the image-processor register load, at swap, at frame). Details: [dg timing](../dg/behaviour.md#timing-and-ordering).

## Revision differences

- **Old DG4.** When the DG4 board's revision (read over the scan chain, not from the VOC) decodes below 1 the format load ORs 0x60000 (bits 17 and 18, the HSYNC and VSYNC tri-state bits; CSYNC, bit 16, is left alone) into the initial levels and logs that it disables the H and V sync outputs.
- **Layouts 1a and 1b.** The diagnostic selects between two register layouts, an earlier and a later, by the chip's boundary-scan revision (identification code 0x5631057, revision nibbles 2, 3, 5, 6, 8, 9, b, c, e, f select the later). The later layout adds register fields the earlier lacks (bits in 0x30, 0x34, 0x43, 0x44 bit 23, 0x4b, and the 8-bit clamp width in 0x84), listed in [command-table.md](../../formats/token/command-table.md#65-video-output-chip-voc-registers-address-0x200--0x100-x-id--r).
- **Workarounds.** The sync-output disable on the old revision is the only one the firmware carries.

## Software expectations

The firmware writes the registers above through the display bus; the kernel never reaches a VOC register directly. `irsaudit` writes and reads back the register list, checks FIFO and sync interrupts and compares video CRCs. `ircombine` and `setmon` supply the `.vfo` words ([LoadFormat](../dg/README.md#the-loadformat-request-383-words)).

## Pixel formats and arithmetic

**Established.** The chip drives four 8-bit pixels per colour per clock to the DAC (`Zredout_0..3`, green, blue) and takes the XMAP's 12-bit colour outputs. Register 1 bits 11-9 pick the pixel multiplex: 4:4, 4:2, 4:1 and 4:8 for the normal formats and 4 field-sequential variants. A video clock is 1, 2 or 4 pixels (the format's clock-ratio denominator). Requester control (0x44), field names from the diagnostic's table (**established** as names): enable bit 0, read enable, external-request enable and level bits 2-3, request done bit 4, pixel size bits 6-5 (0 small to 3 extra-large), dither bit 7, transfer size bit 8, transfer alpha bit 9, transfer Z bit 10, FIFO balance bits 21-11, arbiter status bit 22, interlaced cursor bit 23 (later layout only). **Established** (`dgConfigureVideoRequester` 0x0c00e324, jump table at 0x0c00ee14): pixel-format word 26 values 1 and 5 (alpha) set bits 8 and 9, 2 (RGB12) sets bit 8, 3 sets bit 10, and 0 and 4 set none. Bits 6-5 take a size code 0-3 stored by `DoDGRqstSetupFrameBuffer` (0x0c0111bc) from its pixel-depth word and the raster-board count, and bit 7 is the record's dither flag (word 27 of the format load). The reading of bit 8 as a 12-bit rather than 10-bit component transfer is **inferred** from the diagnostic's "XferSize 12 on non-RGB" check; the 32 and 42 bits a pixel that the shipped bandwidth checker budgets for pixel formats 0 and 4 and for 1-3 are its own cost figures ([bandwidth check](../dg/README.md#combination-limits-infinitereality-video-format-combiner-users-guide-007-3279-003), `kona.so` 0x428590), not component sums (a 12-bit RGB pixel is 36 bits). What the pixel-size and dither bits do to the stream is **unknown: no shipped software or published source depends on it**; a published description of the part's requester control, or its netlist, would settle it ([video requester](../dg/README.md#the-video-requester), [command table](../../formats/token/command-table.md#65-video-output-chip-voc-registers-address-0x200--0x100-x-id--r)).

## Algorithms

The timing sequencer is a table machine: 14 signals, 50 edge slots (4 4 8 6 6 2 2 2 6 2 2 2 2 2 per signal), 32 line types of length up to 8191 clocks, a 256-entry state table of (line type, repetitions up to 2047), and a 32-entry two-bit frame-detection table ([display tables](../../software/ucode/dg.md)); the valid states' repetitions sum to the frame's lines ([format files](../../software/video/display-file-format.md)). The horizontal-phase and genlock-ratio arithmetic is in [dg algorithms](../dg/behaviour.md#algorithms). The PLL parameters come from the X module's solver ([LoadFormat words 279-294](../dg/README.md#the-loadformat-request-383-words)); what the clock chip does with each code is **unknown: no shipped software or published source depends on it**; a published description of the PLL part, or the clock chip's data sheet with the board's reference frequency, would settle it.

## Board wiring

**Established** (netlist `dg4_2voc`): the chip has `addr[8]`, `Zdata[32]`, `cs_l`, `wr_l` from the bridge, `chan_id[5]` and `bd_id[12]` identity pins, 8-bit pixel inputs and outputs on four lanes per colour, framebuffer write enables, the output signals `hsync`, `vsync`, `Zcsync`, `Zcblank`, `Ztrisync`, `Zfield`, `Zframe_st`, `Zimpreg_ld`, `Zxmapreg_ld`, `Zvideo_out`, the PLL and clock pins (`pll_clk`, `pll_data`, `pll_sel`, `intclk_sel`, `xmap_clk`, `vof_clk`), request and swap lines (`req`, `req_ack`, `vidreq`, `swap`) and the interrupt `int_out_l`. The bridge chip `fm0` selects them with `voc_sel_l[9]`. Full account: [dg board wiring](../dg/behaviour.md#board-wiring).


## Used by

- [InfiniteReality (KONA) architecture overview](../../platforms/ir/architecture.md)
- [Diagnostic data, format files and installed tools](../../software/diags/data-files.md)
- [The IR diagnostic: `irsaudit` function reference](../../software/diags/irsaudit.md)
- [OpenGL driver: context, buffer configuration and display commands](../../software/opengl/opengl.md)
- [Setup and video-configuration tools: function reference](../../software/userland/setup-tools.md)
- [ARM firmware (arm1.u) functions and data, one entry per symbol](../../software/ucode/arm1_functions.md)
- [Boundary-scan chip types, element lists and chain records](../../software/ucode/arm1_scan_tables.md)
- [Display tables: video formats, combinations, VOF sources and the option-board image](../../software/ucode/dg.md)
- [Display-generator requests one by one](../../software/ucode/dg_requests.md)
- [tport.bin: a second ARM image with the display-generator code](../../software/ucode/tport.md)

## Cold read

Last read at 4b93c10808ba on 2026-12-24: 3 gaps fixed, 7 hardware-only, 3 model approximations listed below.

- QEMU 632d1149b12c has no base-board VOC: the engine plays display requests, display-bus words only read back what request 1 wrote, so no status level or interrupt flag is ever set (`iris-kona/src/back/display/option.rs` at 9cfac1c725a9).
- No timing sequencer runs: retrace timing comes from the format load's words, 60 Hz before a load gives a line count (`docs/system/mips/sgi/hardware/kona.rst`).
- The GVO option's two VOC register files are plain stored words (`hw/misc/sgi-kona-gvo.c`).
