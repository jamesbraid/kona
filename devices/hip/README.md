# HIP: what the kernel driver shows of the host interface

The hardware-visible side of the 6.5.30m kernel driver's DMA and interrupt handling. Register tables and constants are in [HIP.h](HIP.h); the driver-side structures are in [kernel.md](../../software/kernel/kernel.md). Facts are labelled **established** (read from the disassembly, function named; where the fact is what shipped software does or expects of the chip, the chip itself was not measured), **inferred** (reasoning given) or **unknown**. A model's own choice is **inferred**, named as such. First configuration only: one IP27 Onyx2, one InfiniteReality2 (HIP2, XG) pipe.

Aliases: HIP, HIP1 and HIP2 (first and second host-interface generation), host interface, host-interface chip, `HH_*` registers (kpm's prefix; `HIP1_` and `HIP2_` where the generations differ), graphics FIFO, ARM co-processor and ARM mailbox, token map (`HA_ICU_*`, 512 entries), `KONA_HIP_*` constants, "HILO" board sets (the diagnostic's name for the second generation), the driver objects `kona_intr_hip2.o`, `kona_edtinit_hip2.o` and `kona_mapram_hip2.o`, and the tool routines `TEST_hh_reg`, `TEST_ge_hip`, `hipReset` and `analyze_hip`. `gfxinfo` names the board (`KONAL` on IP27, `KONAD` on IP35), not this chip.

Sources: `software/kernel/disasm/kona_dma/kona_dma.text.s`, the Kona kernel driver assembly unit 2, the Kona stack assembly unit 13, the Kona kernel driver request-dispatch assembly unit (2), and the 6.5.5 header `sys/kona.h` (not installed; named in libGLcore.so) for the ioctl structures.

## DMA

