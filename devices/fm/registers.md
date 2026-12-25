<!-- generated from devices/fm/registers.toml by defs-gen - do not edit, change the source -->
<!-- SPDX-License-Identifier: BSD-3-Clause -->
<!-- defs-gen 5 -->
<!-- input sha256 f91d40fec3a25563becd01e417371e0f7406207c9331c4754256022069c6899f -->

# frame-manager registers on the display bus

Frame-manager registers on the display bus: the swap strobe, the per-channel display ids and the board-level control words.

Unit `fm`, macro prefix `FM`.
Default source: back-end definitions table, formats/token/command-table.md section 6.2.

Every item has a grade: established, inferred or unknown. A grade says how the item was derived from its source; it does not claim the item was measured on silicon.

## Address spaces

| Space | Offset unit | Description |
|---|---|---|
| fm_regs | register index |  |

## Registers

| Register | Offset | Access | Width | Count | Space | Reset | Grade | Source |
|---|---|---|---|---|---|---|---|---|
| `swap_strobe` | 0x80 | w | 32 |  | fm_regs | unknown | established | back-end definitions table, formats/token/command-table.md section 6.2 |
| `video_output_display_id` | 0x81 | w | 32 | 10 | fm_regs | unknown | established | back-end definitions table, formats/token/command-table.md section 6.2 |
| `frame_window_control` | 0x8b | w | 32 |  | fm_regs | unknown | established | back-end definitions table, formats/token/command-table.md section 6.2 |
| `display_id_range` | 0x8c | w | 32 |  | fm_regs | unknown | inferred | back-end definitions table, formats/token/command-table.md section 6.2 |
| `display_id_status` | 0x8d | rw | 32 |  | fm_regs | unknown | established | back-end definitions table, formats/token/command-table.md section 6.2 |
| `clock_select` | 0x8e | w | 32 |  | fm_regs | unknown | established | back-end definitions table, formats/token/command-table.md section 6.2 |
| `intr_state` | 0x8f | w | 32 |  | fm_regs | unknown | inferred | back-end definitions table, formats/token/command-table.md section 6.2 |
| `raster_config` | 0x90 | rw | 32 |  | fm_regs | unknown | established | back-end definitions table, formats/token/command-table.md section 6.2 |

### Register `swap_strobe`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 1:0 | `strobe` | established |  | back-end definitions table, formats/token/command-table.md section 6.2 |  |

### Register `video_output_display_id`

formerly voc_did. Ten swap slots at 0x81-0x8a: the firmware's slot loop writes bus address 0x81 plus the slot number for ten slots. Slot n takes the display id of a swap for the window bound to channel slot n (slots 0-7 are the eight video outputs); that 0x89 and 0x8a serve the option channels is inferred.

Array of 10 registers, stride 1.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 5:0 | `did` | established |  | back-end definitions table, formats/token/command-table.md section 6.2 |  |

### Register `frame_window_control`

formerly xwindow

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 22 | `reset_ratio` | established |  | back-end definitions table, formats/token/command-table.md section 6.2 |  |
| 21:20 | `sync_source` | established |  | back-end definitions table, formats/token/command-table.md section 6.2 |  |
| 19:10 | `x1_inv` | established |  | back-end definitions table, formats/token/command-table.md section 6.2 |  |
| 9:0 | `x0_inv` | established |  | back-end definitions table, formats/token/command-table.md section 6.2 |  |

### Register `display_id_range`

formerly did_range. The diagnostic writes size_a = 64 and size_b = 32, the lengths of the normal display-id table (64 entries from bus 0x00) and the overlay table (32 entries from bus 0x40) it defines for the image processor, so size_a is the normal table and size_b the overlay table (inferred from the sizes; what the chip does with them is unknown).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 23:19 | `arg_d` | unknown |  | back-end definitions table, formats/token/command-table.md section 6.2 |  |
| 18:13 | `arg_c` | unknown |  | back-end definitions table, formats/token/command-table.md section 6.2 |  |
| 12:7 | `size_b` | inferred |  | back-end definitions table, formats/token/command-table.md section 6.2 |  |
| 6:0 | `size_a` | inferred |  | back-end definitions table, formats/token/command-table.md section 6.2 |  |

### Register `display_id_status`

formerly did_status. Bit 3 is read as set while a display-id table is still loading (the diagnostic's own routine name is fmDidLoadShifting). The diagnostic's table tests also write 2 here before reading a table back and 0 after; what those writes do is unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 3 | `shifting` | established |  | back-end definitions table, formats/token/command-table.md section 6.2 |  |

### Register `clock_select`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 23 | `internal` | established |  | back-end definitions table, formats/token/command-table.md section 6.2 |  |
| 22:20 | `arg_22_20` | unknown |  | back-end definitions table, formats/token/command-table.md section 6.2 |  |
| 19:10 | `y1_inv` | established |  | back-end definitions table, formats/token/command-table.md section 6.2 |  |
| 9:0 | `y0_inv` | established |  | back-end definitions table, formats/token/command-table.md section 6.2 |  |

### Register `intr_state`

### Register `raster_config`

Raster-board configuration. Write bits 7:5 (boards) and 4:0 (option, 0, 1 or 2 from the scan-chain-detected option); read bits 10:8 (stuffing, the board-count read code: 0 four boards, 1 two, 3 or 5 one, 7 none).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 10:8 | `stuffing` | established |  | back-end definitions table, formats/token/command-table.md section 6.2 |  |
| 7:5 | `boards` | established |  | back-end definitions table, formats/token/command-table.md section 6.2 |  |
| 4:0 | `option` | inferred |  | back-end definitions table, formats/token/command-table.md section 6.2 |  |
