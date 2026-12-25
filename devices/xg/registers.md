<!-- generated from devices/xg/registers.toml by defs-gen - do not edit, change the source -->
<!-- SPDX-License-Identifier: BSD-3-Clause -->
<!-- defs-gen 5 -->
<!-- input sha256 c4b661920f23e6e4562271c823946aaad43274c45c698aebdb2115d134170932 -->

# XG crosstalk widget registers of the InfiniteReality pipe

Registers of the pipe's crosstalk widget (XG), as the shipped kernel driver and the pipe-monitor diagnostic show them. Offsets are bytes from the start of the 16 MB window mapped on the pipe; the widget registers sit below the 8 MB mark and the host interface starts there (see the hip unit). Every register is a 32-bit word at an offset of 4 modulo 8: the 64-bit crosstalk register slots seen through the big-endian low half (inferred from every offset in the diagnostic's table). The hip unit also lists the configuration and error-status words at 0x64 and 0x6c, as widget_config and widget_err_status; here the same words are config and err_stat, described with their full field lists. Reset values are not given: no shipped software or published source depends on them.

Unit `xg`, macro prefix `XG`.
Default source: XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table.

Every item has a grade: established, inferred or unknown. A grade says how the item was derived from its source; it does not claim the item was measured on silicon.

## Registers

| Register | Offset | Access | Width | Count | Space | Reset | Grade | Source |
|---|---|---|---|---|---|---|---|---|
| `widget_id` | 0x4 | r | 32 |  |  | unknown | established | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table |
| `xt_stat` | 0xc | r | 32 |  |  | unknown | established | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table |
| `xt_ctrl` | 0x24 | rw | 32 |  |  | unknown | established | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table |
| `req_timeout` | 0x2c | rw | 32 |  |  | unknown | inferred | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table |
| `intdest_upper` | 0x34 | rw | 32 |  |  | unknown | inferred | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table |
| `intdest_lower` | 0x3c | rw | 32 |  |  | unknown | inferred | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table |
| `xt_intrvec` | 0x5c | rw | 32 |  |  | unknown | established | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table |
| `config` | 0x64 | r | 32 |  |  | unknown | established | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table |
| `err_stat` | 0x6c | rw | 32 |  |  | unknown | established | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table |
| `hi_lo_water` | 0x74 | rw | 32 |  |  | unknown | established | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table |
| `gfx_det` | 0x7c | rw | 32 |  |  | unknown | established | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table |
| `gfx_avcc` | 0x84 | r | 32 |  |  | unknown | established | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table |
| `gfx_avdwc` | 0x8c | r | 32 |  |  | unknown | established | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table |
| `map_addr` | 0x94 | rw | 32 |  |  | unknown | established | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table |
| `nic` | 0x9c | rw | 32 |  |  | unknown | established | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table |
| `xt_llp_log` | 0xa4 | r | 32 |  |  | unknown | established | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table |

### Register `widget_id`

Generic widget identification word. The attach code reads it and keeps the revision; the part and manufacturer are the pair the driver registers for. Layout from the generic widget identification layout (Linux). Bit 0 is not named there; the published Crossbow identification register reads 1 in bit 0, so 1 is expected here too (inferred).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:28 | `revision` | established |  | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table | Widget revision, kept by the attach code. |
| 27:12 | `part` | established |  | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table | Part number; 0xc102 for this widget. |
| 11:1 | `manufacturer` | established |  | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table | Manufacturer number; 0x2aa. |

### Register `xt_stat`

Crosstalk link status and counters. Named and masked in the diagnostic's table; the driver never reads it. Inferred: the roles follow the names.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:24 | `rec_cnt` | inferred |  | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table |  |
| 23:16 | `tx_cnt` | inferred |  | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table |  |
| 8 | `llp_maxretry` | inferred |  | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table |  |
| 7 | `llp_seqnum_retry` | inferred |  | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table |  |
| 6 | `llp_chkbit_retry` | inferred |  | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table |  |
| 5 | `llp_size` | inferred |  | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table |  |
| 4:0 | `pending` | inferred |  | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table |  |

### Register `xt_ctrl`