The ioctl argument layouts (the vector descriptor, its 32-bit caller mirror, the 32-word command buffer) are in [kernel.md](../../software/kernel/kernel.md#dma-ioctls). The kernel never programs a DMA engine by register. It sends a command in the privileged stream (the kick sequence of `kona_kern.h`) carrying a buffer address, a length and a stride, and the pipe does the transfer. The driver's job is to lock the pages, map them into a space the pipe can address, send the command and wait for the pipe's completion event.

### Address path

**Established.** Host memory reaches the pipe through a **map RAM** in the XG window: an array of 32-bit entries at window offset 0x100000 + 4 * index, one entry per 16 KB page of pipe space.

- `kona_mapram_pagesizeshiftof` returns the constant 14, so the page is 16 KB.
- `alloc_gfx_io_space` (`gfx_io_space.o`) hands out a run of pages from a per-pipe free list and calls a registered map routine, which for this board is `kona_mapram_map`. That walks the host buffer in 16 KB pieces (user addresses through `uvaddr_to_alenlist`, kernel addresses through `kvaddr_to_alenlist`) and writes, for each piece, `0x20000000 | ((physical >> 14) << 2)` into the next map RAM entry.
- The address returned is `(first page index << 14) + (buffer address & 0x3fff)`. That value A is what the DMA commands carry, as the two words `(A >> 12)` and `((A & 0xfff) | 0x9000)` (`kona_kern.h`, address pair).
- `kona_mapram_init` (run from `KONAinitialize`) writes `0x10000000 | index` into every entry and reads each back. A mismatch prints a message and kills the pipe with reason 21, and the routine returns at once; attach also runs it, through `kona_init_board_mapping`, and goes on regardless ([kernel-functions.md](../../software/kernel/kernel-functions.md)). The entry count is the 3-bit field in XG window+0x64 bits 3-5 (8 when zero) shifted left by 15 (`devices/xg/README.md`, attach step 6).
- `free_gfx_io_space` returns the run to the free list; `kona_mapram_unmap` does nothing. If the free list is empty the allocator calls a registered grow routine; "Ran out of gfx io space!" is the message in `kona_dma.o`.

**Established** (kpm's XG table, [xg page](../xg/README.md#the-rest-of-the-window)): an entry is `PPN` (bits 0-27, the 4 KB frame number), `INVALID` (bit 28), `PAGESIZE` (bits 29-30) and `ODD_PARITY` (bit 31). So the 0x20000000 the driver writes is page-size code 1, paired with its 16 KB page, not a valid flag, and the initialisation pattern 0x10000000 \| index marks every entry invalid. The low two bits of the stored frame number are zero for a 16 KB-aligned page. The 0x9000 in the low word is a set of transfer attributes, not part of the address ([below](#dma-pools)).

### Decoding the address pair

**Inferred** (the driver's two address forms; no shipped code states the chip's rule). Every host address the driver hands the pipe is two words, a high word and a low word `(offset & 0xfff) | 0x9000`. The high word is `io >> 12` with bit 28 clear for a mapped address (`io` is the pipe-space address above), or `0x10000000 | (pa >> 12)` for a physical one ([who sends which](../../platforms/ir/non-irix-driver.md#8-host-memory-the-pipe-reads-and-writes)). A mapped word selects map RAM entry `word >> 2`, and the offset in the 16 KB page is `((word & 3) << 12) | (low & 0xfff)`. Worked example: `io` = 0x1b234 gives word 0x1b and low 0x9234; the entry is 0x1b >> 2 = 6, the offset (3 << 12) | 0x234 = 0x3234, and 6 x 0x4000 + 0x3234 = 0x1b234. A word with bit 28 set names an absolute 4 KB host frame and bypasses the table. Bit 28 is also the entry's invalid bit; the two positions coincide, which fits the chip testing it, but no code shows that.

**Unknown: no shipped software or published source depends on it:** what the pipe does when a mapped word hits an invalid entry (the error bits 12 and 13 of the XG error register name a map RAM parity and an invalid-entry fault); whether the chip decodes bit 28 as a bypass; whether the physical form's 28-bit frame carries the Hub node number in its upper bits (the driver passes the kernel's physical address unmodified, so on a multi-node host it does, **inferred**). A bus trace of one input DMA or the XG's own description would settle the decode.

**Which widget the DMA requests go to.** The XG is the pipe's single Crosstalk widget (identity 0xc102) and the host-interface registers sit inside its +0x800000 window; there is no separate host-interface widget. The widget that receives the pipe's DMA requests is bits 25-22 of the XG control register (+0x24, `DMA_DEST_ID`), which `kona_reset_adaptor` fills from the interrupt handle's target, the master widget number of the node that owns the pipe, a four-bit value the kernel reads from the hardware graph at run time. It is a property of the topology, not a driver constant ([xg](../xg/README.md#where-the-pipes-interrupt-packets-go)).

### Host to pipe: `kona_dmawrite`, `kona_idma`

**Established.** The ioctl (`KONA_DMAWRITE`) takes the 6.5.5 `kona_dmawrite_args`: a table of `tlen` vector descriptors (24 bytes each: base pointer, total length, line length, stride, 4 bytes padding), then up to 32 words of caller commands and a count. For each vector:

1. `lock_dmavec`: a zero line length means "same as the total length". The span is `total` for a flat vector, else `llen + (total/llen - 1) * (llen + stride)`. A zero span returns EINVAL (22). The page count of `(base & 0x3fff) + span` in 16 KB units must fit in 32 bits (E2BIG, 7, otherwise). Locks the user pages (`userdma`).
2. `alloc_gfx_io_space` maps them (above).

Then the caller commands are written to the command port, then for each vector `kona_idma` sends, in the privileged stream:

`DO_IDMA` (token 0x1eb) with six payload words: `A_hi`, `A_lo`, `len`, `llen`, `stride`, `flags`. `flags` is 256 when the caller waits for completion (`kona_idma` arms a software timeout and the ioctl sleeps on the semaphore at `P+5176`) and 0 otherwise. Established: `kona_idma` was re-read in full. After the token it sends the six words in this order: the address shifted right by 12, the low 12 bits of the address or-ed with 0x9000, the length, the line length, the stride and the flags. Any nonzero wait argument becomes 256, and the timeout is armed first. The routine only copies the three values, so it does not show their units. **Established** that the driver counts them in bytes: `lock_dmavec` adds them to a byte address to find the pages to lock, and the select-feed completion turns a byte count into words by dividing by 4 ([below](#pipe-to-host-select-feedback-kona_dmaread)). Whether the chip counts them the same way is **inferred**, since the kernel's span and the pipe's transfer must cover the same bytes; the units of the pipe's own counters are in [output DMA](#output-dma-from-the-pipe-side). The vector is then unlocked and its pipe-space range freed.

The caller commands are a list of groups, each one a token word, a count word n and n payload words; only the token and the n payload words are written, the count is not. The same format is used by `KONA_DMAREAD`. **Established** (`kona_dmaread` loop, `kona_dmawrite` loop).

**Established, and odd.** The loop that maps the vectors keeps one address and one page shift, those of the last vector, and the loop that sends them reuses that address and frees it once per vector. With one vector (the normal case) this is consistent; with `tlen > 1` the descriptors after the first would all use the last mapping. **Established** (6.5.30m): no shipped sender passes more than one vector. `libGLcore`'s two senders (the Kona GL driver display-list assembly unit and the Kona GL driver pixel assembly unit) and `kona.so`'s two (`konDrawImage`, `konWriteFBSubBlock`) all store a count of 1 in the 32-bit argument block, so the multi-vector path is never taken.

**Completion.** The pipe reports the end of an input DMA with the ARM event code 0x100 through `HH_ARM_MBOX` (`kona_arm_intr`, HIP.h `KONA_ARM_EV_IDMA`): the driver wakes the waiter and cancels the timeout. If the timeout fires first, `kona_idma_timeout` prints the pipe-space address and length (cmn_err tag 2122) and kills the pipe with reason 4.

**What does not go by DMA.** **Established** (`__glkonDrawArraysV`, `software/opengl/asm/kon/kon_gvertarray.s`, 6.5.30m `libGLcore.so`; handler `arm_varray_bgn_loop`, [GE.h](../ge/GE.h) `HP_VARRAY_BGN_LOOP`). `glDrawArrays` never hands the pipe a buffer: the library stores the selector 0x182, the vertex count and two filler words, then the vertex words themselves, to the user-mapped command page (the listing's store to absolute address 0x4000 is the doorbell: libGL attaches the pipe at user address 0x4000, so that address is offset 0 of the mapping, the command FIFO; the offsets in [the window table](#register-map-and-access-paths) are from that attach address), so vertex arrays are programmed I/O. The tokens whose names say IDMA or LDMA (0x16d, 0x16e, 0x171, 0x1c8 and the kernel's 0x1eb) are also ordinary command words of two to six payload words. Each starts a transfer that the pipe's own engines perform, input DMA through the map RAM above or list DMA from the pipe's list memory ([the token table](../../formats/token/command-table.md#215-display-lists-and-dma)). They are PIO commands that start engine DMA, so "PIO burst" is not their role. Only 0x1eb is sent for a user buffer (`kona_idma`).

### Pipe to host: select feedback, `kona_dmaread`

**Established.** `KONA_DMAREAD` (and the pair the start select-feed Kona driver request / the finish select-feed Kona driver request that it wraps) reads data back from the pipe:

1. `kona_start_selectfeed` refuses if the context already has a feed in flight (EBUSY, 16). It copies base, total length, line length, stride and the `snapshot` word into the context's feed record, locks the buffer with `lock_dmavec` when the length is nonzero, maps it, and sends `START_SELECTFEED` (token 0x1f5) with six payload words: `A_hi`, `A_lo`, `len`, `llen`, `stride`, `snapshot`. With a zero length the lock and mapping are skipped and the address words are whatever the record already holds.
2. `kona_dmaread` then writes the caller's command groups (format above) to the command port. These are the commands that make the pipe produce the data.
3. `kona_finish_selectfeed` arms a timeout, sends `FINISH_SELECTFEED` (token 0x1f6) with two payload words, 256 and the context's slot index (`(context address - table base) / 176`), and sleeps on the context's semaphore.
4. The pipe answers with the geometry-engine event 0x100 (`KONA_GE_EV_SELECTFEED`) carrying the slot index, a remaining-bytes count and a status word (`kona_ge_intr`). The driver wakes the sleeper. The word count returned is `(len - remaining) / 4`, and the overflow flag is bit 11 (0x800) of the status word. A timeout (`kona_selectfeed_timeout`, message tag 2123) sets the count to -1 and kills the pipe with reason 5. The driver's message calls the slot index "rnid".

**Established** (firmware `arm_start_selectfeed` 0x0c022a50, `arm_finish_selectfeed`, `arm_restart_selectfeed`, `start_kcomm`, `arm1.u` 6.5.30m; irsaudit `TEST_ge_hip` 0x1006f0f4 for the register pairing). The six words of `START_SELECTFEED` program output-DMA channel 0 through the raster-bus register path (`tbus_regwrite`): `len` to 0x453, 0 to 0x454, `A_hi` to 0x450, `A_lo` to 0x451, `llen` to 0x452 and 0x455, `stride` to 0x456. irsaudit writes test patterns to 0x452, 0x453 and 0x456 and reads them back from the host registers `HH_ODMA_LEN` (0x270), `HH_ODMA_TOTAL` (0x278) and `HH_ODMA_STRIDE` (0x290), so the raster-bus numbers 0x450-0x456 are the host's `HH_ODMA_*` registers in the order PNUM, POFF, LEN, TOTAL, OVER, LLEN, STRIDE (**inferred** for the four irsaudit does not read back), and by the same layout 0x460-0x464 are the `HH_ODMA2_*` set. `snapshot` = 1 makes the ARM keep a copy of the five values (r8 + 0xcb4 and 0xcc8); `RESTART_SELECTFEED` reprograms channel 0 from that copy while a feed is active (r8 + 0xca4 = 1). So `snapshot` asks the pipe to remember the set-up for a restart. `FINISH_SELECTFEED`'s first word (256 from the kernel) is passed to `start_kcomm`, which writes it as word 0 of the engine-event record through the second channel (0x460-0x464 loaded from `gecomm_pnum`, then the word to 0x476); the slot index follows as word 1, then raster-bus writes to 0x473 and 0x474 (data 0), then 0x453 = 0 and 0x454 = 0x400. So 256 is the event code 0x100 that `kona_ge_intr` reads as "select feedback done", chosen by the kernel and echoed by the pipe. **Inferred:** the writes to 0x473 and 0x474 append the channel's remaining count and status (the record's words 2 and 3, which the kernel reads as remaining bytes and a status with overflow bit 0x800); no software states what those two register numbers do.

**Established** (firmware `arm_do_idma`): `DO_IDMA`'s last word is the mailbox value the ARM sends when the transfer has been set up, and 0 sends nothing. 256 is the ARM event 0x100 the kernel waits for; that is why `kona_idma` sends 256 only when the caller waits.

### DMA pools

**Established.** `KONA_DMAPOOL` (`kona_dmapool`) registers a user buffer the pipe can DMA from at will. The 6.5.5 `kona_dmapool_args` is `{addr, len, type, share}`; `type` must be 0 (any other value returns 2) and both `addr` and `len` must be multiples of 16 KB (EINVAL otherwise). A zero `len` releases the pool. The pool record is the per-context one, or the shared one when `share` is nonzero. The call returns 34 (ERANGE) in three cases (**established**, `kona_dmapool` read in full): a shared pool is requested while no shared record exists for the pipe; a shared pool is requested while this context already holds a pool of its own; or a per-context pool is requested while the shared pool already holds an address. The shared record is the one the context's private record points to at +240, 72 bytes into it; the per-context record is in the context's private record at +208, and a release (zero `len`) goes through the same tests. Otherwise the pages are locked and mapped, and `kona_dmapool_update_pipe` sends `DMAPOOL_SETUP` (token 0x1ed) with three payload words `A_hi`, `A_lo` and the pool length, followed by `GED_NOP` (0x172) and a 0 word. `kona_dmapool_update` resends the setup for a pool record and `kona_dmapool_destroy` unlocks and unmaps one. **Established** ([kernel-functions.md](../../software/kernel/kernel-functions.md)): `kona_act_pcx` runs the update on every context switch-in, and the destroy is called from `KONAdestroyddrn` and from `kona_unshare` when a share group's last member leaves, so a pool follows its node onto the pipe and goes when the node or group does.

**Established** (firmware, `arm1.u` 6.5.30m). `arm_dmapool_setup` (token 0x1ed) refuses the command unless it came through the privileged stream (it tests bit 2 of 0x200060 and prints "Command privilege violation."), then keeps `A_hi`, `A_lo` with its low 12 bits cleared, and the length in its data block (r8 + 0xcdc, 0xce0, 0xce4). Only three handlers read those words: `arm_execlist_idma` (token 0x16e `EXECLIST_IDMA`), `arm_execlist_idma_n` (0x171) and `arm_usercopylist_ldma` (0x167 `USERCOPYLIST_LDMA`). `arm_execlist_idma` takes a byte offset and a word count, prints a message when offset + 4 x count passes the pool length (and goes on), and programs the host-to-pipe DMA registers from the pool: 0x200010 = `A_hi` + (offset >> 12), 0x200014 = (offset & 0xfff) + (`A_lo` & ~0xfff), 0x200018 = 4 x count, 0x200020 = 2. So the pool is the host buffer from which the pipe fetches command lists by DMA, at an offset the command names. libGLcore registers it from its display-list code (the Kona GL driver display-list assembly unit, [opengl.md](../../software/opengl/opengl.md)). **Inferred:** the pool holds compiled display lists that the pipe executes without the host copying them through the FIFO.

**Established** in passing: the page-offset register 0x200014 receives the 0x9000 that the kernel puts in the low word of every address pair, since `A_lo` & ~0xfff keeps it. **Established** (kpm 6.5.30m, its table of the ARM-side registers, [software/ucode/arm1_registers.tsv](../../software/ucode/arm1_registers.tsv)): on HIP2 that register is `HIP2_HA_IDMA_POFF`, with the offset in bits 2-11 and four attribute fields above it: `HIP2_IDMA_PSIZE` (bits 12-13), `HIP2_IDMA_IOMEM` (14), `HIP2_IDMA_COHERENT` (15) and `HIP2_IDMA_GBR` (16). So 0x9000 is `COHERENT` with `PSIZE` = 1. Page-size code 1 is the code the kernel writes into every map-RAM entry for its 16 KB page ([address path](#address-path)), so the word gives the DMA engine the page size of the mapping and asks for cache-coherent transfers (**inferred** from the names and that match). The 6.5.5 the Kona kernel driver header 1 describes the diagnostic map's returned low word as "page offset and other memory attributes", which fits. The page register's bit 28 is `IDMA_PNUM_ABS`, the bit the kernel's physical-address form sets ([kernel.md](../../software/kernel/kernel.md#diagnostic-map-kona_diag_map)), so it marks a host frame number rather than a map-RAM page (**inferred**). What `IOMEM` and `GBR` select is **unknown: no shipped software or published source depends on it**: no sender sets them (routes tried: every 6.5.30m kernel sender of an address pair, kpm's DMA helpers, irsaudit, which uses the words the diagnostic map returns, the firmware, which passes the payload's bits through, and the 6.5.5 headers). A description of the input-DMA page register, or a bus trace of one DMA run once with bit 14 set and once with bit 16 set, would settle it.

**Established** (`kona_dmapool`, 6.5.30m `kona.a`): any `type` other than 0 is refused with 2, so a pool has one kind only. What another `type` was meant to select is **unknown: no shipped software or published source depends on it**; routes tried: the kernel handler, its only sender the Kona GL driver display-list assembly unit in `libGLcore` (which passes 0), the 6.5.5 `sys/kona.h` argument layout and the firmware's `arm_dmapool_setup`, which never sees the field. An earlier or later driver release that accepts a nonzero `type`, or the interface's author, would settle it.

## Where the rest of the DMA path is

The XG-side response errors are in [where a failed host DMA is reported](#where-a-failed-host-dma-is-reported) and [XG.h](../xg/XG.h); the diagnostic mapping (`KONA_DIAG_MAP`) is in [kernel.md](../../software/kernel/kernel.md#diagnostic-map-kona_diag_map); the firmware's programming of the input-DMA registers 0x200010-0x200020 is in [DMA pools](#dma-pools) and [software/ucode/arm1_firmware.md](../../software/ucode/arm1_firmware.md).

**Established** (`kona_nclops.o`, 6.5.30m; its listing has no reference to the DMA code): the multi-pipe network code has no DMA path of its own, it works through display-port writes ([kernel.md](../../software/kernel/kernel.md#multi-pipe-dplex-display-port-writes)).

How the input-DMA engine walks a request once 0x200020 starts it (burst sizes, ordering of its host reads, how it splits a transfer at a page boundary) is **unknown: no shipped software or published source depends on it**: every program only starts a transfer and waits for its completion event. Routes tried: the firmware's DMA handlers, kpm's ARM-side register table (fields and masks only), `irsaudit`'s `TEST_idma` (CRC check only), the kernel and the 6.5.5 headers. A Crosstalk bus trace of one input DMA that crosses a 16 KB page boundary, or a description of the chip's DMA engine, would settle it.

## Interrupts

What raises each interrupt, what the kernel does about it and how it acknowledges. Registers are in HIP.h (`HH_INTR_*`), the XG error bits in [XG.h](../xg/XG.h).

### Delivery

**Established.** At attach the driver allocates three Xtalk interrupt handles, connects each to a handler (`kona_edtinit_hip2.o`, relocations at 0x20-0x38 of its data: `kona_intr_set`, `kona_xg_intr_handler`, `kona_intr_handler`, `kona_ge_intr_handler`) and `kona_reset_adaptor` packs their vector numbers into XG+0x5c (`devices/xg/README.md`, step 6).

**Inferred.** The handler table is consecutive and the three connect calls use the three slots after `kona_intr_set` in that order, so: the handle at `P+2240` (V1, bits 18-25 of XG+0x5c) serves `kona_xg_intr_handler`; the handle at `P+2256` (V3, bits 0-7) serves `kona_intr_handler`; the handle at `P+2264` (V2, bits 9-16) serves `kona_ge_intr_handler`. This is a reading of table order, not of a register description.

So there are three sources: XG errors (own vector), the geometry-engine bit of `HH_INTR_STATUS` (own vector, own handler), and the rest of `HH_INTR_STATUS` (one vector).

Where the three vectors' packets go (the Hub's widget by target id, the node and register by the programmed address) is in [xg](../xg/README.md#where-the-pipes-interrupt-packets-go). On the second generation no host-interface register holds a vector or a target: bits 0-14 of `HH_INTR_INFO` and bits 0-15 of `HH_GINTR_INFO` are zero fields in kpm's table, and no register of the window was found to select one (**established** for the table, a negative result for the rest). Routing is the XG's programmed destination and vectors and the platform's generic Crosstalk interrupt allocation. The first generation's two registers do carry a vector and a CPU number (HIP.h).

### XG errors: `kona_xg_intr_handler`

**Established.** Counts the interrupt, prints "XG error interrupt received", kills the pipe with reason 12 (`kona_die`, see `kona_kern.h`) and calls `kona_report_errs`, which reads XG+0x6c and prints one message per set bit (31 bits, listed in XG.h). It does not clear the register: `kona_reset_adaptor` does that (read, write 0 to XG+0x2c, read, write back). There is no recovery short of reinitialising the pipe.

### Host-interface interrupts: `kona_intr_handler`

**Established.** For each interrupt the handler adds one to a per-CPU counter and to `P+5268`. It returns at once when the software mask `P+2368` is still 0x100 (the value `KONAinitialize` sets and `KONAstart` replaces with 0xf7c, HIP.h). Otherwise it takes the lock at `P+2352`, reads `HH_INTR_STATUS`, ANDs it with the mask and with `~0x20` (GE is left to its own handler), and serves the set bits in this order. Bit numbers and names are the HIP2 ones in HIP.h:

| Bit | Source | What the kernel does |
|---|---|---|
| 0 | FIFO_HI | prints "unexpected HIP2 graphics fifo hi-water interrupt. Ignored." (never enabled) |
| 1 | FIFO_LO | `kona_lowater_intr`: wakes the thread waiting for the graphics FIFO to drain; below |
| 2 | FIFO_OV | prints "graphics fifo overflow. Data lost. Resetting pipe." and `kona_die` reason 10 |
| 3 | VIDEO | `kona_video_intr`: retrace sequence, cursor update, swap completion (`devices/dg/README.md`) |
| 4 | ARM | `kona_arm_intr`: reads `HH_ARM_MBOX`; below |
| 6 | ODMA | prints "odma overflow" (cmn_err tag 2120); no die |
| 8 | PARITY | prints "parity error. Data lost. Resetting pipe." and `kona_die` reason 22 |
| 9 | VOC | `kona_voc_intr`: `rrmGenlockNotify(-1)`, the video-option or genlock notification |
| 10 | PIO_OV | "PIO overflow ..." and `kona_die` reason 13 |
| 11 | IDMA_OV | "IDMA overflow ..." and `kona_die` reason 14 |
| 5 | GE | not here, see below |
| 7 | UNUSED | never enabled, not handled |

After the table the handler writes the served bits back to `HH_INTR_STATUS`, only when that masked value is non-zero, and writes 0xbadc0ffe to `HH_INTR_ACK` whether or not anything was served, then drops the lock (**established**, installed 6.5.30 kernel `kona_intr_handler`). Despite the "Resetting pipe" text, reasons 10, 13, 14 and 22 only mark the pipe dead (`kona_die`); `devices/xg/README.md` has what a real reset does.

`KONAstart` (`kona_setup.o`, the first command after the pipe is configured) reads `HH_INTR_STATUS`. With bit 8 set it prints a message, kills the pipe (reason 22), writes the status back with the GE bit cleared and writes 0xbadc0ffe to `HH_INTR_ACK`; that stray-parity path is its only write of either register. Otherwise it writes the running mask 0xf7c to `HH_INTR_ENABLE` and sends `PIPE_SETUP` (0x1f1) with the three payload words `P+2592`, `P+2596` and 0x4000 (**established** from the listing, the Kona kernel driver setup assembly unit). **Inferred:** the two words are the address pair of the page the geometry engine uses for its event record, the 0x4000 a size; `kona_ge_intr` reads that record through the pointer at `P+2584`.

### ARM events: `kona_arm_intr`

**Established.** The handler reads `HH_ARM_MBOX` (0x240), sets `P+5464` to 1, and acts on the value V:

| V | Action | Grade |
|---|---|---|
| 0 | text print: loop (up to 5000 rounds) writes 0x10 to `HH_INTR_STATUS`, waits up to 5000 x 20 us for bit 4 to rise, reads the mailbox and keeps its low byte; stops at a zero byte or 511 characters; prints the string as "ARM: ..." (level 6). "ARM is spewing garbage" if it never ends | established |
| 0x100 | input DMA done: wake the waiter at `P+5176`, cancel the timeout at `P+5192` | established |
| 0x102 | `kona_mem_swapin_complete(P, 0, 0)` | established |
| 0x103 | context-activate done: wake `P+5296`, cancel the timeout at `P+5312` | established |
| other | message "unknown reason for ARM interrupt" (tag 2100) | established |

The values are the 6.5.5 `KONA_ARM_*` events (HIP.h): the print value 0 and three numbered events at offsets 0, 2 and 3 of the event range. Offset 1 (0x101) is not defined for the mailbox (0x101 is a geometry-engine event), so a mailbox word of 0x101 takes the "other" row, as the handler and the header agree. The mailbox is read as a plain 32-bit register; only the text-port code stores to it, writing 0 (`receive_armdata` and `kona_alive` in `kona_tport.o`).

### Reading reply words

**Established** (the kernel's `receive_armdata`, `kona_tport.o` 0xce8-0xdd4, and the IO6 PROM's reply reader; they share no code). A reply is read one word at a time: poll `HH_INTR_STATUS` for bit 4, read `HH_ARM_MBOX`, write 0 to the mailbox, then write 0x10 to `HH_INTR_STATUS`, which acknowledges the word and lets the ARM post the next. The kernel waits 100 us between polls and gives up after 50,000, and a caller's cap of 0 does not override that; a miss leaves the words already read in the buffer and returns -1. The PROM waits 2 ticks between polls, gives up after 5000 (100 for the install probe) and returns -1 at the first word that never comes. Whether the host's store of 0 to the mailbox does anything in the chip is **unknown: no shipped software or published source depends on it**: the kernel's text loop and `TEST_mbox` pace the ARM with the status write alone, and the alive probe's store before its command reads as a clear of a stale word (**inferred**). A model may drop the store; the status write is the acknowledge that must work. A trace of the mailbox before and after the store on a real pipe would settle it. What the mailbox reads while no word is pending is also **unknown: no shipped software or published source depends on it**: every reader polls status bit 4 first. A read of `HH_ARM_MBOX` on a real idle pipe would settle it. Both sides send the same two commands; words 0 to 2 of the second reply are used by neither:

- **Alive probe**: write 0 to the mailbox, send `1, 9, 0`, read one word; alive only if it is 0x1234abcd.
- **Graphics information**: send `1, 0xc, 0`, read five words; words 3 and 4 are the width and height, replaced by 1280 and 1024 when negative (zero is accepted). Both readers store word `i` at buffer offset `4 * i` and read offsets 12 and 16.

**Inferred:** the register pair, the mask bit and the per-word acknowledge are the pipe's own reply mechanism, not a convention either caller made up, since the two readers agree on all three without sharing code. The command shapes are in [textport.md](../../platforms/ir/textport.md#wire-shape).

### The ARM's text channel and start-up readiness

**Established, firmware side** (`_printf` 0x0c019d64, `putchar` 0x0c019c98, `send_host_intr` 0x0c022d50; read in full). On a real board (the simulator flag at the start of `init` clear) every `printf` the firmware makes is a message on the mailbox, framed by words: a leading 0, then the characters one word each (the low byte), then a trailing 0. Each word goes through `send_host_intr`: it spins until bit 0 of the ARM's doorbell register (ARM 0x200094, read at r9 - 0x16c) reads 0, stores the word to the host mailbox (ARM 0x200090, read by the host as `HH_ARM_MBOX`) and sets the doorbell, which raises bit 4 of `HH_INTR_STATUS`. The host's write of 0x10 to `HH_INTR_STATUS` clears the bit and the doorbell (`TEST_mbox`, [below](#interrupt-conditions)), which lets the next word out. The spin has no counter and no exit, so a word the host never acknowledges stops the ARM inside its `printf`: it dispatches no token, starts nothing, and the command FIFO fills.

**The host's side in IRIX** is the `kona_arm_intr` text loop above (the first word, 0, is the event that selects it; the loop then acknowledges, waits up to 5000 x 20 us for the next word, keeps its low byte, and stops at a 0 or after 511 characters). A polled driver has to run the same loop whenever `HH_INTR_STATUS` bit 4 reads set, including during start-up and with that interrupt masked. **Established** (`init`, 0x0c004134-0x0c004174): the firmware prints its banner ("Welcome to ARMLand", the revision lines and the board lines) before it configures any board, so a started ARM sends several messages before it can accept a token; IRIX drains them because `KONAstart` enables the ARM interrupt (mask 0xf7c) right after the start, with the first word already pending. **Inferred:** a driver that starts the ARM and does not acknowledge bit 4 hangs it in the second word of the banner.

**Readiness.** There is no readiness wait in IRIX: it sends `PIPE_SETUP` straight after the start and then `gfxinit` sends the configuration request and polls the reply page ([startup-failures.md](../../platforms/ir/startup-failures.md#3-kona-return-area-did-not-go-valid)). **Established:** the firmware itself does not read the first token until the banner is drained and `check_pipe_sync` (0x0c002f7c) has seen the engines' mailbox handshake, so commands sent earlier wait in the FIFO (a start-up flood past the FIFO size would overflow it, `PIO_OV`). So the first reply, the configuration page going valid, is the only completion signal the software has; a HAL should poll it with a bound and drain the text channel while it waits. **Unknown:** how long `check_pipe_sync` can take if the engines never answer (its counter runs to about 2^28 before it reports the handshake invalid and goes on, 0x0c002fd4-0x0c002fe8).

### Geometry-engine events: `kona_ge_intr_handler`, `kona_ge_intr`

**Established.** The GE handler calls `kona_ge_intr` and then writes 0x20 to `HH_INTR_STATUS`. `kona_ge_intr` reads an event record the microcode stores in the area at `P+2584`: word 0 the event code, words 1-3 its arguments. It overwrites word 0 with `code | 0xbad00000` as soon as it has read it. If the record shows an argument of 256 in word 1 and a code below the number of contexts, it swaps the two (message "fixing mangled selectfeed interrupt"): **inferred** a workaround for the microcode storing the two words in the wrong order. Then:

| Code | Action |
|---|---|
| 0 | text print: the arguments are a print request that `kona_geprint` formats into a 512-byte buffer (truncated with a message if too long); printed at level 6 |
| 0x100 | select feedback done ([pipe to host](#pipe-to-host-select-feedback-kona_dmaread)): arguments are the context slot ("rnid"), remaining bytes and a status word; stored in the context's feed record, then wake it and cancel its timeout |
| 0x101 | context deactivate done: under the lock at `P+2576`, and only if the timeout handle at `P+5288` is set (otherwise the code is consumed and ignored), wake `P+5272` (`KONApcxswap` waits on it), cancel the timeout and clear the handle (`kona_intr.o` +0x380-0x3c8) |
| 0x102 | `kona_mem_swapout_complete(P, 0, 0)` |
| 0x103 | `kona_mopup_complete(P, 0)` |
| 0x104 | `kona_mem_suspend_complete(P, 0, &word1)` |
| 0x105 | `kona_checkpipe_complete(P, 0)`: the answer to the check-pipe stream command |
| other | "spurious GE interrupt reason" (tag 2101) plus a dump of `HH_ODMA2_PNUM/POFF/TOTAL` and `HH_ODMA_PNUM/POFF/TOTAL` |

**Established** (the completion bodies, `kona_mem.o` and `kona_ddrn.o` of 6.5.30m `kona.a`). Each completion is also the timeout path: the second argument is nonzero when the driver's software timer fired instead of the event.

- `kona_mem_swapout_complete(P, timedout, rec)` and `kona_mem_swapin_complete` take the lock at `P+2576` and pop the head of their request queue (swap-out: head `P+5080`, tail `P+5072`; swap-in: head `P+5096`, tail `P+5088`; next pointer at request +56). An empty queue prints a level-7 warning. On a real event they first cancel the request's timer (handle at request +88) unless the pipe is in recovery (`P+2172` set), and stop if the cancel finds the timer already gone. On a timeout outside recovery they print the record's first two bytes and word +8 and kill the pipe (reason 16 for swap-out, 15 for swap-in). The popped request gets state byte +3 = 1 (swap-out done) or 2 (swap-out timed out, or any swap-in), goes onto the finished list at `P+5104`, and its waiter is woken (`vsema` on request +72).
- `kona_mem_suspend_complete(P, timedout, words)`: on a timeout it prints tag 2109 and kills the pipe (reason 16). Otherwise word 0 of the event arguments is a count n; when n is not negative it clears `P+5168` and copies words 0 to n into the array at `P+5112`. Either way it wakes `P+5152`. **Inferred:** the pipe's answer to `MEM_SUSPEND` is a short list the kernel keeps for the following resume.
- `kona_mopup_complete(P, timedout)` wakes `P+5320`; on a timeout it prints tag 2121 and kills the pipe (reason 17), otherwise it cancels the timer at `P+5336`; it then clears that handle.

The codes are the 6.5.5 `KONA_GE_*` events (HIP.h).

**What the driver reads from the engines after an event.** **Established** (`kona_ge_intr`, `kona_ge_intr_handler`, `kona_crash.o`, 6.5.30m). The driver reads no engine register. Its only engine-produced input is the four-word event record above. The one status it interprets is the third argument of a select-feedback event (0x100): bit 11 (0x800) is an overflow flag, and the remaining-byte count beside it sets the length returned. The other event codes carry no status. After an unrecognised event code the handler dumps six host-interface registers, `HH_ODMA2_PNUM`, `_POFF`, `_TOTAL` and `HH_ODMA_PNUM`, `_POFF`, `_TOTAL`: these are the output-DMA address and count registers, not engine fault registers. When it kills a pipe, `kona_die` reads `HH_INTR_INFO`, `HH_TBUS_STATUS` and the FIFO level. A command's reply comes from the ARM (the mailbox) or as the return-data buffer, so no engine status word has to be synthesised. **Unknown:** whether the engines' own fault outputs reach the host at all; no shipped software reads them.

### Flow control: the FIFO interrupts

**Established.** `HH_GFIFO_HI` is set to 0x700 at initialisation. When a sender finds the FIFO fuller than 0x300 entries it calls `kona_hiwater_intr` (from the flow layer, not from the interrupt handler): it first spins up to `P+2328` microseconds reading `HH_GFIFO_LEVEL`. If the level does not fall it writes 3 to `HH_INTR_STATUS`, sets the FIFO_LO bit in the mask (`P+2368 |= 2`, written to `HH_INTR_ENABLE`), re-reads the level and, if still high, arms a software timeout (`kona_hiwater_timeout`, message tag 2102 and `kona_die` reason 6 if the level is still above the threshold when it expires) and gives up the CPU. The FIFO_LO interrupt calls `kona_lowater_intr`, which cancels the timeout, removes the FIFO_LO bit from the mask and clears status bits 0-1.

**What kernel flow control programs.** The 6.5.5 diagnostic header says that turning flow control on (ioctl 10101) involves seven register roles: an interrupt enable (three bits matter, FIFO high, FIFO low, FIFO overflow), the interrupt info register with its global enable bit, the graphics interrupt info register (vector and CPU mask), the FIFO high mark, the FIFO low mark, the interrupt status and the acknowledge register. With flow control off, the default, the pipe discards data that overflows the FIFO instead of interrupting the host (header statement, **established** as what the header says; not seen in any binary). The 6.5.30m code of ioctl 10101 only changes the three enable bits of its shadow and, for the on case, attaches the caller to flow control and writes 0 to +0xc00108 ([kernel.md](../../software/kernel/kernel.md#private-ioctls)). The credit-query ioctl (10102) returns the Hub's credit total, bias and live count, each shifted left 3, and the constant 100000; the header's fourth field is an interrupt delay in nanoseconds, which the binary does not compute.

**Established** (`software/kernel/registers.tsv`, 6.5.30m): no kernel path writes `HH_GFIFO_LO`, and the firmware cannot reach it; only `irsaudit`'s `TEST_intr` writes it (0). So the kernel runs with whatever the low-water mark holds after reset. **Inferred:** the flow control works for any mark below the kernel's wait level of 0x300 raw, because FIFO_LO rises once the level is at or below the mark and an empty FIFO always raises it ([HIP.h](HIP.h) at `HH_GFIFO_LO`). The value after reset is **unknown: no shipped software or published source depends on it** beyond that bound; routes tried: the kernel's register accesses, `kpm`'s dump (prints the mark, writes it never), `irsaudit`, the firmware, the 6.5.5 the Kona kernel driver header 1 flow-control notes. A value of 0 is consistent with that bound. A read of `HH_GFIFO_LO` on a real pipe after a reset pulse, before anything writes it, would settle it.

### How each reader tests `HH_GFIFO_LEVEL` (0x800208)

**Established** (disassembly of 6.5.30m `kona_tport.o`, `kona_flow.o`, the IO6 PROM sender and `usr/gfx/KONA/bin/ireeprom`; the register is a fill level, see [HIP.h](HIP.h)). The readers test the same masked field in four different ways, and all treat zero as "go":

| Reader | Test | Bound |
|---|---|---|
| kernel textport senders (`kona_setcolor` and the other senders in `kona_tport.o` that mask with 0x7fe) | signed: wait while the masked value is above zero, calling `us_delay(2)` between reads | gives up silently after 0x186a1 (100001) tests and sends anyway |
| kernel flow layer (`kona_hiwater_intr`, `kona_delay_monitor_gfifo`) | compares the level with the software mark at `P+2332`, 0x300 raw as shipped (the chip's high mark is 0x700) | the spin limit and timers above |
| IO6 PROM sender | waits until the masked value is exactly zero, no delay | at most 0x1388 (5000) reads, then sends anyway ([non-irix-driver.md](../../platforms/ir/non-irix-driver.md#2-textport-behaviour)) |
| `ireeprom` (`KonWGWrite`, symbol at 0x10002a4c, body after the prologue at 0x10002a60 to 0x10002ad0) | mask 0xffe, proceeds once the value is below 0x5dd (1501) | otherwise sleeps and retries about 1000 times, then prints "ireeprom: Gfx Fifo write error" |

Nothing in the kernel reads the level as a count of free credits; the credit counters are the Hub's ([the credit-wait path](../xg/README.md#pipe-reset-konainitialize-and-the-credit-wait-path)). **Inferred:** the field (bits 10-1) counts 32-bit words, so the raw register is twice the word count: a raw high mark of 4 trips on two words in `irsaudit` ([interrupt conditions](#interrupt-conditions)). The death message below prints the raw value and calls it words, so its figures may be twice the word count (**unknown**, settled by the same level read as below). The FIFO depth is **unknown**: the largest value any shipped software expects is the kernel's 0x700 mark, and `irsaudit`'s overflow test sends 2051 words to overflow the first-revision FIFO. The kernel prints the raw register, unmasked, as "Graphics FIFO depth is N words." when it kills a pipe (`kona_die`, [startup-failures.md](../../platforms/ir/startup-failures.md)); zero means the pipe held no words when it died, not a second fault. **Established** (four published console texts of real pipes): 26, 1458, 1640 and 1804 words, the last printed beside a high-water message with level 0x70c, a level just above the 0x700 mark, so the level and the mark share units; a community archive of console texts also holds 0. Every value is even, as the always-zero bit 0 requires. Whether the level follows consumption word by word on a real pipe is **unknown: no shipped software or published source depends on it** beyond the thresholds above. What would settle it is a level read on a real pipe after a counted number of stores with the ARM stalled.

### Where a failed host DMA is reported

**Established** (the driver's handlers above, `XG.h`, `HIP.h`; labels for what the driver treats as a failure, not for what the chip raises). There is no single "DMA failed" cause. A failure of a transfer between the pipe and host memory can surface in three places, with different numbers:

| Where | Bit | Name | Driver action | Grade |
|---|---|---|---|---|
| Xtalk error register XG+0x6c, own interrupt vector (`kona_xg_intr_handler`) | 8, mask 0x100 | `XTALK_READ_REQ_TIMEOUT` | prints the line, `kona_die` reason 12 | established |
| the same register | 9, 0x200 | `XTALK_RESPONSE` | same | established |
| the same register | 27, 0x08000000; 28, 0x10000000 | `IDMA_RESPONSE_SIZE`, `IDMA_RESPONSE_BAD_TNUM` | same | established |
| the same register | 26, 0x04000000 | `ODMA_FIFO_OVERFLOW` | same | established |
| the same register | 12, 0x1000; 13, 0x2000 | `MAPRAM_PARITY`, `MAPRAM_INVALID` (the address-translation RAM of [xg page](../xg/README.md)) | same | established |
| `HH_INTR_STATUS` | 11, 0x800 | `IDMA_OV` | "IDMA overflow", `kona_die` reason 14 | established |
| `HH_INTR_STATUS` | 6, 0x40 | `ODMA` | prints "odma overflow" only | established |

Software timers cover the rest: an input DMA that never completes is `kona_idma_timeout` (`kona_die` reason 4, [kernel.md](../../software/kernel/kernel.md)); a select-feedback that never completes is reason 5.

**Established, and easy to confuse:** the value 0x100 means four unrelated things in the driver. It is bit 8 of `HH_INTR_STATUS`, `PARITY` (the "parity error. Data lost. Resetting pipe." path, `kona_die` reason 22); it is the software enable mask `KONAinitialize` writes to `HH_INTR_ENABLE` before the pipe starts (only the `PARITY` bit); it is bit 8 of the Xtalk error register, `XTALK_READ_REQ_TIMEOUT`; and it is the event value 0x100 in two code spaces that are not interrupt causes at all (the ARM mailbox value "input DMA done" and the geometry-engine event code "select feedback done", tables above).

**Inferred.** A host-memory read by the pipe that gets no reply is the XG bit 8 case (0x100 of XG+0x6c); a bad reply to an input DMA is bits 9, 27 or 28. Whether the host-interface chip has a bit of its own for a failed DMA is **unknown: no shipped software or published source depends on it**: no named `HH_INTR_STATUS` bit is a response error, and the driver never reads which cause set an XG error beyond printing it; routes tried: kpm's host-interface table, the kernel's three handlers, `irsaudit`'s DMA tests and the 6.5.5 headers.

### Failure codes not named elsewhere

**Established** (6.5.30m `kona.a`). The death reason is the second argument of `kona_die` and is what the health report returns ([kernel.md](../../software/kernel/kernel.md)). The word starts at 1 in `kona_alloc_bdata` (`kona_edtinit.o`, "never initialised") and `KONAinitialize` (`kona_setup.o`) clears it to 0, which means working (`software/kernel/include/kona_kern.h` records the same). The reasons the driver raises are 2, 4, 5, 6, 9, 10, 12, 13, 14, 15, 16, 17, 18, 21, 22 and 25; the interrupt causes among them are in [kernel-functions.md](../../software/kernel/kernel-functions.md), and each site is in the `kona_die` callers of `software/kernel/disasm/`.

**Codes 3, 7, 8, 11, 19, 20, 23 and 24 are named by the 6.5.5 header** (**established**, the installed header; the table is in [startup-failures.md](../../platforms/ir/startup-failures.md#5-the-death-reason-numbers)): context verify failed, FIFO clogged without and with host-bus I/O outstanding, output DMA overflowed, a deliberate death from the debug request, context activate timed out, FIFO above the high-water mark, and graphics credits stuck below the bias. No 6.5.30m driver path raises them (**established**, the `kona_die` callers). Which condition each one detects in the release that raised it is **unknown: no shipped software or published source depends on it**; it would be settled by the driver objects of a release that raises them, which this repository does not read.

### What the retrace interrupt writes: 0x800228 and 0x8003a8

A guest that counts register writes sees two host-interface offsets written at the retrace rate (about 60 a second). Both come from the one path in `kona_intr_handler` that serves the VIDEO cause (bit 3 of `HH_INTR_STATUS`).

**`HH_INTR_ACK`, 0x800228 (`host_intr_ack` in registers.toml).** **Established** (`kona_intr_handler` `kona_intr_hip2.o` +0x1cc, `KONAstart` +0x42c, 6.5.30m; `irsaudit` `TEST_intr` 0x10079ef8). Write-only, 32 bits, no field layout: the value is ignored as far as any shipped software shows. The handler writes 0xbadc0ffe once per interrupt, after it has written the served cause bits back to `HH_INTR_STATUS` (write-one-to-clear, inferred) and before it drops its lock. `KONAstart` writes the same word once after a stray parity status; the diagnostic writes 0 after each status write-back. Side effects: **inferred** end-of-interrupt strobe that re-arms the line; **unknown** whether the hardware needs it (the diagnostic clears a cause without it) and whether it ever clears a pending cause by itself. A model that accepts and drops the write is consistent with every caller read; reads of this offset are never made.

**`HH_TBUS_STATUS`, 0x8003a8 (`host_tbus_status` in registers.toml).** Four status bits, mask 0xf: DRAW bit 0, LOAD bit 1, ACTIVE bit 2, STALL bit 3 (kpm's names). TBUS is the raster bus, so these are raster-bus progress bits. Every reading below is from the 6.5.30m driver objects (`kona.a(kona_timeout.o)`, `kona_video.o`, `kona_crash.o`, `kona_intr.o`; the IP35 `kona_timeout.o` has the same tunable default), `kpm` and the ARM firmware; it is what software expects, not a hardware measurement. Hardware behaviour beyond it is unknown.

*1. The watchdog.* **Established** (`kona_callout`, `kona_timeout.o` +0x1b4, read in full with the object's relocations). The kernel's `itimeout` calls it through `kona_itimeout_func` every 500000 us (0x7a120) for as long as the driver's timeout list is non-empty; `kona_timeout` arms the first tick when it adds a record to an empty list, and the callback re-arms itself while the list is non-empty. With an empty list there is no watchdog and the register is not read. One call does, in order:

1. If the kernel debugger holds the current CPU, set the driver's debugger flag and return; if the flag is already set, clear it and return. Neither path touches the pipe.
2. If the pipe is marked dead, skip to step 4. Otherwise read 0x8003a8. If bit 2 is set, the pipe counts as active. If not, it still counts as active when the ARM-event handler `kona_arm_intr` has set the activity word since the last tick (it sets it on entry, before it reads the mailbox, for every ARM event). Otherwise, if the tunable `kona_full_timeouts` is zero, it logs "Pipe hung: no TBUS or ARM activity" (tag 2112) and treats the pipe as hung; if the tunable is non-zero it does neither.
3. (No other register is read. DRAW, LOAD and STALL are never tested.)
4. Write 4 to 0x8003a8 (also for a dead pipe), clear the activity word, and call `kona_timein(P, hung)`: one tick is taken off the first timeout record, records that reach zero fire, and a hung pipe fires every record at once.

**The shipped default is `kona_full_timeouts` = 1** (`.sdata` initial value in both the IP27 and IP35 `kona_timeout.o`; no other object in `kona.a`, `gfx.o`, `rrm.o` or `kernel.o` refers to it, and `/var/sysgen` holds no tuning file that names it). So with the shipped objects the hung-pipe test never fires: the read of 0x8003a8 has no effect, the write of 4 and the tick still happen. Only a build or a patched tunable with the value 0 turns the "pipe hung" path on. Timeouts therefore expire by counting ticks: the driver's timeout values are 120 ticks (60 s) for input DMA, select-feedback DMA, FIFO high-water, memory transfers, retrace waits, mop-up and check-pipe, and 180 ticks (90 s) for context activate and deactivate (`.sdata` initial values of `kona_idma_timeout_value`, `kona_selectfeed_timeout_value`, `kona_fifo_timeout_value`, `kona_mem_timeout_value`, `kona_retrace_timeout_value`, `kona_mopup_timeout_value`, `kona_checkpipe_timeout_value`, `kona_act_timeout_value`, `kona_deact_timeout_value`). The FIFO-full wait `kona_gfifo_spin` also calls `kona_callout` directly every 500000 us while it waits.

*2. The retrace write.* **Established.** `kona_video_intr` (`kona_video.o` +0x17b8) reads `HH_SEQID`, runs the swap bookkeeping, writes the swap strobe only when no swap is queued, then writes 1 to 0x8003a8, then walks the retrace queue. It holds the cursor lock; the watchdog holds the tick lock and then the list lock, so the two have no defined order and can interleave on different CPUs. The retrace path never touches the activity word, so a retrace interrupt alone is not activity to the watchdog; only bit 2 or an ARM event is. The driver expects nothing from the register across a retrace: no code reads DRAW afterwards. Because the writers store single, different bits (1 after a retrace, 4 after the watchdog), interleaving only matters if the write replaces the whole register; **inferred**: it clears only the written bits (see 3).

*3. What sets and clears the bits.* Only these accesses exist (kernel `registers.tsv`, kpm, firmware): the watchdog reads it; `kona_video_intr` writes 1; the watchdog writes 4; `kona_die` reads it into the saved health word (returned by the health ioctl) and writes 8; kpm's `setup_dma` writes 1, and kpm's host-register dump reads it with the global interrupt enable cleared. Nothing polls ACTIVE or STALL around a context switch, DMA completion, retrace waits or idle waits: DMA and swap completion are reported by ARM events and the timeout list, not by this register. Clearing: **inferred write-one-to-clear**, because each writer stores the bit it just tested or wants gone (4 right after reading bit 2; 1 on every retrace; 8 at death). What sets the bits: **unknown: no shipped software or published source depends on it**; what would settle it is a read of 0x8003a8 on a real pipe before and after a known draw, a pixel read, a stall of the raster bus and a retrace, each after writing 0xf to clear, or a description of the chip. A reading of the name only, **inferred**: ACTIVE means the raster bus moved data since the last clear (it is the one bit the driver treats as "the pipe is working"), and a retrace-time write of 1 suggests DRAW is a per-frame indicator; LOAD and STALL have no reader. The ARM-side twin `HA_TBUS_STATUS` (0x2000f4, same four bits) is written with 3 by the firmware's `init_hip` as its first action and by the diagnostic's engine tests before they use the engines; no program reads it back, so whether 3 sets or clears DRAW and LOAD there is unknown (`software/ucode/arm1_firmware.md`).

*4. Reset value.* **Unknown: no shipped software or published source depends on it.** The firmware's initial write of 3 to the twin suggests the bits do not rely on a quiet reset (inferred, weak); every kernel read happens long after the firmware has run, so none is a reset value. A read of 0x8003a8 on a real pipe straight after power-on or a reset pulse, before the firmware's first write, would settle it.

**What an idle pipe must read (recommendation for a model; an approximation, not a hardware measurement).** With the shipped driver the value read at 0x8003a8 cannot change driver behaviour, so an idle pipe may read 0 and no 2-CPU or retrace timing can trip the watchdog through this register. Make it a four-bit write-one-to-clear register that resets to 0, accepts the writes of 1, 4 and 8 without a log message, and keeps bits above 3 zero. The ACTIVE rule below matters only if the tunable is 0, and it is a stand-in for the unknown real trigger. To stay safe if the tunable is ever 0, set ACTIVE (bit 2) whenever the model's pipe consumes a command word or delivers an ARM event, and re-assert it right after a clear while the pipe's firmware is running; then every 500 ms tick finds bit 2 set or an ARM event pending and no timeout is forced. The 2-CPU Inferno hang should not be looked for here: with `kona_full_timeouts` = 1 the watchdog cannot force a timeout, and a timeout can still fire by counting 120 or 180 ticks (60 or 90 s) without its completion event, so check which record expired instead.

### Reading `HH_INTR_ENABLE` and the XG error register

**Established** (every use of offset 0x230 in `kona_setup.o` and `kona_flow.o`, 6.5.30m, is a `gfx_pio_write_32` of the software copy at `P+2368`). objdump labels those calls with the offset-0 symbol, so the callee `gfx_pio_write_32` comes from the R_MIPS_26 relocation, not the label. The kernel never reads `HH_INTR_ENABLE` (0x800230): it writes 0x100 in `KONAinitialize`, 0xf7c in `KONAstart` and read-modify-writes bits 1 and 2 of its copy around the FIFO waits. kpm's table gives the register mask 0x3ff on the first host-interface revision and 0xfff on the second. Its value after reset, and whether bits above the mask read zero, are **unknown: no shipped software or published source depends on it**; a model may reset it to zero and keep only the masked bits. A read of the register on a real pipe after a reset pulse, before `KONAinitialize` writes it, would settle both. A read has no side effect any software relies on (the write-one-to-clear register is `HH_INTR_STATUS`).

The XG error register (+0x6c, mask 0x7fffffff) is read by `kona_report_errs` (at attach and from `kona_reset_adaptor`) and by the XG error interrupt; each prints one message per set bit, and the reset path writes the value back ([XG.h](../xg/XG.h)). **Inferred:** a healthy pipe reads zero, since any set bit would print a message at every attach. The power-on value, whether a read clears anything and what an Onyx2 with a DG5-2 reads are **unknown**: no published console log of a working pipe shows an XG error line. What would settle it is a kpm dump or an attach console log from that configuration.

### Interrupt facts no software settles

How the pipe decides when to raise PARITY, ODMA, PIO_OV and IDMA_OV beyond what the names say is **unknown: no shipped software or published source depends on it**, with the routes tried at `HH_INTR_STATUS` in [HIP.h](HIP.h). A description of the chip's interrupt logic, or a test that forces each fault (a bad parity word, an output-DMA overrun, a PIO burst or input-DMA burst past the high mark) and reads `HH_INTR_STATUS`, would settle it. The XG registers 0x04, 0x24, 0x2c and 0x74 are labelled in [XG.h](../xg/XG.h).

**Inferred** (HIP.h at `HH_INTR_ACK`, from `irsaudit` `TEST_intr` clearing a status bit without it): the acknowledge write is an end-of-interrupt strobe whose data is ignored; the kernel always writes it after the status write-back, so it may be accepted and need not be required.

**Established** (`kona_hiwater_intr`, `kona_flow.o` 6.5.30m): the pipe-state words `P+2328` and `P+2332` are software settings, a spin time the driver passes to its microsecond delay and a FIFO level compared with `HH_GFIFO_LEVEL`; neither is written to the chip.

RM and kernel timeout interrupts are not separate sources: timeouts are software timers.

## What the IR diagnostic shows of the host interface

`usr/diags/IR/bin/irsaudit` (IRIX 6.5.30m) tests the host interface from the host. It maps only the user register page (FIFO at +0, registers at +0x4000, every register offset it uses is in 0x000-0x3f8) and reaches the ARM side through `HH_ARM_ADDRESS` (0x3e8) and `HH_ARM_DATA` (0x3f0), with `HH_ARM_DATA_INCR` (0x3f8) for runs of consecutive words. Facts below are **established** from its code, with the function and address, unless labelled.

### ARM-side register names

`TEST_ha_reg` (0x10079244) checks a table of ARM-side registers (kpm carries 227 ARM-side records) with a name and a read/write mask each. It names the registers the firmware uses ([software/ucode/arm1_firmware.md](../../software/ucode/arm1_firmware.md#control-and-status-registers)). **Established** (address, name and mask of every row read from the table's 12-byte records in the `irsaudit` image, one record per register, entries at 0x10200c64-0x10200d48; the masks are the diagnostic's own, so a mask can differ from the one `kpm` carries for the same register, as with `HA_ICU_ERROR_PC` and `HA_ICU_DIVERT_PC`, 0xffffffc here and 0xfffffff in [software/ucode/arm1_registers.tsv](../../software/ucode/arm1_registers.tsv)). The firmware-role column is the reading of [software/ucode/arm1_firmware.md](../../software/ucode/arm1_firmware.md):

| ARM address | Name | Read/write mask | Firmware role | Grade (address, name, mask) |
|---|---|---|---|---|
| 0x000000 | `HA_SRAM` | 0xffffffff | ARM memory | established |
| 0x200000 | `HA_ARM_CTRL` | 0x3 | the firmware reads bit 31 as "in a simulator" (outside the writable mask) | established |
| 0x200010 | `HA_IDMA_PNUM` | 0x1fffffff | input-DMA page number | established |
| 0x200014 | `HA_IDMA_POFF` | 0xffc | input-DMA page offset; the mask stops at bit 11, but the firmware writes the 0x9000 attribute word here ([DMA pools](#dma-pools)), so the HIP2 field is wider than this mask | established |
| 0x200020 | `HA_IDMA_CTRL` | 0x3 | input-DMA mode (the firmware writes 2, the diagnostic 1) | established |
| 0x200030 | `HA_LDMA_ADDR` | 0x3fffff8 | list-DMA pipe address | established |
| 0x20003c | `HA_LDMA_CTRL` | 0x1 | list-DMA control; the firmware never writes it | established |
| 0x200048 | `HA_LDMA_SRC` | 0x1 | list-DMA source: the firmware's "steer the input stream into the list-DMA writer" | established |
| 0x200050 | `HA_ICU_CTRL` | 0x3 | token-map control; bit 0 is `ARMACC` | established |
| 0x200054 | `HA_ICU_DIVERT_PC` | 0xffffffc | the divert vector | established |
| 0x20005c | `HA_ICU_WC` ("ICU DH word count") | 0x13f | the per-context word the firmware saves at +0xc | established |
| 0x200068 | `HA_ICU_STATE` | 0x3 | the in-begin flag | established |
| 0x20006c | `HA_ICU_ERROR_PC` | 0xffffffc | the begin/end refusal vector (`arm_bgnend`) | established |
| 0x200070 | `HA_ICU_LOOP_ADDR` ("arrayed command start address") | 0x1ff | the vertex-array loop token | established |
| 0x200074 | `HA_ICU_ARRCNT` ("arrayed command count") | 0xffff | the loop's repeat count | established |
| 0x200090 | `HA_HOST_MBOX` | 0xffffffff | the mailbox word to the host | established |

**Established:** the ARM address 0xc00000 in the same table is the ARM cache data RAM (`HA_CACHE_DATA`; the tag RAM is `HA_CACHE_TAG` at 0xa00000) on revision-A host-interface chips, and 0x8000000 on revision B (`HA_CACHE_DATA_REVB`). irsaudit chooses between them by comparing the 64-bit word `HipRevRead` loads from host offset 0xc008 with exactly 0x30 (branches at 0x10077d9c and 0x10079328). Which side of that test the first-configuration pipe takes, and so the value its revision word holds, is **unknown: no shipped software or published source depends on it** beyond that comparison; a console log of an irsaudit run or a read of host offset 0xc008 on that pipe, or a description of the chip's revision word, would settle it. It is an ARM-side address and has nothing to do with the host's 0xc00000 window.

### Interrupt conditions

`TEST_intr` (0x10079858) resets the pipe, gives the host ARM-space access (`HH_ARM_CTRL` = 1, so the ARM is not running), loads its own six-entry token map (`initialize_icu`, below) and writes `HH_INTR_ENABLE` = 0, `HH_INTR_STATUS` = 0xfff, `HH_INTR_INFO` = 0. It then polls `HH_INTR_STATUS` directly, so the status bits set whether or not they are enabled.

| Bit | What raises it in the test | Clearing |
|---|---|---|
| 4 ARM | the host writes 0xbabebabe to ARM 0x200094. Bit 4 rises; ARM 0x200094 then reads nonzero ("expected ARM to pend") | writing the bits back to `HH_INTR_STATUS` (0x3ff on HIP1, 0xfff on HIP2) clears bit 4 and makes ARM 0x200094 read 0 ("ARM still pending" otherwise); no `HH_INTR_ACK` write is involved |
| 0 FIFO_HI | `HH_GFIFO_HI` = 4 and `HH_GFIFO_LO` = 3 (raw values; the registers' writable mask is 0x7fe, so the fields are 2 and 1), then 40 FIFO words (eight token-1 commands of four payload words). On the board sets the diagnostic calls HILO (those with the wider HIP2 register fields) two words suffice (log text "Setting #requests to 1") | status write-back, then `HH_INTR_ACK` = 0 |
| 1 FIFO_LO | an empty FIFO: nothing is written first. `HH_GFIFO_LEVEL` must then read 0 ("Unable to clear the GFX FIFO") | the test restores `HH_GFIFO_HI` = 256, `HH_GFIFO_LO` = 0 and writes 0x3ff to the status |
| 2 FIFO_OV | 2051 words with no ARM consuming (original board set only; skipped on HILO) | status write-back |
| 5 GE | `TEST_ge_hip` (0x1006f0f4): a raster-bus write to register 0x400 from the host's diagnostic path | |
| 3 VIDEO, 9 VOC | `vdEnableDgInterrupts` (0x10130c9c) enables them with `HH_INTR_ENABLE` = 0x208 after `HH_INTR_INFO` = 0x8000 (GLOBAL_EN) and `HH_GINTR_INFO` = 0x30000 (PRIV \| FORCE); `vdCheckDgInterrupts` reads bits 3 and 9 | status write-back, then `HH_INTR_ACK` = 0 |

`TEST_mbox` (0x1007a720) shows the mailbox round trip: the host writes 0x5a5a5a5a to ARM 0x200090 and 1 to 0x200094, waits for bit 4, reads 0x5a5a5a5a from `HH_ARM_MBOX` (0x240), writes the status back and `HH_INTR_ACK` = 0, and requires 0x200094 to read 0 afterwards.

What this settles:

- `HH_INTR_STATUS` is write-one-to-clear, and clearing the ARM bit also clears the ARM's doorbell 0x200094. That is how the kernel's text loop ([ARM events](#arm-events-kona_arm_intr)) paces the ARM: writing 0x10 lets the firmware's `send_host_intr` post the next character.
- `HH_INTR_ACK` is only ever written after a status write-back: with 0xbadc0ffe by the kernel (its interrupt handler and `KONAstart`) and with 0 by both diagnostics. The test that most needs it (the ARM bit) works without it. **Inferred:** it is an end-of-interrupt strobe for the interrupt message, with its data ignored; no shipped software relies on it to clear status.
- The FIFO marks compare against the level with "at or above" for HI and "at or below" for LO, since two words reach a HI field of 2 and an empty FIFO raises LO. **Inferred:** the level counts 32-bit words; the "#requests" in the HIP2 log is the only hint of another unit.
- The FIFO holds fewer than 2051 words on HIP1. **Inferred** from the 11-bit HIP1 level field (`HIP1_GFIFO_LEVEL` 0xffe of 0x208; HIP2 is 0x7fe): 2048 words.

### The token map seen from the host

`initialize_icu` (0x100385d4) sets `HA_ICU_CTRL` = 1, writes entries for tokens 0-5 at ARM 0x400000 through `HH_ARM_DATA_INCR`, writes 0xbabebabe to `HA_ICU_ERROR_PC` and clears `HA_ICU_CTRL`. Tokens 1 and 2 are routed entries with payload counts 4 and 1, token 3 is an ARM entry, token 4 is END (kind 2) and token 5 is BEGIN (kind 1). Token 0 is written too; its entry is the table's first record, whose layout is **unknown** here (the other five were read as above). The records come from irsaudit's `icumap_contents` data table, which the loop reads until a -1 word; decoding that table from the binary's data section (not held in this checkout) would settle it. `icuSanity` (0x1008ac74) writes all 512 entries with `HA_ICU_CTRL` = 0, reads them back with `HA_ICU_CTRL` = 1 and compares every bit: the map is 512 x 32 bits of read/write memory.

`TEST_icu` (0x10076dec), with no ARM running:

- The 40 words of eight token-1 commands and the 16 words of eight token-2 commands leave the FIFO by themselves: routed tokens go to the engines in hardware.
- The ARM token (token 3 with two payload words) stays in the FIFO until something reads ARM 0x200400 (the handler fetch), 0x200200 (the next payload word) and 0x20023c (the last word). The diagnostic does these three reads itself and calls them `ha_cmd`, `ha_data` and `ha_data_last`. So the hardware advances past an ARM-run command only when its last word has been read at r9 + 0x3c, which settles the firmware reading in [software/ucode/arm1_firmware.md](../../software/ucode/arm1_firmware.md#the-input-loop).
- A token stream sent as single 32-bit stores to FIFO offset 0 (`fcGfxWrite32`) works: the first word of a command is the token number, and the map entry's payload count (routed) or the ARM's reads (ARM-run) decide where the next command starts.
- BEGIN followed by a second BEGIN and then an ARM token leaves bits 0 and 1 of ARM 0x200060 set; the test requires both ("Replace GE board; repair by reworking flawed HIP ASIC" otherwise). kpm names the two bits `ICU_STATUS_BGNENDS` and `ICU_STATUS_BGNENDE`, the same names as the two bits of `HA_ICU_STATE` (0x200068), the in-begin flag the firmware saves with a context. **Inferred:** they are the begin/end checker's state and error flags, raised here by the second BEGIN and by the refused token. The firmware never reads them, so which of the two the hardware sets first is **unknown: no shipped software or published source depends on it** (routes tried: irsaudit `TEST_icu`, the firmware's `arm_bgnend`, which uses 0x200068 only, kpm's table). What would settle it: read ARM 0x200060 after the first BEGIN and again after the second, on a pipe whose ARM is not running, as `TEST_icu` sets it up.

### Input DMA command queue

`TEST_idma_cntrl` (0x10077408) sets `HA_IDMA_CTRL` = 1 and writes 16 values in turn to 0x200010, 0x200014 and 0x200018. Then status 0x200024 bit 1 must be set ("CFULL bit not set") with a nonzero field in bits 14-18 ("command FIFO size error"); 16 reads of ARM 0x200028 return the values in order ("error in reading value from CFIFO"); and bit 0 must be set at the end ("CEMPTY bit is not set"). So page, offset and count writes enter a 16-entry command queue, 0x200024 bit 0 is "queue empty" and bit 1 "queue full", and in mode 1 the queue can be read back at 0x200028. The firmware's wait on bit 1 is a wait for room in this queue. The writable offset field is 12 bits on HIP1 (mask 0xfff) and 17 bits on HIP2 (0x1ffff, table at 0x10200b40), so the 0x9000 the kernel adds to every low address word fits inside the stored field only on HIP2.

`TEST_idmabug` (0x100b0e70) plays the firmware's `arm_do_idma` from the host: 0x200010 = page, 0x200014 = offset, 0x200018 = 0x10000 bytes, 0x20001c = 0, 0x200064 = 1, then the pass-through counter 0x200058 = 0x4000 (the full word count, with none of bits 26-28 set), then it waits for bit 2 of 0x200024 and bit 4 of 0x200060. **Inferred:** 0x200024 bit 2 reports the transfer complete.

### Output DMA from the pipe side

`TEST_odma` sets up the primary channel with raster-bus writes (`tbRegWrite`, which sends FIFO token 5, then (register << 16) \| the value's bits 32-47, then its low 32 bits): 0x440 = channel 0, 0x441 = pack mode 0x43, 0x452 = 0x453 = the length, 0x450 and 0x451 = the mapped address; draws pixels; writes 0x477 = 1; and polls `HH_ODMA_TOTAL` (0x278) until it reads 0. The secondary channel uses 0x440 = 1 and 0x460-0x463 and is fed through 0x476, ending with 0x477 = 1 and a poll of `HH_ODMA2_TOTAL` (0x2b8). `wait_for_odma` (0x10037c68) writes `HH_ODMA_FLUSH` (0x298) = 0 after TOTAL reaches 0. **Inferred:** 0x476 is the data port into the output DMA and 0x477 = 1 ends a transfer, the order the firmware's `start_rdata` and `finish_rdata` use.

### Output-DMA registers as the host programs them

**Established** (`kpm`, 6.5.30m `/usr/gfx/KONA/bin/kpm`: the dump tool's DMA helpers `set_transfer_address` 0x1001f534, `setup_dma` 0x1001f76c, `wait_for_dma_completion` 0x1001f7c0, `cleanup_dma` 0x1001f898; the register order and widths from kpm's own host-interface table in [software/diags/kpm/hip_registers.tsv](../../software/diags/kpm/hip_registers.tsv); the select-feedback pairing from [above](#pipe-to-host-select-feedback-kona_dmaread)). The host-interface chip has two output-DMA channels that carry data from the pipe to the host. The primary channel is the set the select-feedback and pixel-read commands use; the secondary channel is the one `kpm` drives directly through the host registers to pull pipe state into a host buffer. A channel is a page number and an offset into that page, a length counter, a total counter and an overflow field, plus (primary only) a line length and a stride:

- `HH_ODMA_PNUM`, host offset 0x260, 29 bits wide.
  **Inferred**: the primary output-DMA channel's destination page number.
  `arm_start_selectfeed` (`arm1.u`, 6.5.30m) writes the high word of a select-feedback
  address to raster-bus index 0x450, which pairs with this register.
- `HH_ODMA2_PNUM`, host offset 0x2a0, 29 bits wide.
  **Established**: the secondary channel's destination page number.
  `setup_dma` in `kpm` (6.5.30m, address 0x1001f76c) stores the high word
  of the diagnostic map's address pair in it.
- `HIP1_HH_ODMA_POFF`, host offset 0x268, 12 bits wide.
  **Inferred**: the primary channel's byte offset within its destination page.
  `arm_start_selectfeed` (`arm1.u`, 6.5.30m) writes the low address word
  to raster-bus index 0x451, which pairs with this register.
- `HIP2_HH_ODMA_POFF`, host offset 0x268, 17 bits wide.
  **Inferred**: the second host-interface generation's wider primary-channel page offset.
  The extra bits fit the 0x9000 flag bits that the diagnostic map returns
  with an offset (`kpm`, 6.5.30m), which a 12-bit field cannot hold.
- `HIP1_HH_ODMA2_POFF`, host offset 0x2a8, 12 bits wide.
  **Established**: the secondary channel's page offset on the first generation.
  `setup_dma` in `kpm` (6.5.30m) stores the low word of the
  diagnostic map's address pair in it.
- `HIP2_HH_ODMA2_POFF`, host offset 0x2a8, 17 bits wide.
  **Inferred**: the same secondary-channel offset widened to 17 bits on the second generation,
  so it can carry the 0x9000 flag bits that `kpm` (6.5.30m) writes with the offset.
- `HH_ODMA_LEN`, host offset 0x270, 32 bits wide.
  **Established**: the primary channel's length counter.
  `TEST_ge_hip` in `irsaudit` (6.5.30m) writes a pattern to raster-bus index 0x452
  and reads it back from this register.
- `HH_ODMA2_LEN`, host offset 0x2b0, 32 bits wide.
  **Established**: the secondary channel's length counter.
  `setup_dma` in `kpm` (6.5.30m, address 0x1001f76c) writes the whole transfer length
  to it, and the same value to the total counter.
- `HH_ODMA_TOTAL`, host offset 0x278, 32 bits wide.
  **Established**: bytes left in a primary-channel transfer.
  `TEST_odma` in `irsaudit` (6.5.30m) polls it until it reads zero,
  which is the completion test.
- `HH_ODMA2_TOTAL`, host offset 0x2b8, 32 bits wide.
  **Established**: bytes left in a secondary-channel transfer.
  `wait_for_dma_completion` in `kpm` (6.5.30m, address 0x1001f7c0)
  re-reads it until it is zero, sleeping between reads.
- `HH_ODMA_OVER`, host offset 0x280, 12 bits wide.
  **Inferred**: the primary channel's overflow field.
  `arm_start_selectfeed` (`arm1.u`, 6.5.30m) clears it through raster-bus index 0x454,
  and the completion record's overflow bit 0x800 is the top bit of this 12-bit field.
- `HH_ODMA2_OVER`, host offset 0x2c0, 12 bits wide.
  **Established**: the secondary channel's overflow field.
  `setup_dma` in `kpm` (6.5.30m, address 0x1001f76c) clears it
  before it programs the channel.
- `HH_ODMA_LLEN`, host offset 0x288, 32 bits wide.
  **Inferred**: the primary channel's line length, reloaded at each line.
  `arm_start_selectfeed` (`arm1.u`, 6.5.30m) writes the same line-length word
  to raster-bus indexes 0x452 and 0x455.
- `HH_ODMA_STRIDE`, host offset 0x290, 32 bits wide.
  **Established**: the primary channel's distance between line starts.
  `TEST_ge_hip` in `irsaudit` (6.5.30m) writes a pattern to raster-bus index 0x456
  and reads it back from this register.
- `HH_ODMA_CHANNEL`, host offset 0x250, 1 bit wide.
  **Inferred**: selects which channel the next raster-bus output-DMA write targets.
  `TEST_odma` in `irsaudit` (6.5.30m) writes raster-bus index 0x440 as 0
  for the primary channel and 1 for the secondary channel.
- `HH_PACK_MODE`, host offset 0x258, 7 bits wide.
  **Inferred**: the pixel packing mode of read-back data.
  `TEST_odma` in `irsaudit` (6.5.30m) writes raster-bus index 0x441 with 0x43
  before it draws the pixels it reads back.

The order a host program uses, as `kpm` does it for the secondary channel: clear `HH_ODMA2_OVER`; write `HH_ODMA2_PNUM`, `HH_ODMA2_POFF`, `HH_ODMA2_LEN` and `HH_ODMA2_TOTAL`; write 1 to `HH_TBUS_STATUS` (0x3a8, at the end of `setup_dma`; **inferred** to clear the sticky `TBUS_DRAW` bit, as the kernel's writes are read in [kernel.md](../../software/kernel/kernel.md#hh_tbus_status)); start the pipe-side transfer through the raster-bus path ([above](#output-dma-from-the-pipe-side)); poll `HH_ODMA2_TOTAL` for 0; write `HH_ODMA_FLUSH`. The buffer comes from the diagnostic-map ioctl 10100 with a 2 MB request and kind 8 (through the map RAM), so the page and offset are pipe-space values, not host physical addresses ([kernel.md](../../software/kernel/kernel.md#diagnostic-map-kona_diag_map)). **Unknown: no shipped software or published source depends on it:** the units of `LEN`, `TOTAL` and `STRIDE` beyond "bytes" (`kpm` uses byte counts, the firmware passes the pixel-read line length unchanged), the width of the counters inside the chip, and whether `OVER` is a count or a flag set; routes tried: `kpm`, `irsaudit`, the firmware's select-feedback and read-back code, the kernel's overflow handler (which only prints) and kpm's register table (masks only). What would settle it: reading `HH_ODMA2_TOTAL` and `HH_ODMA2_OVER` on a real pipe after transfers of known size, line length and stride, with one transfer larger than the counter can hold; or a description of the chip.

Individual `kpm` helper readings (6.5.30m, complete N32 routines):

- `set_transfer_address` (`kpm` 0x1001f534, 568 bytes): **Established.** Rejects a
  zero or out-of-range request, clears the transfer descriptor's active field,
  and, when the requested size is at least 0x800000, obtains a 2 MB diagnostic
  map with ioctl 0x2774 and flags 9 (map operation, kind 8). It stores the returned page, offset and
  length in the descriptor, copies its three address/length words to the
  caller's outputs, and returns the success marker `0x21524541`; allocation,
  ioctl and descriptor-state failures return `0xdeadbabe`. (`kpm`, full
  routine at 0x1001f534.)
- `setup_dma` (`kpm` 0x1001f76c, 84 bytes): **Established.** Clears host offset
  0x2c0, writes its three arguments to offsets 0x2a0, 0x2a8 and 0x2b0, copies
  the length to 0x2b8, writes 1 to `HH_TBUS_STATUS` at 0x3a8, and returns zero.
  (`kpm`, full routine at 0x1001f76c.)
- `wait_for_dma_completion` (`kpm` 0x1001f7c0, 216 bytes): **Established.**
  Polls secondary output-DMA total at host offset 0x2b8, calling the supplied
  delay callback between checks for at most the caller's count (with the first
  two checks using argument zero). It writes 1 to offset 0x298 before restoring
  registers and returns the final total value. (`kpm`, full routine at
  0x1001f7c0.)
- `cleanup_dma` (`kpm` 0x1001f898, 352 bytes): **Established.** If a transfer
  descriptor is active, writes flags 10 (release operation, kind 8) and the descriptor to ioctl 0x2774,
  marks the descriptor inactive, and frees its mapped buffer when present. It
  returns zero on success, -1 when the mapping or ioctl path fails, and zero
  immediately when no transfer is active. (`kpm`, full routine at 0x1001f898.)

### Reset

`ResetKona` in irsaudit is only the pipe-initialise ioctl and nothing checks the state afterwards. kpm's `hipReset` (`usr/gfx/KONA/bin/kpm`, 0x10017204) either resets the chip through boundary scan (`jt_isolate_chip` "hip" "RESET", then "IDCODE"), or sets the overlap-disable bit (bit 0 of 0x380 on HIP1, 0x3a0 on HIP2) and writes 5 to `HH_TFIFO_HI`; it does not write `HH_RESET`. The FIFO_LO test passes straight after a reset, so whatever the reset leaves in the low-water mark, an empty FIFO is at or below it.

### Stalling and unstalling the ARM

- `HH_ARM_STALL`, host offset 0x320, a write-only trigger.
  **Established**: halts the ARM so the host can read its memory.
  `armAccessEnable` in `kpm` (6.5.30m, address 0x10012340) writes 0 to it
  before setting the host-access bit of `HH_ARM_CTRL`, and `StallArm` in `irsaudit` writes 1.
- `HH_ARM_UNSTALL`, host offset 0x328, a write-only trigger.
  **Established**: lets a stalled ARM run again.
  `UnStallArm` in `irsaudit` (6.5.30m, address 0x10038594) writes 1 to it
  after the host has finished its memory access.
- `HH_ARM_ADDRESS`, host offset 0x3e8, 28 bits wide.
  **Established**: the ARM memory address the host wants to read or write.
  `PioReadArm32` in `irsaudit` (6.5.30m, address 0x100384ac) writes the address here
  and reads the data back from `HH_ARM_DATA` at 0x3f0.

### The host's boundary-scan controller and the ARM debug window

**Established** (`kpm` 6.5.30m, the host-side routines the `jt_*` library calls through `jt_set_procs`, in the code at 0x10010284-0x10010aa0 that the symbol table attributes to `kona_jt_set_custom_error_report`; `irsaudit`'s messages "HH_JTAG_DATA write" and "HH_JTAG_DATA read" and its `jt_*` copy of the same library). The host reaches the pipe's boundary-scan chains through five registers of the host interface: `HH_JTAG_DATA` (0x350), `HH_JTAG_TMS` (0x358), `HH_JTAG_CTRL` (0x360), `HH_JTAG_STATUS` (0x368) and `HH_JTAG_ACCESS` (0x370, bit 0 `JTAG_ACCESS_HOST`); `HH_JTAG_RESET` (0x378) has a zero mask in kpm's table, a trigger with no field (no program writes it, kpm only reads it into a dump). The ARM firmware drives the same controller through its own bit-bang port at 0x2000c0-0x2000cc ([software/ucode/arm1_firmware.md](../../software/ucode/arm1_firmware.md)), and the bit in `HH_JTAG_ACCESS` hands the controller to one side or the other (**inferred** from the name `JTAG_ACCESS_HOST` and from `kpm` setting it before every access). The sequence `kpm` follows, register by register:

- `HH_JTAG_ACCESS`, host offset 0x370, bit 0 is `JTAG_ACCESS_HOST`.
  **Established**: takes the scan controller for the host.
  `kpm` (6.5.30m) writes 1 to it before its first scan access.
- `HH_JTAG_CTRL`, host offset 0x360, 11 bits wide.
  **Established**: `kpm` (6.5.30m) writes the chain number shifted left by 5
  (its field `JTAG_CTRL_JSEL`, bits 5 to 10) to choose a board's scan chain.
  Bits 0 to 4 are **inferred** to be the shift length, since the self-test writes
  0x501 for 1 bit and 0x500 for 32 bits.
- `HH_JTAG_TMS`, host offset 0x358, 6 bits wide.
  **Established**: `kpm` (6.5.30m) writes it before the data word,
  31 before a reset shift, 18 before a data shift and 3 between tests;
  these are **inferred** to be the standard reset, shift and return-to-idle sequences.
- `HH_JTAG_DATA`, host offset 0x350, 32 bits wide.
  **Established**: writing it starts a shift in `kpm` (6.5.30m) and `irsaudit`,
  and reading it after the busy flag clears returns the bits shifted out.
- `HH_JTAG_STATUS`, host offset 0x368, bit 0.
  **Established**: `kpm` (6.5.30m) polls it up to 1000 times,
  with a delay call between polls, before it reports "JTAG stall timeout";
  that bit 0 is the busy flag is **inferred** from that poll.
- `HH_JTAG_RESET`, host offset 0x378, a trigger with no field (zero mask).
  **Inferred** from the name: resets the scan controller.
  **Established** (`kpm` 6.5.30m): no program writes it.
  `jt_hard_reset` (0x10033b10) calls slot 3 of `kona_jt_proc_vector` (0x100960c8),
  which holds 0x1001048c, a stub that returns -1 without touching the chip;
  `irsaudit`'s copy of the vector (0x101de5a8) points slot 3 at the same kind of stub, 0x1002f720.
  `hipInspectionPreJtag` (0x10012834) only reads the offset into its register dump.

The self-test (`jt_test_thyself`'s host procedure, messages "JTAG controller test 1-bit shift failed", "5-bit", "32-bit") writes 0x99799999 as the 32-bit pattern and expects 0x66866666, its bitwise complement, back. **Unknown: no shipped software or published source depends on it:** what the chain select does to a field value of 0 (no chain), the exact clocking of TMS against the data bits for lengths other than the three the self-test uses, and what `HH_JTAG_RESET` does beyond its name (the hard-reset procedure of both `kpm` and `irsaudit` is a stub that returns -1, and no store to 0x378 exists in either); routes tried: `kpm` and `irsaudit` code, strings and procedure vectors, the firmware's bit-bang routines, the kernel (which never touches these registers).

**Established** (kpm 6.5.30m: `hipInspectionPreJtag` 0x10012834 reads 0x338, 0x340 and 0x348 into its dump; `analyze_hip` 0x100173a0 interprets the first). `HH_ARM_CURR_ADDR` (0x338), `HH_CURR_DATA_FM_ARM` (0x340) and `HH_CURR_DATA_TO_ARM` (0x348) are 32-bit registers next to `HH_ARM_STALL`, `HH_ARM_UNSTALL` and `HH_ARM_STEP`. `analyze_hip` reads `HH_ARM_CURR_ADDR` as the ARM address of the bus cycle the processor is stalled on: it compares it with `HA_CMD` (0x200400, "reading address ... (HA_CMD)", the processor waiting for the next command), `HA_DATA`, `HA_DATA_LAST` and `HA_DATA_NOPIPE` (0x200200, 0x20023c, 0x200240, waiting for payload), the `HA_GED_CTRL` range 0x200600-0x2009ff and the `HA_GED_DATA` range 0x200a00-0x200bfc ("writing to ... ", waiting for the distributor), and reports anything else as an access at that address, adding "(Opcode fetch)" when bit 10 of `HH_ARM_STATUS` (`ARM_STATUS_NOPC`) is set. **Inferred:** the two data registers hold the word on the bus in each direction for that cycle. kpm prints them raw and nothing else reads them. Their behaviour while the processor runs is **unknown: no shipped software or published source depends on it** (routes tried: kpm, irsaudit, `ireeprom`, the 6.5.30m kernel, the firmware, which cannot see its own debug window). With the ARM not stalled the value is unknown; reading all three registers repeatedly on a running pipe and on one stalled with `HH_ARM_STALL`, and comparing them with the address and data the firmware is known to be using, would settle it.

- `HIP1_HH_FCI_LOOPBACK`, host offset 0x388, 16 bits wide.
  **Inferred** from the name: a loopback control of the first generation's crosstalk interface.
  **Unknown: no shipped software or published source depends on it.**
  Routes tried: the kpm table (name and mask only), `irsaudit`, the 6.5.30m kernel
  (no store to the offset), the firmware and the 6.5.5 headers.
  What would settle it: a published description of the first-generation host-interface chip's
  crosstalk interface, or a capture of host stores to the register page in which offset 0x388
  is written (the shipped kernel and diagnostic never write it, so only another host program
  could).
- `HIP2_HH_PIO_HI`, host offset 0x2c8, 5 bits wide.
  **Inferred** from the name: the high address bits of programmed I/O on the second generation.
  **Unknown: no shipped software or published source depends on it.**
  Routes tried: the kpm table (name and mask only), `irsaudit`, `kona_edtinit_hip2.o`
  and `kona_mapram_hip2.o` of the 6.5.30m kernel (no store to the offset), the firmware and the 6.5.5 headers.
  What would settle it: a published description of the second-generation host-interface chip's
  programmed-I/O address path, or a capture of host stores to the register page in which offset
  0x2c8 is written (no shipped software writes it) alongside the Xtalk addresses of the PIO that follows.

## The command stream as the ARM firmware reads it

What the pipe's own firmware (`arm1.u`, IRIX 6.5.30m; [software/ucode/arm1_firmware.md](../../software/ucode/arm1_firmware.md)) shows of the command format the host sends. Facts are labelled **established** (read from the firmware), **inferred** (with the reasoning) or **unknown**.

**Established.** A host command is a token number from 0 to 0x1ff followed by its payload words (GE.h lists the 512 token names). The host-interface hardware looks the token up in a 512-entry table the ARM builds at start-up ([software/ucode/arm1.md](../../software/ucode/arm1.md), [software/ucode/icu_map.tsv](../../software/ucode/icu_map.tsv)). An entry tells the hardware one of two things: run this ARM routine (306 tokens, the routine's address is the entry shifted left four bits), or route the command (206 tokens), with a payload word count in bits 6-10 (0 meaning 32), a command number in bits 15-23 and a type in bits 29-30 (2 single precision, 3 double precision). Bits 1-2 mark whether the token may arrive between a begin and its end.

```mermaid
flowchart LR
  tok["host token, 512 map entries"] --> map["host interface (HIP) token map"]
  map -- "306 ARM-run" --> arm["ARM firmware handler"]
  map -- "54 routed: handler index = command & 63" --> eng["engine handler table"]
  map -- "152 routed: vertex, begin/end, primitives" --> ged["distributor program"]
  arm -. "54 point at the bad-command handler" .-> bad["never reached by a working driver"]
  arm -- "handler address to port 0x8c0" --> ge["geometry engines"]
  eng --> ge
  ged --> ge
  arm -. "can switch routed matrix tokens to ARM and back" .-> map
```


**Established.** An ARM routine reads the payload itself: one word per read of a payload port, the last word of the command with a read at offset 0x3c of the register window. No length is stored for an ARM-run token; the routine knows it. A token whose routine is the firmware's bad-command handler (54 of the 306, including the `TEXIMAGE*` and `GETINTEGERV` tokens) is never sent by a working driver. The pipe answers a host query by sending words back through the output DMA, set up by RDATA_SETUP and the ARM's register writes ([software/ucode/arm1_firmware.md](../../software/ucode/arm1_firmware.md)), and events through one mailbox word per interrupt.

**Established.** The ARM firmware also sends commands to itself and to the engines using the same entry format: it writes an entry-shaped word to a descriptor port and then the payload ([software/ucode/arm1.md](../../software/ucode/arm1.md)). The host cannot see that path.

**Established** (irsaudit, [above](#the-token-map-seen-from-the-host)): a stream of single 32-bit words at FIFO offset 0 is split by the token map alone: the first word is a token number, a routed entry's count says how many payload words follow, and an ARM-run command ends when the ARM reads its last word at offset 0x3c. **Established as the software's contract** ([GE.h](../ge/GE.h)): a 64-bit store to the FIFO delivers two words, the one at the lower address (the high half of the register) first; libGLcore's vector forms and the X module's copy helpers depend on that order. How the Crosstalk write is split inside the host interface is **unknown: no shipped software or published source depends on it** beyond that order (routes tried: libGLcore, `kona.so`, the kernel, irsaudit's 32-bit-only FIFO tests, kpm and the 6.5.5 headers). The FIFO's depth is under `HH_GFIFO_LEVEL` in [HIP.h](HIP.h), and the divert path in [software/ucode/arm1_firmware.md](../../software/ucode/arm1_firmware.md#refused-tokens-beginend-divert-bad-command): it needs `ICU_CTRL_DHDIVERT`, which no shipped software sets.

## Reset and start of the ARM

**Established** ([HIP.h](HIP.h) for the register). The reset register `HH_RESET` (0x300) has a host-interface reset bit and an ARM start bit; the register `HH_ARM_CTRL` (0x308) grants the host access to the ARM's memory and `HH_ARM_STATUS` (0x310) reports stall, remap, abort and processor mode, and the register names (`HH_ARM_STALL`, `HH_ARM_UNSTALL`, `HH_ARM_STEP`, `HH_ARM_ADDRESS`, `HH_ARM_DATA`) suggest the host can load, start, stall and single-step the firmware (**inferred** from the names).

**Established** (the firmware side, `init` and `init_ge_board`). When the ARM starts it clears its RAM window, sets up its exception vectors, reads whether it runs inside a simulator from the first register of its window, scans the boards on the boundary-scan chain, builds the token map, loads the distributor program and tables, downloads the engine start-up stub, configures the raster and display boards and waits for the engines' mailbox handshake (`check_pipe_sync`) before it accepts the first host command. Until then it does not read the token fetch register, so host commands cannot be dispatched (**inferred**: the loop that reads it starts after `init` returns). The order and the register accesses are in [software/ucode/arm1_firmware.md](../../software/ucode/arm1_firmware.md).

**Established** (`init_graphics` and `get_eeprom_state` in `kona_tport.o`, 6.5.30m, [kernel-functions.md](../../software/kernel/kernel-functions.md)): `HH_RESET` bit 0 holds the host interface in reset (the kernel's pulse writes 1 then 0). To start a pipe that does not answer, the kernel writes `HH_INTR_INFO` = 0, `HH_RESET` = 3, a read-back and `HH_RESET` = 2; that bit 1 lets the ARM run, booting from the board's EEPROM, is **inferred** from that sequence and the register's `ARM_START` name, and **established** as the PROM authors' intent by the IRIX 6.5.7 PROM's text driver source, which performs the same four writes with a comment that the ARM comes up and boots from EEPROM location 0 (it ends with a 10-tick, about 15 ms, wait). The same source shows the order of the PROM's probe: it first sends the alive check of [textport.md](../../platforms/ir/textport.md#what-the-irix-657-proms-pipe-text-driver-source-says) and resets only when the pipe does not answer, so a pipe that is already running is not reset and its screen does not flash; with no answer it reads the EEPROM state word (reset pulse, host access on, remap off, then the header at the boot-header offset) and does not register the pipe unless the state is the good value (message "Found Bad KONA eeprom"). The kernel's pulses are in [xg page](../xg/README.md). What the reset does to the token map, the FIFOs and the counters is **unknown: no shipped software or published source depends on it**, with the routes in [HIP.h](HIP.h) at `HH_RESET`.

## Firmware load into the pipe's memories

**Established** (`usr/gfx/gfxinit`, `kona_loaducode` at 0x1000ca5c, which loads the four files in the order given in [setup-tools.md](../../software/userland/setup-tools.md)). The kernel does not load firmware: `KONAdownload` returns 0 and does nothing (`kona_stubs.o` at 0x37c). The loader writes the images through the indirect port: `HH_ARM_ADDRESS` (0x3e8) selects an address and `HH_ARM_DATA_INCR` (0x3f8) stores a word and advances by 4. Nothing reads the words back unless `KONA_VERIFYUCODE` is set, which is off by default. The loader reads no port and waits for nothing. The section directory's header words, the file containers and the rest of the sequence are in [the non-IRIX driver page](../../platforms/ir/non-irix-driver.md#1-loading-the-arm-firmware); the file inventory with hashes, the field-by-field container layouts, the store-by-store sequence and the verify pass are in [microcode-load.md](../../platforms/ir/microcode-load.md). When a section fails to load, it returns with host access on and the ARM stalled.

The load is ten sections. Each load address is the one the loader writes to `HH_ARM_ADDRESS` before the stores: the AIF header's image base and data base for sections 1 and 2, the data base plus its size for the zero-initialised area, and fixed constants for the rest. Section 1 ends at ARM 0x4040248 but section 2 starts at the header's data base, 0x4040260. The 0x18 bytes between them are never written by the loader and no file holds them; they are link padding (**inferred**, no code reads that range). From section 2 on, each section ends where the next begins. The `arm1.u` sizes match its AIF header (read-only 0x40248, read-write 0x27c7c, zero-initialised 0x2d4fc; see [data-files.md](../../software/diags/data-files.md)).

| # | Source | Bytes in the file | Load address | Grade |
| --- | --- | --- | --- | --- |
| 1 | `arm1.u`, read-only image | 0x80-0x402c7 | ARM 0x4000000 | established (exact byte match) |
| 2 | `arm1.u`, read-write data | 0x402c8-0x67f43 | ARM 0x4040260 | established (exact byte match) |
| 3 | `arm1.u`, zero-initialised area | 0x2d4fc zero bytes | ARM 0x4067edc | established (size from header) |
| 4 | `arm1.u`, first 0x2c bytes of the read-only segment again | 0x80-0xab (the first 0x2c bytes after the AIF header; header word 3 gives the length) | ARM 0x0 | established ([microcode-load.md](../../platforms/ir/microcode-load.md#3-the-host-sequence-store-by-store)) |
| 5 | `geif.u`, whole file | 2048 bytes | ARM 0x40954b8 | established |
| 6 | `ged1b.u`, first chunk | 0x76-0xf01 | ARM 0x4095cb8 | established |
| 7 | `ged1b.u`, second chunk | 0xf0a-0x1749 | ARM 0x4096b44 | established |
| 8 | `ge11.u`, first chunk | 0x79-0x22b48 | ARM 0x4097384 | established |
| 9 | `ge11.u`, second chunk | 0x22b51-0xb732c | ARM 0x40b9e54 | established |
| 10 | section directory, 56 words | after section 3 | ARM 0x40953d8 | established (address); inferred (field names) |

Section 4 is the ARM's reset code. Its eleven words zero 128 words over ARM 0xa00000-0xa00fe0 and branch to the image's linked base plus its entry offset (`arm1.u` header words 10 and 3). The ARM first runs after the write to `HH_ARM_UNSTALL` (0x328), which the loader makes last; that order is **inferred**.

Before the first data word the loader sets bit 0 of `HH_ARM_CTRL` (0x308, host access) and bit 0 of the ARM-side control register at 0x200050 (the `HA_ICU_CTRL` row of the ARM-side register table earlier in this file, `ARMACC`). After the last data word it clears the ARM-side bit, writes 5 to `HH_TFIFO_HI` (0x3b0) and 0 to `HH_ARM_CTRL`, writes 1 to `HH_ARM_UNSTALL` (0x328) and then calls `KONAstart` ([the store-by-store order](../../platforms/ir/microcode-load.md#3-the-host-sequence-store-by-store)). The loader does not read 0x3b0 back (kpm's dump does). The 0x3b0 write is **inferred** to set the transaction FIFO's high-water mark from the register's name in the pipe-manager table.

## Identity words in the pipe's EEPROM area

**Established** (`get_eeprom_state` in `kona_tport.o`, and the PROM's install check). The state word is read through the indirect port: write 1 to `HH_ARM_CTRL` (0x308), write 0x2000bc to `HH_ARM_ADDRESS` (0x3e8), write 0 to `HH_ARM_DATA` (0x3f0), then for each word address write the address and read `HH_ARM_DATA`. The word addresses run from 0x87ff00 to 0x87ff2c in steps of 4. The function returns the eighth word, at 0x87ff1c. **Established** (the whole routine, `software/kernel/disasm/kona_tport/kona_tport.text.s`, label `get_eeprom_state`, read in full): the loop writes the address, reads one word and stores it into a 48-byte stack buffer, twice per pass, and leaves when the next address would pass 0x87ff2f. That is twelve write and read pairs over 0x87ff00-0x87ff2c, and the returned word is the one at buffer offset 28, the address 0x87ff1c.

The eighth word is the EEPROM header's state field. **Inferred** from the `ireeprom` image header, where the header sits at flash offset 0x7ff00 and word 7 is the state (1 erased, 2 good, 3 failed comparison). `ireeprom`'s writer builds that header (word 0 is the image's link base plus 0xf8000000, 0x10002d58-0x10002d64) and the state meaning is [read from its write and read-back paths](../../software/userland/setup-tools.md#what-ireeprom-requires-of-the-board); the stores of each state value are not decoded on either page, so the numbering of 1 and 3 stays **inferred**: reading `ireeprom`'s writer from its header build at 0x10002d58 to its failed-read-back path would settle it. Only the value 2 matters to any reader, and the PROM and kernel checks establish that. The PROM install routine accepts the pipe only when that word is exactly 2. Any other value makes it print a bad-EEPROM warning and gives the pipe no graphics console. A widget that is present and typed correctly loses its console only when this check and the synchronisation probe both fail.

## Register map and access paths

The register list is [registers.md](registers.md): the second generation's registers that shipped software reads or writes, the ARM-side registers the host reaches, and the two XG words the attach code reads. [HIP.h](HIP.h) holds every field of both generations side by side, including the registers no shipped program touches (`HH_SWITCH`, `HH_NOP`, `HH_PIO_HI`, `HH_ARM_STEP`, `HH_JTAG_RESET`, `HH_IDMA_HI`, `HH_GFIFO_WAIT` and the first generation's own). This section says where the registers sit and how software reaches them.

**What a process maps.** **Established** (6.5.5 `sys/kona.h`; `KONAmapgfx` in 6.5.30m, [kernel.md](../../software/kernel/kernel.md#what-a-process-maps)). Four windows in a fixed order, at offsets that do not depend on the CPU board:

| User offset | Size | Role |
|---|---|---|
| 0x0000 | 16 KB | graphics command FIFO |
| 0x4000 | 16 KB | host-interface registers (read-only except for diagnostics) |
| 0x8000 | 16 KB | return-data buffer |
| 0xc000 | 16 KB on the first host-interface generation, 2 MB on the second | chip registers, diagnostics only |

The return-data buffer starts with a valid word and a count word, then data, and ends with an overflow word and a pad word (6.5.5 header, **established**; HIP.h).

The header ties the sizes of the second and fourth windows to the chip generation; their offsets do not move. In 6.5.30m (**established**, `KONAmapgfx`) window 0x0 reaches widget +0xc10000, 0x4000 reaches +0x810000 (+0x800000 for a privileged caller), 0xc000 reaches +0 for 2 MB and only for a privileged caller, and 0x8000 reaches the current node's return-data buffer.

**Where the kernel reaches the same registers.** **Established** that each window is used as shown; the flow-controlled role of +0xc00000 is **inferred** (HIP.h, [XG.h](../xg/XG.h)):

| Widget offset | What |
|---|---|
| +0x800000 | the host-interface registers; register `r` is at +0x800000 + `r`. Every kernel access except the kick uses this view |
| +0xc00000 | the same registers through the flow-controlled path, so a store is ordered with the command words around it. The kernel uses it only for the kick at +0xc00108 |
| +0xc10000 | the graphics command port: one plain 32-bit store per word, at offset 0 |
| +0x810000 | the unprivileged register page (bit 16 of the address set) |

**Access rules.** **Established** for what the software does: the kernel, the PROMs and both diagnostics reach the registers with 32-bit loads and stores only (`gfx_pio_read_32`, `gfx_pio_write_32`, and a `sync` after a store); none of them makes a 64-bit access to a register. kpm's table (established about the chip) puts registers 8 bytes apart over 0x000-0x3f8 and decodes the access address as bits 0-2 zero, bits 3-9 the register number and bit 16 the user flag; the first generation adds bit 15 (not-first), bit 17 (CPU valid) and bits 18-24 (CPU number). The command port takes plain 4-byte stores at offset 0 from the kernel, the PROMs and `konal.so`; `kona.so` stores a token's first payload word at 32 x token and the rest at offset 0, except that its doubleword helper sends an odd single word to +0xc ([display channels](../dg/display-channels.md), `KonSeqData4_ip19`). What the chip does with the low address bits of a command-port store and with 8-byte stores there is **unknown: no shipped software or published source depends on it**; it would be settled by a description of the host-interface chip's page decode. Whether the first-payload store lands at 32 x token or at 0xc + 32 x token (the address the iris model decodes) depends on the value `kona.so` keeps in its FIFO pointer, the word at +8 of its screen private record; reading where that pointer is set from the mapped base would settle it.

**Register roles by offset.** Field positions are **established** as the pipe-manager tool's table gives them ([software/diags/kpm/hip_registers.tsv](../../software/diags/kpm/hip_registers.tsv); established about the chip); each role is **inferred** from the tool's names.

| Offset | Role |
|---|---|
| 0x000 | graphics FIFO (first generation view) |
| 0x100 | FIFO switch, 9 bits |
| 0x108 | graphics interrupt info: privileged bit 16, force bit 17; the first generation adds vector, CPU number and a write-order bit |
| 0x1f8 | no-operation |
| 0x200 | free-running time counter |
| 0x208 | FIFO level |
| 0x210, 0x218 | FIFO high and low marks |
| 0x220 | interrupt info, global enable bit 15 |
| 0x228 | interrupt acknowledge |
| 0x230, 0x238 | interrupt enable and status |
| 0x240 | ARM mailbox |
| 0x248 | sequence number |
| 0x250-0x290 | primary output DMA |
| 0x298 | output DMA flush |
| 0x2a0-0x2c0 | secondary output DMA |
| 0x2c8 | PIO high mark (second generation) |
| 0x300 | reset |
| 0x308 | ARM control |
| 0x310-0x348 | ARM status, stall, unstall, single step, current address and data |
| 0x350-0x378 | boundary-scan controller |
| 0x380-0x3a0 | link overlap, loopback and error status (names differ by generation) |
| 0x3a8 | transaction-bus status |
| 0x3b0 | transaction FIFO high mark |
| 0x3b8 | input-DMA high mark (second generation) |
| 0x3c0-0x3d8 | video-controller address, ready, data: an indirect port to the display board, the pair `kona_attach` reads the board class through ([XG attach](../xg/README.md#attach-kona_attach), [far side of the port](../dg/README.md#the-far-side-of-the-video-controller-port)); what answers it is unknown, and a trace of the two attach reads on a live pipe would settle it |
| 0x3e0 | FIFO wait |
| 0x3e8-0x3f8 | ARM address and data ports |

The ARM-side registers the host reaches through 0x3e8 and 0x3f0 are in [ARM-side register names](#arm-side-register-names).

## Reset values

[registers.md](registers.md) lists every reset value as unknown, and that is the honest state: only `irsaudit`'s FIFO-level check (first row below) reads a host-interface register after a reset, and the kernel rewrites what it relies on. What software shows, by register:

| Register | After reset | Rating |
|---|---|---|
| `HH_GFIFO_LEVEL` 0x208 | 0, an empty FIFO: `irsaudit` fails unless the level reads 0 after its reset ("Unable to clear the GFX FIFO"), what the software expects and not a measured reset | inferred |
| `HH_GFIFO_LO` 0x218 | unknown; any mark below the kernel's 0x300 works and 0 fits ([flow control](#flow-control-the-fifo-interrupts)) | unknown |
| `HH_GFIFO_HI` 0x210 | unknown; the kernel writes 0x700 after every reset, `irsaudit` restores 256 | unknown |
| `HH_INTR_ENABLE` 0x230 | unknown; the kernel writes 0x100 after every pulse and never reads it ([reading it](#reading-hh_intr_enable-and-the-xg-error-register)) | unknown |
| `HH_INTR_STATUS` 0x238 | unknown; the adaptor reset and `irsaudit` write 0xfff to it after a reset | unknown |
| `HH_INTR_INFO` 0x220 | unknown; the kernel writes 0x8000 (global enable) after every pulse, and 0 before the EEPROM start | unknown |
| `HH_RESET` 0x300 | 0 after a kernel pulse, which writes 1 then 0 | established (kernel) |
| `HH_TBUS_STATUS` 0x3a8 | unknown ([what the retrace interrupt writes](#what-the-retrace-interrupt-writes-0x800228-and-0x8003a8)) | unknown |
| `HH_SEQID` 0x248 | 0 after the firmware starts, presumed | inferred ([dg](../dg/README.md)) |
| XG error register +0x6c | 0 on a healthy pipe, since any set bit prints at every attach | inferred |
| token map | unknown; the firmware builds all 512 entries at start-up | unknown |
| map RAM | unknown; the driver writes `0x10000000 \| index` to every entry before use | unknown |
| every other register | unknown; nothing reads them after reset | unknown |

What a reset does to the FIFO contents, the DMA counters and the token map is **unknown: no shipped software or published source depends on it**; it would be settled by a description of the host-interface chip, or by a shipped program that reads that state across a pulse (none is known). The registers the kernel rewrites after a pulse are listed in [reset and interrupt semantics](../../platforms/ir/reset-and-interrupts.md#2-what-the-reset-operations-are) and in [the XG page](../xg/README.md#pipe-reset-konainitialize-and-the-credit-wait-path).

## Bring-up sequence

The order IRIX 6.5.30m follows (established; each step's evidence is at its link). The widget half is in [the XG page](../xg/README.md).

1. **Attach** (`kona_attach`): require subsystem 0 at widget +0x64, map the window, allocate the three interrupt handles, run `kona_reset_adaptor` unless a driver debug flag skips it. Its host-interface writes are `HH_INTR_STATUS` = 0xfff and both error words (`HH_GV_ERR_STAT1`, `_STAT2`, 0x390 and 0x398) = 0 ([attach](../xg/README.md#attach-kona_attach)).
2. **`KONAinitialize`** (ioctl 106): the adaptor reset again, then the `HH_RESET` pulse (1, read, 0, read), `HH_INTR_ENABLE` = 0x100, `HH_INTR_INFO` = 0x8000, the map-RAM pattern test (death reason 21 on a mismatch), the flow-control reset and `HH_GFIFO_HI` = 0x700 ([pipe reset](../xg/README.md#pipe-reset-konainitialize-and-the-credit-wait-path)).
3. **Firmware load** by `gfxinit`: host access to the ARM on, ten sections stored through `HH_ARM_ADDRESS` and `HH_ARM_DATA_INCR`, the directory last, host access off, `HH_TFIFO_HI` = 5, then `HH_ARM_UNSTALL` ([firmware load](#firmware-load-into-the-pipes-memories); the loader's store order is in [microcode-load.md](../../platforms/ir/microcode-load.md#3-the-host-sequence-store-by-store)).
4. **`KONAstart`**: read `HH_INTR_STATUS` (a parity bit kills the pipe), write the running mask 0xf7c to `HH_INTR_ENABLE`, send `PIPE_SETUP` ([host-interface interrupts](#host-interface-interrupts-kona_intr_handler)).
5. **The ARM's start-up traffic**: its banner arrives as mailbox words that the host must acknowledge, and the ARM reads no token until its engine handshake is done ([readiness](#the-arms-text-channel-and-start-up-readiness)).
6. **First reply**: the configuration page going valid is the only completion signal; the X server's initial packets follow ([non-irix-driver.md](../../platforms/ir/non-irix-driver.md#6-from-a-freshly-started-arm-to-the-first-fill)).

A pipe that is already running a flash program (the text console before any firmware load) takes a shorter path: the alive probe `1, 9, 0`, and only when it gets no reply `HH_INTR_INFO` = 0, `HH_RESET` = 3, a read, `HH_RESET` = 2, a wait, a second probe ([reset and start of the ARM](#reset-and-start-of-the-arm)). Recovery after a hang is the whole sequence again ([recovery after a hang](../../platforms/ir/reset-and-interrupts.md#6-recovery-after-a-hang)).

## Byte order

- **Registers and command words.** **Established.** Every register access is a 32-bit number and every FIFO word is a 32-bit numeric value (tokens, integers, IEEE floats; a double is two words, high word first). IRIX never sends bytes to the FIFO. Every host IRIX runs on is big-endian.
- **64-bit stores to the FIFO.** **Established as the software's contract** ([GE.h](../ge/GE.h)): two words, the one at the lower address first. How the chip splits the Crosstalk write is **unknown: no shipped software or published source depends on it**; a description of the host-interface chip would settle it.
- **Which bus half a 32-bit access uses, `SYS_END`, and the byte order of words the pipe writes into host memory** (event record, return data, read-back): in [the XG page](../xg/README.md#byte-order-lanes-and-sys_end). The kernel reads the mailbox as a plain 32-bit register.
- **Firmware images and the files the loader reads** are big-endian words ([microcode-load.md](../../platforms/ir/microcode-load.md)).
- **Pixel data.** The pipe takes whole words: the host sends an X ZPixmap with rows padded to 32-bit words ([non-irix-driver.md](../../platforms/ir/non-irix-driver.md#3-x-pixel-grammar)), and the first 8-bit pixel is **inferred** to sit in the high byte of its word ([the XG page](../xg/README.md#byte-order-lanes-and-sys_end)). The byte order inside packed read-back words, and what a little-endian client must do, are **unknown** ([pixel packing](#pixel-packing-of-read-back-data)).

## Pixel packing of read-back data

The host interface carries pixels as words and does no arithmetic on them. The one pixel-related setting that lives in it is `HH_PACK_MODE` (0x258, 7 bits), written through raster-bus register 0x441. **Established** (`arm1.u`, [command-table.md section 8.2](../../formats/token/command-table.md#82-the-89-word-register-shadow) and [7.15](../../formats/token/command-table.md#715-gl-pixel-operations-state-transfers-and-accumulation)): the word has four fields, bits 1:0, bit 2, bits 5:3 and bit 6, built by the packer set-up and the pixel-transfer end routines; bit 6 is always set. **Inferred:** bit 2 is a byte-swap flag and bits 5:3 a size code looked up from the read path's type field. `irsaudit` writes 0x43 before it draws pixels it reads back. **Unknown: no shipped software or published source depends on it:** the layout of the words the chip produces from each pack mode, and the map from host type to size code. It would be settled by reading the consumers of the 26-word type table in `libGLcore`'s read path against the host type enumerants, then comparing a read-back word with the pack mode the packer wrote.

## Error behaviour

| Condition | What happens | Where |
|---|---|---|
| XG error interrupt | always fatal: message per set bit of +0x6c, pipe dead (reason 12), not cleared | [XG errors](#xg-errors-kona_xg_intr_handler) |
| FIFO overflow, parity, PIO overflow, input-DMA overflow cause bits | message and pipe dead (reasons 10, 22, 13, 14) | [host-interface interrupts](#host-interface-interrupts-kona_intr_handler) |
| high-water cause bit, output-DMA overflow cause bit | message only | same |
| a transfer that never completes, a wait that never ends | software timers kill the pipe with a reason (2, 4, 5, 6 and 15 to 18) | [where a failed host DMA is reported](#where-a-failed-host-dma-is-reported), [death reasons](../../platforms/ir/startup-failures.md#5-the-death-reason-numbers) |
| FIFO overflow with flow control off | the pipe drops the overflowing data without an interrupt; this is the diagnostic ioctl's off state (ioctl 10101 value 0 clears the three FIFO cause enables), a 6.5.5 header statement | established (header) |
| a dead pipe | stays dead until the whole bring-up runs again; ioctl 10101 with value 1 on a dead pipe returns EACCES | [recovery](../../platforms/ir/reset-and-interrupts.md#6-recovery-after-a-hang) |
| a bounded wait that runs out | the text loop gives up and sends anyway ([FIFO level readers](#how-each-reader-tests-hh_gfifo_level-0x800208)); a mailbox read returns -1 and keeps the words already read | established |
| a request the kernel rejects | `EINVAL` for a zero span, a misaligned pool, a bad ioctl slot; `E2BIG` for a span of more than 2^32 pages and for a physical map over 4096 bytes; `EBUSY` for a second select feed or a second diagnostic map; `EFAULT` for a failed user copy or a negative flow-control value; `ENODEV` with no flow object | established ([DMA](#dma), [kernel.md](../../software/kernel/kernel.md#private-ioctls)) |

Select-feed finish returns 0 even after its timeout; the word count -1 is the only sign (**established**, `kona_dma.o`). A DMA-pool call with a misaligned address or length reports 22 but still releases the old pool and continues with an empty one. A user word that names a privileged ARM-run token is refused by the firmware ("Command privilege violation.", then the bad-command handler); the handlers that test the privilege bit are listed in [arm1_firmware.md](../../software/ucode/arm1_firmware.md#control-and-status-registers). What the hardware does with a privileged routed token sent without the privileged bit is **unknown: no shipped software or published source depends on it**; it would be settled by a description of the chip's input-control logic, which a first pass over `arm1.u` did not locate.

## Timing and ordering

- **Command words and the kick.** The kernel brackets a packet with the kick at +0xc00108 (0x30000 or 0x10000 before the token, 0x10000 before the payload words, 0 when the packet is done), sent through the flow-controlled window so it is ordered with the command-port stores (**inferred** ordering; values **established**, HIP.h). Before a packet it waits on the FIFO level as in [the reader table](#how-each-reader-tests-hh_gfifo_level-0x800208).
- **Interrupt acknowledgement order.** The handler writes the served cause bits back to `HH_INTR_STATUS`, then 0xbadc0ffe to `HH_INTR_ACK`; the GE handler writes 0x20 to `HH_INTR_STATUS`. While the mask shadow is 0x100 the handler returns without reading anything, so no DMA, swap or ARM event is taken before `KONAstart` (**established**).
- **Mailbox pacing.** The ARM posts one word and sets its doorbell; the host reads `HH_ARM_MBOX`, and writing 0x10 to `HH_INTR_STATUS` clears the cause bit and the doorbell so the next word can go ([ARM events](#arm-events-kona_arm_intr)). Reader bounds (**established**): the kernel's reply reader polls with 100 us between tries, 50,000 by default; its text loop waits up to 5000 x 20 us for each next character; the PROM 2 ticks between tries, 5000 by default and 100 for the install probe, after a 10-tick wait for the alive reply and 200 for the configuration report. A tick is about 1.5 ms in the PROM driver source, so these are about 15 ms before the first alive poll, about 0.3 s for 100 polls and about 15 s for 5000 (computed from the source's own delay macro).
- **What a pipe must do to complete an input DMA** (**established** for what the kernel needs): read every byte of the transfer from host memory through the map RAM, put 0x100 in the mailbox, set cause bit 0x10, then send the general vector. The kernel then unmaps and unpins. The order of the second and third step is the kernel-side reading: the handler reads the cause first and the mailbox second, so the word has to be in place before the bit is visible (**inferred**), and that 0x100 is the packet's last word echoed is also **inferred**. Whether the chip withholds the vector while enable bit 0x10 is clear is **inferred** from the driver keeping the register and its shadow in step. The completion of a select feedback is the engine event 0x100 through the event page and the GE vector, not the mailbox ([pipe to host](#pipe-to-host-select-feedback-kona_dmaread)).
- **Watchdog and timeouts.** A 500 ms tick runs while any timeout record exists; timeouts count ticks, 120 (60 s) or 180 (90 s) ([what the retrace interrupt writes](#what-the-retrace-interrupt-writes-0x800228-and-0x8003a8)).
- **Start order.** The ARM runs after the last store, `HH_ARM_UNSTALL`, and reads no token until its banner is drained and its engine handshake is done, which can take about 2^28 counts if the engines never answer ([readiness](#the-arms-text-channel-and-start-up-readiness)). Commands sent earlier wait in the FIFO.
- **Pipe death order** (**established**, `kona_crash.o`): return if already dead; store the reason and save `HH_INTR_INFO` and `HH_TBUS_STATUS`; write `HH_INTR_INFO` back with bit 15 clear; write 8 to `HH_TBUS_STATUS` and 0xbadc0ffe to `HH_ODMA_FLUSH`; log the FIFO level; wake every sleeper.
- **Output-DMA programming order** for a host program is in [output-DMA registers as the host programs them](#output-dma-registers-as-the-host-programs-them).

How fast the chip drains the FIFO or moves a DMA is **unknown: no shipped software or published source depends on it**; a description of the host-interface chip would settle it.

## Revision differences

The chip has two generations. HIP1 sits behind the F-chip of an Everest I/O board (Onyx IP19, IP21, IP25); HIP2 sits behind the XG widget (Onyx2 IP27, IP35-class hosts) ([architecture.md](../../platforms/ir/architecture.md#host-generations-and-how-a-pipe-identifies-itself-on-the-host-bus)). `irsaudit` keys its tests on a board-set value (0 for an IP19 or IP25 host, 1 for every other host, called HILO there), which is **inferred** to be the host-interface generation ([irsaudit-releases.md](../../software/diags/irsaudit-releases.md#the-board-set-value)). Its host probe has a flag for IP19, IP25, IP27 and IP35 only, none for IP21, so by that rule an IP21 host would get 1, the HIP2 value. The placement of IP21 behind HIP1 therefore rests on the Everest I/O board path and the driver board names, not on irsaudit; whether irsaudit runs on IP21 at all is **unknown: no shipped software or published source depends on it**, and a run of irsaudit on an IP21 host, or an IP21 pipe's `gfxinfo` text, would settle it. Differences as kpm's table (HIP.h) gives them, established about the chip unless marked:

| Item | HIP1 | HIP2 |
|---|---|---|
| fourth user window | 16 KB | 2 MB (6.5.5 header) |
| `HH_GFIFO_LEVEL` field | bits 11-1 (mask 0xffe), so 2048 words (**inferred**) | bits 10-1 (mask 0x7fe); depth unknown |
| `HH_INTR_ENABLE`, `_STATUS` | 10 bits (0x3ff) | 12 bits (0xfff): adds PIO overflow (10) and input-DMA overflow (11) |
| page offset (`HH_ODMA_POFF`, `_ODMA2_POFF`, input-DMA page offset) | 12 bits | 17 bits, which holds the 0x9000 attribute bits the kernel adds to every low address word |
| `HH_GINTR_INFO` 0x108 | vector, CPU number, privileged, force, write-order bit | privileged and force only |
| access address decode | adds not-first bit 15, CPU-valid bit 17, CPU number | user bit 16 only |
| link overlap-disable | bit 0 of 0x380 | bit 0 of 0x3a0 |
| other registers | 0x388 loopback, 0x390-0x398 link error status, 0x3a0 PIO status | 0x2c8 PIO high mark, 0x3b8 input-DMA high mark, 0x390-0x398 error status with different fields |
| FIFO tests in `irsaudit` | overflow test sends 2051 words; high-water test sends 40 words | overflow test skipped; high-water test needs two words ("Setting #requests to 1") |
| ARM-side cache data RAM address | 0xc00000 on chip revision A | 0x8000000 on chip revision B; the tool picks by a revision read of 0x30 (the pipe's value is unknown, [above](#arm-side-register-names)). That revisions A and B are the two generations is **inferred** only |

Release differences in the driver: the 6.5.5 header lists death reasons to 24, and 6.5.30m adds 25 (credit count above the total); the IP35 objects differ from IP27's only in the node shift, a 256-byte connection record with a 512-CPU mask, a hub graphics word with no valid bit and one credit parameter set (**established**, kernel re-read). What a chip revision within one generation changes beyond the ARM cache-tag address is **unknown: no shipped software or published source depends on it**; a description of the chip would settle it.

## Software expectations

| Software | What it expects of the host interface | Where |
|---|---|---|
| IRIX kernel `kona.a` (IP27, IP35) | 32-bit accesses only; sets the three vectors and a mask of 0xf7c; never reads `HH_INTR_ENABLE`, never writes `HH_GFIFO_LO`; waits for the FIFO level; acknowledges by write-back then 0xbadc0ffe; takes completions through the mailbox and the event page; kills the pipe on any error cause | [interrupts](#interrupts), [flow control](#flow-control-the-fifo-interrupts) |
| `gfxinit` loader | loads ten sections through the indirect ports and never reads back unless asked; unstall last; never writes the reset or stall registers | [firmware load](#firmware-load-into-the-pipes-memories) |
| IO6 PROM | sends commands through the command port, wait for a zero FIFO level up to 5000 reads, reads replies by polling `HH_INTR_STATUS` bit 4 and `HH_ARM_MBOX`, uses no interrupts and no flow control | [textport.md](../../platforms/ir/textport.md#the-prom-as-a-second-sender) |
| `ireeprom` | gates each word on a masked level below 0x5dd and expects one reply protocol | [reader table](#how-each-reader-tests-hh_gfifo_level-0x800208) |
| `libGLcore`, X modules | store to the command page only; no `libGLcore` read of the FIFO level was found; vertex arrays are programmed I/O | [DMA](#host-to-pipe-kona_dmawrite-kona_idma) |
| `irsaudit`, `kpm` | exercise registers the kernel never touches (stall, scan chain, output DMA, the ARM-side registers) | [diagnostic](#what-the-ir-diagnostic-shows-of-the-host-interface) |

No Linux, OpenBSD or other public driver drives the pipe; the repository's public sources hold widget identity only ([AGENTS.md](../../AGENTS.md)).

## Errata and driver workarounds

No erratum list for the chip is held; whether the chip has errata is **unknown: no shipped software or published source depends on it**, and a published description of the chip would settle it. What the driver and diagnostics show:

- **Swapped event words.** `kona_ge_intr` swaps word 0 and word 1 of the event record when word 1 is 256 and word 0 is a valid context slot, and logs "fixing mangled selectfeed interrupt". **Inferred:** a workaround for the microcode storing the two words in the other order.
- **Multi-vector DMA write.** The driver maps every vector but sends each with the last vector's mapping and frees it once per vector. Unreachable: every shipped sender passes one vector ([host to pipe](#host-to-pipe-kona_dmawrite-kona_idma)).
- **"Resetting pipe" messages.** Reasons 10, 13, 14 and 22 print "Resetting pipe" but only mark the pipe dead ([host-interface interrupts](#host-interface-interrupts-kona_intr_handler)).
- **Pool call with a bad alignment** frees the old pool and continues with an empty one ([DMA pools](#dma-pools)).
- **Map RAM unmap does nothing**, and the 6.5.30m mapping routine rounds an element down to 16 KB, so it cannot map a 4 KB element ([non-irix-driver.md](../../platforms/ir/non-irix-driver.md#one-map-ram-entry-field-by-field)).
- **The hung-pipe test never fires** with the shipped `kona_full_timeouts` of 1 ([watchdog](#what-the-retrace-interrupt-writes-0x800228-and-0x8003a8)).
- **Waits that give up.** The textport senders stop waiting after 100001 tests and the PROM after 5000 reads, then send anyway, so a flood can overflow the FIFO.
- **A hardware-fault message.** `irsaudit`'s begin/end test prints "Replace GE board; repair by reworking flawed HIP ASIC" when a second begin does not set both state bits ([token map](#the-token-map-seen-from-the-host)).
- **Header against binary.** The 6.5.5 header calls the fourth word of the credit query (ioctl 10102) an interrupt delay in nanoseconds; 6.5.30m returns the constant 100000 and reads no pipe register ([kernel.md](../../software/kernel/kernel.md#private-ioctls)).

## Board wiring

No shipped software drives a general-purpose pin of the host interface. Its interrupts to the host are Crosstalk packets, not pins: the driver programs a target widget number, a 48-bit Hub address and three 8-bit vectors in the XG (host interface V3, geometry engine V2, XG error V1; [delivery](#delivery)), and the XG sends them ([where the packets go](../xg/README.md#where-the-pipes-interrupt-packets-go)). The video-controller interrupts reach the chip on its `vint[2]` pins from the display board's bridge chip ([fm](../fm/README.md#interrupts)). DMA responses go to the widget in bits 25-22 of the XG control register. The target widget number is a property of the topology, read at run time and not a driver constant; HIP1 pipes sit on IO4 pipe slots (masters 0x30 and 0x31, at most three per machine) and HIP2 pipes on a Crosstalk port. The diagnostic netlists for the host-interface chip name a boot strap `eprom_boot_en` and an engine reset output `ge11_reset`, and no pin for force, stall or ARM reset ([non-irix-driver.md](../../platforms/ir/non-irix-driver.md#1-loading-the-arm-firmware)). The netlist also names `dram_type[3]` pins; what drives them is **unknown: no shipped software or published source depends on it**; the board schematic or the straps read on a real board would settle it. Per-board strap values and pin levels are **unknown: no shipped software or published source depends on it**.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Register map and access paths](#register-map-and-access-paths) |
| reset values | [Reset values](#reset-values) |
| bring-up sequence | [Bring-up sequence](#bring-up-sequence) |
| interrupts | [Interrupts](#interrupts) |
| DMA and descriptor formats | [DMA](#dma) |
| byte order | [Byte order](#byte-order) |
| error behaviour | [Error behaviour](#error-behaviour) |
| timing and ordering | [Timing and ordering](#timing-and-ordering) |
| revision differences | [Revision differences](#revision-differences) |
| software expectations | [Software expectations](#software-expectations) |
| pixel formats and arithmetic | [Pixel packing of read-back data](#pixel-packing-of-read-back-data) |
| algorithms | [Address path](#address-path), [decoding the address pair](#decoding-the-address-pair) and [host to pipe](#host-to-pipe-kona_dmawrite-kona_idma): the map-RAM entry, the address-pair split and the vector span; the chip has no hash, CRC or filter a driver computes |
| errata and driver workarounds | [Errata and driver workarounds](#errata-and-driver-workarounds) |
| board wiring | [Board wiring](#board-wiring) |

Checklist: complete

## Used by

- [InfiniteReality (KONA) architecture overview](../../platforms/ir/architecture.md)
- [The IR diagnostic: `irsaudit` function reference](../../software/diags/irsaudit.md)
- [Diagnostic tools: `kpm` and the boundary-scan library](../../software/diags/kpm.md)
- [Kernel driver: one entry per function](../../software/kernel/kernel-functions.md)
- [Kernel driver objects, one entry per archive member](../../software/kernel/kernel-objects.md)
- [Kernel driver: DMA ioctl structures](../../software/kernel/kernel.md)
- [`libGLcore`: function reference by source file](../../software/opengl/libglcore.md)
- [OpenGL driver: context, buffer configuration and display commands](../../software/opengl/opengl.md)
- [How the ARM firmware (arm1.u) is built and what each token handler does](../../software/ucode/arm1_firmware.md)
- [Geometry-engine microcode files](../../software/ucode/ge.md)
- [What the geometry-engine routines compute](../../software/ucode/ge_compute.md)

## Cold read

Last read at 4b93c10808ba on 2026-12-24: 3 gaps fixed, 21 hardware-only, 14 model approximations listed below.

- Mailbox `0x800240` queues up to five words; any write advances it, and a clear of cause bit 4 also consumes an unread completion word at the head, not a reply word. Partial: whether the store or the clear consumes a word on a real pipe, and the queue depth.
- Reset pulse at `0x800300` zeroes interrupt enable, interrupt info, the high mark and the low window word, and keeps map RAM; a link pulse clears map RAM and the firmware. Partial: which registers a pulse resets, and whether a pulse empties the map RAM valid state.
- Reset value 0 for every register the page lists as unknown (interrupt status, enable and info, high mark, TBUS status, loader words). Partial: the power-on values of `HH_INTR_STATUS` and `HH_TBUS_STATUS`.
- Pipe status `0x8003a8`: bits 0, 1 and 3 read zero; bit 2 reads set while stores wait, and latches on command, DMA, load and drawing work until a write with bit 2 clears it. Partial: what sets DRAW, LOAD, ACTIVE and STALL on a real pipe.
- Interrupt acknowledge `0x800228` is accepted and dropped. Partial: whether the chip needs the write to end an interrupt.
- A host read with no reply raises no cause bit, no XG error bit and no vector; the page infers XG bit 8. Partial: whether the chip raises XG+0x6c bit 8 in that case.
- The XG interrupt vector is stored and never sent, so XG error interrupts never reach the host. Partial: whether the chip sends an XG error interrupt for a bad reply.
- Command FIFO: at most 32 charged stores wait unrun, and the level reads 0x7fe while a display list runs. Partial: the FIFO depth, when the pipe returns a credit, and whether the level falls word by word as the pipe consumes.
- Flow control: the high-water mark `0x800210` is stored and has no effect, and the low-water cause means the work has drained, not that the level reached `HH_GFIFO_LO`. Partial: when a real pipe raises the FIFO causes.
- Geometry-engine events: the model queues 16 reasons behind the unread one and drops the 17th, and posts a reason at once rather than after queued work. Partial: the queue depth on a real pipe, which the page does not give.
- DMA packets fail on a bad tag, lines that are not whole words dividing the total, or a span over 64 MiB; all DMA goes to the one widget the machine names. Partial: how the chip decodes a bad packet, and whether bits 25:22 of the XG control register choose the widget.
- Video-controller port `0x3c0`/`0x3d0`: the model answers only the two board-class reads through it, reads 0 for other selectors and has no `0x3c8` or `0x3d8`. Partial: what answers the port on a real pipe.
- ARM data port with increment `0x3f8` is write-and-advance only; [registers.md](registers.md) gives it read-write. Partial: what a read through `0x3f8` returns, and whether it advances.
- Eight-byte register accesses are accepted; the page says no software makes one and the chip's split of a 64-bit FIFO store is unknown. Partial: how the chip splits a 64-bit store.
