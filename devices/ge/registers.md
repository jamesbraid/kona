<!-- generated from devices/ge/registers.toml by defs-gen - do not edit, change the source -->
<!-- SPDX-License-Identifier: BSD-3-Clause -->
<!-- defs-gen 5 -->
<!-- input sha256 ebec236264122b5b0b30ec3f8493c70bd441204a56cd07a4f1d91f29cbc46bea -->

# GE11 geometry-engine diagnostic and special registers of the InfiniteReality pipe

Two register sets of the geometry engine (GE11): the control and status registers the pipe-monitor diagnostic dumps (offsets are bytes from the block base, DIAG_BASE), and the numbered special registers that engine microcode reaches (the ge_special space, offset = special register number). The firmware writes them through two distributor descriptors, one carrying the register address and one the value, and the diagnostic writes the same descriptors to the ARM's engine ports; which physical bus carries them from the distributor to the engine is unknown. Names, numbers and masks are from the diagnostic's tables; roles are marked inferred where only the names or the writers' use show them. Reset values are not given: no shipped software or published source depends on them.

Unit `ge`, macro prefix `GE`.

Every item has a grade: established, observed, software expectation, inferred, approximation or unknown. A grade says how the item was derived from its source; it does not claim the item was measured on silicon.

## Address spaces

| Space | Offset unit | Description |
|---|---|---|
| ge_special | register index | special register numbers of one geometry-engine core. The diagnostic's table gives a number and a name and no access: rw is the generated default and engine microcode writes most of them. No program reaches chip_id, chip_rev, vertex_countt, ust_access or diag_pin, so their access is unknown. |

## Registers

| Register | Offset | Access | Width | Count | Space | Reset | Grade | Source |
|---|---|---|---|---|---|---|---|---|
| `execution_control` | 0x0 | rw | 32 |  |  | unknown | established |  |
| `breakpoint_address` | 0x4 | rw | 32 |  |  | unknown | established |  |
| `ramscan_control` | 0x8 | rw | 32 |  |  | unknown | established |  |
| `write_sync_fifo` | 0xc | rw | 32 |  |  | unknown | established |  |
| `diag_sel` | 0x10 | rw | 32 |  |  | unknown | established |  |
| `enable_mask` | 0x14 | rw | 32 |  |  | unknown | established |  |
| `cm_ofifo_tag` | 0x18 | rw | 32 |  |  | unknown | established |  |
| `ucode_error` | 0x1c | r | 32 |  |  | unknown | established |  |
| `ofifo0_a_status` | 0x20 | r | 32 |  |  | unknown | established |  |
| `ofifo0_b_status` | 0x24 | r | 32 |  |  | unknown | established |  |
| `ofifo1_a_status` | 0x28 | r | 32 |  |  | unknown | established |  |
| `ofifo1_b_status` | 0x2c | r | 32 |  |  | unknown | established |  |
| `ofifo2_a_status` | 0x30 | r | 32 |  |  | unknown | established |  |
| `ofifo2_b_status` | 0x34 | r | 32 |  |  | unknown | established |  |
| `ofifo_control` | 0x38 | rw | 32 |  |  | unknown | established |  |
| `wram_wrptr` | 0x0 | rw | 32 |  | ge_special | unknown | established |  |
| `wram_fifo_hi` | 0x1 | rw | 32 |  | ge_special | unknown | established |  |
| `wram_fifo_lo` | 0x2 | rw | 32 |  | ge_special | unknown | established |  |
| `vertex_countt` | 0x3 | rw | 32 |  | ge_special | unknown | established |  |
| `chip_id` | 0x4 | rw | 32 |  | ge_special | unknown | established |  |
| `ust_access` | 0x5 | rw | 32 |  | ge_special | unknown | established |  |
| `chip_rev` | 0x6 | rw | 32 |  | ge_special | unknown | established |  |
| `diag_pin` | 0x7 | rw | 32 |  | ge_special | unknown | established |  |
| `comp_format` | 0x8 | rw | 32 |  | ge_special | unknown | established |  |
| `fpu_mode` | 0x9 | rw | 32 |  | ge_special | unknown | established |  |
| `lut_mode` | 0xa | rw | 32 |  | ge_special | unknown | established |  |
| `flag_glob_lo` | 0xb | rw | 32 |  | ge_special | unknown | established |  |
| `cull` | 0xc | rw | 32 |  | ge_special | unknown | established |  |
| `clip_homo` | 0xd | rw | 32 |  | ge_special | unknown | established |  |
| `clip_user` | 0xe | rw | 32 |  | ge_special | unknown | established |  |
| `flag_glob_hi` | 0xf | rw | 32 |  | ge_special | unknown | established |  |
| `cull_accum` | 0x1c | rw | 32 |  | ge_special | unknown | established |  |
| `core_id` | 0x40 | rw | 32 |  | ge_special | unknown | established |  |
| `fpu_cond_a` | 0x41 | rw | 32 |  | ge_special | unknown | established |  |
| `flag_thrd_a` | 0x42 | rw | 32 |  | ge_special | unknown | established |  |
| `flag_thrd_b` | 0x43 | rw | 32 |  | ge_special | unknown | established |  |
| `sort_thrd_a` | 0x44 | rw | 32 |  | ge_special | unknown | established |  |
| `sort_thrd_b` | 0x45 | rw | 32 |  | ge_special | unknown | established |  |
| `fpu_cond_b` | 0x4c | rw | 32 |  | ge_special | unknown | established |  |

