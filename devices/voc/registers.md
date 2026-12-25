<!-- generated from devices/voc/registers.toml by defs-gen - do not edit, change the source -->
<!-- SPDX-License-Identifier: BSD-3-Clause -->
<!-- defs-gen 5 -->
<!-- input sha256 c92a8cdcc00312e543d8c981f32bb1d6356168244eaffad4289121823ed01b7b -->

# video-output chip (VOC) registers

Video-output chip registers of channel id 0 on the display bus.

Unit `voc`, macro prefix `VOC`.
Default source: back-end definitions table, formats/token/command-table.md section 6.5.

Every item has a grade: established, inferred or unknown. A grade says how the item was derived from its source; it does not claim the item was measured on silicon.

## Address spaces

| Space | Offset unit | Description |
|---|---|---|
| voc_regs | register index |  |

## Registers

| Register | Offset | Access | Width | Count | Space | Reset | Grade | Source |
|---|---|---|---|---|---|---|---|---|
| `status` | 0x200 | r | 32 |  | voc_regs | unknown | established | command-table.md section 6.5: dg README, dg register list, irsaudit RegInfo tables |
| `control` | 0x201 | rw | 32 |  | voc_regs | unknown | established | command-table.md section 6.5: dg README, dg register list, irsaudit RegInfo tables |
| `dbuf_request` | 0x202 | rw | 32 |  | voc_regs | unknown | established | command-table.md section 6.5: irsaudit RegInfo tables |
| `req_window` | 0x203 | rw | 32 |  | voc_regs | unknown | established | command-table.md section 6.5: dg README, irsaudit RegInfo tables |
| `req_origin` | 0x204 | rw | 32 |  | voc_regs | unknown | established | command-table.md section 6.5: dg README, irsaudit RegInfo tables |
| `req_size` | 0x205 | rw | 32 |  | voc_regs | unknown | established | command-table.md section 6.5: dg README, irsaudit RegInfo tables |
| `seq_control` | 0x206 | rw | 32 |  | voc_regs | unknown | established | command-table.md section 6.5: dg README, irsaudit RegInfo tables |
| `seq_initial` | 0x207 | rw | 32 |  | voc_regs | unknown | established | command-table.md section 6.5: dg README, irsaudit RegInfo tables |
| `genlock_vphase` | 0x208 | rw | 32 |  | voc_regs | unknown | established | command-table.md section 6.5: dg README, irsaudit RegInfo tables |
| `state_table` | 0x209 | rw | 32 |  | voc_regs | unknown | established | command-table.md section 6.5: dg README, irsaudit RegInfo tables |
| `line_type_a` | 0x20a | rw | 32 |  | voc_regs | unknown | established | command-table.md section 6.5: dg README, irsaudit RegInfo tables |
| `line_type_b` | 0x20b | rw | 32 |  | voc_regs | unknown | established | command-table.md section 6.5: dg README, irsaudit RegInfo tables |
| `edge_slot` | 0x20c | rw | 32 | 8 | voc_regs | unknown | established | command-table.md section 6.5: dg README, irsaudit RegInfo tables |
| `pixel_blank` | 0x214 | rw | 32 |  | voc_regs | unknown | established | command-table.md section 6.5: dg README, irsaudit RegInfo tables |
| `pfd_control` | 0x230 | rw | 32 |  | voc_regs | unknown | established | command-table.md section 6.5: dg README, irsaudit RegInfo tables |
| `seq_low` | 0x231 | rw | 32 |  | voc_regs | unknown | established | command-table.md section 6.5: dg README, irsaudit RegInfo tables |
| `seq_high` | 0x232 | rw | 32 |  | voc_regs | unknown | established | command-table.md section 6.5: dg README, irsaudit RegInfo tables |
| `pfd_diag` | 0x233 | rw | 32 |  | voc_regs | unknown | established | command-table.md section 6.5: dg README, irsaudit RegInfo tables |
| `frame_duration` | 0x234 | rw | 32 |  | voc_regs | unknown | established | command-table.md section 6.5: dg README, irsaudit RegInfo tables |
| `sync_detect_control` | 0x243 | rw | 32 |  | voc_regs | unknown | established | command-table.md section 6.5: dg README, irsaudit RegInfo tables |
| `req_control` | 0x244 | rw | 32 |  | voc_regs | unknown | established | command-table.md section 6.5: dg README, irsaudit RegInfo tables |
| `tiles_per_row` | 0x245 | rw | 32 |  | voc_regs | unknown | established | command-table.md section 6.5: dg README, irsaudit RegInfo tables |
| `line_start` | 0x247 | rw | 32 |  | voc_regs | unknown | established | command-table.md section 6.5: dg README, dg register list |
| `line_middle` | 0x248 | rw | 32 |  | voc_regs | unknown | established | command-table.md section 6.5: dg README, dg register list |
| `line_end` | 0x249 | rw | 32 |  | voc_regs | unknown | established | command-table.md section 6.5: dg README, dg register list |
| `pan` | 0x24a | rw | 32 |  | voc_regs | unknown | established | command-table.md section 6.5: dg README, irsaudit RegInfo tables |
| `z_request` | 0x24b | rw | 32 |  | voc_regs | unknown | established | command-table.md section 6.5: irsaudit RegInfo tables |
| `field_start0` | 0x250 | rw | 32 | 8 | voc_regs | unknown | inferred | command-table.md section 6.5: dg README, irsaudit RegInfo tables |
| `field_start1` | 0x258 | rw | 32 | 8 | voc_regs | unknown | inferred | command-table.md section 6.5: dg README, irsaudit RegInfo tables |
| `field_pattern` | 0x260 | rw | 32 | 8 | voc_regs | unknown | inferred | command-table.md section 6.5: dg README, irsaudit RegInfo tables |
| `pll_control` | 0x270 | rw | 32 |  | voc_regs | unknown | established | command-table.md section 6.5: dg README, irsaudit RegInfo tables |
| `pll_address` | 0x271 | rw | 32 |  | voc_regs | unknown | established | command-table.md section 6.5: dg README, irsaudit RegInfo tables |
| `pll_readback` | 0x272 | r | 32 |  | voc_regs | unknown | established | command-table.md section 6.5: dg README, irsaudit RegInfo tables |
| `pll_data` | 0x273 | rw | 32 |  | voc_regs | unknown | established | command-table.md section 6.5: dg README, irsaudit RegInfo tables |
| `genlock_hclock` | 0x281 | rw | 32 |  | voc_regs | unknown | established | command-table.md section 6.5: dg README, irsaudit RegInfo tables |
| `genlock_line_ratio` | 0x282 | rw | 32 |  | voc_regs | unknown | established | command-table.md section 6.5: dg README, irsaudit RegInfo tables |
| `hmask2` | 0x283 | rw | 32 |  | voc_regs | unknown | established | command-table.md section 6.5: irsaudit RegInfo tables |
| `backporch_clamp` | 0x284 | rw | 32 |  | voc_regs | unknown | established | command-table.md section 6.5: irsaudit RegInfo tables |
| `fifo_control` | 0x28a | rw | 32 |  | voc_regs | unknown | established | command-table.md section 6.5: dg README, dg register list, irsaudit RegInfo tables |
| `fifo_pointer` | 0x28b | rw | 32 |  | voc_regs | unknown | established | command-table.md section 6.5: irsaudit RegInfo tables |
| `sac_control` | 0x28d | rw | 32 |  | voc_regs | unknown | established | command-table.md section 6.5: irsaudit RegInfo tables |
| `scaler_control` | 0x28f | rw | 32 |  | voc_regs | unknown | established | command-table.md section 6.5: irsaudit RegInfo tables, dg_requests.md |
| `x_coeff_max` | 0x290 | rw | 32 |  | voc_regs | unknown | established | command-table.md section 6.5: dg register list, irsaudit RegInfo tables |
| `x_slope` | 0x291 | rw | 32 |  | voc_regs | unknown | established | command-table.md section 6.5: dg register list, irsaudit RegInfo tables |
| `x_delta` | 0x292 | rw | 32 |  | voc_regs | unknown | established | command-table.md section 6.5: dg register list, irsaudit RegInfo tables |
| `x_seg_start` | 0x293 | rw | 32 | 4 | voc_regs | unknown | established | command-table.md section 6.5: dg register list, irsaudit RegInfo tables |
| `y_coeff_max` | 0x297 | rw | 32 |  | voc_regs | unknown | established | command-table.md section 6.5: dg register list, irsaudit RegInfo tables |
| `y_slope` | 0x298 | rw | 32 |  | voc_regs | unknown | established | command-table.md section 6.5: dg register list, irsaudit RegInfo tables |
| `y_delta` | 0x299 | rw | 32 |  | voc_regs | unknown | established | command-table.md section 6.5: dg register list, irsaudit RegInfo tables |
| `y_seg_start` | 0x29a | rw | 32 | 4 | voc_regs | unknown | established | command-table.md section 6.5: dg register list, irsaudit RegInfo tables |

