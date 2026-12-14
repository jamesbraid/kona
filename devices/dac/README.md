# dac

Video DAC and encoder ports of the display bus.

Source: back-end definitions table, formats/token/command-table.md sections 6.2 and 6.6.

The values are in [registers.toml](registers.toml), each graded and sourced, and the generated reference page is [registers.md](registers.md).

Also called: the video DAC (RAMDAC) of each output channel (`dac0` and `dac1` in the two-VOC netlist, one per output channel; the firmware's boundary-scan name `adv7160_chip_type`, an Analog Devices part number the register map matches), the gain DAC (`gdac`, one chip per pair of channels), the output gain and pedestal controls, and the video encoder (`encoder` in the netlist, `tmc22090_chip_type` in the firmware; the NTSC and PAL encoder behind the S-Video and composite connectors, the "VTR channel" of the published guides). Firmware symbols: `dgVDacClutWrite`, `dgVDacControlWrite`, `dgVDacModeWrite`, `dgMakeVDacFetal`, `dgGDacChannelWrite`, `dgEncoderControlWrite`, `dgEncoderClutWrite`, `dgMakeEncoderFetal`; requests OutputGain, OutputPedestal, LoadEncoder, EncoderOutputGain, SyncSelects. The part identity of the video DAC and the encoder is **inferred** from the scan-chain names and the matching register maps; no shipped code reads an ID register ([dac-cursor.md](dac-cursor.md#unknowns-with-tests)). The indexed registers behind the ports are in [dacidx](../dacidx/README.md).

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Ports and addresses](#ports-and-addresses) |
| reset values | [Start-up values](#start-up-values) |
| bring-up sequence | [Start-up values](#start-up-values) |
| interrupts | Not applicable: the DACs and the encoder raise no interrupt; no interrupt net of the board is listed on them ([dg interrupts](../dg/README.md#interrupts)) |
| DMA and descriptor formats | Not applicable: a DAC is written through register ports; the colour map and cursor image are streamed by repeated data-port writes, not by descriptors ([port writes](#ports-and-addresses)) |
| byte order | [Byte order and write order](#byte-order-and-write-order) |
| error behaviour | [Error behaviour](#error-behaviour) |
| timing and ordering | [Timing and ordering](#timing-and-ordering) |
| revision differences | [Revision differences](#revision-differences) |
| software expectations | [Software expectations](#software-expectations) |
| pixel formats and arithmetic | [Pixel formats and arithmetic](#pixel-formats-and-arithmetic) |
| algorithms | [Display-chain rounding](display-chain-rounding.md) (the gamma-to-DAC truncation and the colour-map widening); the cursor position scaling the kernel does is in [dg algorithms](../dg/behaviour.md#algorithms) and the encoder parameter tables are loaded as data ([dacidx](../dacidx/README.md)) |
| errata and driver workarounds | [Quirks](#quirks) |
| board wiring | [Board wiring](#board-wiring) |

Checklist: complete

## Ports and addresses

Fields and grades are in [registers.md](registers.md#registers); the evidence is [DG.h](../dg/DG.h) and [command-table.md section 6.6](../../formats/token/command-table.md#66-video-dac-encoder-and-gain-registers).

- **Video DAC, channel n, block at 0xb00 + 0x100 n** (n = 0-7), four 8-bit ports: register 0 the index (two byte writes, low then high, forming a 16-bit index that selects the colour map or the indexed register spaces 0x000, 0x200, 0x300, 0x400); register 1 the colour-map data (three consecutive writes red, green, blue per entry, index advancing, **inferred**); register 2 the indexed-register data (the only readable port, **software expectation**); register 3 the mode.
- **Gain DAC pair p at 0x1300 + 0x100 p**: registers 0xf, 4, 5 carry the three colour gains of an even channel and 0x17, 2, 3 of an odd one ([DG.h](../dg/DG.h) `dgGDacChannelWrite` 0x0c006bf4). One chip carrying the gains of two channels is **inferred**.
- **Output gain 0x1708**: written as 255 minus the gain byte, for channel 1 when the channel record's flag at +0x184 has bit 26 set and for the encoder's output gain; other channels use the gain DAC.
- **Encoder at 0x1800-0x1803**: 0x1800 control address, 0x1802 control data, 0x1801 colour-map address, 0x1803 colour-map data. The control index space is in [dacidx](../dacidx/registers.md#constants).

## Start-up values

**Software expectation** (`dgMakeVDacFetal` `arm1.u` 0x0c00a108-0x0c00a3e0, `dgMakeEncoderFetal` 0x0c00a44c; [dg start-up values](../dg/behaviour.md#reset-values-and-power-up-state)): for every video DAC, the mode register is written 6, then after a wait of 1000 loop passes 7; the colour map is loaded with a 256-entry ramp (each byte shifted left 2 ORed with the byte shifted right 6); indexed 0x004 is 0xff, indexed 5 is 0x88, indexed 6 is 0xe4, and indexed 0x007, 0x008, 0x009, 0x00d and the cursor control 0x204 are 0. The encoder's colour-map address and data are zeroed in a 256-pass loop; the LoadEncoder request then writes its control tables. **Published power-on state of the video DAC part** (ADV7160/ADV7162 data sheet REV. 0, Power-On Reset section, printed p. 24; held, [sources](dac-cursor.md#sources); the board's part is only **inferred** to be this one): the power-on reset sets all bits of the mode register and of command registers 2 and 3, and clears the address register and command registers 1, 4 and 5; the reset lasts 1 microsecond and the part is not to be accessed meanwhile. Every other register, the cursor control and position among them, has no stated power-on value, so those are **unknown** (no shipped software depends on them). The encoder's power-on state is unknown; no data sheet for it is held, and a data sheet for the encoder part would settle it.

**Software expectation** bring-up order for one channel: DAC mode 6, wait, mode 7; command registers; colour map; pixel mask; cursor control off; later per channel the output gain and pedestal, the sync selects, the cursor image and colours when the kernel enables a DAC cursor ([dg bring-up](../dg/behaviour.md#bring-up-sequence)).

## Byte order and write order

**Software expectation.** Every port is 8 bits wide on a 32-bit display-bus word; the written byte is the low byte of the word. Multi-byte values are written low byte first: the index (low, then high), the cursor position (x low, x high, y low, y high), the cursor image words (low byte first to index 0x400). The cursor image's pixel order inside a byte (four pixels per byte; the leftmost pixel in bits 7-6 is **inferred**) and the colour triples (red, green, blue, 10 bits each) are in [dac-cursor.md](dac-cursor.md#3-position-bytes-0x200-0x203). The index re-send rule: the second access of the same kind reaches the high index byte, and an intervening access to another register or a change between reading and writing makes the next access the low byte again; the kernel re-sends the index address before each cursor byte ([dac-cursor.md](dac-cursor.md#1-does-the-index-advance-after-each-data-write)).

## Error behaviour

The video DAC data sheet says reserved bits of the mode, command and cursor-control registers read back as zeros and must be written as zero (printed pp. 26-30), and its register map marks the other indexes reserved. **Unknown:** what the parts do with a write to a reserved index or an out-of-range value, which the data sheet does not say. No shipped software relies on a refusal. Known limits: the position is two's complement 16 bits per axis (valid -4096 to 4095); the pixel mask is 8 bits although the diagnostic's table mask is 0x3ff; a zero-size cursor rectangle halts the kernel thread before any write ([Cursor](../dg/README.md#cursor)). Would be settled by the published data sheet read for reserved indexes (held, [sources](dac-cursor.md#sources)); the board's wiring of the parts to that data sheet is inferred, so a write test on a real DAC would be the only direct settle.

## Timing and ordering

**Software expectation.** The mode register is written 6, then 7 after 1000 loop passes; every firmware access to the display bus sits between two short delay loops; the kernel writes the DAC cursor once per video interrupt, enabling it first for all eight channel blocks (data 4 then 2 to register 0, which selects 0x204, then 5 or 0 to register 2) and then the four position bytes ([Cursor](../dg/README.md#cursor)). The cursor's origin: the part counts from the rising edge of BLANK, so (0, 0) is the first pixel after it; whether that is the first active-video pixel on this board is **unknown** (would be settled by a one-pixel cursor at (0, 0) and (1, 1) on a known format). The interlaced cursor bit is never set by the kernel.

## Revision differences

**Unknown:** the video DAC part identity and the encoder's revision; no software reads either. The data sheet says the ID register at index 3 always returns 0x76 on the ADV7160 and 0x79 on the ADV7162 (printed p. 27) and that index 0x0b is a read-only silicon revision (printed p. 30), so a read of those two indexes would settle the identity, and a board schematic would too.

## Software expectations

The kernel (`kona_enable_dac_cursor`, `kona_video_intr`) writes the cursor control and position ports for the channel that owns the cursor. The X server (`konDisplayCursor`, `konRecolorCursor`, the DAC cursor builder at 0x53b6c0) builds the 263-word cursor load request (display request 56, `LoadDacCursor`). The firmware sets the colour map, the command registers and the gain. `irsaudit`'s `TEST_dacreg` walks the indexed register table and compares the low 8 bits. The stock X server never selects the DAC cursor (its channel rectangles carry validity 0 or 1, the DAC path needs 2), so the DAC cursor is exercised only by a driver that sends validity 2 ([dac-cursor.md](dac-cursor.md)).

## Pixel formats and arithmetic

- **Input**: four 8-bit pixels per colour per clock from the video output chip (`reda..redd`, `greena..greend`, `bluea..blued`).
- **Colour map**: 10-bit components; the mode register's bit 1 selects 10-bit palette and DACs and bit 2 a 10-bit processor bus; start-up mode 6 sets both, 7 adds bit 0, which the data sheet names the reset control for the pixel-port sampling sequence (mode register bit MR10, printed p. 26: written 1, 0, 1 to restart the sequence at pixel A); the firmware's write of 6 then 7 is the 0-to-1 step of that sequence (**established** for bits 2-1 and the bit-0 definition from the published description, for the part the board is inferred to carry; that the firmware means it as a restart is **inferred**). Operating-mode bits 4-3 stay 0.
- **Gamma to DAC**: the 12-bit gamma output is truncated to the top eight bits on the base board (wires only gamma bits 11-4 go on); no rounding or dither control exists on that link ([display-chain-rounding.md](display-chain-rounding.md#2-gamma-output-to-the-dac-inputs)).
- **Cursor colours**: 10:10:10, bypassing gamma (inside the DAC) ([display-chain-rounding.md](display-chain-rounding.md#3-cursor-colours-and-gamma)); in X11 mode value 0 and 1 are transparent, 2 selects the triple at 0x304 and 3 the triple at 0x303 ([dac-cursor.md](dac-cursor.md#4-which-colour-does-each-2-bit-value-select)).
- **Gain**: 0.0 to 10.0 in the combination (the encoder-path write at 0x1708 is 255 minus the gain byte); mid-range 6.0 gives 700 mV peak white (published, 007-3279-003 PDF p. 39). Pedestal ("setup") is off by default and must stay off for PAL and Japanese NTSC.
- **Rate limits**: the DACs of channels 0 and 1 stop at 220 million pixels a second and the other six at 170 million ([Combination limits](../dg/README.md#combination-limits-infinitereality-video-format-combiner-users-guide-007-3279-003)).

## Quirks

- The cursor control word's "4 then 2" write to register 0 of each DAC block is the two-byte index 0x204; an earlier reading took it for a write to display-bus address 0x22, which no code issues ([dac-cursor.md](dac-cursor.md#2-what-is-display-bus-address-0x22)).
- The diagnostic names indexed 0x304 `CURSOR_CLR_2`, but it is the part's cursor colour 1; the diagnostic's numbering is its own.
- The diagnostic's table mask for the pixel mask is 0x3ff but the read-back compares eight bits, so the register is eight bits wide.
- The diagnostic writes the index as one 32-bit word equal to the block address plus the register number rather than as two byte writes; how the high byte arrives is **unknown** ([dac-cursor.md](dac-cursor.md#unknowns-with-tests)).

## Board wiring

**Established** (netlist `dg4_2voc`): each video DAC has pixel inputs `reda..redd[8]`, `greena..greend[8]`, `bluea..blued[8]`, `blank_l`, `sync_l`, `tri_sync_l`, `field_odd`, `clock` and `clock_l`, the register interface `c0`, `c1`, `ce_l`, `wr_l` and `Zdat[10]`, pixel-select pins `psa..psd[2]` and scan pins; it is selected by `vdac_sel_l[8]` from `fm0`. The gain DACs are selected by `gdac_sel_l[5]` and the encoder by `enc_sel_l`; the encoder has RGB inputs (`Zred`, `Zgreen`, `Zblue`), keying (`Zkey`), `Zghsync_l` and `Zgvsync_l` sync inputs and the composite output `Zcvbs[8]`. Output connectors, published: a 13W3 connector per monitor (DG5-2: two; DG5-8: eight), an S-Video output, two composite outputs (RCA, BNC) ([published board names](../dg/README.md#channels-and-boards-owners-guides-ir4-addendum)); the sync-on-green and alternate sync port wiring is in the combination's sync fields ([Loading a combination channel](../dg/README.md#loading-a-combination-channel)). Pin widths for every variant: [netmap_chips.tsv](../../software/diags/netmap_chips.tsv). Full board account: [dg board wiring](../dg/behaviour.md#board-wiring).


## Used by

- [ARM firmware (arm1.u) functions and data, one entry per symbol](../../software/ucode/arm1_functions.md)
- [Boundary-scan chip types, element lists and chain records](../../software/ucode/arm1_scan_tables.md)
- [Display-generator requests one by one](../../software/ucode/dg_requests.md)
- [tport.bin: a second ARM image with the display-generator code](../../software/ucode/tport.md)
