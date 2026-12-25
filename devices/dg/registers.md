<!-- generated from devices/dg/registers.toml by defs-gen - do not edit, change the source -->
<!-- SPDX-License-Identifier: BSD-3-Clause -->
<!-- defs-gen 5 -->
<!-- input sha256 3ffd423a102f8374bf10fa5e524034946d582321754d567ea7484f2f43a04e30 -->

# display generator display-bus map of the InfiniteReality pipe

The display generator's bus address map and the display-bus registers no other unit describes. The host kernel reaches the bus through an address port and a data port in the host interface (hip: host_vc_address and host_vc_data); the firmware reaches it through a window in its own address space, one 32-bit word per bus address. Offsets in the dg_bus space are bus addresses. The XMAP, video-output, DAC, frame-manager and host-interface registers on this bus are in the xmap, voc, dac, dacidx, fm and hip units; this unit adds the block map, the display-id mode table and the XMAP clock select, and records the addresses of the alternate clock select and the attach probe word as constants. Option-board blocks above the base board's are known only as the addresses the firmware writes and are not described. Reset values are not given.

Unit `dg`, macro prefix `DG`.
Default source: DG.h (devices/dg), the kernel video and attach code, and the display-generator firmware's bus accesses.

Every item has a grade: established, inferred or unknown. A grade says how the item was derived from its source; it does not claim the item was measured on silicon.

## Address spaces

| Space | Offset unit | Description |
|---|---|---|
| dg_bus | register index | display-bus addresses, one 32-bit word per address |

## Registers

| Register | Offset | Access | Width | Count | Space | Reset | Grade | Source |
|---|---|---|---|---|---|---|---|---|
| `dispmode` | 0x0 | w | 32 | 128 | dg_bus | unknown | established | DG.h (devices/dg), the kernel video and attach code, and the display-generator firmware's bus accesses |
| `xmap_clock` | 0x1900 | w | 32 |  | dg_bus | unknown | established | DG.h (devices/dg), the kernel video and attach code, and the display-generator firmware's bus accesses |

### Register `dispmode`

Display-id mode table, one bus address per display id from 0 to 0x7f. The mode request writes its mode byte (third payload word) to the address its second word names, the display id, after updating the frame manager's swap table when the first word is nonzero; the default-state request DoDGRqstFetal, run at every start, writes 0x20 to the first 0x40 entries and 0 to the next 0x20. Inferred: each entry steers pixels carrying that display id.

Array of 128 registers, stride 1.

### Register `xmap_clock`

XMAP clock select. Established: `DoDGRqstXMapClockSelect` writes the request word, 0 or 1, here when the board-type word is zero (to 0x8000 otherwise), and any other request value prints an error. Inferred, from the handler's name: the value picks one of two XMAP clock sources, and the board type decides which bus address holds the control.

## Words

| Word | Width | Grade | Source |
|---|---|---|---|
| `ATTACH_PROBE` | 32 | established | DG.h (devices/dg), the kernel video and attach code, and the display-generator firmware's bus accesses |

### Word `ATTACH_PROBE`

Board-set probe word, read once at attach. The kernel reads it and then the first video DAC block; if bit 10 of the DAC word is set it records board set 2 and inventory type 19, otherwise the low two bits of this word decide: 1 records board set 5 and type 22, 2 records board set 6 and type 23, other values leave both alone. Why the low bits read 1 or 2, and bits 31:2, are unknown: no shipped software depends on them beyond this test.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 1:0 | `board_code` | inferred |  | DG.h (devices/dg), the kernel video and attach code, and the display-generator firmware's bus accesses | Selects the later board sets, which older driver headers predate (inferred). |

## Constants