### Register `status`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 24 | `int_host` | established |  | command-table.md section 6.5: dg README, dg register list, irsaudit RegInfo tables |  |
| 23 | `int_vdrc` | established |  | command-table.md section 6.5: dg README, dg register list, irsaudit RegInfo tables |  |
| 22 | `int_ext_frame` | established |  | command-table.md section 6.5: dg README, dg register list, irsaudit RegInfo tables |  |
| 21 | `int_ext_sync_detect` | established |  | command-table.md section 6.5: dg README, dg register list, irsaudit RegInfo tables |  |
| 20 | `int_ext_sync_loss` | established |  | command-table.md section 6.5: dg README, dg register list, irsaudit RegInfo tables |  |
| 19 | `int_fifo_under` | established |  | command-table.md section 6.5: dg README, dg register list, irsaudit RegInfo tables |  |
| 18 | `int_fifo_over` | established |  | command-table.md section 6.5: dg README, dg register list, irsaudit RegInfo tables |  |
| 17:16 | `fs_colour_field` | established |  | command-table.md section 6.5: dg README, dg register list, irsaudit RegInfo tables |  |
| 13 | `vdrc_enable` | established |  | command-table.md section 6.5: dg README, dg register list, irsaudit RegInfo tables |  |
| 12 | `xmapreg_load` | established |  | command-table.md section 6.5: dg README, dg register list, irsaudit RegInfo tables |  |
| 11 | `impreg_load` | established |  | command-table.md section 6.5: dg README, dg register list, irsaudit RegInfo tables |  |
| 10 | `stereo_out` | established |  | command-table.md section 6.5: dg README, dg register list, irsaudit RegInfo tables |  |
| 9 | `line_start` | established |  | command-table.md section 6.5: dg README, dg register list, irsaudit RegInfo tables |  |
| 8 | `video_active` | established |  | command-table.md section 6.5: dg README, dg register list, irsaudit RegInfo tables |  |
| 7 | `frame_start` | established |  | command-table.md section 6.5: dg README, dg register list, irsaudit RegInfo tables |  |
| 6 | `field` | established |  | command-table.md section 6.5: dg README, dg register list, irsaudit RegInfo tables |  |
| 5 | `field_start` | established |  | command-table.md section 6.5: dg README, dg register list, irsaudit RegInfo tables |  |
| 4 | `trisync` | established |  | command-table.md section 6.5: dg README, dg register list, irsaudit RegInfo tables |  |
| 3 | `cblank` | established |  | command-table.md section 6.5: dg README, dg register list, irsaudit RegInfo tables |  |
| 2 | `csync` | established |  | command-table.md section 6.5: dg README, dg register list, irsaudit RegInfo tables |  |
| 1 | `vsync` | established |  | command-table.md section 6.5: dg README, dg register list, irsaudit RegInfo tables |  |
| 0 | `hsync` | established |  | command-table.md section 6.5: dg README, dg register list, irsaudit RegInfo tables |  |

