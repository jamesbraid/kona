<!-- generated from devices/hip/registers.toml by defs-gen - do not edit, change the source -->
<!-- SPDX-License-Identifier: BSD-3-Clause -->
<!-- defs-gen 5 -->
<!-- input sha256 0e44169e053381ee1dcc0dd6abdc17e66e850eb5305c5437a1dca92581a447ad -->

# host-interface registers

Host-interface chip (HIP) registers as the second generation (HIP2, the Onyx2 pipe) shows them: the register window the kernel, the PROM and the diagnostics use, the ARM-side registers the host reaches through the indirect port, and the XG words the attach code reads. Reset values are not given: no shipped software or published source depends on them. Registers no shipped program loads or stores, and the first generation's own registers, are in the unit's header comment only.

Unit `hip`, macro prefix `HIP`.
Default source: devices/hip/README.md and HIP.h.

Every item has a grade: established, inferred or unknown. A grade says how the item was derived from its source; it does not claim the item was measured on silicon.

## Address spaces

| Space | Offset unit | Description |
|---|---|---|
| arm | byte |  |
| rbus | register index |  |
| xg | byte |  |
| hip_regs | byte |  |

## Registers

| Register | Offset | Access | Width | Count | Space | Reset | Grade | Source |
|---|---|---|---|---|---|---|---|---|
| `armspace_arm_ctrl` | 0x0 | rw | 32 |  | arm | unknown | established | devices/hip/README.md and HIP.h |
| `armspace_idma_pnum` | 0x10 | rw | 32 |  | arm | unknown | established | devices/hip/README.md and HIP.h |
| `armspace_idma_poff` | 0x14 | rw | 32 |  | arm | unknown | established | devices/hip/README.md and HIP.h |
| `armspace_idma_ctrl` | 0x20 | rw | 32 |  | arm | unknown | established | devices/hip/README.md and HIP.h |
| `armspace_idma_status` | 0x24 | r | 32 |  | arm | unknown | established | devices/hip/README.md and HIP.h |
| `armspace_ldma_addr` | 0x30 | rw | 32 |  | arm | unknown | established | devices/hip/README.md and HIP.h |
| `armspace_ldma_ctrl` | 0x3c | rw | 32 |  | arm | unknown | established | devices/hip/README.md and HIP.h |
| `armspace_ldma_src` | 0x48 | rw | 32 |  | arm | unknown | established | devices/hip/README.md and HIP.h |
| `armspace_icu_ctrl` | 0x50 | rw | 32 |  | arm | unknown | established | devices/hip/README.md and HIP.h |
| `armspace_icu_divert_pc` | 0x54 | rw | 32 |  | arm | unknown | established | devices/hip/README.md and HIP.h |
| `armspace_icu_wc` | 0x5c | rw | 32 |  | arm | unknown | established | devices/hip/README.md and HIP.h |
| `armspace_icu_status` | 0x60 | r | 32 |  | arm | unknown | established | devices/hip/README.md and HIP.h |
| `armspace_icu_state` | 0x68 | rw | 32 |  | arm | unknown | established | devices/hip/README.md and HIP.h |
| `armspace_icu_error_pc` | 0x6c | rw | 32 |  | arm | unknown | established | devices/hip/README.md and HIP.h |
| `armspace_icu_loop_addr` | 0x70 | rw | 32 |  | arm | unknown | established | devices/hip/README.md and HIP.h |
| `armspace_icu_arrcnt` | 0x74 | rw | 32 |  | arm | unknown | established | devices/hip/README.md and HIP.h |
| `armspace_host_mbox` | 0x90 | rw | 32 |  | arm | unknown | established | devices/hip/README.md and HIP.h |
| `armspace_host_intr` | 0x94 | rw | 32 |  | arm | unknown | established | devices/hip/README.md and HIP.h |
| `host_gintr_info` | 0x108 | rw | 32 |  | hip_regs | unknown | established | kernel kick sequence; irsaudit vdEnableDgInterrupts writes 0x30000 |
| `host_rtc` | 0x200 | r | 32 |  | hip_regs | unknown | established | pipe-manager register table (kpm, 6.5.30) |
| `host_gfifo_level` | 0x208 | r | 32 |  | hip_regs | unknown | established | pipe-manager register table (kpm, 6.5.30); driver mask 0x7fe |
| `host_gfifo_hi` | 0x210 | rw | 32 |  | hip_regs | unknown | established | pipe-manager register table (kpm, 6.5.30); driver write of 0x700 at init |
| `host_gfifo_lo` | 0x218 | rw | 32 |  | hip_regs | unknown | established | pipe-manager register table (kpm, 6.5.30) |
| `host_intr_info` | 0x220 | rw | 32 |  | hip_regs | unknown | established | pipe-manager register table (kpm, 6.5.30); death path clears bit 15 |
| `host_intr_ack` | 0x228 | w | 32 |  | hip_regs | unknown | established | devices/hip/README.md and HIP.h |
| `host_intr_enable` | 0x230 | rw | 32 |  | hip_regs | unknown | established | pipe-manager register table (kpm, 6.5.30); driver enable-mask writes |
| `host_intr_status` | 0x238 | rw | 32 |  | hip_regs | unknown | established | devices/hip/README.md and HIP.h |
| `host_arm_mbox` | 0x240 | rw | 32 |  | hip_regs | unknown | established | devices/hip/README.md and HIP.h |
| `host_seqid` | 0x248 | r | 32 |  | hip_regs | unknown | established | devices/hip/README.md and HIP.h |
| `host_odma_channel` | 0x250 | r | 32 |  | hip_regs | unknown | inferred | devices/hip/README.md and HIP.h |
| `host_pack_mode` | 0x258 | r | 32 |  | hip_regs | unknown | inferred | devices/hip/README.md and HIP.h |
| `host_odma_pnum` | 0x260 | r | 32 |  | hip_regs | unknown | inferred | devices/hip/README.md and HIP.h |
| `host_odma_poff` | 0x268 | r | 32 |  | hip_regs | unknown | inferred | devices/hip/README.md and HIP.h |
| `host_odma_len` | 0x270 | r | 32 |  | hip_regs | unknown | established | devices/hip/README.md and HIP.h |
| `host_odma_total` | 0x278 | r | 32 |  | hip_regs | unknown | established | devices/hip/README.md and HIP.h |
| `host_odma_over` | 0x280 | r | 32 |  | hip_regs | unknown | inferred | devices/hip/README.md and HIP.h |
| `host_odma_llen` | 0x288 | r | 32 |  | hip_regs | unknown | inferred | devices/hip/README.md and HIP.h |
| `host_odma_stride` | 0x290 | r | 32 |  | hip_regs | unknown | established | devices/hip/README.md and HIP.h |
| `host_odma_flush` | 0x298 | w | 32 |  | hip_regs | unknown | established | devices/hip/README.md and HIP.h |
| `host_odma2_pnum` | 0x2a0 | rw | 32 |  | hip_regs | unknown | established | devices/hip/README.md and HIP.h |
| `host_odma2_poff` | 0x2a8 | rw | 32 |  | hip_regs | unknown | established | devices/hip/README.md and HIP.h |
| `host_odma2_len` | 0x2b0 | rw | 32 |  | hip_regs | unknown | established | devices/hip/README.md and HIP.h |
| `host_odma2_total` | 0x2b8 | rw | 32 |  | hip_regs | unknown | established | devices/hip/README.md and HIP.h |
| `host_odma2_over` | 0x2c0 | rw | 32 |  | hip_regs | unknown | established | devices/hip/README.md and HIP.h |
| `host_reset` | 0x300 | rw | 32 |  | hip_regs | unknown | established | devices/hip/README.md and HIP.h |
| `host_arm_ctrl` | 0x308 | rw | 32 |  | hip_regs | unknown | established | devices/hip/README.md and HIP.h |
| `host_arm_status` | 0x310 | r | 32 |  | hip_regs | unknown | established | devices/hip/README.md and HIP.h |
| `host_arm_stall` | 0x320 | w | 32 |  | hip_regs | unknown | established | pipe-manager register table (kpm, 6.5.30) |
| `host_arm_unstall` | 0x328 | w | 32 |  | hip_regs | unknown | established | pipe-manager register table (kpm, 6.5.30); irsaudit UnStallArm (0x10038594) writes 1 |
| `host_arm_curr_addr` | 0x338 | r | 32 |  | hip_regs | unknown | established | devices/hip/README.md and HIP.h |
| `host_curr_data_fm_arm` | 0x340 | r | 32 |  | hip_regs | unknown | inferred | devices/hip/README.md and HIP.h |
| `host_curr_data_to_arm` | 0x348 | r | 32 |  | hip_regs | unknown | inferred | devices/hip/README.md and HIP.h |
| `host_jtag_data` | 0x350 | rw | 32 |  | hip_regs | unknown | established | devices/hip/README.md and HIP.h |
| `host_jtag_tms` | 0x358 | rw | 32 |  | hip_regs | unknown | established | devices/hip/README.md and HIP.h |
| `host_jtag_ctrl` | 0x360 | rw | 32 |  | hip_regs | unknown | established | devices/hip/README.md and HIP.h |
| `host_jtag_status` | 0x368 | r | 32 |  | hip_regs | unknown | established | devices/hip/README.md and HIP.h |
| `host_jtag_access` | 0x370 | rw | 32 |  | hip_regs | unknown | established | devices/hip/README.md and HIP.h |
| `host_gv_err_stat1` | 0x390 | rw | 32 |  | hip_regs | unknown | established | devices/hip/README.md and HIP.h |
| `host_gv_err_stat2` | 0x398 | rw | 32 |  | hip_regs | unknown | established | devices/hip/README.md and HIP.h |
| `host_gv_overlap` | 0x3a0 | rw | 32 |  | hip_regs | unknown | established | devices/hip/README.md and HIP.h |
| `host_tbus_status` | 0x3a8 | rw | 32 |  | hip_regs | unknown | established | devices/hip/README.md and HIP.h |
| `host_tfifo_hi` | 0x3b0 | rw | 32 |  | hip_regs | unknown | established | pipe-manager register table (kpm, 6.5.30); hipReset (0x10017204) writes 5 |
| `host_vc_address` | 0x3c0 | rw | 32 |  | hip_regs | unknown | established | devices/hip/README.md and HIP.h |
| `host_vc_ready` | 0x3c8 | r | 32 |  | hip_regs | unknown | inferred | devices/hip/README.md and HIP.h |
| `host_vc_data` | 0x3d0 | rw | 32 |  | hip_regs | unknown | established | devices/hip/README.md and HIP.h |
| `host_vc_data_incr` | 0x3d8 | rw | 32 |  | hip_regs | unknown | inferred | devices/hip/README.md and HIP.h |
| `host_arm_address` | 0x3e8 | rw | 32 |  | hip_regs | unknown | established | devices/hip/README.md and HIP.h |
| `host_arm_data` | 0x3f0 | rw | 32 |  | hip_regs | unknown | established | devices/hip/README.md and HIP.h |
| `host_arm_data_incr` | 0x3f8 | rw | 32 |  | hip_regs | unknown | inferred | devices/hip/README.md and HIP.h |
| `cmd_descriptor` | 0x400 | w | 32 |  | hip_regs | unknown | established | devices/hip/README.md and HIP.h |
| `cmd_operand` | 0x840 | w | 32 |  | hip_regs | unknown | established | devices/hip/README.md and HIP.h |
| `cmd_data` | 0x8c0 | w | 32 |  | hip_regs | unknown | established | devices/hip/README.md and HIP.h |
| `rbus_odma2_data` | 0x476 | w | 32 |  | rbus | unknown | established | devices/hip/README.md and HIP.h |
| `rbus_odma2_flush` | 0x477 | w | 32 |  | rbus | unknown | inferred | devices/hip/README.md and HIP.h |
| `widget_config` | 0x64 | r | 32 |  | xg | unknown | established | devices/hip/README.md and HIP.h |
| `widget_err_status` | 0x6c | rw | 32 |  | xg | unknown | established | devices/hip/README.md and HIP.h |

