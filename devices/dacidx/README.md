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

**Software expectation** (`dgMakeVDacFetal` 0x0c00a108-0x0c00a3e0, `DoDGRqstLoadEncoder` 0x0c0088b4, `dgMakeEncoderFetal` 0x0c00a44c; the values are listed in [registers.md](registers.md#words) and [dg start-up values](../dg/behaviour.md#reset-values-and-power-up-state)):

| Index | Start-up value | Source |
|---|---|---|
| 0x004 pixel mask | 0xff (8 bits wide) | `dgMakeVDacFetal` 0x0c00a390 |
| 0x005 command register 1 | 0x88 | 0x0c00a1e4 |
| 0x006 command register 2 | 0xe4 | 0x0c00a1e4 |
| 0x007, 0x008, 0x009, 0x00d | 0 (pixel multiplexing 1:1, PLL off) | the same routine |
| 0x204 cursor control | 0 | 0x0c00a3e0 |

The decode of 0x88 and 0xe4 against the published video DAC description is in [registers.md](registers.md#words); the part's identity is inferred. For the encoder, `DoDGRqstLoadEncoder` clears control register 0 twice and rewrites it from the master-clock-select word, writes fixed values to the mode, clock and sync registers with bit 2 of register 2 taken from the request word, loads one of two fixed 19-value tables into registers 0x10-0x23 (0x1f skipped) chosen by the master-clock-select word (the first table when it is zero, the second otherwise, and only the second leaves 0x20 in register 0x27), and ends with registers 0x26 and 0x27. The encoder's colour map is zeroed at start-up. The values of the two tables are in `arm1.u`; they are not reproduced here. The video DAC data sheet states the power-on values of the mode, command and address registers ([dac](../dac/README.md#start-up-values)); the power-on values of every other index, the cursor registers among them, are **unknown**, and no shipped software depends on them.


## Used by

- [ARM firmware (arm1.u) functions and data, one entry per symbol](../../software/ucode/arm1_functions.md)