### Register `control`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 11:9 | `pixel_mux` | established | p4_4=0, p4_2=1, p4_1=2, p4_8=3, fs_4=4, fs_2=5, fs_1=6, fs_8=7 | command-table.md section 6.5: dg README, dg register list, irsaudit RegInfo tables |  |
| 8 | `ie_host` | established |  | command-table.md section 6.5: dg README, dg register list, irsaudit RegInfo tables |  |
| 7 | `ie_vdrc` | established |  | command-table.md section 6.5: dg README, dg register list, irsaudit RegInfo tables |  |
| 6 | `ie_ext_frame` | established |  | command-table.md section 6.5: dg README, dg register list, irsaudit RegInfo tables |  |
| 5 | `ie_ext_sync_detect` | established |  | command-table.md section 6.5: dg README, dg register list, irsaudit RegInfo tables |  |
| 4 | `ie_ext_sync_loss` | established |  | command-table.md section 6.5: dg README, dg register list, irsaudit RegInfo tables |  |
| 3 | `ie_fifo_under` | established |  | command-table.md section 6.5: dg README, dg register list, irsaudit RegInfo tables |  |
| 2 | `ie_fifo_over` | established |  | command-table.md section 6.5: dg README, dg register list, irsaudit RegInfo tables |  |
| 1:0 | `dbuf_mode` | established | immediate=0, copy_impreg_load=1, copy_swap=2, copy_frame=3 | command-table.md section 6.5: dg README, dg register list, irsaudit RegInfo tables |  |