### Register `armspace_arm_ctrl`

formerly ha_arm_ctrl

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 1:0 | `value` | established |  | devices/hip/README.md and HIP.h |  |

### Register `armspace_idma_pnum`

formerly ha_idma_pnum

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 28 | `abs` | inferred |  | devices/hip/README.md and HIP.h | kpm's IDMA_PNUM_ABS; the bit the kernel's physical-address form sets, so inferred to mark a host frame number rather than a map RAM page. |
| 27:0 | `page` | established |  | devices/hip/README.md and HIP.h |  |

### Register `armspace_idma_poff`

formerly ha_idma_poff

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 16 | `gbr` | inferred |  | devices/hip/README.md and HIP.h | HIP2 only; no shipped software sets it and what it selects is unknown. |
| 15 | `coherent` | inferred |  | devices/hip/README.md and HIP.h | HIP2 only; set by the 0x9000 the kernel puts in every low address word. |
| 14 | `iomem` | inferred |  | devices/hip/README.md and HIP.h | HIP2 only; no shipped software sets it and what it selects is unknown. |
| 13:12 | `psize` | inferred |  | devices/hip/README.md and HIP.h | HIP2 only; page-size code, 1 for the 16 KB page the kernel maps. |
| 11:2 | `offset` | established |  | devices/hip/README.md and HIP.h |  |

