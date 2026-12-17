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

**Software expectation** (`dgMakeVDacFetal` 0x0c00a108-0x0c00a3e0, `DoDGRqstLoadEncoder` 0x0c0088b4, `dgMakeEncoderFetal` 0x0c00a44c; the values are in the table below; the field decodes are in [registers.md](registers.md#words), and [dg start-up values](../dg/behaviour.md#reset-values-and-power-up-state) lists them with the rest of the display generator's):

| Index | Start-up value | Source |
|---|---|---|
| 0x004 pixel mask | 0xff (8 bits wide) | `dgMakeVDacFetal` 0x0c00a390 |
| 0x005 command register 1 | 0x88 | 0x0c00a1e4 |
| 0x006 command register 2 | 0xe4 | 0x0c00a1e4 |
| 0x007, 0x008, 0x009, 0x00d | 0 (pixel multiplexing 1:1, PLL off) | the same routine |
| 0x204 cursor control | 0 | 0x0c00a3e0 |

The decode of 0x88 and 0xe4 against the published video DAC description is in [registers.md](registers.md#words); the part's identity is inferred. The video DAC data sheet states the power-on values of the mode, command and address registers ([dac](../dac/README.md#start-up-values)); the power-on values of every other index, the cursor registers among them, are **unknown**, and no shipped software depends on them.

### Encoder load (`DoDGRqstLoadEncoder`, 0x0c0088b4)

**Established** (the whole routine and both tables read value by value). Every write is an index to the encoder's control address port (0x1800) then a value to its data port (0x1802), through `dgEncoderControlWrite` (0x0c00852c), which sends both as one 32-bit store with a short delay after each. With M the master-clock-select word, which display request 43 stores (the shipped fallback command stream sends 1, so the nonzero column is the one a normal start loads), and `m` meaning M is zero:

| Index | Value | Note |
|---|---|---|
| 0 | 0, then 0 again, then 0x19 if M is zero else 0x11 | control register 0, three writes |
| 0x0e | 0x81 | no name: the register's function is **unknown**; the encoder data sheet would give it |
| 0x0f | 0xea if M is zero else 0x90 | as 0x0e; the value changes with M, so it is part of the standard choice |
| 1 | 8 | |
| 2 | bit 0 of request word 0 moved to bit 2 | the shipped combination sends 0, so 0 |
| 3, 4 | 0 | 4 is the key control; 3 has no name here and its function is **unknown** (the encoder data sheet would give it) |

Then registers 0x10-0x1e and 0x20-0x23 (0x1f is skipped), nineteen values:

| Registers | M zero | M nonzero |
|---|---|---|
| 0x10-0x13 | 0x45, 0x0d, 0x21, 0x21 | 0x3a, 0x07, 0x1f, 0x0f |
| 0x14-0x17 | 0x16d, 0x303, 0x12b, 0x1b7 | 0x123, 0x28b, 0x105, 0x177 |
| 0x18-0x1b | 0x75, 0x19, 0x23, 0xb5 | 0x65, 0x12, 0x1c, 0x6a |
| 0x1c-0x1e | 0x93, 0x45, 0x61 | 0x4d, 0x3a, 0x52 |
| 0x20-0x23 | 0x19, 0x18, 0xf3, 0x4c | 0xc7, 0xaa, 0xaa, 0x4a |

The closing writes are register 0x26 = 0 and register 0x27 = 0 (M zero) or 0x20 (M nonzero), made by the routine's last write and not by either table. Request word 0 is made by the X server's combination callback as 1 when a host-side flag word is zero and 0 otherwise (`kona.so` 0x4fb37c); which flag it tests, and so what the bit-2 write means, is **unknown** (the encoder part's data sheet is not held and would settle it). That the two tables are two video standards is **inferred**, since the choice follows M and the board has a `pal_ntsc_sel` pin. The values above 0xff (registers 0x14-0x17) cannot cross the encoder's 8-bit netlist bus in one write ([dac wiring](../dac/README.md#board-wiring)); how the top bits arrive is **unknown**. Settling it takes the encoder part's data sheet (its register widths and any two-write sequence for the wide registers; not held, the Library has none) or the display-generator board schematic; no shipped code shows a second write, since each of these four is sent once through the same one-store routine as the narrow ones.

**Ports.** The control index is written before every access (`dgEncoderControlRead` writes the index and reads the data port back), so no shipped software depends on whether the index advances after an access, or on its width beyond the 0x00-0x27 it uses; both are **unknown**, would be settled by the encoder part's data sheet. The encoder's colour map is zeroed at start-up by one address write of 0 (0x1801) then 768 data writes of 0 to 0x1803 (256 entries of three).


## Used by

- [ARM firmware (arm1.u) functions and data, one entry per symbol](../../software/ucode/arm1_functions.md)