### Register `dbuf_request`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 0 | `enable` | established |  | command-table.md section 6.5: irsaudit RegInfo tables |  |

### Register `req_window`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 14:5 | `width_groupxels_m1` | established |  | command-table.md section 6.5: dg README, irsaudit RegInfo tables |  |
| 4:0 | `channel` | established |  | command-table.md section 6.5: dg README, irsaudit RegInfo tables |  |

### Register `req_origin`

Requester window origin. The firmware's window loader writes x / 4 in bits 21:12 and y in bits 11:0, or 0 when its first two channel arguments are equal.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 21:12 | `x_groupxel` | established |  | command-table.md section 6.5: dg README, irsaudit RegInfo tables |  |
| 11:0 | `y` | established |  | command-table.md section 6.5: dg README, irsaudit RegInfo tables |  |

### Register `req_size`

Requester window size. The firmware's window loader writes the width in groupxels (rounded up) in bits 21:12 and the height in lines in bits 11:0.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 21:12 | `width_groupxels` | established |  | command-table.md section 6.5: dg README, irsaudit RegInfo tables |  |
| 11:0 | `height` | established |  | command-table.md section 6.5: dg README, irsaudit RegInfo tables |  |

### Register `seq_control`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 12:9 | `reset_rate` | established |  | command-table.md section 6.5: dg README, irsaudit RegInfo tables |  |
| 8:4 | `line_edge_select` | established |  | command-table.md section 6.5: dg README, irsaudit RegInfo tables |  |
| 3 | `clear_state_pointer` | established |  | command-table.md section 6.5: dg README, irsaudit RegInfo tables |  |
| 2:1 | `reset_source` | established | none=0, output_format_a=1, phase_detector=3 | command-table.md section 6.5: dg README, irsaudit RegInfo tables |  |
| 0 | `enable` | established |  | command-table.md section 6.5: dg README, irsaudit RegInfo tables |  |

### Register `seq_initial`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:19 | `vphase_count` | established |  | command-table.md section 6.5: dg README, irsaudit RegInfo tables |  |
| 18 | `tristate_vsync` | established |  | command-table.md section 6.5: dg README, irsaudit RegInfo tables |  |
| 17 | `tristate_hsync` | established |  | command-table.md section 6.5: dg README, irsaudit RegInfo tables |  |
| 16 | `tristate_csync` | established |  | command-table.md section 6.5: dg README, irsaudit RegInfo tables |  |
| 13:0 | `initial_levels` | established |  | command-table.md section 6.5: dg README, irsaudit RegInfo tables |  |

### Register `genlock_vphase`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 29 | `hysteresis_enable` | established |  | command-table.md section 6.5: dg README, irsaudit RegInfo tables |  |
| 28:26 | `hysteresis_width` | established |  | command-table.md section 6.5: dg README, irsaudit RegInfo tables |  |
| 25:13 | `external_vphase` | established |  | command-table.md section 6.5: dg README, irsaudit RegInfo tables |  |
| 12:0 | `internal_vphase` | established |  | command-table.md section 6.5: dg README, irsaudit RegInfo tables |  |

### Register `state_table`

State-table port; each word holds two states, the even state first.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:27 | `odd_line_type` | established |  | command-table.md section 6.5: dg README, irsaudit RegInfo tables |  |
| 26:16 | `odd_repeat` | established |  | command-table.md section 6.5: dg README, irsaudit RegInfo tables |  |
| 15:11 | `even_line_type` | established |  | command-table.md section 6.5: dg README, irsaudit RegInfo tables |  |
| 10:0 | `even_repeat` | established |  | command-table.md section 6.5: dg README, irsaudit RegInfo tables |  |