### Register `execution_control`

Execution control. The firmware's engine start-up writes 1 after loading microcode; the diagnostic writes 0 before a reload and 1 after, so go starts and stops the microcode. The other bits are named in the diagnostic's table but no program sets them, so the engine's response to them is unknown: no shipped software or published source depends on it. The diagnostic reads the register twice as the first words of its register dump.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 5 | `inval` | established |  |  |  |
| 4 | `uclat` | established |  |  | Both writers store 1 in the register, so this bit is clear in every value written. The IMPACT sibling's diagnostics name it microcode latency, set for three and clear for four (a software expectation for that chip, devices/ge/behaviour.md); what it selects here is unknown, and the engine netlist's latency control or a run that sets it would settle it. |
| 3 | `bpstall` | established |  |  |  |
| 2 | `bpset` | established |  |  |  |
| 1 | `sstep` | established |  |  |  |
| 0 | `go` | established |  |  |  |

### Register `breakpoint_address`

Breakpoint address. The diagnostic reads it for the register dump and as the first word of every RAM-scan transfer; no program writes it, so no shipped tool sets a breakpoint. Inferred from the BPSET and BPSTALL bits: the microcode address at which the engine stalls, 18 bits wide like the engine's microcode address port.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 17:0 | `address` | inferred |  |  |  |

### Register `ramscan_control`

RAM scan control, 'trashed' by a scan in the diagnostic's name. The diagnostic writes 0x60000 before it dumps an engine and 0 afterwards, and pulses 0x60001 then 0x60000 between scan blocks. Inferred: bits 18:17 put the engine's internal RAMs on the scan path and bit 0 advances the scan one step. The firmware never writes it.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 18:17 | `scan_path` | inferred |  |  |  |
| 0 | `step` | inferred |  |  |  |

### Register `write_sync_fifo`

Write/sync FIFO control. The diagnostic writes 13 (disable set, water mark 6) just before reading the diagnostic registers of a stopped engine and reads it back later. Inferred: disable turns the write-sync FIFO off so a drain or scan is not held up by it, and wm is the FIFO's water mark. The firmware leaves it at its reset value.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 5:1 | `wm` | established |  |  |  |
| 0 | `disable` | established |  |  |  |

### Register `diag_sel`

