# dacidx

Indexed registers behind the video DAC and encoder ports, and the DAC cursor control word.

Source: back-end definitions table, formats/token/command-table.md section 6.6.

The values are in [registers.toml](registers.toml), each graded and sourced, and the generated reference page is [registers.md](registers.md).

Also called: the indexed (extended) registers of the video DAC's address space, selected by the two-byte index in DAC block register 0 and read or written through register 2; the DAC cursor control word; the video encoder's control index space behind the encoder's address and data ports (0x1800 and 0x1802). Firmware symbols: `dgVDacControlWrite`, `dgVDacControlRead`, `dgEncoderControlWrite`, `DoDGRqstLoadEncoder`; in the diagnostic, the indexed table walked by `TEST_dacreg` (`vdac_regs`) and the encoder register list. The ports are in [dac](../dac/README.md#ports-and-addresses).

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Constants](registers.md#constants) |
| reset values | [Start-up values](#start-up-values) |
| bring-up sequence | [Start-up values](#start-up-values) |
| interrupts | Not applicable: the registers raise no interrupt ([dac](../dac/README.md#behaviour-checklist)) |
| DMA and descriptor formats | Not applicable: indexed registers are written through register ports; the cursor image RAM at index 0x400 is filled by a stream of data writes, not descriptors ([dac](../dac/README.md#ports-and-addresses)) |
| byte order | [Byte order and write order](../dac/README.md#byte-order-and-write-order) |
| error behaviour | [Error behaviour](../dac/README.md#error-behaviour) |
| timing and ordering | [Timing and ordering](../dac/README.md#timing-and-ordering) |
| revision differences | [Revision differences](../dac/README.md#revision-differences) |
| software expectations | [Software expectations](../dac/README.md#software-expectations) |
| pixel formats and arithmetic | [Pixel formats and arithmetic](../dac/README.md#pixel-formats-and-arithmetic) |
| algorithms | [Display-chain rounding](../dac/display-chain-rounding.md) (what the DAC does to the pixel values these registers configure); the cursor position scaling is done by the kernel before the write ([dg algorithms](../dg/behaviour.md#algorithms)) |
| errata and driver workarounds | [Quirks](../dac/README.md#quirks) |
| board wiring | [Board wiring](../dac/README.md#board-wiring) |

Checklist: complete

## Start-up values

**Established** (`dgMakeVDacFetal` 0x0c00a108-0x0c00a3e0, `DoDGRqstLoadEncoder` 0x0c0088b4, `dgMakeEncoderFetal` 0x0c00a44c; the values are in the table below; the field decodes are in [registers.md](registers.md#words), and [dg start-up values](../dg/behaviour.md#reset-values-and-power-up-state) lists them with the rest of the display generator's):

| Index | Start-up value | Source |
|---|---|---|
| 0x004 pixel mask | 0xff (8 bits wide) | `dgMakeVDacFetal` 0x0c00a390 |
| 0x005 command register 1 | 0x88 | 0x0c00a1e4 |
| 0x006 command register 2 | 0xe4 | 0x0c00a1e4 |
| 0x007 command register 3 | 0 (1:1 pixel multiplexing, no extra blank delay, PRGCKOUT at clock/4) | the same routine |
| 0x008 command register 4 | 0 (sync decode on red and blue off, tri-level sync off, DAC gain code 0, signature acquire off; the data sheet says that bit should be 1 for normal operation, see below) | the same routine |
| 0x009 PLL command | 0 (PLL off) | the same routine |
| 0x00d command register 5 | 0 (external clock, not the internal PLL) | the same routine |
| 0x204 cursor control | 0 | 0x0c00a3e0 |

The decode of 0x88 and 0xe4 against the published video DAC description is in [registers.md](registers.md#words) and the decode of the zeroed registers is from the data sheet's register diagrams (printed pp. 27-30); the part's identity is inferred. The data sheet's register map (Figure 34, printed p. 23) puts the read-only silicon revision register at 0x00b, and the register heading on p. 30 says 0x01b. The revision register is taken to be at 0x00b (**inferred**: 0x01b falls in the block the map marks reserved, 0x016-0x1ff, so the heading reads as the typo). No shipped software reads it.

Command register 4 is written 0, so its signature acquire bit (CR47) reads 0. The data sheet says that bit should be 1 for normal operation (p. 30). What the 0 changes on the output is **unknown**. The video DAC data sheet states the power-on values of the mode, command and address registers ([dac](../dac/README.md#start-up-values)); the power-on values of every other index, the cursor registers among them, are **unknown**, and no shipped software depends on them.

### Encoder load (`DoDGRqstLoadEncoder`, 0x0c0088b4)

**Established** (the whole routine and both tables read value by value). Every write is an index to the encoder's control address port (0x1800) then a value to its data port (0x1802), through `dgEncoderControlWrite` (0x0c00852c), which sends both as one 32-bit store with a short delay after each. With M the master-clock-select word, which display request 43 stores (the shipped fallback command stream sends 1, so the nonzero column is the one a normal start loads), and `m` meaning M is zero:

| Index | Value | Note |
|---|---|---|
| 0 | 0, then 0 again, then 0x19 if M is zero else 0x11 | control register 0, three writes |
| 0x0e | 0x81 | miscellaneous control: enables registers 0x0e and 0x0f (bit 7) and selects 100% colour bars (bit 0, test only); both D/A converters on ([encoder register map](#encoder-register-map)) |
| 0x0f | 0xea if M is zero else 0x90 | standards control: 0xea is 625 lines, PAL, no setup, luminance and chrominance gain set 2; 0x90 is 525 lines, NTSC, 7.5 IRE setup, gain set 0 |
| 1 | 8 | format control: input format 2 (GBR), 24-bit input mode, test patterns off |
| 2 | bit 0 of request word 0 moved to bit 2 | interface control; bit 2 disables the encoder's sync outputs to a frame buffer; the shipped combination sends 0, so 0 |
| 3, 4 | 0 | 3 is the test control and 4 the key control; zero leaves test modes and keying off |

Then registers 0x10-0x1e and 0x20-0x23 (0x1f is skipped), nineteen values:

| Registers | M zero | M nonzero |
|---|---|---|
| 0x10-0x13 | 0x45, 0x0d, 0x21, 0x21 | 0x3a, 0x07, 0x1f, 0x0f |
| 0x14-0x17 | 0x16d, 0x303, 0x12b, 0x1b7 | 0x123, 0x28b, 0x105, 0x177 |
| 0x18-0x1b | 0x75, 0x19, 0x23, 0xb5 | 0x65, 0x12, 0x1c, 0x6a |
| 0x1c-0x1e | 0x93, 0x45, 0x61 | 0x4d, 0x3a, 0x52 |
| 0x20-0x23 | 0x19, 0x18, 0xf3, 0x4c | 0xc7, 0xaa, 0xaa, 0x4a |

The closing writes are register 0x26 = 0 and register 0x27 = 0 (M zero) or 0x20 (M nonzero), made by the routine's last write and not by either table. The routine never writes registers 0x05-0x0d, 0x24 or 0x25, so their start-up values are **unknown** (the encoder's power-on state is unknown too, see [dac](../dac/README.md#start-up-values)). **Established** (`kona.so` 0x4fb360-0x4fb380, with the record load at 0x4fa58c): request word 0 is made by the X server's combination set-up as 1 when the combination record's `usingEncoderOutput` field (+552, filled by `vfmtReadKonaCombination`) is zero and 0 otherwise. Only the three shipped combinations that have an encoder channel set that field ([the 6.5.30m combination files](../dg/combination-files.md)), so every other stock combination sends 1 and turns the encoder's frame-buffer sync outputs off. That the two tables are the two video standards is **inferred** from the arithmetic in the [encoder register map](#encoder-register-map): the table values are the sheet's PAL and NTSC timings at square-pixel clocks, and the board has a `pal_ntsc_sel` pin. The table gives each 10-bit value whole, but registers 0x14-0x17 take only its low byte, because the values above 0xff cannot cross the encoder's 8-bit netlist bus in one write ([dac wiring](../dac/README.md#board-wiring)), and the firmware does not need them to: each is the low byte of a 10-bit width whose top two bits the firmware writes separately in register 0x18 (**inferred**, [below](#encoder-register-map)), so the bits that do not cross the bus are the ones register 0x18 carries.

**Ports.** The control index is written before every access (`dgEncoderControlRead` writes the index and reads the data port back), so no shipped software depends on whether the index advances after an access. The sibling part's pointer advances through the register map after each access ([encoder register map](#encoder-register-map)); that the board's part does the same is **inferred**. The encoder's colour map is zeroed at start-up by one address write of 0 (0x1801) then 768 data writes of 0 to 0x1803 (256 entries of three).


### Encoder register map

The firmware names the part `tmc22090_chip_type`. The TMC22090 data sheet is not held, but the TMC22091/TMC22191 product specification (published by Raytheon, then Fairchild, Cadeka and MaxLinear; `https://www.maxlinear.com/ds/tmc22091_tmc22191.pdf`, SHA-256 `6d9ef64de8c5813d39ddb236294d0cf02858e25867f917ceb20035b4462ee80c`, not yet in the Library) says those two are the later versions of the TMC22090 and TMC22190, adding setup and PAL-M selection, converter power-down and luminance processing under registers 0x0e and 0x0f. Everything in this section is read from that sibling (**inferred** for the board's part) and agrees with every value the firmware writes, which is the evidence that the board's part is a member of the family:

- The four ports match the sheet's microprocessor port (Table 2, printed p. 11): 0x1800 is the control-register pointer (select 00), 0x1801 the colour-lookup-table address pointer (01), 0x1802 the addressed control register (10), 0x1803 the addressed table entry (11). The table address advances after every third byte, in the order red, green, blue or green, blue, red by the input format, which is why the firmware's 768 zero writes clear 256 entries. The control pointer advances through the register map after each access, stops at 0x40, and register 0x1f is read-only.
- Registers 0x10-0x13 and 0x19-0x1e are 8-bit lengths in pixel-clock cycles (sync tip, breezeway, burst, colour back porch, front porch, equalisation low and high, vertical sync low and high, colour bar length); 0x1b and 0x1c add 256 (or 512 when register 0x0e bit 1 is set). Registers 0x14-0x17 are the low bytes of 10-bit lengths (extended back porch, active video, active start, active end) whose top two bits are bits 7:6, 5:4, 3:2 and 1:0 of register 0x18. The firmware's register 0x18 values reproduce the top bits of its four wide values exactly: 0x75 for 0x16d, 0x303, 0x12b, 0x1b7 (tops 1, 3, 1, 1) and 0x65 for 0x123, 0x28b, 0x105, 0x177 (tops 1, 2, 1, 1).
- Registers 0x20-0x23 are a 32-bit subcarrier frequency word, byte 0x20 least significant; 0x24-0x25 and 0x26-0x27 are the video and burst phase offsets, low byte first.
- The M-zero table is the PAL standard at a 14.75 MHz pixel clock: the sync tip 0x45 is 69 clocks (4.7 microseconds), the word 0x4cf31819 gives 4.4336 MHz of subcarrier when the word is a fraction of 2^32 of the pixel clock, and the front porch 0x19 is 1.7 microseconds. The M-nonzero table is NTSC at 12.27 MHz: sync tip 0x3a is 58 clocks, the word 0x4aaaaac7 gives the 3.579545 MHz NTSC subcarrier when the clock is taken unrounded, 12.272727 MHz. Master clock select is therefore a choice between a PAL and an NTSC pixel clock (**inferred**: the arithmetic matches the standards' nominal values; which clock the board selects with M was not traced).
- Register 0x00: 0x19 and 0x11 are software reset released (bit 4), hardware-reset mode bit set (bit 0) and the PAL select (bit 3, ignored once register 0x0e bit 7 enables the standards register); the two zero writes before them hold the state machines in reset.

**Unknown:** whether the board's part is the TMC22090 or a TMC22091-class part; the firmware sets register 0x0e bit 7 (the sibling's enable for registers 0x0e and 0x0f), which the sibling's compatibility section lists as absent from the 22090 (selectable setup, PAL-M, the extended equalisation and vertical-sync lengths, converter power-down, luminance processing). The firmware also relies on registers 0x0e and 0x0f for the standard choice, so the board's part is either a 22091-class part or a 22090 that decodes them. The combined TMC22090/22091/22190/22191 sheet in Raytheon's 1994 databook (a public scan, not in the Library; not read) would settle which of the two decodes registers 0x0e and 0x0f, and a board part marking or photograph would settle which part the board carries.


## Used by

- [ARM firmware (arm1.u) functions and data, one entry per symbol](../../software/ucode/arm1_functions.md)

## Cold read

Last read at 4b93c10808ba on 2026-12-24: 4 gaps fixed, 2 hardware-only, 3 model approximations listed below.

- QEMU's kona model (`iris-kona` at 9cfac1c725a9) frames and consumes the encoder load request and holds no encoder registers.
- QEMU's kona model keeps only the cursor position and control (indexed 0x200-0x204) from DAC block writes; command registers, PLL command and pixel mask are dropped. Partial: whether the firmware's 0 in the signature acquire bit changes the output.
- QEMU's kona model does not advance the DAC index after an access in 0x000-0x00f. Partial: whether the part advances there.