### Register `line_type_a`

Selected line type, word A: the edge mask for edges 0-31.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:0 | `edge_mask_lo` | established |  | command-table.md section 6.5: dg README, irsaudit RegInfo tables |  |

### Register `line_type_b`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 30:18 | `length_m3` | established |  | command-table.md section 6.5: dg README, irsaudit RegInfo tables |  |
| 17:0 | `edge_mask_hi` | established |  | command-table.md section 6.5: dg README, irsaudit RegInfo tables |  |

### Register `edge_slot`

Array of 8 registers, stride 1.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 12:0 | `position` | established |  | command-table.md section 6.5: dg README, irsaudit RegInfo tables |  |

### Register `pixel_blank`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 16 | `enable` | established |  | command-table.md section 6.5: dg README, irsaudit RegInfo tables |  |
| 15:8 | `last` | established |  | command-table.md section 6.5: dg README, irsaudit RegInfo tables |  |
| 7:0 | `first` | established |  | command-table.md section 6.5: dg README, irsaudit RegInfo tables |  |

### Register `pfd_control`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 29:26 | `line_count_hi` | established |  | command-table.md section 6.5: dg README, irsaudit RegInfo tables |  |
| 25:24 | `csync_source` | established | internal=0, external=1, output_format=2 | command-table.md section 6.5: dg README, irsaudit RegInfo tables |  |
| 23:16 | `line_count` | established |  | command-table.md section 6.5: dg README, irsaudit RegInfo tables |  |
| 15:5 | `precision` | established |  | command-table.md section 6.5: dg README, irsaudit RegInfo tables |  |
| 4 | `frame_select` | established |  | command-table.md section 6.5: dg README, irsaudit RegInfo tables |  |
| 3:2 | `clock_select` | established | host=0, host_div2=1, host_div4=2, fourth=3 | command-table.md section 6.5: dg README, irsaudit RegInfo tables |  |
| 1 | `flip` | established |  | command-table.md section 6.5: dg README, irsaudit RegInfo tables |  |
| 0 | `enable` | established |  | command-table.md section 6.5: dg README, irsaudit RegInfo tables |  |

### Register `seq_low`

### Register `seq_high`

### Register `pfd_diag`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 23:12 | `previous` | established |  | command-table.md section 6.5: dg README, irsaudit RegInfo tables |  |
| 11:0 | `duration` | established |  | command-table.md section 6.5: dg README, irsaudit RegInfo tables |  |

### Register `frame_duration`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 19:0 | `duration` | established |  | command-table.md section 6.5: dg README, irsaudit RegInfo tables |  |

### Register `sync_detect_control`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 18 | `frame_ref_select` | established |  | command-table.md section 6.5: dg README, irsaudit RegInfo tables |  |
| 17:15 | `frames_on` | established |  | command-table.md section 6.5: dg README, irsaudit RegInfo tables |  |
| 14:12 | `frames_off` | established |  | command-table.md section 6.5: dg README, irsaudit RegInfo tables |  |
| 11:1 | `line_count` | established |  | command-table.md section 6.5: dg README, irsaudit RegInfo tables |  |
| 0 | `enable` | established |  | command-table.md section 6.5: dg README, irsaudit RegInfo tables |  |

### Register `req_control`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 23 | `interlaced_cursor` | established |  | command-table.md section 6.5: dg README, irsaudit RegInfo tables |  |
| 22 | `arbiter_status` | established |  | command-table.md section 6.5: dg README, irsaudit RegInfo tables |  |
| 21:11 | `fifo_balance` | established |  | command-table.md section 6.5: dg README, irsaudit RegInfo tables |  |
| 10 | `transfer_z` | established |  | command-table.md section 6.5: dg README, irsaudit RegInfo tables |  |
| 9 | `transfer_alpha` | established |  | command-table.md section 6.5: dg README, irsaudit RegInfo tables |  |
| 8 | `transfer_size` | inferred |  | command-table.md section 6.5: dg README, irsaudit RegInfo tables |  |
| 7 | `dither` | established |  | command-table.md section 6.5: dg README, irsaudit RegInfo tables |  |
| 6:5 | `pixel_size` | established | small=0, medium=1, large=2, xlarge=3 | command-table.md section 6.5: dg README, irsaudit RegInfo tables |  |
| 4 | `request_done` | established |  | command-table.md section 6.5: dg README, irsaudit RegInfo tables |  |
| 3 | `ext_request` | established |  | command-table.md section 6.5: dg README, irsaudit RegInfo tables |  |
| 2 | `ext_request_enable` | established |  | command-table.md section 6.5: dg README, irsaudit RegInfo tables |  |
| 1 | `read_enable` | established |  | command-table.md section 6.5: dg README, irsaudit RegInfo tables |  |
| 0 | `enable` | established |  | command-table.md section 6.5: dg README, irsaudit RegInfo tables |  |

