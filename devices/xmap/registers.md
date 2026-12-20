<!-- generated from devices/xmap/registers.toml by defs-gen - do not edit, change the source -->
<!-- SPDX-License-Identifier: BSD-3-Clause -->
<!-- defs-gen 5 -->
<!-- input sha256 94ee8069231eaf394c779c849352bb417b477b275a01ac9d56a7827ec1abafbd -->

# XMAP registers and the words written through them

XMAP direct registers, indirect-memory ports and the words written through them.

Unit `xmap`, macro prefix `XMAP`.
Default source: command-table.md sections 6.3, 6.4 and 7.1 to 7.5.

Every item has a grade: established, observed, software expectation, inferred, approximation or unknown. A grade says how the item was derived from its source; it does not claim the item was measured on silicon.

## Address spaces

| Space | Offset unit | Description |
|---|---|---|
| xmap_regs | register index |  |

## Registers

| Register | Offset | Access | Width | Count | Space | Reset | Grade | Source |
|---|---|---|---|---|---|---|---|---|
| `cursor_channel` | 0x100 | w | 32 |  | xmap_regs | unknown | established | command-table.md sections 6.3, 6.4 and 7.1 to 7.5 |
| `cursor_base` | 0x101 | w | 32 |  | xmap_regs | unknown | established | command-table.md sections 6.3, 6.4 and 7.1 to 7.5 |
| `cursor_pos` | 0x102 | w | 32 |  | xmap_regs | unknown | established | command-table.md sections 6.3, 6.4 and 7.1 to 7.5 |
| `cursor_mode` | 0x103 | w | 32 |  | xmap_regs | unknown | established | command-table.md sections 6.3, 6.4 and 7.1 to 7.5 |
| `copy_strobe` | 0x104 | w | 32 |  | xmap_regs | unknown | established | command-table.md sections 6.3, 6.4 and 7.1 to 7.5 |
| `subst_enable` | 0x105 | w | 32 |  | xmap_regs | unknown | inferred | command-table.md sections 6.3, 6.4 and 7.1 to 7.5 |
| `subst_low` | 0x106 | w | 32 |  | xmap_regs | unknown | established | command-table.md sections 6.3, 6.4 and 7.1 to 7.5 |
| `subst_high` | 0x107 | w | 32 |  | xmap_regs | unknown | established | command-table.md sections 6.3, 6.4 and 7.1 to 7.5 |
| `read_select` | 0x108 | w | 32 |  | xmap_regs | unknown | inferred | command-table.md sections 6.3, 6.4 and 7.1 to 7.5 |
| `unread_09` | 0x109 | w | 32 |  | xmap_regs | unknown | unknown | command-table.md sections 6.3, 6.4 and 7.1 to 7.5 |
| `crc_status` | 0x10a | r | 32 |  | xmap_regs | unknown | established | command-table.md sections 6.3, 6.4 and 7.1 to 7.5 |
| `board_count` | 0x10b | w | 32 |  | xmap_regs | unknown | established | command-table.md sections 6.3, 6.4 and 7.1 to 7.5 |
| `display_id_compare_addr` | 0x10c | w | 32 |  | xmap_regs | unknown | inferred | command-table.md sections 6.3, 6.4 and 7.1 to 7.5 |
| `image_processor_delay` | 0x10d | w | 32 |  | xmap_regs | unknown | inferred | command-table.md sections 6.3, 6.4 and 7.1 to 7.5 |
| `pipe_delay` | 0x10e | w | 32 |  | xmap_regs | unknown | inferred | command-table.md sections 6.3, 6.4 and 7.1 to 7.5 |
| `list_chunk_config` | 0x10f | w | 32 |  | xmap_regs | unknown | inferred | command-table.md sections 6.3, 6.4 and 7.1 to 7.5 |
| `readback_enable` | 0x110 | w | 32 |  | xmap_regs | unknown | inferred | command-table.md sections 6.3, 6.4 and 7.1 to 7.5 |
| `readback_addr` | 0x111 | w | 32 |  | xmap_regs | unknown | inferred | command-table.md sections 6.3, 6.4 and 7.1 to 7.5 |
| `readback_data` | 0x112 | r | 32 |  | xmap_regs | unknown | inferred | command-table.md sections 6.3, 6.4 and 7.1 to 7.5 |
| `indirect_addr` | 0x118 | w | 32 |  | xmap_regs | unknown | established | command-table.md sections 6.3, 6.4 and 7.1 to 7.5 |
| `cmap_data` | 0x119 | w | 32 |  | xmap_regs | unknown | established | command-table.md sections 6.3, 6.4 and 7.1 to 7.5 |
| `unused_1a` | 0x11a | w | 32 |  | xmap_regs | unknown | unknown | command-table.md sections 6.3, 6.4 and 7.1 to 7.5 |
| `gamma_data` | 0x11b | w | 32 |  | xmap_regs | unknown | established | command-table.md sections 6.3, 6.4 and 7.1 to 7.5 |
| `display_id_data` | 0x11c | w | 32 |  | xmap_regs | unknown | established | command-table.md sections 6.3, 6.4 and 7.1 to 7.5 |
| `channel_setup` | 0x11d | w | 32 |  | xmap_regs | unknown | established | command-table.md sections 6.3, 6.4 and 7.1 to 7.5 |
| `table_close` | 0x11e | w | 32 |  | xmap_regs | unknown | inferred | command-table.md sections 6.3, 6.4 and 7.1 to 7.5 |
| `flush` | 0x11f | w | 32 |  | xmap_regs | unknown | inferred | command-table.md sections 6.3, 6.4 and 7.1 to 7.5 |