Diagnostic select. The firmware's engine start-up and the diagnostic's microcode load both set its output bit just before setting go; output is its only named field. Inferred: the register picks the internal signals the engine drives on its diagnostic pins and bit 8 turns that output on. Bit 5 is unknown: no program sets it.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 8 | `output` | established |  |  |  |

### Register `enable_mask`

Enable mask, two three-bit fields. The diagnostic only reads it and nothing writes it, so the engines run with the reset mask. Which units the bits enable is unknown: no shipped software or published source depends on it.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 6:4 | `enabmsk_b` | established |  |  |  |
| 2:0 | `enabmsk_a` | established |  |  |  |

### Register `cm_ofifo_tag`

Command-memory and output-FIFO tag control. The firmware writes 0x4930 for a Gray-decoded board id of 8 or more and 0x9b60 below that, and the diagnostic clears it and then writes the same two values. Decoded, the trims in the order write width, write delay, clock width, clock delay (wtrim_wd, wtrim_dly, ctrim_wd, ctrim_dly) are (3, 2, 2, 2) for 0x4930 and (6, 6, 6, 4) for 0x9b60, so newer boards get shorter strobes. Inferred: the trims set the width and delay of the write and clock strobes of the tag RAM.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 16 | `pulse_en` | established |  |  |  |
| 15:13 | `ctrim_dly` | established |  |  |  |
| 12:10 | `ctrim_wd` | established |  |  |  |
| 9:7 | `wtrim_dly` | established |  |  |  |
| 6:4 | `wtrim_wd` | established |  |  |  |
| 0 | `cfg` | established |  |  |  |

### Register `ucode_error`

Microcode error flags, twenty one-bit flags each named for a microcode fault. The diagnostic reads it in its register dump and no program writes it. Inferred: the engine latches a bit when its program commits that fault, which is why a dump of a hung engine includes it.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 19 | `aalu_wr` | established |  |  |  |
| 18 | `cmd_uc_tag` | established |  |  |  |
| 17 | `pcc_cnfl` | established |  |  |  |
| 16 | `msk_ovfl` | established |  |  |  |
| 15 | `rd_spreg` | established |  |  |  |
| 14 | `wr_spreg` | established |  |  |  |
| 13 | `inval_adr` | established |  |  |  |
| 12 | `eram_switch` | established |  |  |  |
| 11 | `eram_wr` | established |  |  |  |
| 10 | `eram_rd` | established |  |  |  |
| 9 | `eram_hist` | established |  |  |  |
| 8 | `eram_lut` | established |  |  |  |
| 7 | `elut_adr` | established |  |  |  |
| 6 | `rd_ofifo` | established |  |  |  |
| 5 | `fpu_opr` | established |  |  |  |
| 4 | `cmd_tag` | established |  |  |  |
| 3 | `crd_cnfl` | established |  |  |  |
| 2 | `fpu_op` | established |  |  |  |
| 1 | `wsc_cnfl` | established |  |  |  |
| 0 | `ecdata_cnfl` | established |  |  |  |

### Register `ofifo0_a_status`

Status of the first output FIFO, half A: a seven-bit write pointer and a seven-bit read pointer. The diagnostic reads it in its register dump of sixteen reads and copies the 64-byte result on without splitting the fields, so no shipped code decodes the pointers. Inferred: seven-bit pointers mean 128 entries, and the difference is how many words wait to leave the engine on that path.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 13:7 | `rd_ptr` | established |  |  |  |
| 6:0 | `wr_ptr` | established |  |  |  |

### Register `ofifo0_b_status`

Status of the first output FIFO, half B: a seven-bit write pointer and a seven-bit read pointer. The diagnostic reads it in its register dump of sixteen reads and copies the 64-byte result on without splitting the fields, so no shipped code decodes the pointers. Inferred: seven-bit pointers mean 128 entries, and the difference is how many words wait to leave the engine on that path.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 13:7 | `rd_ptr` | established |  |  |  |
| 6:0 | `wr_ptr` | established |  |  |  |