### Register `tiles_per_row`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 4:0 | `tiles` | established |  | command-table.md section 6.5: dg README, irsaudit RegInfo tables |  |

### Register `line_start`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 14 | `valid` | established |  | command-table.md section 6.5: dg README, dg register list |  |
| 13:3 | `groupxels_m1` | established |  | command-table.md section 6.5: dg README, dg register list |  |
| 2:0 | `tiles_m1` | established |  | command-table.md section 6.5: dg README, dg register list |  |

### Register `line_middle`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 22:15 | `repeat_count` | established |  | command-table.md section 6.5: dg README, dg register list |  |
| 14 | `valid` | established |  | command-table.md section 6.5: dg README, dg register list |  |
| 13:3 | `groupxels_m1` | established |  | command-table.md section 6.5: dg README, dg register list |  |
| 2:0 | `tiles_m1` | established |  | command-table.md section 6.5: dg README, dg register list |  |

### Register `line_end`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 14 | `valid` | established |  | command-table.md section 6.5: dg README, dg register list |  |
| 13:3 | `groupxels_m1` | established |  | command-table.md section 6.5: dg README, dg register list |  |
| 2:0 | `tiles_m1` | established |  | command-table.md section 6.5: dg README, dg register list |  |

### Register `pan`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:6 | `pixel_offset` | established |  | command-table.md section 6.5: dg README, irsaudit RegInfo tables |  |
| 5:0 | `groupxel_offset` | established |  | command-table.md section 6.5: dg README, irsaudit RegInfo tables |  |

### Register `z_request`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 4 | `enable` | established |  | command-table.md section 6.5: irsaudit RegInfo tables |  |
| 3:0 | `field_count` | established |  | command-table.md section 6.5: irsaudit RegInfo tables |  |

### Register `field_start0`

Array of 8 registers, stride 1.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 23:20 | `skip` | established |  | command-table.md section 6.5: dg README, irsaudit RegInfo tables |  |
| 19:7 | `first_tile` | established |  | command-table.md section 6.5: dg README, irsaudit RegInfo tables |  |
| 6:0 | `start_line` | established |  | command-table.md section 6.5: dg README, irsaudit RegInfo tables |  |

### Register `field_start1`

Array of 8 registers, stride 1.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 23:20 | `skip` | established |  | command-table.md section 6.5: dg README, irsaudit RegInfo tables |  |
| 19:7 | `first_tile` | established |  | command-table.md section 6.5: dg README, irsaudit RegInfo tables |  |
| 6:0 | `start_line` | established |  | command-table.md section 6.5: dg README, irsaudit RegInfo tables |  |

### Register `field_pattern`

Array of 8 registers, stride 1.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 27:24 | `next_cursor_offset` | established |  | command-table.md section 6.5: dg README, irsaudit RegInfo tables |  |
| 23:12 | `active_lines` | established |  | command-table.md section 6.5: dg README, irsaudit RegInfo tables |  |
| 11:10 | `colour3` | established |  | command-table.md section 6.5: dg README, irsaudit RegInfo tables |  |
| 9 | `eye3` | established |  | command-table.md section 6.5: dg README, irsaudit RegInfo tables |  |
| 8:7 | `colour2` | established |  | command-table.md section 6.5: dg README, irsaudit RegInfo tables |  |
| 6 | `eye2` | established |  | command-table.md section 6.5: dg README, irsaudit RegInfo tables |  |
| 5:4 | `colour1` | established |  | command-table.md section 6.5: dg README, irsaudit RegInfo tables |  |
| 3 | `eye1` | established |  | command-table.md section 6.5: dg README, irsaudit RegInfo tables |  |
| 2:1 | `colour0` | established |  | command-table.md section 6.5: dg README, irsaudit RegInfo tables |  |
| 0 | `eye0` | established |  | command-table.md section 6.5: dg README, irsaudit RegInfo tables |  |