Widget control register. The adaptor reset writes the base value with the interrupt target, crossbar credits and widget number, reads it back to push the write out, and later sets the interrupt enable. So the driver turns on map RAM parity and Guava-bus parity and keeps the bad-packet, strobe, classic-mode and forced-parity test bits off. The low fields match the generic widget control layout.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 28 | `force_perr_guava_out` | established |  | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table |  |
| 27 | `force_perr_guava_in` | established |  | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table |  |
| 26 | `xtalk_classic_mode` | established |  | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table |  |
| 25:22 | `dma_dest_id` | established |  | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table | Target widget number the driver writes here: the master Hub widget, the same number it writes to intdest_upper bits 19:16. The name is the diagnostic table's; that it steers the XG's own DMA requests is inferred from the name alone, and which of the two fields routes the interrupt packets is unknown (a description of the XG would settle it). |
| 21 | `guava_ena_par` | established |  | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table |  |
| 20 | `clr_llp_stats` | established |  | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table |  |
| 19 | `mapram_bad_par` | established |  | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table |  |
| 18 | `mapram_ena_par` | established |  | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table |  |
| 17 | `interrupt_ena` | established |  | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table | Set last by the driver. |
| 16 | `f_bad_pkt` | established |  | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table |  |
| 15:12 | `llp_xbar_crd` | established |  | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table | Crossbar credit count the driver writes: 4, or 3 for an early crossbar revision. |
| 11 | `clr_rllp_cnt` | established |  | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table |  |
| 10 | `clr_tllp_cnt` | established |  | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table |  |
| 9 | `sys_end` | established |  | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table |  |
| 8:4 | `max_trans` | established |  | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table |  |
| 3:0 | `widget_id` | established |  | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table |  |

### Register `req_timeout`

Generic widget request-timeout register. The adaptor reset writes 0 here between two reads of the error status and nothing else touches it; the name and the reading (0 stops an old pending-request timer from raising a new error while the reset clears the status) come from the generic widget layout.

### Register `intdest_upper`

Upper half of the interrupt destination, named from the generic widget layout. The adaptor reset writes the interrupt target's crossbar id in bits 19:16 and bits 47:32 of the address the interrupt service returned in bits 15:0; the XG then sends its interrupt packets to that node.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 19:16 | `target_id` | established |  | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table |  |
| 15:0 | `address_hi` | established |  | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table |  |

### Register `intdest_lower`

Lower half of the interrupt destination, named from the generic widget layout: address bits 31:0, written once by the adaptor reset from the same interrupt-service result, before the upper half. Together they give the hub address each interrupt packet from the pipe is written to.

### Register `xt_intrvec`

The three interrupt vectors. The adaptor reset writes the second vector's barrier bit with three vector numbers: the XG's own error interrupt, the geometry-engine interrupt and the host-interface interrupt each reach the hub with their own vector. That the barrier bit orders the interrupt behind the DMA writes before it is inferred.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 25:18 | `xg_intr_vec` | established |  | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table | The XG's own error interrupt vector. |
| 17 | `barrier_vec1` | established |  | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table |  |
| 16:9 | `intr_vec1` | established |  | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table | Geometry-engine vector, written with its barrier bit set (inferred from the handler order). |
| 8 | `barrier_vec0` | established |  | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table |  |
| 7:0 | `intr_vec0` | established |  | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table | Host-interface vector, no barrier. |

### Register `config`

Widget configuration. The attach code first requires bits 2:0 (subsystem) to be zero, then reads it for the map RAM size code (a nonzero code is read once more); the entry count is that code shifted left by 15, with 0 meaning 8. The node PROM also reads the subsystem field. No shipped code found reads the map RAM type field.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 7:6 | `mapram_type` | established |  | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table | Named in the diagnostic table; no shipped code found reads it. |
| 5:3 | `mapram_size` | established |  | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table | Fitted page-map RAM size code. |
| 2:0 | `subsystem` | established |  | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table | Must be 0 for the kernel to attach. The node PROM makes a KONA board record for 0 and a different board (type 0x69) for 1. |

### Register `err_stat`

Error status, one bit per error. The error handler reads it and logs one message per set bit, bits 0 to 30 in order; which bit prints which message is established. The adaptor reset reads it, writes 0 to req_timeout, reads it again and writes the value back; that the bits are write-one-to-clear is inferred from that sequence. Guava is the driver's word for the other side of a bus the XG talks to; which chip it names is unknown.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 30 | `xtalk_write_full_input` | established |  | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table |  |
| 29 | `guava_write_too_few` | established |  | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table |  |
| 28 | `idma_response_bad_tnum` | established |  | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table |  |
| 27 | `idma_response_size` | established |  | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table |  |
| 26 | `odma_fifo_overflow` | established |  | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table |  |
| 25 | `cmd_fifo_overflow` | established |  | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table |  |
| 24 | `gfx_dword_credit_udf` | established |  | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table |  |
| 23 | `gfx_dword_credit_ovf` | established |  | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table |  |
| 22 | `gfx_cacheline_credit_udf` | established |  | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table |  |
| 21 | `gfx_cacheline_credit_ovf` | established |  | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table |  |
| 20 | `xtalk_rsp_credit_udf` | established |  | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table |  |
| 19 | `xtalk_rsp_credit_ovf` | established |  | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table |  |
| 18 | `xtalk_req_credit_udf` | established |  | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table |  |
| 17 | `xtalk_req_credit_ovf` | established |  | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table |  |
| 16 | `guava_bus_parity` | established |  | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table |  |
| 15 | `guava_bus_data_parity` | established |  | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table |  |
| 14 | `guava_bus_cmd_parity` | established |  | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table |  |
| 13 | `mapram_invalid` | established |  | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table |  |
| 12 | `mapram_parity` | established |  | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table |  |
| 11 | `gfifo_overflow` | established |  | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table |  |
| 10 | `xtalk_request` | established |  | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table |  |
| 9 | `xtalk_response` | established |  | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table |  |
| 8 | `xtalk_read_req_timeout` | established |  | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table |  |
| 7 | `xtalk_bad_command` | established |  | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table |  |
| 6 | `xtalk_address` | established |  | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table |  |
| 5 | `guava_bad_interrupt` | established |  | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table |  |
| 4 | `guava_bad_command` | established |  | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table |  |
| 3 | `guava_valid_when_idle` | established |  | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table |  |
| 2 | `guava_pio_cmd_ovf` | established |  | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table |  |
| 1 | `guava_pio_data_ovf` | established |  | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table |  |
| 0 | `guava_overlap` | established |  | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table |  |