### Register `armspace_idma_ctrl`

formerly ha_idma_ctrl

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 1:0 | `mode` | established |  | devices/hip/README.md and HIP.h |  |

### Register `armspace_idma_status`

ha_idma_status: input-DMA command queue and transfer status (irsaudit TEST_idma_cntrl, TEST_idmabug)

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 2 | `done` | inferred |  | devices/hip/README.md and HIP.h | Transfer complete, as irsaudit TEST_idmabug waits on it. |
| 1 | `cfull` | established |  | devices/hip/README.md and HIP.h | Command queue full; the firmware waits on it for room. |
| 0 | `cempty` | established |  | devices/hip/README.md and HIP.h | Command queue empty. |

### Register `armspace_ldma_addr`

formerly ha_ldma_addr

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 25:3 | `addr` | established |  | devices/hip/README.md and HIP.h |  |

### Register `armspace_ldma_ctrl`

formerly ha_ldma_ctrl

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 0 | `value` | established |  | devices/hip/README.md and HIP.h |  |

### Register `armspace_ldma_src`

formerly ha_ldma_src

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 0 | `value` | established |  | devices/hip/README.md and HIP.h |  |

### Register `armspace_icu_ctrl`

formerly ha_icu_ctrl

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 1:0 | `value` | established |  | devices/hip/README.md and HIP.h |  |