### Register `cursor_channel`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 4:0 | `channel` | established |  | command-table.md sections 6.3, 6.4 and 7.1 to 7.5 |  |

### Register `cursor_base`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 16:0 | `base` | established |  | command-table.md sections 6.3, 6.4 and 7.1 to 7.5 |  |

### Register `cursor_pos`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 25:13 | `y` | established |  | command-table.md sections 6.3, 6.4 and 7.1 to 7.5 |  |
| 12:0 | `x` | established |  | command-table.md sections 6.3, 6.4 and 7.1 to 7.5 |  |

### Register `cursor_mode`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 8:0 | `mode` | established | off=0, crosshair=1, glyph=2 | command-table.md sections 6.3, 6.4 and 7.1 to 7.5 |  |

### Register `copy_strobe`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 2 | `force_cursor_pos` | inferred |  | command-table.md sections 6.3, 6.4 and 7.1 to 7.5 |  |
| 0 | `copy` | established |  | command-table.md sections 6.3, 6.4 and 7.1 to 7.5 |  |

### Register `subst_enable`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 0 | `enable` | inferred |  | command-table.md sections 6.3, 6.4 and 7.1 to 7.5 |  |

### Register `subst_low`

### Register `subst_high`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 11:10 | `mode` | established |  | command-table.md sections 6.3, 6.4 and 7.1 to 7.5 |  |
| 9:0 | `colour_high` | inferred |  | command-table.md sections 6.3, 6.4 and 7.1 to 7.5 |  |

### Register `read_select`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 1:0 | `chip` | inferred |  | command-table.md sections 6.3, 6.4 and 7.1 to 7.5 |  |

### Register `unread_09`

### Register `crc_status`

Read by the diagnostic's `verify_xmap_crc_done` (`irsaudit` 0x1013a5c0): for each XMAP number 0-3 it writes the number to register 8, then reads this register up to 100 times until bit 1 is set. The other bits are unknown: nothing tests them.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 1 | `done` | inferred |  | command-table.md sections 6.3, 6.4 and 7.1 to 7.5 | Polled until set; named for the polling function, which prints it as the CRC-done bit. |

### Register `board_count`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 1:0 | `code` | established | one_board=0, two_boards=1, four_boards=2 | command-table.md sections 6.3, 6.4 and 7.1 to 7.5 |  |

### Register `display_id_compare_addr`

formerly di_compare_addr

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 5:0 | `addr` | inferred |  | command-table.md sections 6.3, 6.4 and 7.1 to 7.5 |  |

### Register `image_processor_delay`

formerly imp_delay

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 8:0 | `delay` | inferred |  | command-table.md sections 6.3, 6.4 and 7.1 to 7.5 |  |

### Register `pipe_delay`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 2:0 | `delay` | inferred |  | command-table.md sections 6.3, 6.4 and 7.1 to 7.5 |  |

### Register `list_chunk_config`

formerly fastlist_config

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 9:5 | `fixed` | inferred |  | command-table.md sections 6.3, 6.4 and 7.1 to 7.5 |  |
| 4:0 | `chunk_size` | inferred |  | command-table.md sections 6.3, 6.4 and 7.1 to 7.5 |  |

### Register `readback_enable`

Read-back control. The diagnostic's sanity test writes 1 before it reads one register back through the read-back address and data registers and 0 afterwards; the firmware writes 0 at start-up. What the register does inside the chip is unknown.

### Register `readback_addr`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 18:0 | `addr` | inferred |  | command-table.md sections 6.3, 6.4 and 7.1 to 7.5 |  |

### Register `readback_data`

### Register `indirect_addr`

formerly ind_addr

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 18 | `flag` | unknown |  | command-table.md sections 6.3, 6.4 and 7.1 to 7.5 |  |
| 17:14 | `page` | established |  | command-table.md sections 6.3, 6.4 and 7.1 to 7.5 |  |
| 13:12 | `colour` | established | red=0, green=1, blue=2 | command-table.md sections 6.3, 6.4 and 7.1 to 7.5 |  |
| 11:0 | `entry` | established |  | command-table.md sections 6.3, 6.4 and 7.1 to 7.5 |  |

### Register `cmap_data`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 29:20 | `red` | established |  | command-table.md sections 6.3, 6.4 and 7.1 to 7.5 |  |
| 19:10 | `green` | established |  | command-table.md sections 6.3, 6.4 and 7.1 to 7.5 |  |
| 9:0 | `blue` | established |  | command-table.md sections 6.3, 6.4 and 7.1 to 7.5 |  |