### Register `hi_lo_water`

FIFO water marks. The adaptor reset reads it and writes it back with the two command-FIFO marks kept and the output-DMA marks set, so the driver chooses where output DMA stalls and resumes and leaves the command marks at the chip's own values (unknown: no shipped software or published source depends on them). The driver's low mark (0x40) is above its high mark (0x3f); whether the diagnostic table's low and high names are swapped is unknown, and a description of the XG would settle it.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 27:22 | `cmd_hiwater` | established |  | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table |  |
| 21:16 | `cmd_lowater` | established |  | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table |  |
| 15:8 | `odma_hiwater` | established |  | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table |  |
| 7:0 | `odma_lowater` | established |  | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table |  |

### Register `gfx_det`

Flow-control attach register. A sender attaches by writing its transaction number shifted left by one (17 gives 0x22) and detaches by writing 1, reading it back at once; every packet sender brackets its writes this way. Inferred: res_tnum is the crossbar transaction number on which the pipe returns flow-control credits to the hub, and detach stops the credit return before another process may own the pipe. The node PROM writes 0x23 here once at install.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 5:1 | `res_tnum` | established |  | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table |  |
| 0 | `detach` | established |  | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table |  |

### Register `gfx_avcc`

Available cache-line credits, read by the diagnostic through the user I/O window; named in its table. Inferred from the name: how many cache-line credits the pipe has left to return.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 11:0 | `cache_blocks` | established |  | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table |  |

### Register `gfx_avdwc`

Available doubleword credits, read by the diagnostic like gfx_avcc.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 11:0 | `dw_credits` | established |  | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table |  |

### Register `map_addr`

Map RAM address register, read by the diagnostic. Inferred from the name: the 18-bit entry number a map RAM access selects.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 17:0 | `addr` | established |  | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table |  |

### Register `nic`

One-wire serial-number port, named in the diagnostic's table. The node PROM drives the same bit layout at 0x98, the offset the widget header names for it, with 32-bit accesses; whether 0x98 and this 0x9c are one register is unknown, and a read of both on a pipe, or the chip's register description, would settle it.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 19:10 | `pulse` | established |  | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table |  |
| 9:2 | `sample` | established |  | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table |  |
| 1 | `done` | established |  | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table |  |
| 0 | `rd_data` | established |  | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table |  |

### Register `xt_llp_log`

Link-level error counters, named in the diagnostic's table; the driver never reads it. Inferred: the counters' roles follow their names.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 19:10 | `chkbit_err_cnt` | inferred |  | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table |  |
| 9:0 | `seqnum_err_cnt` | inferred |  | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table |  |

## Words

| Word | Width | Grade | Source |
|---|---|---|---|
| `MAP_RAM_ENTRY` | 32 | established | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table |

### Word `MAP_RAM_ENTRY`

One page map RAM entry. The driver writes the page-size code and the 4 KB frame number when it maps a page, and the invalid bit with the entry number when it initialises the table, so DMA addresses the pipe issues are translated through this table. The parity bit is the chip's (map RAM parity is enabled in xt_ctrl).

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31 | `odd_parity` | established |  | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table |  |
| 30:29 | `pagesize` | established | mapram_pagesize (kb4=0, kb16=1, kb64=2, mb1=3) | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table |  |
| 28 | `invalid` | established |  | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table |  |
| 27:0 | `ppn` | established |  | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table | Frame number, in 4 KB units. |

## Enums

### Enum `mapram_pagesize`

Page-size codes the 6.5-base driver maps shifts 12, 14, 16 and 20 to, as that driver's expectation and not chip behaviour. The later driver writes only code 1, the 16 KB page.