### Register `armspace_icu_divert_pc`

formerly ha_icu_divert_pc

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 27:2 | `vector` | established |  | devices/hip/README.md and HIP.h |  |

### Register `armspace_icu_wc`

formerly ha_icu_wc

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 8 | `datainv` | inferred |  | devices/hip/README.md and HIP.h | kpm's ICU_WC_DATAINV; no shipped software reads the bit by name. |
| 5:0 | `count` | inferred |  | devices/hip/README.md and HIP.h | kpm's ICU_WC_COUNT; the firmware saves the whole word per context. |

### Register `armspace_icu_status`

ha_icu_status: token-map status; the host sees PRIV and FORCE from the kick, the begin/end checker flags from TEST_icu

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 3 | `force` | inferred |  | devices/hip/README.md and HIP.h | From HH_GINTR_INFO bit 17; the firmware never reads it. |
| 2 | `priv` | established |  | devices/hip/README.md and HIP.h | Privileged-stream flag from HH_GINTR_INFO bit 16; the firmware refuses privileged tokens when clear. |
| 1 | `bgnende` | inferred |  | devices/hip/README.md and HIP.h | kpm's ICU_STATUS_BGNENDE. |
| 0 | `bgnends` | inferred |  | devices/hip/README.md and HIP.h | kpm's ICU_STATUS_BGNENDS. |