### Register `pll_control`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 4 | `exec_write_external` | established |  | command-table.md section 6.5: dg README, irsaudit RegInfo tables |  |
| 3 | `exec_write_internal` | established |  | command-table.md section 6.5: dg README, irsaudit RegInfo tables |  |
| 2 | `exec_read` | established |  | command-table.md section 6.5: dg README, irsaudit RegInfo tables |  |
| 1 | `auto_update` | established |  | command-table.md section 6.5: dg README, irsaudit RegInfo tables |  |
| 0 | `ready` | established |  | command-table.md section 6.5: dg README, irsaudit RegInfo tables |  |

### Register `pll_address`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 3:0 | `address` | established |  | command-table.md section 6.5: dg README, irsaudit RegInfo tables |  |

### Register `pll_readback`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 10:0 | `value` | established |  | command-table.md section 6.5: dg README, irsaudit RegInfo tables |  |

### Register `pll_data`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 10:0 | `value` | established |  | command-table.md section 6.5: dg README, irsaudit RegInfo tables |  |

### Register `genlock_hclock`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 11:2 | `h_divider` | established |  | command-table.md section 6.5: dg README, irsaudit RegInfo tables |  |
| 1 | `auto_clock` | established |  | command-table.md section 6.5: dg README, irsaudit RegInfo tables |  |
| 0 | `source` | established | external=0, internal=1 | command-table.md section 6.5: dg README, irsaudit RegInfo tables |  |

### Register `genlock_line_ratio`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 21:14 | `divider` | established |  | command-table.md section 6.5: dg README, irsaudit RegInfo tables |  |
| 13:1 | `line_length` | established |  | command-table.md section 6.5: dg README, irsaudit RegInfo tables |  |
| 0 | `edge` | established | falling=0, rising=1 | command-table.md section 6.5: dg README, irsaudit RegInfo tables |  |

### Register `hmask2`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 25:13 | `width` | established |  | command-table.md section 6.5: irsaudit RegInfo tables |  |
| 12:0 | `start` | established |  | command-table.md section 6.5: irsaudit RegInfo tables |  |

### Register `backporch_clamp`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 21:14 | `width` | established |  | command-table.md section 6.5: irsaudit RegInfo tables |  |
| 13:1 | `delay` | established |  | command-table.md section 6.5: irsaudit RegInfo tables |  |
| 0 | `edge` | established |  | command-table.md section 6.5: irsaudit RegInfo tables |  |

### Register `fifo_control`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 15 | `int_source_odd` | established |  | command-table.md section 6.5: dg README, dg register list, irsaudit RegInfo tables |  |
| 14 | `ext_control_enable` | established |  | command-table.md section 6.5: dg README, dg register list, irsaudit RegInfo tables |  |
| 13 | `field_reset_enable` | established |  | command-table.md section 6.5: dg README, dg register list, irsaudit RegInfo tables |  |
| 12 | `frame_reset_enable` | established |  | command-table.md section 6.5: dg README, dg register list, irsaudit RegInfo tables |  |
| 11:0 | `high_water` | established |  | command-table.md section 6.5: dg README, dg register list, irsaudit RegInfo tables |  |

### Register `fifo_pointer`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 21:11 | `read_ptr` | established |  | command-table.md section 6.5: irsaudit RegInfo tables |  |
| 10:0 | `write_ptr` | established |  | command-table.md section 6.5: irsaudit RegInfo tables |  |

### Register `sac_control`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 1 | `output_enable` | established |  | command-table.md section 6.5: irsaudit RegInfo tables |  |
| 0 | `input_enable` | established |  | command-table.md section 6.5: irsaudit RegInfo tables |  |