### Register `unused_1a`

### Register `gamma_data`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 11:0 | `entry` | established |  | command-table.md sections 6.3, 6.4 and 7.1 to 7.5 |  |

### Register `display_id_data`

formerly did_data

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 23:7 | `cmap_base` | established |  | command-table.md sections 6.3, 6.4 and 7.1 to 7.5 |  |
| 6:3 | `planes_minus_1` | established |  | command-table.md sections 6.3, 6.4 and 7.1 to 7.5 |  |
| 2 | `luminance` | established |  | command-table.md sections 6.3, 6.4 and 7.1 to 7.5 |  |
| 1 | `grey` | established |  | command-table.md sections 6.3, 6.4 and 7.1 to 7.5 |  |

### Register `channel_setup`

formerly chan_setup

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 6 | `alpha_to_blue` | established |  | command-table.md sections 6.3, 6.4 and 7.1 to 7.5 |  |
| 5 | `no_gamma` | established |  | command-table.md sections 6.3, 6.4 and 7.1 to 7.5 |  |
| 4 | `ext_gamma` | established |  | command-table.md sections 6.3, 6.4 and 7.1 to 7.5 |  |
| 3:0 | `gamma_page` | established |  | command-table.md sections 6.3, 6.4 and 7.1 to 7.5 |  |

### Register `table_close`

### Register `flush`

## Constants

| Constant | Value | Grade | Source | Description |
|---|---|---|---|---|
| `CHIP_SELECT_COUNT` | 0x4 | established | command-table.md sections 6.3, 6.4 and 7.1 to 7.5 | XMAP chips selected by the read chip select; formerly COUNT |
| `CMAP_LOAD_PIECE_WORDS` | 0x200 | established | command-table.md sections 6.3, 6.4 and 7.1 to 7.5 | colour-map and cursor loads are sent in pieces of this many words |
| `CURSOR_COLOUR_WORD` | 0x100 | established | command-table.md sections 6.3, 6.4 and 7.1 to 7.5 | first colour word of a slot; four words, pixel values 3, 2, 1, 0 |
| `CURSOR_CROSSHAIR_BLOCK` | 0x269c | established | command-table.md sections 6.3, 6.4 and 7.1 to 7.5 | address of the crosshair slot; its colour block follows at +256 |
| `CURSOR_HOT_SPOT_CROSSHAIR` | 0x20 | established | command-table.md sections 6.3, 6.4 and 7.1 to 7.5 | crosshair mode hot spot, both axes |
| `CURSOR_IMAGE_WORDS` | 0x100 | established | command-table.md sections 6.3, 6.4 and 7.1 to 7.5 | 64 rows of four words |
| `CURSOR_POS_BIAS` | 0x20 | inferred | command-table.md sections 6.3, 6.4 and 7.1 to 7.5 | added to each coordinate so the cursor can sit partly off the top-left corner |
| `CURSOR_PRIORITY_NONE` | 0x20 | established | command-table.md sections 6.3, 6.4 and 7.1 to 7.5 | cursor owner value meaning no owner; the smallest priority wins |
| `CURSOR_SLOTS` | 0x27 | established | command-table.md sections 6.3, 6.4 and 7.1 to 7.5 | slot k is at address k x 260; 10140 words used |
| `CURSOR_SLOT_WORDS` | 0x104 | established | command-table.md sections 6.3, 6.4 and 7.1 to 7.5 | words per cursor slot: 256 image words, 4 colour words |
| `DID_ENTRIES` | 0x80 | established | command-table.md sections 6.3, 6.4 and 7.1 to 7.5 | per-display-id mode table entries; the last doubles as the sequence-number push slot |
| `EXT_GAMMA_ENTRIES` | 0x400 | established | command-table.md sections 6.3, 6.4 and 7.1 to 7.5 |  |
| `EXT_GAMMA_MARKER` | 0xdeadfeed | established | command-table.md sections 6.3, 6.4 and 7.1 to 7.5 | first word of an external gamma load, then the count 1024 |
| `GAMMA_ENTRIES_PER_PAGE` | 0x1000 | established | command-table.md sections 6.3, 6.4 and 7.1 to 7.5 | per colour; each colour-map index fills two consecutive entries |
| `GAMMA_PAGES` | 0x10 | established | command-table.md sections 6.3, 6.4 and 7.1 to 7.5 |  |
| `TRAILING_FLUSH_WRITES` | 0x3 | established | command-table.md sections 6.3, 6.4 and 7.1 to 7.5 | flush writes before the table-close write and again after it |

## Test vectors

A vector is a value recorded from a source. An example only shows the layout.

| Target | Value | Kind | Decoded |
|---|---|---|---|
| `cursor_pos` | 0x2001 | example | x=1, y=1 |
| `list_chunk_config` | 0x339 | vector | chunk_size=25, fixed=25 |
| `indirect_addr` | 0x40000 | example | entry=0, colour=0, page=0, flag=1 |
| `display_id_data` | 0x80050 | vector | grey=0, luminance=0, planes_minus_1=10, cmap_base=4096 |
