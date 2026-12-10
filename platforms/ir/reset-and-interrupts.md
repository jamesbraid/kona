# Reset and interrupt semantics a miniport needs

What the shipped IRIX 6.5.30m software does to reset the pipe, to take its interrupts and to recover it after a hang, collected into one place for a driver that is not IRIX, with each open question stated against the evidence that would settle it. The register-level detail stays in [the XG page](../../devices/xg/README.md) and [the host-interface page](../../devices/hip/README.md); this page adds what was read for the gaps a miniport design met, and says where the earlier text was incomplete.

Ratings are the six of the QEMU manual-page rules. **Software expectation** is what a shipped binary does or assumes, read from its disassembly (kernel `kona.a` of IP27 and IP35, `gfxinit`, `ireeprom`, `arm1.u`, the committed disassembly of the IP27 kernel object): it is not a statement about silicon. **Inferred** gives its reasoning. **Unknown** gives the routes tried. **Established** is kept for published documents and file bytes. No hardware was read and nothing was run.

## Summary

| Question | Answer | Rating | Section |
|---|---|---|---|
| What the pipe's interrupt packet carries | a target id, a 48-bit address and one 8-bit vector per source, programmed at attach; the Hub's pending bit is raised by data `0x100 \| level` | software expectation for what is programmed and for the Hub's format; unknown for how the XG forms the data | 1 |
| What bit 8 asserts | in the packet data, "set the pending level" (the kernel itself raises a Hub level that way); in `XG_XT_INTRVEC`, bit 8 is a different thing, `BARRIER_VEC0`, and the driver leaves it clear | software expectation; inferred that the XG ors the set flag in itself | 1 |
| Which target field routes the packet | not shown; both fields always receive the same number | unknown | 1 |
| What a `HH_RESET` pulse clears | nothing is read after it; the driver rewrites what it needs, so only the interrupt enables, global enable, credit state and the ARM start bit are known to be affected | software expectation / inferred | 2 |
| A half-received command across a reset | unknown; no shipped code resets to resync | unknown | 3 |
| Map RAM after a reset | unknown; the driver writes every entry before use, and expects the map to survive a `HH_RESET` pulse and a link reset | unknown / software expectation | 4 |
| `SYS_END` | every writer in every build sets it to 1; the reset value and effect are unknown | software expectation / unknown | 5 |
| Recovery after a hang | the kernel marks the pipe dead and stops; the only re-initialisation is the whole attach, reset, load, start sequence | software expectation | 6 |

## 1. The interrupt packet