### Register `scaler_control`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 20:19 | `first_field_inhibit` | established |  | command-table.md section 6.5: irsaudit RegInfo tables, dg_requests.md |  |
| 18:15 | `vminify_kick` | established |  | command-table.md section 6.5: irsaudit RegInfo tables, dg_requests.md |  |
| 14 | `enc_stereo_mode` | established |  | command-table.md section 6.5: irsaudit RegInfo tables, dg_requests.md |  |
| 13:12 | `enc_frame_mode` | established | no_drop=0, field_drop=1, frame_drop=2, low_latency=3 | command-table.md section 6.5: irsaudit RegInfo tables, dg_requests.md |  |
| 11 | `fifo_read_clock` | established |  | command-table.md section 6.5: irsaudit RegInfo tables, dg_requests.md |  |
| 10 | `enc_fb_write_clock_enable` | established |  | command-table.md section 6.5: irsaudit RegInfo tables, dg_requests.md |  |
| 9 | `enc_field_dominance` | established |  | command-table.md section 6.5: irsaudit RegInfo tables, dg_requests.md |  |
| 8 | `field_out_select` | established |  | command-table.md section 6.5: irsaudit RegInfo tables, dg_requests.md |  |
| 7 | `interlace` | established |  | command-table.md section 6.5: irsaudit RegInfo tables, dg_requests.md |  |
| 6:5 | `seg_preload` | established |  | command-table.md section 6.5: irsaudit RegInfo tables, dg_requests.md |  |
| 4 | `x_magnify_start_pair` | established |  | command-table.md section 6.5: irsaudit RegInfo tables, dg_requests.md |  |
| 3:2 | `y_filter` | established |  | command-table.md section 6.5: irsaudit RegInfo tables, dg_requests.md |  |
| 1:0 | `x_filter` | established | none=0, minify=1, magnify=2 | command-table.md section 6.5: irsaudit RegInfo tables, dg_requests.md |  |

### Register `x_coeff_max`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 19:0 | `value` | established |  | command-table.md section 6.5: dg register list, irsaudit RegInfo tables |  |

### Register `x_slope`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 20:0 | `value` | established |  | command-table.md section 6.5: dg register list, irsaudit RegInfo tables |  |

### Register `x_delta`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 23:0 | `value` | established |  | command-table.md section 6.5: dg register list, irsaudit RegInfo tables |  |

### Register `x_seg_start`

Array of 4 registers, stride 1.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 23:0 | `value` | established |  | command-table.md section 6.5: dg register list, irsaudit RegInfo tables |  |

### Register `y_coeff_max`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 19:0 | `value` | established |  | command-table.md section 6.5: dg register list, irsaudit RegInfo tables |  |

### Register `y_slope`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 20:0 | `value` | established |  | command-table.md section 6.5: dg register list, irsaudit RegInfo tables |  |

### Register `y_delta`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 23:0 | `value` | established |  | command-table.md section 6.5: dg register list, irsaudit RegInfo tables |  |

### Register `y_seg_start`

Array of 4 registers, stride 1.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 23:0 | `value` | established |  | command-table.md section 6.5: dg register list, irsaudit RegInfo tables |  |

## Constants

| Constant | Value | Grade | Source | Description |
|---|---|---|---|---|
| `BASE_ADDRESS` | 0x200 | established | back-end definitions table, formats/token/command-table.md section 6.5 | bus address of register 0 of channel id 0 |
| `BASE_IDS` | 0x8 | established | back-end definitions table, formats/token/command-table.md section 6.5 | channel ids on the base board |
| `EDGE_SLOTS` | 0x8 | established | back-end definitions table, formats/token/command-table.md section 6.5 | edge slots of the selected signal |
| `EDGE_SLOT_UNUSED` | 0x1fff | established | back-end definitions table, formats/token/command-table.md section 6.5 | edge position meaning the slot is unused |
| `GROUPXEL_PIXELS` | 0x4 | established | back-end definitions table, formats/token/command-table.md section 6.5 | pixels in a groupxel |
| `ID_STRIDE` | 0x100 | established | back-end definitions table, formats/token/command-table.md section 6.5 | bus-address step per channel id |
| `PAN_GROUPXELS` | 0xa0 | established | back-end definitions table, formats/token/command-table.md section 6.5 | pan wraps every 160 pixels, the tile width (40 groupxels); the value is in pixels despite the name |

## Test vectors

A vector is a value recorded from a source. An example only shows the layout.

| Target | Value | Kind | Decoded |
|---|---|---|---|
| `pan` | 0xc3 | example | groupxel_offset=3, pixel_offset=3 |
