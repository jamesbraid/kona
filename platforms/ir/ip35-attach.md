# IP35 attach: what the IP35 kernel driver does differently from IP27

The IRIX 6.5.30m kernel driver for an Origin 350 / Onyx 350 / Onyx 3000 host (IP35) against the IP27 driver the other pages read. The short claim going in was that the IP35 `kona` objects match the IP27 ones except for the node shift. **That holds for 21 of the 28 members, which are identical in every section, and is wrong for seven.** Twenty-two members have identical `.text`: the 21 and `kona_edtinit`, which differs only in a board-name string in `.rodata`. Three more (`kona_flow`, `kona_intr_hip2`, `kona_timeout`) differ in nothing but a per-processor field offset. `kona_map` also clears a larger table, and two (`kona_edtinit_hip2`, `kona_tport`) differ in how they find a board, program the Hub and pick the interrupt target. This page lists every difference, gives the widget register base formula, and says what a miniport does on IP35.

Ratings are the six of the QEMU manual-page rules. **Software expectation** is what the shipped IP35 object does, read from its disassembly: it says what the driver writes and assumes, not what the Bedrock or the XG does. **Established** is kept for byte comparisons of files we hold. **Inferred** gives its reasoning; **unknown** gives routes tried. Nothing was run and no IP35 hardware was read.

## Method

Both archives are from the same 6.5.30m install: `usr/cpu/sysgen/IP35boot/kona.a` (360980 bytes, SHA-256 `c2726515b3ef6ebb4f5220644654b595b975c1bf91b4b487ce594d7717580b98`) and `usr/cpu/sysgen/IP27boot/kona.a` (363668 bytes, `0b4e51c8cb8e5fcfedbe942c334aa5260fff8e9cbe4587da4976f9958c29c3c2`). Each has the same 28 members. For each member the contents of `.text`, `.data`, `.sdata`, `.rodata`, `.srdata`, `.lit8`, `.lit4` and the bss sections were dumped and compared, and the disassembly with relocations was compared. Where text differs, the comparison was repeated with register names removed and branch and move instructions ignored, so that register allocation and scheduling changes do not show as differences; what remained was read by hand. **Established** for the comparison; software expectation for the readings.

## Which members differ