**What is programmed** (software expectation, `kona_reset_adaptor` in `kona_edtinit_hip2.o`, identical in the IP27 and IP35 builds apart from the node shift; [xg](../../devices/xg/README.md#reset-kona_reset_adaptor) has the steps). The driver writes the interrupt target number T into `XG_XT_CTRL.DMA_DEST_ID` (bits 25:22) and into `INTDEST_UPPER` bits 19:16, the 48-bit destination address A into `INTDEST_UPPER` bits 15:0 (A bits 47:32) and `INTDEST_LOWER` (bits 31:0), and three vectors into `XG_XT_INTRVEC` (0x5c):

| Field of `XG_XT_INTRVEC` | Bits | Written | Source |
|---|---|---|---|
| `INTR_VEC0` | 7:0 | vector V3 | host-interface interrupt (`kona_intr_handler`) |
| `BARRIER_VEC0` | 8 | 0 | |
| `INTR_VEC1` | 16:9 | V2 | geometry-engine interrupt (`kona_ge_intr_handler`) |
| `BARRIER_VEC1` | 17 | 1 | |
| `XG_INTR_VEC` | 25:18 | V1 | XG error (`kona_xg_intr_handler`) |

A is the node's Hub interrupt-modify register: the kernel builds it as the target CPU's node number shifted left by 38, plus the doubleword `0x0000800001800090` ([xg](../../devices/xg/README.md#where-the-pipes-interrupt-packets-go)). V is the interrupt level the kernel reserved on that CPU (**inferred** to be a Hub level number: the kernel's own CPU levels, 7 and 107, are of that kind).

**What the Hub expects in the data** (software expectation, IP27 `kernel.o` `sendintr`). The kernel raises a CPU interrupt by storing `level | 0x100` to the doubleword at the target node's register block plus 0x90 (the interrupt-modify register), with level the CPU slice plus 7 or plus 107. So the Hub takes data bits 7:0 as the level and bit 8 as "set". The disassembly shows only that set form; that data with bit 8 clear clears the pending bit is the convention of the Crossbow interrupt registers ([xg](../../devices/xg/README.md#where-the-pipes-interrupt-packets-go), spec section 3.1.1) and is **inferred** for the Hub. No code in `kona.a` clears a Hub pending bit by hand: the kernel's own dispatcher does that for every device, and it was not decoded here.

**What bit 8 asserts.** The packet's bit 8 is the Hub's set flag. It cannot come from the driver's programming: the vector fields are 8 bits wide and bit 8 of the register is `BARRIER_VEC0`, which is a different bit of a different word. **Inferred:** the XG ors the set flag into the packet itself, because without it no pipe interrupt could set a pending level in a Hub that treats bit 8 as the set flag, and the driver depends on pipe interrupts reaching a CPU (DMA completion, swap, errors). **Unknown:** whether the XG sends a second packet with the flag clear when its condition drops; no driver code depends on it, because the handlers acknowledge in the pipe's own registers (`HH_INTR_STATUS` write-back, `HH_INTR_ACK`, the error register) and never touch the Hub. What the barrier bits do is **inferred** from their name (hold the interrupt packet behind earlier DMA writes); the driver sets only `BARRIER_VEC1`, for the geometry-engine vector whose handler reads the event page the pipe has just written.

**Which target field routes the packet.** Unknown. `DMA_DEST_ID` and the `INTDEST_UPPER` target field always receive the same number T from the same source in `kona_reset_adaptor`, and the kernel textport's reset (`kona_tport_reset_adaptor`, section 5) programs only `DMA_DEST_ID` and never takes an interrupt, so no shipped path separates them. Routes tried: both builds of `kona_edtinit_hip2.o` and `kona_tport.o`, kpm's field names (`DMA_DEST_ID` is named for DMA), the Crossbow specification (its interrupt registers sit in the same layout as `INTDEST_UPPER`). What would settle it: a run on any host where the two numbers differ, or the XG's own description. A model should send the interrupt to `INTDEST_UPPER`'s target and DMA responses to `DMA_DEST_ID`'s, and treat a driver that writes them differently as untested.

## 2. What the reset operations are

Every reset-like operation the shipped software performs. Software expectation unless noted.

| Operation | Who | Writes | What the writer assumes survives |
|---|---|---|---|
| link reset | `kona_reset_adaptor` step 1 (`xwidget_gfx_reset`); the textport path does it itself | crossbar link: save control, write 0 to the link reset register, poll status bit 31 | the XG registers do not survive; the map RAM does |
| XG register rewrite | `kona_reset_adaptor` steps 2 to 11 | `XG_XT_CTRL`, destination words, `XG_XT_INTRVEC`, `REQ_TIMEOUT`, `XG_ERR_STAT`, `XG_HI_LO_WATER`, then `HH_INTR_STATUS` = 0xfff and both `HH_GV_ERR_STAT` words = 0 | |
| host-interface pulse | `KONAinitialize`, the credit-recovery path | `HH_RESET` 0x300 = 1, read, 0, read | the map RAM, I/O-space mappings; the interrupt enables, global enable, credit threshold and flow state are rewritten after it |
| ARM start from the flash program | `init_graphics` (textport) | `HH_INTR_INFO` = 0, `HH_RESET` = 3, read, `HH_RESET` = 2 | see below |
| scan-chain reset | `kpm` `hipReset` | boundary scan "RESET", or overlap-disable bit and `HH_TFIFO_HI` = 5; no `HH_RESET` | |

`gfxinit` and `ireeprom` never write `HH_RESET` (no store to user-window offset 0x4300 in either). **Established** (negative result, all three user tools read).

**What a pulse clears.** The kernel reads nothing back after a pulse, so no shipped software shows a before-and-after value. What it rewrites is the set that must have been cleared or may have been: `HH_INTR_ENABLE`, `HH_INTR_INFO` bit 15, the credit and FIFO flow state, the window register at 0x7c and the map RAM contents (`KONAinitialize` only). That the pulse returns those host-interface registers to a reset state is **inferred** from the rewriting. The ARM: the pulse leaves `HH_RESET` at 0, which clears the ARM start bit (bit 1, inferred from the 3-then-2 start sequence below), so an ARM that was running is **inferred** to stop; whether the 1-then-0 pulse with the start bit already 0 stops a running ARM is unknown. The loader relies on this: it loads only after `KONAinitialize` and never stalls ([microcode-load.md](microcode-load.md#3-the-host-sequence-store-by-store)).

**The textport recovery.** Software expectation (`kona_earlyinit` and `init_graphics`, `kona_tport.o`, both builds). For each pipe the kernel finds, it sends the alive command and waits for the reply word 0x1234abcd ([textport.md](textport.md)). If the pipe does not answer it reads the flash state word; only a state of exactly 2 goes on, any other state skips the pipe. For state 2 it runs `init_graphics`: `HH_INTR_INFO` = 0, `HH_RESET` = 3, a read-back, `HH_RESET` = 2, then calls the alive routine again with its timeout argument set to 0 (the first call used 100). It then reads the pipe's graphics information and starts the textport. That is the whole precedent for restarting a pipe from its flash program; it runs only before any firmware has been loaded.

## 3. A half-received command

Unknown. The earlier analysis ([command-cut-short.md](command-cut-short.md#3-a-pipe-reset-short-of-restarting-the-arm)) stands: no shipped code pulses `HH_RESET` to resync a stream, and no firmware path reads the reset. The only shipped way to abandon a half-parsed command is the privileged context mop-up packet. What would settle it: the host-interface chip's input logic, or a model run that pulses `HH_RESET` between two words of a routed command and an ARM-run command. A miniport should use the packet of that page, or pad to the exact wire length, and treat `HH_RESET` as a full re-initialisation that discards the stream.

## 4. Map RAM contents after a reset

Unknown for the chip. Software expectation for the driver: `kona_mapram_init` writes `0x10000000 | index` (invalid, page-size code 0) to every entry at attach and at `KONAinitialize`, reading each back, and the pipe is declared dead on a mismatch; `kona_mapram_map` then writes `0x20000000 | frame` for mapped pages. The credit-recovery path pulses `HH_RESET` and resets the link without re-running the init, so the driver expects the map RAM to survive both. The IP27 and IP35 `kona_mapram_hip2.o` are instruction-identical. No user tool reaches the map RAM (`gfxinit` maps only the host-interface registers). Routes tried: both kernel builds, `gfxinit`, `ireeprom`, the committed IP27 kernel disassembly. What would settle it: a read of any entry before the first write, or the XG description. A miniport must write every entry after every reset it performs and must not rely on contents.

## 5. `SYS_END`

Software expectation: every writer sets it. `kona_reset_adaptor` writes `0x00240200` (bit 9) in both builds. The textport path, which runs before the full attach, writes a control word of the same low bits with a target number added: `0x02640200` (target 9), `0x02a40200` (target 10) or `0x02e40200` (target 11), or-ed with the widget number in bits 3:0 and the crossbar credit count (3 or 4) in bits 15:12. The IP27 build picks 9 when bit 31 of the crossbar's link-9 status word reads 1 and 10 otherwise; the IP35 build picks 10 when the pipe's widget number is 10 and 11 for every other widget. Neither sets `INTERRUPT_ENA`. It then writes `0x00800000` (bit 23, `GFX_DWORD_CREDIT_OVF`) to the error status register, consistent with write-one-to-clear ([registers](../../devices/xg/registers.md)). The values are in the register map as `TPORT_CTRL_BASE_TARGET_9`, `_10`, `_11` and `TPORT_ERR_STAT_WRITE`.

The reset value of the bit and what it swaps are **unknown**; the detailed analysis and what a little-endian host should do are in [the XG page](../../devices/xg/README.md#byte-order-lanes-and-sys_end). The new fact here is only that the second code path, in both builds, also drives the bit to 1, so the one value IRIX ever uses is 1 on every host it runs on.

## 6. Recovery after a hang

Software expectation, from the kernel and `gfxinit`.

1. **Detection.** The kernel never polls for a hang. A software timer per wait (60 s for DMA, FIFO, mop-up and memory transfers, 90 s for context activate and deactivate) fires `kona_die(reason)` ([hip](../../devices/hip/README.md#failure-codes-not-named-elsewhere)), as do the error interrupts. The tunable `kona_full_timeouts` is 1, so the TBUS-activity shortcut never fires.
2. **What `kona_die` does.** It acts once per pipe; saves `HH_INTR_INFO` and `HH_TBUS_STATUS`; writes `HH_INTR_INFO` back with bit 15 cleared (no more host interrupts), 8 to `HH_TBUS_STATUS` and 0xbadc0ffe to 0x800298; prints the fatal-error line and the FIFO depth; and scans the pipe's graphics threads ([startup-failures.md](startup-failures.md#2-death_reason-17-and-pipe-0-in-bad-state-0x11)). It does not reset the pipe. The pipe stays dead until something reinitialises it.
3. **One automatic recovery, for credits.** If the Hub's credits stop returning while the recovery flag is set, `kona_flow_await_returned_credits` runs `kona_reset_adaptor`, the `HH_RESET` pulse, a flush, a detach and flow reset, a re-attach with `XG_GFX_DET` = 34, and finishes the attach. It does not re-run the map RAM init or reload the firmware ([xg](../../devices/xg/README.md#pipe-reset-konainitialize-and-the-credit-wait-path)).
4. **Re-initialisation.** `KONAinitialize` (ioctl 106) clears the death word, resets, restores the interrupt enables, rewrites the map RAM and flow state. The ARM then needs the whole load again ([microcode-load.md](microcode-load.md)) and `KONAstart`. The next `gfxinit` run does that; it first reports a leftover death word and runs the post-mortem tool. **No shipped script does it automatically**: `startgfx` and `stopgfx` only turn the textport getty off and on and signal the display manager.

**For a miniport.** A hang is recovered by the same sequence as start-up: link reset and XG rewrite, `HH_RESET` pulse, interrupt enables, map RAM rewrite, flow-control reset, the four-file load with the directory last, unstall, start. Nothing shipped resets a pipe that has a client attached and keeps its context, so after any reset treat all contexts as lost.

## Unknowns

| Question | Routes tried | What would settle it |
|---|---|---|
| Interrupt target field the XG routes by | both builds' reset paths, kpm names, Crossbow spec | a run with the two numbers different, or the XG description |
| Whether the XG lowers the Hub pending bit | the handlers, `kona.a` | the XG description, or a bus capture of the interrupt packets |
| Effect of `HH_RESET` on stream, FIFO, counters, map RAM | all kernel and user paths, no reader of any of it | a model of the host-interface input logic |
| Reset value of `SYS_END` and what it swaps | every writer sets it | the XG description |
| Why the IP27 textport reset reads link 9 and the IP35 one compares the widget number | both builds read | the crossbar and Hub topology of each board |