### Register `armspace_icu_state`

formerly ha_icu_state

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 1:0 | `value` | established |  | devices/hip/README.md and HIP.h |  |

### Register `armspace_icu_error_pc`

formerly ha_icu_error_pc

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 27:2 | `vector` | established |  | devices/hip/README.md and HIP.h |  |

### Register `armspace_icu_loop_addr`

formerly ha_icu_loop_addr

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 8:0 | `value` | established |  | devices/hip/README.md and HIP.h |  |

### Register `armspace_icu_arrcnt`

formerly ha_icu_arrcnt

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 15:0 | `count` | established |  | devices/hip/README.md and HIP.h |  |

### Register `armspace_host_mbox`

formerly ha_host_mbox

### Register `armspace_host_intr`

ha_host_intr: the doorbell behind HH_INTR_STATUS bit 4; reads nonzero while a mailbox word is pending

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 0 | `pend` | inferred |  | devices/hip/README.md and HIP.h | kpm's HOST_INTR_PEND. |

### Register `host_gintr_info`

formerly hh_gintr_info; the kernel reaches it only through the flow-controlled alias of the window (the kick)

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 17 | `force` | established |  | kernel kick sequence; irsaudit vdEnableDgInterrupts writes 0x30000 | Set only when the kernel interrupts another context's stream; what it changes inside the chip is unknown. |
| 16 | `priv` | established |  | kernel kick sequence; irsaudit vdEnableDgInterrupts writes 0x30000 | Marks the FIFO words that follow as privileged kernel commands. |
| 15:0 | `zero` | inferred |  | kernel kick sequence; irsaudit vdEnableDgInterrupts writes 0x30000 | A zero field in kpm's HIP2 table; the first generation keeps a vector, a CPU id and a write-order bit here. |

### Register `host_rtc`

formerly hh_rtc

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:0 | `count` | inferred |  | pipe-manager register table (kpm, 6.5.30) |  |

### Register `host_gfifo_level`

formerly hh_gfifo_level

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 10:1 | `level` | established |  | pipe-manager register table (kpm, 6.5.30); driver mask 0x7fe |  |

### Register `host_gfifo_hi`

formerly hh_gfifo_hi

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 10:1 | `threshold` | established |  | pipe-manager register table (kpm, 6.5.30); driver write of 0x700 at init |  |

### Register `host_gfifo_lo`

formerly hh_gfifo_lo

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 10:1 | `threshold` | established |  | pipe-manager register table (kpm, 6.5.30) |  |

### Register `host_intr_info`

formerly hh_intr_info

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 15 | `global_enable` | established |  | pipe-manager register table (kpm, 6.5.30); death path clears bit 15 |  |
| 14:0 | `zero` | inferred |  | pipe-manager register table (kpm, 6.5.30); death path clears bit 15 | A zero field in kpm's HIP2 table; the first generation keeps a vector (7:0) and a CPU id (14:8) here that no shipped binary sets. |

### Register `host_intr_ack`

formerly hh_intr_ack

### Register `host_intr_enable`

formerly hh_intr_enable

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 11:0 | `mask` | established |  | pipe-manager register table (kpm, 6.5.30); driver enable-mask writes |  |

### Register `host_intr_status`