### Register `ofifo1_a_status`

Status of the second output FIFO, half A: a seven-bit write pointer and a seven-bit read pointer. The diagnostic reads it in its register dump of sixteen reads and copies the 64-byte result on without splitting the fields, so no shipped code decodes the pointers. Inferred: seven-bit pointers mean 128 entries, and the difference is how many words wait to leave the engine on that path.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 13:7 | `rd_ptr` | established |  |  |  |
| 6:0 | `wr_ptr` | established |  |  |  |

### Register `ofifo1_b_status`

Status of the second output FIFO, half B: a seven-bit write pointer and a seven-bit read pointer. The diagnostic reads it in its register dump of sixteen reads and copies the 64-byte result on without splitting the fields, so no shipped code decodes the pointers. Inferred: seven-bit pointers mean 128 entries, and the difference is how many words wait to leave the engine on that path.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 13:7 | `rd_ptr` | established |  |  |  |
| 6:0 | `wr_ptr` | established |  |  |  |

### Register `ofifo2_a_status`

Status of the third output FIFO, half A: a seven-bit write pointer and a seven-bit read pointer. The diagnostic reads it in its register dump of sixteen reads and copies the 64-byte result on without splitting the fields, so no shipped code decodes the pointers. Inferred: seven-bit pointers mean 128 entries, and the difference is how many words wait to leave the engine on that path.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 13:7 | `rd_ptr` | established |  |  |  |
| 6:0 | `wr_ptr` | established |  |  |  |

### Register `ofifo2_b_status`

Status of the third output FIFO, half B: a seven-bit write pointer and a seven-bit read pointer. The diagnostic reads it in its register dump of sixteen reads and copies the 64-byte result on without splitting the fields, so no shipped code decodes the pointers. Inferred: seven-bit pointers mean 128 entries, and the difference is how many words wait to leave the engine on that path.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 13:7 | `rd_ptr` | established |  |  |  |
| 6:0 | `wr_ptr` | established |  |  |  |

### Register `ofifo_control`

Output FIFO control, 'trashed' by a RAM scan in the diagnostic's name. The firmware writes 0xce0 when a configuration flag allows it and 0x8e0 otherwise; the diagnostic writes the same pair on microcode load, and writes 0x801 or 0xc01 to all eight engines to enable bypass. Inferred: bits 11:10 follow the board configuration and bit 0 alone puts the output FIFOs in bypass for a diagnostic. Bits 9:1 are unknown: both normal values carry the same bits 7:5, and a read of the FIFO control logic would settle the rest.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 11:10 | `board_config` | inferred |  |  |  |
| 0 | `bypass` | inferred |  |  |  |

### Register `wram_wrptr`

Working-RAM write pointer. The production microcode writes 0x380 to it at start-up and so does the diagnostic microcode; no other engine word touches it. Inferred: the boot value of the pointer where command words land. Context save carries the FIFO bounds but not this word, which fits a pointer the input hardware advances itself. Number and name are from the diagnostic's special-register table. Numbers 0x40 and up are inferred to be per-core copies and lower numbers shared by the cores of one engine.

### Register `wram_fifo_hi`

One bound of the input FIFO in working RAM: written 0x43 at start-up and whenever the FIFO is rebuilt, reloaded and saved with the context. Inferred. Number and name are from the diagnostic's special-register table. Numbers 0x40 and up are inferred to be per-core copies and lower numbers shared by the cores of one engine.

### Register `wram_fifo_lo`

The other bound of the input FIFO, written 0x435 by every routine that writes wram_fifo_hi, always with it. Inferred. Number and name are from the diagnostic's special-register table. Numbers 0x40 and up are inferred to be per-core copies and lower numbers shared by the cores of one engine.

### Register `vertex_countt`