| Label | Value | Grade | Source |
|---|---|---|---|
| `kb4` | 0 | established | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table |
| `kb16` | 1 | established | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table |
| `kb64` | 2 | established | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table |
| `mb1` | 3 | established | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table |

## Constants

| Constant | Value | Grade | Source | Description |
|---|---|---|---|---|
| `CLIENT_REGS` | 0x800000 | established | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table | Host-interface registers, reached without flow control. |
| `CTRL_RESET_VALUE` | 0x240200 | established | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table | Base of the control word the adaptor reset writes: map RAM parity and Guava-bus parity enabled, big-endian system, with the interrupt target, crossbar credit count (4, or 3 for an early crossbar revision) and widget number or-ed in. INTERRUPT_ENA is set by a later write. |
| `FC_CLIENT_REGS` | 0xc00000 | established | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table | The same host-interface registers reached through flow control. That FC means flow control is inferred from the kernel's flow-control kick going here. |
| `FC_GFX` | 0xc10000 | established | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table | Graphics FIFO reached through flow control; the user FIFO page is mapped from here. |
| `GFX_DET_TNUM` | 0x11 | established | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table | Credit transaction number the flow layer uses when a sender attaches to the graphics FIFO; the attach value is that number shifted left by one. |
| `MAP_RAM_BASE` | 0x100000 | established | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table | Start of the page map RAM, one 32-bit entry per 16 KB page, entry n at the base plus 4 n. The window layout comes from the diagnostic's window-base records. |
| `MAP_RAM_END` | 0x200000 | established | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table | End of the page map RAM window (the base plus 0x40000 entries); the fitted size is set by the config register's map RAM size code. |
| `MAP_RAM_INVALID_INIT` | 0x10000000 | established | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table | Value or-ed with the entry number that the driver writes to every map RAM entry at start-up and reads back, declaring the pipe dead on a mismatch. |
| `ODMA_WATERMARKS_VALUE` | 0x3f40 | established | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table | Output-DMA water marks the reset writes into hi_lo_water: low mark 0x40, high mark 0x3f. The command marks keep whatever the chip held. |
| `TPORT_CTRL_BASE_TARGET_10` | 0x2a40200 | established | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table | Textport control word base with target number 10: chosen by the link-9 selector bit reading 0 in one kernel build, and by the pipe widget number being 10 in the other. |
| `TPORT_CTRL_BASE_TARGET_11` | 0x2e40200 | established | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table | Textport control word base with target number 11, used by the kernel build that selects by widget number, for every widget number except 10. |
| `TPORT_CTRL_BASE_TARGET_9` | 0x2640200 | established | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table | Textport control word base with target number 9 (bits 25:22): written by the kernel textport reset (kona_tport_reset_adaptor, build that selects by link-9 status) when bit 31 of the crossbar link-9 status word reads 1. The widget number and credit count are or-ed in; the bits are those of CTRL_RESET_VALUE with the interrupt-enable bit left clear. |
| `TPORT_ERR_STAT_WRITE` | 0x800000 | established | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table | Constant the textport reset writes to the error status register after the control word: bit 23 only. Consistent with write-one-to-clear; what sets bit 23 across a link reset is unknown. |
| `WIDGET_MFR` | 0x2aa | established | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table | Crosstalk manufacturer number the driver registers for. |
| `WIDGET_PART` | 0xc102 | established | XG.h (devices/xg), IRIX 6.5.30m kona.a kona_edtinit_hip2.o and the pipe-monitor diagnostic's XG register table | Crosstalk part number the driver registers for; the same value Linux lists for the KONA widget. |

## Test vectors

A vector is a value recorded from a source. An example only shows the layout.

| Target | Value | Kind | Decoded |
|---|---|---|---|
| `widget_id` | 0xc102554 | example | revision=0, part=49410, manufacturer=682 |
| `xt_ctrl` | 0x1644203 | example | widget_id=3, sys_end=1, llp_xbar_crd=4, mapram_ena_par=1, guava_ena_par=1, dma_dest_id=5, interrupt_ena=0 |
| `xt_intrvec` | 0x464433 | example | xg_intr_vec=17, intr_vec1=34, intr_vec0=51, barrier_vec1=1, barrier_vec0=0 |
| `hi_lo_water` | 0x3f40 | example | odma_lowater=64, odma_hiwater=63, cmd_lowater=0, cmd_hiwater=0 |
| `gfx_det` | 0x22 | example | detach=0, res_tnum=17 |
| `gfx_det` | 0x23 | example | detach=1, res_tnum=17 |
| `MAP_RAM_ENTRY` | 0x20001234 | example | ppn=4660, invalid=0, pagesize=1, odd_parity=0 |