| Constant | Value | Grade | Source | Description |
|---|---|---|---|---|
| `ARM_WINDOW` | 0x600000 | established | DG.h (devices/dg), the kernel video and attach code, and the display-generator firmware's bus accesses | The firmware-side window onto the display bus: bus address a is at this base plus 4 a. The firmware's bus read and write requests use it. Inferred to be the same space the kernel reaches through the address and data ports, because the cursor registers, the swap strobe and the video-DAC blocks are written by both with the same values. |
| `ATTACH_PROBE_ADDR` | 0x8800 | established | DG.h (devices/dg), the kernel video and attach code, and the display-generator firmware's bus accesses | Bus address of the board-set probe word the kernel reads once at attach; see the ATTACH_PROBE word. The firmware also uses this address as the data word of the I2C controller it hands to its monitor-name routine. |
| `ENC_BASE` | 0x1800 | established | DG.h (devices/dg), the kernel video and attach code, and the display-generator firmware's bus accesses | Start of the four consecutive bus addresses that the firmware's encoder routines write (established): a control register file reached through an address and a data port, and a colour map with its own address and data ports (the dac unit lists the four ports). That the chip behind them is the video encoder is inferred from the routine names. |
| `GDAC_BASE` | 0x1300 | established | DG.h (devices/dg), the kernel video and attach code, and the display-generator firmware's bus accesses | Gain DAC register file: the pair of channels n is at this bus address plus GDAC_STRIDE times n. One chip carrying the gains of two channels is inferred. |
| `GDAC_EVEN_C0` | 0xf | established | DG.h (devices/dg), the kernel video and attach code, and the display-generator firmware's bus accesses | Register the gain write picks for colour index 0 of an even channel in a pair. |
| `GDAC_EVEN_C1` | 0x4 | established | DG.h (devices/dg), the kernel video and attach code, and the display-generator firmware's bus accesses | Register for colour index 1 of an even channel. |
| `GDAC_EVEN_C2` | 0x5 | established | DG.h (devices/dg), the kernel video and attach code, and the display-generator firmware's bus accesses | Register for colour index 2 of an even channel. |
| `GDAC_ODD_C0` | 0x17 | established | DG.h (devices/dg), the kernel video and attach code, and the display-generator firmware's bus accesses | Register for colour index 0 of an odd channel. |
| `GDAC_ODD_C1` | 0x2 | established | DG.h (devices/dg), the kernel video and attach code, and the display-generator firmware's bus accesses | Register for colour index 1 of an odd channel. |
| `GDAC_ODD_C2` | 0x3 | established | DG.h (devices/dg), the kernel video and attach code, and the display-generator firmware's bus accesses | Register for colour index 2 of an odd channel. |
| `GDAC_STRIDE` | 0x100 | established | DG.h (devices/dg), the kernel video and attach code, and the display-generator firmware's bus accesses | Bus addresses per gain DAC pair block. |
| `VDAC_BASE` | 0xb00 | established | DG.h (devices/dg), the kernel video and attach code, and the display-generator firmware's bus accesses | Video DAC register file: channel n is at this bus address plus VDAC_STRIDE times n; see the dac unit. One DAC per output channel is inferred; start-up initialises all of them. |
| `VDAC_STRIDE` | 0x100 | established | DG.h (devices/dg), the kernel video and attach code, and the display-generator firmware's bus accesses | Bus addresses per video DAC block. |
| `VOC_BASE` | 0x200 | established | DG.h (devices/dg), the kernel video and attach code, and the display-generator firmware's bus accesses | Start of the video-output-chip register blocks: VOC id v is at this bus address plus VOC_STRIDE times v; see the voc unit. Ids 0 to 7 are the base board's channels and larger ids are inferred to be option-board VOCs. |
| `VOC_STRIDE` | 0x100 | established | DG.h (devices/dg), the kernel video and attach code, and the display-generator firmware's bus accesses | Bus addresses per VOC block: every per-channel routine builds its address from the id shifted left by 10 in firmware bytes, which is 256 bus addresses. Each VOC is inferred to decode an 8-bit register number. |
| `XMAP_BASE` | 0x100 | established | DG.h (devices/dg), the kernel video and attach code, and the display-generator firmware's bus accesses | Start of the XMAP register window: XMAP register n is at this bus address plus n. The kernel writes the cursor values here and the firmware initialises the first block; see the xmap unit. The chips behind the window are inferred from function names. |
| `XMAP_CLOCK_ALT_ADDR` | 0x8000 | established | DG.h (devices/dg), the kernel video and attach code, and the display-generator firmware's bus accesses | Bus address of the XMAP clock select on boards whose board-type word is not zero: the same request word is written here instead of xmap_clock. |