formerly hh_intr_status

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 11 | `idma_ov` | established |  | devices/hip/README.md and HIP.h |  |
| 10 | `pio_ov` | established |  | devices/hip/README.md and HIP.h |  |
| 9 | `voc` | established |  | devices/hip/README.md and HIP.h |  |
| 8 | `parity` | established |  | devices/hip/README.md and HIP.h |  |
| 7 | `unused` | established |  | devices/hip/README.md and HIP.h |  |
| 6 | `odma` | established |  | devices/hip/README.md and HIP.h |  |
| 5 | `ge` | established |  | devices/hip/README.md and HIP.h |  |
| 4 | `arm` | established |  | devices/hip/README.md and HIP.h |  |
| 3 | `video` | established |  | devices/hip/README.md and HIP.h |  |
| 2 | `fifo_ov` | established |  | devices/hip/README.md and HIP.h |  |
| 1 | `fifo_lo` | established |  | devices/hip/README.md and HIP.h |  |
| 0 | `fifo_hi` | established |  | devices/hip/README.md and HIP.h |  |

### Register `host_arm_mbox`

formerly hh_arm_mbox

### Register `host_seqid`

formerly hh_seqid

### Register `host_odma_channel`

formerly hh_odma_channel; only read by kpm, the firmware selects the channel through raster-bus index 0x440

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 0 | `value` | inferred |  | devices/hip/README.md and HIP.h |  |

### Register `host_pack_mode`

formerly hh_pack_mode; only read by kpm, written through raster-bus index 0x441

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 6:0 | `value` | inferred |  | devices/hip/README.md and HIP.h |  |

### Register `host_odma_pnum`

formerly hh_odma_pnum; primary output-DMA destination page, loaded through raster-bus index 0x450

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 28:0 | `page` | inferred |  | devices/hip/README.md and HIP.h |  |

### Register `host_odma_poff`

formerly hh_odma_poff; primary output-DMA offset in the page with the attribute bits above it (HIP2), loaded through raster-bus index 0x451

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 16:0 | `value` | inferred |  | devices/hip/README.md and HIP.h |  |

### Register `host_odma_len`

formerly hh_odma_len; primary output-DMA length counter, loaded through raster-bus index 0x452 (irsaudit TEST_ge_hip reads a pattern back)

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:0 | `value` | established |  | devices/hip/README.md and HIP.h |  |

### Register `host_odma_total`

formerly hh_odma_total; bytes still to move on the primary channel, polled to 0 by irsaudit TEST_odma

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:0 | `value` | established |  | devices/hip/README.md and HIP.h |  |

### Register `host_odma_over`

formerly hh_odma_over; primary output-DMA overflow field, cleared through raster-bus index 0x454

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 11:0 | `value` | inferred |  | devices/hip/README.md and HIP.h |  |

### Register `host_odma_llen`

formerly hh_odma_llen; primary output-DMA line length, loaded through raster-bus index 0x455

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:0 | `value` | inferred |  | devices/hip/README.md and HIP.h |  |

### Register `host_odma_stride`

formerly hh_odma_stride; primary output-DMA distance between line starts, loaded through raster-bus index 0x456 (irsaudit TEST_ge_hip reads a pattern back)

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:0 | `value` | established |  | devices/hip/README.md and HIP.h |  |

### Register `host_odma_flush`

formerly hh_odma_flush

### Register `host_odma2_pnum`

formerly hh_odma2_pnum; secondary output-DMA destination page, written by kpm setup_dma

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 28:0 | `page` | established |  | devices/hip/README.md and HIP.h |  |

### Register `host_odma2_poff`

formerly hh_odma2_poff; secondary output-DMA offset in the page with the attribute bits above it (HIP2), written by kpm setup_dma

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 16:0 | `value` | inferred |  | devices/hip/README.md and HIP.h |  |

### Register `host_odma2_len`

formerly hh_odma2_len; secondary output-DMA length in bytes, written by kpm setup_dma

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:0 | `value` | established |  | devices/hip/README.md and HIP.h |  |

### Register `host_odma2_total`

formerly hh_odma2_total; bytes still to move on the secondary channel, written by kpm setup_dma and polled to 0

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:0 | `value` | established |  | devices/hip/README.md and HIP.h |  |

### Register `host_odma2_over`

formerly hh_odma2_over; secondary output-DMA overflow field, cleared by kpm setup_dma

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 11:0 | `value` | inferred |  | devices/hip/README.md and HIP.h |  |