Named vertex count in the diagnostic's table (the double T is its spelling). No engine word addresses it and no shipped software depends on it. Number and name are from the diagnostic's special-register table. Numbers 0x40 and up are inferred to be per-core copies and lower numbers shared by the cores of one engine.

### Register `chip_id`

Chip identity. No engine instruction reaches it. The diagnostic's version routine reads a RAM word, not this register. No shipped software or published source depends on its value. Number and name are from the diagnostic's special-register table. Numbers 0x40 and up are inferred to be per-core copies and lower numbers shared by the cores of one engine.

### Register `ust_access`

Named UST access in the diagnostic's table; the engine programs never select it, so no handler stamps anything with the engine's time. No shipped software depends on it. Number and name are from the diagnostic's special-register table. Numbers 0x40 and up are inferred to be per-core copies and lower numbers shared by the cores of one engine.

### Register `chip_rev`

Chip revision. Neither engine program touches it; no shipped software or published source depends on it. Number and name are from the diagnostic's special-register table. Numbers 0x40 and up are inferred to be per-core copies and lower numbers shared by the cores of one engine.

### Register `diag_pin`

Diagnostic pin register, unreached by engine code; the firmware picks the diagnostic output through diag_sel instead. Number and name are from the diagnostic's special-register table. Numbers 0x40 and up are inferred to be per-core copies and lower numbers shared by the cores of one engine.

### Register `comp_format`

Pixel-path format word: pixel set-up handlers copy their first command operand into it, and the context save and restore carry it. Inferred: a format word the host picks per transfer. Number and name are from the diagnostic's special-register table. Numbers 0x40 and up are inferred to be per-core copies and lower numbers shared by the cores of one engine.

### Register `fpu_mode`

Mode word set by the pixel set-up handlers from their second operand and by the dispatcher, saved with the context. Inferred: per-command state set together with comp_format and lut_mode, not a rounding mode fixed at boot. Number and name are from the diagnostic's special-register table. Numbers 0x40 and up are inferred to be per-core copies and lower numbers shared by the cores of one engine.

### Register `lut_mode`

Lookup-table mode on the pixel path. Its resting value is 0x14, written at start-up and at the end of an RGB stream; the colour-table and histogram modules change it. Inferred: the mode of the lookup-table step. Number and name are from the diagnostic's special-register table. Numbers 0x40 and up are inferred to be per-core copies and lower numbers shared by the cores of one engine.

### Register `flag_glob_lo`

Shared mode flags, initialised beside flag_glob_hi and the per-thread flag words, loaded and read back by the dispatcher, read by lighting and feedback modules and restored from the context. Inferred: a word of mode bits set by state commands and tested by per-vertex code. Number and name are from the diagnostic's special-register table. Numbers 0x40 and up are inferred to be per-core copies and lower numbers shared by the cores of one engine.

### Register `cull`

Face-cull state of the current primitive: every primitive entry handler writes it as the primitive starts, the triangle modules read it and the cull loop rewrites it. Inferred. Number and name are from the diagnostic's special-register table. Numbers 0x40 and up are inferred to be per-core copies and lower numbers shared by the cores of one engine.

### Register `clip_homo`

View-volume clip codes of the primitive in progress, written by the primitive entry handlers and read by the frustum clipping code. Inferred. Number and name are from the diagnostic's special-register table. Numbers 0x40 and up are inferred to be per-core copies and lower numbers shared by the cores of one engine.

### Register `clip_user`

User clip-plane codes, kept beside clip_homo and tested before user-plane clipping. Inferred. Number and name are from the diagnostic's special-register table. Numbers 0x40 and up are inferred to be per-core copies and lower numbers shared by the cores of one engine.

### Register `flag_glob_hi`

Second word of shared mode flags, paired with flag_glob_lo in every initialiser; clipping rewrites it in place and feedback, evaluator and context-save code read it. Inferred. Number and name are from the diagnostic's special-register table. Numbers 0x40 and up are inferred to be per-core copies and lower numbers shared by the cores of one engine.