| Member | Result |
|---|---|
| `gfx_io_space`, `kona_attach`, `kona_context`, `kona_crash`, `kona_ddrn`, `kona_debug`, `kona_dma`, `kona_frs`, `kona_genlock`, `kona_geprint`, `kona_info`, `kona_intr`, `kona_ioctl`, `kona_mapram_hip2`, `kona_mem`, `kona_nclops`, `kona_sched`, `kona_setup`, `kona_share`, `kona_stubs`, `kona_video` | identical in every dumped section and in the relocated disassembly (21) |
| `kona_edtinit` | identical `.text`; the only difference is in `.rodata`, the board-name string, `KONAL` on IP27 and `KONAD` on IP35 (the IP19 and IP25 builds hold `KONA` and `KONAS` in the same place and the IP21 build `KONAT`; see [board-parts-by-generation.md](board-parts-by-generation.md#which-tool-prints-which-name)) |
| `kona_flow`, `kona_intr_hip2`, `kona_timeout` | one change: a halfword read from a fixed kernel address, `0xffffffffffffc420` on IP27 and `0xffffffffffffc428` on IP35 (6, 6 and 2 sites). It is the current processor's number in the per-processor page, which is 8 bytes later in the IP35 kernel (**inferred**: `kona_fc_attach` multiplies it by 16 to index a table of per-processor records) |
| `kona_map` | `KONAunmapgfx` clears eight 8-byte slots at record offsets 104 to 160 on IP35 where IP27 clears the two at 104 and 112; same processor-number offset change. What the slots hold is unknown; no register is touched |
| `kona_edtinit_hip2` | node shift 33, a different board-record match, and a Hub set-up call (below) |
| `kona_tport` | node shift 33, a different Hub flow-control word, no error-interrupt blocking, a different interrupt-target choice (below) |

## The widget register base

**Software expectation** (`kona_attach` at 0xf2c-0xf5c, `kona_earlyinit` at 0x125c, the same code shape in both builds).

    base = 0x9200000000000000 + (nasid << 33) + (widget << 24)        IP35
    base = 0x9200000000000000 + (nasid << 32) + (widget << 24)        IP27

where `nasid` is the node number of the widget's master node, looked up from the master node's index in a table of halfwords (`.srdata`), and `widget` is the low 8 bits of the widget's id. The constant is the uncached I/O window, `li -55; dsll32 25`. The pipe's registers are at `base` plus the offsets of [XG.h](../../devices/xg/XG.h) and [HIP.h](../../devices/hip/HIP.h) (XG registers below 0x800000, host-interface registers from 0x800000, the command FIFO at 0xc10000). Each widget owns a 16 MB window, which is the size `kona_attach` maps (`xtalk_piomap_alloc` for 0x1000000 bytes). Widget number 0 is not a pipe: the attach code gives it `0x92000000e0000000 + (nasid << N)` instead, which is the node's crossbar register window (next section).

The node number is 7 bits wide on IP35, at address bits 39:33: `kona_fc_attach` extracts it as `(address >> 33) & 0x7f` and the widget as `(address >> 24) & 0xf`, where IP27 uses `(address >> 32) & 0xff`. The widget field is 4 bits on both. The IP35 value follows [non-irix-driver.md](non-irix-driver.md#5-dma-and-the-map-ram) (the kernel's physical-address node field).

**What the first read is.** `kona_attach` reads `base + 0x64` and requires the low three bits to be zero before it goes on; otherwise it releases the semaphore and returns without attaching. That is `XG_CONFIG.SUBSYSTEM` (offset 0x64, bits 2:0), the same field the PROM classifier tests ([prom-classifier.md](../../devices/xg/prom-classifier.md#the-part-number-picks-the-board-type)): the driver attaches only a subsystem-0 pipe. (The earlier XG page called this word a status word of the node's window; it is the pipe's own configuration word.)

## What differs in the attach

**Board-record match** (`kona_attach`, `kona_edtinit_hip2.o`). The driver keeps a table of pipe records (`kona_boards`) and looks for an existing record for the widget before it claims a new one. IP27 matches on the widget number, then requires the existing record's node and the new node to have the same module id and the same crossbar (`get_module_id` and `get_node_crossbow`). IP35 matches on the widget number, then accepts the record if its node is this node, or if its node's crossbar peer (`get_xbow_peer`) is this node. **Inferred:** a Bedrock pair of nodes shares one crossbar, so the same pipe can be reached through either node of the pair and must find one record; and two pipes at the same widget number under different bricks (the Onyx 3000 capture of [the XG page](../../devices/xg/README.md#what-the-published-manuals-add) has two at widget 11) must not. A miniport that numbers pipes by widget alone would merge those two.

**An extra Hub call when the textport is active.** After the three interrupt connects and the `HH_VC_ADDRESS` (0x8003c0) write and read, both builds branch on the kernel's textport-active flag. With the textport off they run `kona_reset_adaptor`. With it on they skip the reset; IP35 then calls `hub_setup_prb(nasid, widget, 3, 2)`, which IP27 does not. That is the call `hub_widget_reset` makes inside the reset ([xg](../../devices/xg/README.md#reset-kona_reset_adaptor), step 1), so on IP35 the Hub's per-widget buffer and credit set-up is done even when the reset is not. The IP35 kernel's `hub_setup_prb` (`kernel.o` 0x22d5c, read in full; the chips repository's graphics-widget-attach page, section 5, has the masks) takes the widget's I/O-interface request-buffer entry, clears two 14-bit counters, sets bits 47:43 to 1, sets bit 42 when the second argument is not 1, and replaces the low byte with the first argument. So 3 is a credit count and 2 selects the mode whose flag is bit 42 (inferred names from the public SHub layout: fire-and-forget, versus conveyor for 1). Established for the arithmetic; what the mode does in the Bedrock is unknown. They are the same two values the reset path passes. The entry sits at `0x9200000001c00000 + (nasid << 32) + 408 + 8 * i` in the IP27 kernel (`<< 33` in the IP35 one), with `i` the widget number below 8 and widget minus 7 from 8 up. The constant is a literal in the `.lit8` pool of the object, not a relocation or a run-time value: gp-32672 in `IP27boot/kernel.o`, gp-24536 in the linked IP27 `/unix` (value read from the file at 0xc0000000014cc198), gp-32720 in `IP35boot/kernel.o`, and `0x9200000001c00000` in all three. It is the node-addressed Hub alias `0x9200000001800000` plus the I/O block offset `0x400000`; the same entry through the Hub's local alias is `0x9200000001400198 + 8 * i`. Bit 42 is named `F` in both Hub and Bedrock PROM register tables and `fire_and_forget` in the public header, so it is the fire-and-forget flag; the IP27 kernel initialises `force_fire_and_forget` to 1, so every entry it programs has the bit set, and the IP35 start-up call passes mode 1, so the bit there follows a variable whose IP35 default is not held. The credit byte resets to 1 on the Hub and 0xf on the Bedrock (PROM register tables). Established for the arithmetic, the constant and the names; what the flag and the credit count do inside the chip is unknown. The platform-side account (address, reset, callers, defaults) is in the chips repository, Hub page, `hub_setup_prb`.

**Crossbar identity word.** `kona_reset_adaptor` step 3 reads a word and takes N = 3 or 4 from it. It is the word at offset 4 of `0x92000000e0000000 + (nasid << N)`, the node's crossbar WIDGET_ID: the rule is: a nonzero part number (bits 27:12) gives N = 4; a zero part number gives N = 3 when the revision (bits 31:28) is below 3, and 4 otherwise (`kona_reset_adaptor` 0x13fc-0x1410 and 0x1610-0x1624, IP35 build; the IP27 build has the same instructions). Both builds do it; it was previously only inferred.

**Textport reset** (`kona_tport_reset_adaptor`, both builds). Link reset of the pipe's crossbar port: save the link control low word (offset 0x10c of the node's crossbar block plus 0x40 per port), write 0 to the link reset low word (0x134), poll bit 31 of the link status low word (0x114) in 2 microsecond steps, restore the control word. It then calls `hub_widget_flags_set(nasid, widget, 2)` and writes `XG_XT_CTRL` with the widget number, the credit count and the control base of [reset-and-interrupts.md](reset-and-interrupts.md#5-sys_end), then writes 0x800000 to the error register. The one difference besides the shift: the interrupt-target number. IP27: 9 or 10 chosen by bit 31 of the status of crossbar link 9 (offset 0x154 of the crossbar block). IP35: 10 when the pipe's widget number is 10, 11 otherwise. **Inferred:** these are the Hub's widget numbers on the crossbar; the IP35 rule is a different topology (a Bedrock's crossbar ports are numbered differently), not a different register.

**Textport flow-control attach** (`kona_fc_attach` and `kona_fc_detach`, both builds). Fixed values both builds write: the Hub's FIFO page register for the processor's slice = `(base + 0xc10000) | (1 << 40)`, the credit counter = 168, the bias = 36, then `XG_GFX_DET` (window + 0x7c) = 34. The registers are the per-slice set at `0x9200000001000000` plus 0x300, 0x308, 0x310 with a stride of 0x28 per slice, as in [kernel.md](../../software/kernel/kernel.md#flow-control-layer). The master Hub's graphics register at `0x9200000001c00000 + (nasid << N) + 0x140` takes a packed word:

| | IP27 | IP35 |
|---|---|---|
| widget | bits 3:0 | bits 3:0 |
| node of the processor record | 9 bits at bit 4 | 8 bits at bit 5 |
| extra bit | none | bit 4: bit 1 of the processor record's flag byte |
| processor slice | bit 16 (bit 0 of the flag byte) | bit 16 (bit 0 of the flag byte) |
| valid | bit 20 set | none |

IP27 also blocks error-interrupt number 8 on the Hub for the whole attached time (`err_int_block_mask(8)` in `kona_fc_attach`, `err_int_unblock_mask(8)` in `kona_fc_detach`); IP35 does neither. Why is unknown (no shipped software depends on the reason). The packing matches the one already recorded for `gfx_flow.o` ([non-irix-driver.md](non-irix-driver.md#4-flow-control)); the Bedrock's meaning of the fields is **unknown: no shipped software or published source depends on it** beyond these objects.

## What this means for a miniport on IP35

1. Compute the window as above with the 33-bit node shift and a 7-bit node number; do not reuse the IP27 constants.
2. Check `XG_CONFIG.SUBSYSTEM` is 0 before attaching.
3. Key the pipe record on the node and its crossbar peer as well as the widget number.
4. Everything else in the attach, reset, map RAM, interrupt vector set-up, credit wait and `HH_RESET` handling is the same code as IP27: [the XG page](../../devices/xg/README.md), [reset-and-interrupts.md](reset-and-interrupts.md).
5. The Hub's per-widget set-up (`hub_setup_prb(nasid, widget, 3, 2)`) belongs to the kernel, not the pipe; a miniport that runs under a kernel does not make it, but one that attaches with no reset on IP35 should expect the kernel to.

## Unknowns

| Question | Routes tried | What would settle it |
|---|---|---|
| What the eight slots of `KONAunmapgfx` hold on IP35 | the two disassemblies | the record layout, from a reading of the allocator |
| What mode 2 and the overflow field do in the Bedrock (the arguments' arithmetic is read, above) | `kona_attach`, `hub_widget_reset`, IP35 `hub_setup_prb` | a Hub or Bedrock description |
| Bedrock meaning of the graphics-register fields and the missing valid bit | both `kona_fc_attach` bodies | a Bedrock description |
| Why IP35 does not block error interrupt 8 | both bodies | the error-interrupt map of each Hub |
| Whether any release shipped an IP21 `kona.a`, which would hold `KONAT` | the 6.2, 6.5.0 and 6.5.22 media and the 6.5.23 and 6.5.24 install databases list none, and the 6.5.22 IP21 installation kernel has no kona code | an IP21 kernel object from a 6.2 patch or a 6.5.x overlay disc not held |