### Register `host_reset`

formerly hh_reset

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 1 | `arm_start` | inferred |  | devices/hip/README.md and HIP.h |  |
| 0 | `hip_reset` | established |  | devices/hip/README.md and HIP.h |  |

### Register `host_arm_ctrl`

formerly hh_arm_ctrl

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 1 | `cache_disable` | inferred |  | devices/hip/README.md and HIP.h | kpm's HOST_ARM_CACHE_DISABLE; no shipped software sets it. |
| 0 | `host_access` | established |  | devices/hip/README.md and HIP.h |  |

### Register `host_arm_status`

formerly hh_arm_status

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 15:11 | `mode` | inferred |  | devices/hip/README.md and HIP.h |  |
| 10 | `nopc` | inferred |  | devices/hip/README.md and HIP.h |  |
| 9 | `abort` | inferred |  | devices/hip/README.md and HIP.h |  |
| 8 | `nbw` | inferred |  | devices/hip/README.md and HIP.h |  |
| 7 | `nrw` | inferred |  | devices/hip/README.md and HIP.h |  |
| 6 | `seq` | inferred |  | devices/hip/README.md and HIP.h |  |
| 5 | `mreq` | inferred |  | devices/hip/README.md and HIP.h |  |
| 4:2 | `ge_cnt` | inferred |  | devices/hip/README.md and HIP.h |  |
| 1 | `remap` | inferred |  | devices/hip/README.md and HIP.h |  |
| 0 | `stall` | inferred |  | devices/hip/README.md and HIP.h |  |

### Register `host_arm_stall`

formerly hh_arm_stall

### Register `host_arm_unstall`

formerly hh_arm_unstall

### Register `host_arm_curr_addr`

formerly hh_arm_curr_addr; the ARM address of the bus cycle a stalled processor is on, read by kpm analyze_hip

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:0 | `value` | established |  | devices/hip/README.md and HIP.h |  |

### Register `host_curr_data_fm_arm`

formerly hh_curr_data_fm_arm; only printed raw by kpm; the word the ARM drives in the current cycle (inferred from the name)

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:0 | `value` | inferred |  | devices/hip/README.md and HIP.h |  |

### Register `host_curr_data_to_arm`

formerly hh_curr_data_to_arm; only printed raw by kpm; the word presented to the ARM in the current cycle (inferred from the name)

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:0 | `value` | inferred |  | devices/hip/README.md and HIP.h |  |

### Register `host_jtag_data`

formerly hh_jtag_data; a write starts a boundary-scan shift, a read after the busy flag clears returns the bits shifted out

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:0 | `value` | established |  | devices/hip/README.md and HIP.h |  |

### Register `host_jtag_tms`

formerly hh_jtag_tms; kpm writes 31, 18 or 3 before the data word

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 5:0 | `value` | established |  | devices/hip/README.md and HIP.h |  |

### Register `host_jtag_ctrl`

formerly hh_jtag_ctrl; the scan chain select and, inferred, the shift length (the self-test writes 0x501, 0x505 and 0x500)

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 10:5 | `chain` | established |  | devices/hip/README.md and HIP.h | kpm's JTAG_CTRL_JSEL: the chain number kpm writes shifted left by 5. |
| 4:0 | `length` | inferred |  | devices/hip/README.md and HIP.h |  |

### Register `host_jtag_status`

formerly hh_jtag_status; kpm polls it up to 1000 times before it reports a stall

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 0 | `busy` | inferred |  | devices/hip/README.md and HIP.h |  |

### Register `host_jtag_access`

formerly hh_jtag_access; hands the scan controller to the host

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 0 | `host` | established |  | devices/hip/README.md and HIP.h | kpm's JTAG_ACCESS_HOST; kpm writes 1 before its first scan access. |

### Register `host_gv_err_stat1`

formerly hh_gv_err_stat1; the kernel writes 0 after every pipe reset, irsaudit TEST_hippio writes 0xffffffff, kpm reads it. Inferred: it latches the data word of the first failed command and a write re-arms the capture.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:0 | `data` | inferred |  | devices/hip/README.md and HIP.h |  |