### Register `cull_accum`

Result of the cull loop's per-pass flag-setting XOR, stored on every pass; no engine word reads it by number. Inferred: it gathers the loop's result for a reader outside the instruction stream. Number and name are from the diagnostic's special-register table. Numbers 0x40 and up are inferred to be per-core copies and lower numbers shared by the cores of one engine.

### Register `core_id`

Number of the core within the engine, the first private register; printed by the diagnostic from a saved core record (inferred role). Number and name are from the diagnostic's special-register table. Numbers 0x40 and up are inferred to be per-core copies and lower numbers shared by the cores of one engine.

### Register `fpu_cond_a`

Floating-point condition bits of thread A that branches test. Inferred from the name; established as one of the private words the diagnostic lists from a core's saved state. Number and name are from the diagnostic's special-register table. Numbers 0x40 and up are inferred to be per-core copies and lower numbers shared by the cores of one engine.

### Register `flag_thrd_a`

Per-thread flag word of thread A, beside the shared flag words (inferred from the name); shown among the private registers in a dump of a stopped core. Number and name are from the diagnostic's special-register table. Numbers 0x40 and up are inferred to be per-core copies and lower numbers shared by the cores of one engine.

### Register `flag_thrd_b`

Thread B's flag word, inferred to hold that thread's condition results. Number and name are from the diagnostic's special-register table. Numbers 0x40 and up are inferred to be per-core copies and lower numbers shared by the cores of one engine.

### Register `sort_thrd_a`

Primitive-sorting state of thread A (inferred from the name), such as the vertex order a triangle setup keeps. Number and name are from the diagnostic's special-register table. Numbers 0x40 and up are inferred to be per-core copies and lower numbers shared by the cores of one engine.

### Register `sort_thrd_b`

Thread B's sorting state, by its name (inferred). Number and name are from the diagnostic's special-register table. Numbers 0x40 and up are inferred to be per-core copies and lower numbers shared by the cores of one engine.

### Register `fpu_cond_b`

Thread-B partner of fpu_cond_a, inferred from the name; the highest private register number in the diagnostic's table. Number and name are from the diagnostic's special-register table. Numbers 0x40 and up are inferred to be per-core copies and lower numbers shared by the cores of one engine.

## Constants

| Constant | Value | Grade | Source | Description |
|---|---|---|---|---|
| `DIAG_BASE` | 0x40000 | established |  | Address of the first diagnostic register in the address space the diagnostic and the firmware use; the registers below are offsets from it. |
| `OFIFO_ENTRIES` | 0x80 | inferred |  | Entries per output FIFO half, inferred from the seven-bit pointers in the status registers. |
| `SPECIAL_WINDOW_BASE` | 0xfffe0000 | inferred |  | Engine-side address of special register 0 as the microcode forms it: special n is at this base plus 4 n, reached through address registers the start-up code loads. Inferred from the production microcode and its listing. |

## Test vectors

A vector is a value recorded from a source. An example only shows the layout.

| Target | Value | Kind | Decoded |
|---|---|---|---|
| `execution_control` | 0x1 | example | go=1, sstep=0, bpset=0, bpstall=0, uclat=0, inval=0 |
| `write_sync_fifo` | 0xd | example | disable=1, wm=6 |
| `cm_ofifo_tag` | 0x4930 | example | cfg=0, wtrim_wd=3, wtrim_dly=2, ctrim_wd=2, ctrim_dly=2, pulse_en=0 |
| `cm_ofifo_tag` | 0x9b60 | example | cfg=0, wtrim_wd=6, wtrim_dly=6, ctrim_wd=6, ctrim_dly=4, pulse_en=0 |
| `ofifo_control` | 0x801 | example | bypass=1, board_config=2 |
| `ofifo_control` | 0xce0 | example | bypass=0, board_config=3 |