### Register `host_gv_err_stat2`

formerly hh_gv_err_stat2; the kernel writes 0 after every pipe reset, kpm reads it. Fields are kpm's HIP2 names; the first generation packs a different 32-bit layout here.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 8 | `idma_ov` | inferred |  | devices/hip/README.md and HIP.h |  |
| 7 | `pio_ov` | inferred |  | devices/hip/README.md and HIP.h |  |
| 6 | `fifo_ov` | inferred |  | devices/hip/README.md and HIP.h |  |
| 5 | `word` | inferred |  | devices/hip/README.md and HIP.h |  |
| 4 | `cmdp` | inferred |  | devices/hip/README.md and HIP.h |  |
| 3:1 | `cmd` | inferred |  | devices/hip/README.md and HIP.h |  |
| 0 | `datap` | inferred |  | devices/hip/README.md and HIP.h |  |

### Register `host_gv_overlap`

formerly hh_gv_overlap; kpm hipReset sets bit 0 as an alternative to a boundary-scan reset; the first generation has the bit at 0x380

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 0 | `overlap_disable` | inferred |  | devices/hip/README.md and HIP.h | Setting it stops overlapped crosstalk transactions (inferred from the name). |

### Register `host_tbus_status`

formerly hh_tbus_status

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 3 | `stall` | inferred |  | devices/hip/README.md and HIP.h |  |
| 2 | `active` | inferred |  | devices/hip/README.md and HIP.h |  |
| 1 | `load` | inferred |  | devices/hip/README.md and HIP.h |  |
| 0 | `draw` | inferred |  | devices/hip/README.md and HIP.h |  |

### Register `host_tfifo_hi`

formerly hh_tfifo_hi

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 3:0 | `threshold` | established |  | pipe-manager register table (kpm, 6.5.30); hipReset (0x10017204) writes 5 |  |

### Register `host_vc_address`

formerly hh_vc_address

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 15:0 | `value` | established |  | devices/hip/README.md and HIP.h |  |

### Register `host_vc_ready`

formerly hh_vc_ready

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 0 | `ready` | inferred |  | devices/hip/README.md and HIP.h |  |

### Register `host_vc_data`

formerly hh_vc_data

### Register `host_vc_data_incr`

formerly hh_vc_data_incr

### Register `host_arm_address`

formerly hh_arm_address

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 27:2 | `word_address` | established |  | devices/hip/README.md and HIP.h |  |

### Register `host_arm_data`

formerly hh_arm_data

### Register `host_arm_data_incr`

formerly hh_arm_data_incr

### Register `cmd_descriptor`

### Register `cmd_operand`

### Register `cmd_data`

### Register `rbus_odma2_data`

### Register `rbus_odma2_flush`

### Register `widget_config`

Widget configuration word. The attach code reads the map RAM size code from it; the entry count is that code shifted left by 15, and code 0 means 8; formerly xg_config

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:6 | `mapram_type` | established |  | devices/hip/README.md and HIP.h |  |
| 5:3 | `mapram_size` | established |  | devices/hip/README.md and HIP.h |  |
| 2:0 | `subsystem` | established |  | devices/hip/README.md and HIP.h |  |

### Register `widget_err_status`

formerly xg_err_status

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 28 | `idma_response_bad_tnum` | established |  | devices/hip/README.md and HIP.h |  |
| 27 | `idma_response_size` | established |  | devices/hip/README.md and HIP.h |  |
| 26 | `odma_fifo_overflow` | established |  | devices/hip/README.md and HIP.h |  |
| 13 | `mapram_invalid` | established |  | devices/hip/README.md and HIP.h |  |
| 12 | `mapram_parity` | established |  | devices/hip/README.md and HIP.h |  |
| 9 | `response` | established |  | devices/hip/README.md and HIP.h |  |
| 8 | `read_req_timeout` | established |  | devices/hip/README.md and HIP.h |  |
