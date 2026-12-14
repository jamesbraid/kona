# Geometry engines: behaviour an implementer needs

Reset, byte order, errors, timing, revisions, software expectations, workarounds and wiring for the geometry engines (GE, the engine chip the software calls GE11) and the distributor (GED, `ged1b.u`) that feeds them. It answers the questions the register list and [the ARM firmware page](README.md) leave open, and it links to the page that holds each detail. Names the same hardware goes by: geometry engine, GE, GE11 (the IMPACT-generation name the software keeps), geometry distributor, GED, `ge11.u`, `ge.u`, `ge.hex`, `geif.u`, `gepc`, `mgeb_`/`mges_`/`mgesi_`/`mgebi_` handlers, `HA_GE11_CTRL`, "4 GEs (of 4), occmask" in `gfxinfo`, the GE14-4 and GE16-4 boards in `hinv`.

Facts are labelled **established** (a hardware-facing source: netlist, published document or measurement, at the place named), **software expectation** (what a driver, firmware or diagnostic does or assumes, read from the routine named), **inferred** (with the reasoning) or **unknown**. Everything is IRIX 6.5.30m unless a line says otherwise. Register layouts are in [registers.md](registers.md); the engine program and its arithmetic in [software/ucode/ge_isa.md](../../software/ucode/ge_isa.md), [software/ucode/ge_ops.md](../../software/ucode/ge_ops.md) and [algorithms.md](algorithms.md).

## Reset values

**Software expectation:** no engine register has a known power-up value. The `Reset` column of [registers.md](registers.md#registers) is unknown for all fifteen diagnostic registers and the special registers: the diagnostic's table gives positions and masks, not values (its `value` column restates each field's position, [README](README.md#registers-the-arms-path-to-them)). No shipped program found reads an engine register before the start-up writes it, so none depends on the value.

**Software expectation** (start-up writes, `init_ge` in `arm1.u`, order in [Reset and start-up](README.md#reset-and-start-up)): `OFIFO_CONTROL` = 0x8e0 or 0xce0, `CM/Ofifo TAG` from the board id, `DIAG_SEL` = 0x100, `EXECUTION_CONTROL` = 1. Engine memory is set by the program's own start-up handler: **inferred** (store-data pairing, [ge_compute.md](../../software/ucode/ge_compute.md#engine-and-context-initialisation-ges)) that `mGL_CM_Initialize` writes 1.0 on the diagonal of the five matrices and the starting values of the successor words ([ge_compute.md](../../software/ucode/ge_compute.md#how-the-vertex-path-is-chained-successor-words)). At address 0 the program starts at `HereWeGo`, two no-ops and a call of `MemRegInit` ([ge_isa.md](../../software/ucode/ge_isa.md#calls-returns-and-the-end-of-a-command)).

**Distributor:** its program keeps register 48 (primitive class) at 0 and register 49 (vertex state) at the idle value 0x1d after every primitive ([ged.md](../../software/ucode/ged.md#registers)). The firmware writes the engine-occupancy mask and the table pointers itself ([ged.md](../../software/ucode/ged.md#engine-occupancy-mask)).

**ARM side, software expectation** (`init_arm`): the vector words and a 0xdeadbeef canary in the stack area are written at start-up ([arm1_firmware.md](../../software/ucode/arm1_firmware.md#what-the-arm-sees)).

**Unknown:** the hardware reset value of each engine and distributor register, and whether `HH_RESET` or a board reset clears engine memories; would be settled by the register-block reset inputs in the engine and distributor netlists in the diagnostic's netlist set ([software/diags/netmap_chips.tsv](../../software/diags/netmap_chips.tsv) names the chips; the netlists themselves are the next read), since no shipped program observes the value.

## Byte order

**Software expectation.** The host is big-endian (MIPS); the pipe's firmware image is a big-endian ARM image ([software/ucode/ge.md](../../software/ucode/ge.md#arm-program)). Nothing in the command path swaps bytes: a command is 32-bit words, delivered in the order the host stores them, and a double is two words, the high word first ([formats/token/clip-texgen-doubles.md](../../formats/token/clip-texgen-doubles.md#double-form-and-word-order)). Pixel and texel data keep the client's byte order; byte swapping is separate pixel-store state sent to the pipe ([README, pixel images](README.md#pixel-images-hp_drawpixels-hp_drawtexels-hp_bitmap), [formats/token/command-table.md](../../formats/token/command-table.md)). A little-endian host driver must swap words it loads from the shipped files ([platforms/ir/non-irix-driver.md](../../platforms/ir/non-irix-driver.md)).

**Software expectation** (microcode and tables):

- The 72-bit engine instruction is written to the engine as three 32-bit words, bits 31-0 first, then 63-32, then bits 71-64 in the low byte. `ge11.u` stores each instruction as those three words, each big-endian, and `ge.hex` as 18 hex digits ([ge.md](../../software/ucode/ge.md#one-program-three-encodings), [ge_isa.md](../../software/ucode/ge_isa.md#engine-facts-read-from-konas-own-binaries)).
- `geif.u` is 1024 big-endian 16-bit entries; the firmware copies its 512 odd entries into `gepc`, two 16-bit handler addresses to a word ([ge.md](../../software/ucode/ge.md#command-dispatch-table-geifu), [arm1.md](../../software/ucode/arm1.md#how-a-command-reaches-a-geometry-engine-handler)).
- The distributor program is 1024 32-bit words; the engine and distributor registers are 32 bits wide ([registers.md](registers.md#registers)).
- A double-precision result comes back as two words, the high word first (the diagnostic's expected words 149-150, [ge_ops.md](../../software/ucode/ge_ops.md#operation-table)).
- The context image is a stream of 32-bit words consumed in order ([Context save and restore](README.md#context-save-and-restore)); the sticky GL error word at ARM address 0x860 is two bytes read big-endian.

**Unknown:** the byte order the engine's output DMA writes to host memory for packed pixel data other than whole words, because the diagnostic and the feedback path both consume whole 32-bit words; would be settled by the host-side readers of the return area (`libGLcore` read-back unpackers) read for any byte-lane handling.

## Error behaviour

**Engine microcode errors, software expectation as table data.** `ucode_error` (0x4001c) holds twenty one-bit flags (latched, **inferred**) named for conflicts, FPU operation and operand faults, output-FIFO read, look-up-table address, data-memory access, invalid address, special-register access, mask overflow and tag errors ([registers.md](registers.md#register-ucode_error)). No program writes it; the diagnostic reads it in its register dump. **Unknown:** whether a flag stops the engine, interrupts, or is only recorded; would be settled by the engine netlist's use of these bits, and by the pipe monitor's hang report ([software/diags/kpm.md](../../software/diags/kpm.md)) read for what it does after a nonzero value.

**GL errors, software expectation** ([ge_compute.md](../../software/ucode/ge_compute.md#gl-error-recording-errs)). The engine records one GL error in external memory with the public OpenGL codes; each recorder writes only if no error is pending, so the first error stays. The ARM keeps its own sticky error at ARM address 0x860 under the same rule, and `arm_geterror` clears it ([arm1_firmware.md](../../software/ucode/arm1_firmware.md#what-the-arm-sees)). **Inferred** (readings of the handlers, [ge_compute.md](../../software/ucode/ge_compute.md#matrix-operations-per-matrix-matrixfuncs)): a matrix push on a full stack branches to the stack-overflow recorder and a pop on an empty one to stack-underflow; a zero difference in the ortho and frustum set-up branches to the invalid-value recorder ([ge_compute.md](../../software/ucode/ge_compute.md#matrix-building-and-scalar-subroutines-matrixs-umatrixs-maths-umaths)); the selection name stack does the same at 64 names ([ge_compute.md](../../software/ucode/ge_compute.md#feedback-and-selection-feedbacks-selects-selectmodss)).

**ARM firmware, software expectation** ([arm1_firmware.md](../../software/ucode/arm1_firmware.md#refused-tokens-beginend-divert-bad-command)):

- A token the hardware refuses between a begin and its end runs `arm_bgnend`: it records invalid-operation, drops the token's payload and sets the in-begin flag.
- `arm_badcmd` (54 of the 306 ARM-run tokens) prints the current and previous token, dumps 100 payload words and spins. The host drivers send none of these tokens.
- An unknown capability in enable or disable, and a light parameter outside the accepted range, record invalid-enum and drain the remaining payload.
- A context image whose first word differs from its length prints "totalLength != ctxbytes" and spins; a mis-sized region or a wrong check word prints a message naming it ([Context save and restore](README.md#context-save-and-restore)).
- A geometry board id that cannot be read prints "GE board id broken - assuming BDSET_KONA" and start-up goes on ([Reset and start-up](README.md#reset-and-start-up)).
- A display-generator command with a wrong checksum is logged and dropped ([arm1_firmware.md](../../software/ucode/arm1_firmware.md#display-generator-commands)).

**Distributor.** The two null loops (table B entries 0x003-0x005 and 0x006-0x008) swallow any command that reaches an unused entry: 148 entries are spare states, 39 are numbers no geometry token uses ([ged_null_entries.md](../../software/ucode/ged_null_entries.md)). **Unknown:** what the distributor does with a malformed command stream beyond that; no shipped software depends on it (routes in [ged.md](../../software/ucode/ged.md#what-each-type-does)).

## Timing and ordering

**Order, software expectation.** Commands run in the order the host wrote them. An ARM handler runs to completion before the next token's handler is fetched, and an event word is raised when the ARM reaches the command that carries it, after everything queued before it ([Engine events](README.md#engine-events), [what the engine does between a kick and the completion event](README.md#what-the-engine-does-between-a-kick-and-the-completion-event)). Before it sends a handler after a bulk copy, the ARM waits for the pass-through counter 0x200058 to drain; before it starts the engines it writes `DIAG_SEL` then `EXEC_GO` ([arm1_firmware.md](../../software/ucode/arm1_firmware.md#how-a-handler-reaches-the-engines)). Start-up ends with `check_pipe_sync`, the engines' mailbox handshake.

**Engine pipeline, read from the shipped programs** (details and counts at the pages named):

- (**Software expectation**, read from the KONA programs: they are scheduled this way.) A single-precision result is usable four words after the word that computes it; the forwarding window holds results four to seven words old; double-precision operations take two words ([ge_isa.md](../../software/ucode/ge_isa.md#operand-ports-and-result-forwarding)).
- (**Software expectation**, read from both shipped KONA programs.) A conditional transfer on a unit-1 or unit-2 condition sees the flags of the latest flag-setting word at least twelve words earlier; address-unit conditions arrive after about two words (**inferred** as two from the common case) ([ge_ops.md](../../software/ucode/ge_ops.md#the-twelve-word-flag-delay)).
- A direct transfer takes effect after four delay slots (**inferred**, matching latency four); a return runs eight more words first (a software expectation, read in full for `MemRegInit` and for GE11, **inferred** for the other KONA returns) ([ge_isa.md](../../software/ucode/ge_isa.md#calls-returns-and-the-end-of-a-command)).
- **Unknown:** the delay of conditional stores and moves, whether double-precision flags are later, and the latency of an address-register write (the diagnostic leaves four words; a read after one to three is untested); would be settled by tabulating each predicate against the word that set its flags, as [ge_ops.md](../../software/ucode/ge_ops.md#the-twelve-word-flag-delay) describes.

**Distributor batching, inferred** (values software expectation, [ged.md](../../software/ucode/ged.md)): every begin stub loads the batch room 12; a batch is twelve primitives for separate primitives and twelve vertices for strips, loops and fans; at a batch switch the distributor reloads 11 or 10 after resending one or two vertices.

**Clock and latency setting, software expectation for GE11** (IRIX 6.5.7 IMPACT diagnostics, [IMPACT GE11 facts](#impact-ge11-facts-carried-to-kona)): execution-control bit 4 selects microcode latency three (set) or four (clear); KONA's writers store 1, so the bit is clear, **inferred** to mean latency four, which fits the four-word forwarding and four delay slots. The IMPACT initialisation code names an 80 MHz engine clock (12.5 ns). Published figures for InfiniteReality: three SIMD cores at 90 MHz, 540 MFLOPS peak (Hot Chips 8, slide 8, first generation); a usenet post, unverified, says 90 MHz for IR and 112 MHz for IR2 ([references/documents/published-sources.md](../../references/documents/published-sources.md)). **Unknown:** the engine clock of the GE14 and GE16 boards on IR2E, IR3 and IR4; would be settled by a published IR3 or IR4 technical report in the Library giving the geometry-engine clock, or the engine netlist clock-pin annotation.

## Revision differences

**Software expectation:**

- `ge.hex`, `ge11.u` and `ge.u` hold one program of 62521 instructions; no file is specific to one engine generation, and `gfxinit` loads `arm1.u`, `geif.u`, `ged1b.u` and `ge11.u` by fixed name for every board set ([ge.md](../../software/ucode/ge.md#one-program-three-encodings), [platforms/ir/microcode-load.md](../../platforms/ir/microcode-load.md#1-the-files)).
- IRIX 6.5.0 carries an earlier build: 62532 instructions, 44 differing blocks between addresses 0xa634 and 0xab49, the same 1100 labels ([irsaudit-releases.md](../../software/diags/irsaudit-releases.md#the-microcode)). All four loaded files differ in size between 6.5.0 and 6.5.30m, so a driver takes them from one install ([microcode-load.md](../../platforms/ir/microcode-load.md#1-the-files)).
- Board generations: GE14-4 on IR2 ([platforms/ir/architecture.md](../../platforms/ir/architecture.md#7-product-differences)) and GE16-4 on IR2E, IR3 and IR4 ([captures, platforms/ir/ir2e-ir3-products.md](../../platforms/ir/ir2e-ir3-products.md#q2-ir2e-boards-ge16-rm9-chip-identification-words-texture-board)); the microcode and ARM image are shared, with no split by GE14 or GE16 ([same page, Q7](../../platforms/ir/ir2e-ir3-products.md#q7-register-or-rendering-differences-between-ir2-ir2e-and-ir3)). The only revision-dependent firmware is outside the geometry path ([ir4-against-ir3.md](../../platforms/ir/ir4-against-ir3.md#7-where-arm1u-treats-board-set-6-differently)).
- The engine count is read from the board: four per pipe on the captures, sockets for eight on the netlist ([Board wiring](#board-wiring)).

**Unknown:** the register-level differences between the GE14 and GE16 chips (the diagnostic reads `CHIP_REV`, special register 6, but no KONA routine does); would be settled by the chip-revision constants the host tests compare that word with (the IMPACT diagnostic's host code in the IRIX 6.5.7 stand tree against the reply to the `gevers_ucode` program in the IP27 kernel and whatever reads it), read for any difference between the two generations. Also **unknown:** whether the engine addresses the firmware writes differ between IRIX releases (only 6.5.30m was read for this); would be settled by the same reading of a 6.5.0 `arm1.u` ([Who knows the engines' addresses](README.md#who-knows-the-engines-addresses)).

## Software expectations

| Software | What it expects |
|---|---|
| Kernel driver | Loads nothing itself; the engine program is staged by `gfxinit`, and the kernel reads engine events from the event page ([microcode-load.md](../../platforms/ir/microcode-load.md#0-who-loads-what-and-when), [Engine events](README.md#engine-events)). |
| `gfxinit`, `kona_loaducode` | Four files, one install; the engine program is written to the engines by the host and the shipped firmware skips its own microcode loop ([Reset and start-up](README.md#reset-and-start-up), [microcode-load.md](../../platforms/ir/microcode-load.md#3-the-host-sequence-store-by-store)). |
| `libGLcore`, X modules | Send tokens and payloads only; no engine address leaves the host ([Who knows the engines' addresses](README.md#who-knows-the-engines-addresses)). Variable-length commands carry their own counts ([Variable-length command grammars](README.md#variable-length-command-grammars)). |
| IRIX PROM | Downloads no microcode ([microcode-load.md](../../platforms/ir/microcode-load.md#0-who-loads-what-and-when)). |
| `irsaudit`, `kpm` | Reach engine registers through distributor registers 0x232-0x236 (the engine register path of [Registers: the ARM's path to them](README.md#registers-the-arms-path-to-them)); load the diagnostic program and check 172 expected words ([registers.md](registers.md), [ge_ops.md](../../software/ucode/ge_ops.md#the-diagnostic-programs-instruction-test)). |
| Linux, OpenBSD, GXemul | No driver for the pipe; only widget identity ([AGENTS.md](../../AGENTS.md)). |

What the host can see of engine behaviour is listed in [What the host can see only because an engine program ran](README.md#what-the-host-can-see-only-because-an-engine-program-ran). Engine events and the interrupt vector the kernel handles for them are in [platforms/ir/reset-and-interrupts.md](../../platforms/ir/reset-and-interrupts.md#1-the-interrupt-packet).

## Errata and driver workarounds

No engine errata list ships with the software. These are the quirks the shipped code shows, each read in the firmware or a driver:

- The firmware's microcode download loop is skipped as shipped (`backdoor_ge_loading` is 1), so the host must stage the engine program ([Reset and start-up](README.md#reset-and-start-up)).
- `arm_wg_flush_1` is a branch to the bad-command routine though the IP19 X module stores that token; IP27 and IP35 hosts never send it ([arm1_firmware.md](../../software/ucode/arm1_firmware.md#refused-tokens-beginend-divert-bad-command)).
- The move-list routine copies only 8 bytes as shipped and nothing calls it, so no shipped software sends `HP_MOVELIST_LDMA` ([Display lists](README.md#display-lists-the-list-commands)).
- A four-component double vertex array has word count 0 in the firmware table and so no hardware form; **inferred** that `libGLcore` never builds that key ([Vertex arrays](README.md#vertex-arrays-hp_varray_set_cmds-hp_varray_bgn_loop-and-the-32-loop-tokens)).
- The distributor's divert path (`DHDIVERT`) is never enabled; its handler only prints and spins ([arm1_firmware.md](../../software/ucode/arm1_firmware.md#refused-tokens-beginend-divert-bad-command)).
- `RAMSCAN_CONTROL` and `OFIFO_CONTROL` are named as trashed by a RAM scan in the monitor's table, so a scan must be followed by a rewrite ([registers.md](registers.md#register-ramscan_control)).
- The `GE11_UCODE_SIZE` the IMPACT diagnostic loader uses is 64K words with a comment saying it should be 256K ([IMPACT GE11 facts](#impact-ge11-facts-carried-to-kona)).

**Unknown:** silicon-level errata for the GE14 and GE16 chips; would be settled by reading the IRIX 6.5 graphics release notes and patch notes (rollups named in [published-sources.md](../../references/documents/published-sources.md)) for geometry-engine entries, and the InfiniteReality3 upgrade errata (007-3784-001) listed there.

## Board wiring

**Established** (netlists `ge12_4ge`, `ge14_4ge`, `ged`, [ge_isa.md](../../software/ucode/ge_isa.md#the-engines-microcode-port)). A `*_4ge` module has four engines. Each engine has a microcode port (`u_a[18]`, `u_d[72]`), an external data-memory port (two 12-bit even and odd address buses, a 6-bit high address, `e_d[32]`), an input port from the distributor (`hq_d[32]`, `hq_off[6]`, `hq_op[3]`, `hq_st[2]`, `hq_val`), a 64-bit output port to the raster side (`re_d[64]`, `re_dest`, `re_dtype`) and diagnostic pins (`ge_diag`, `ge_gnt`, `ge_rls`). The distributor has eight engine input ports (`hq_*0` to `hq_*7`), a 24-bit control word `gc_ctrl` and two 32-bit data channels with 3-bit tags from the host interface. No pin is named for an interrupt or a general-purpose line: engine events reach the host through the ARM ([Engine events](README.md#engine-events)).

**Engine count and position, software expectation** (`init_ge_config` and `init_ge`, [ged.md](../../software/ucode/ged.md#engine-occupancy-mask)): the firmware builds a one-bit-per-engine occupancy mask from the engine count and the board configuration, stores it, the count and the logical-to-physical engine table in the board-configuration block, and writes 2 to 0x200004 when any of engines 4-7 is present (a second engine board). Published captures show four engines (`gfxinfo`: "4 GEs (of 4)", occupancy 0x0f); the netlist has sockets for eight. The board id comes from scan chain 5; its position field is Gray-coded and `ungray` decodes it ([arm1_functions.md](../../software/ucode/arm1_functions.md)). `init_ge_jtag` configures the BEF chip on the geometry chain with a value that depends on that position.

**Not applicable:** general-purpose I/O and interrupt pin assignment: the engine has none ([Engine events](README.md#engine-events) for the event path).

## IMPACT GE11 facts carried to KONA

The IMPACT (MGRAS) graphics board uses the same engine chip generation, GE11, and its diagnostics are in the IRIX 6.5.7 source tree. A fact there is **software expectation** for GE11 and carries to KONA only by inference; a fact that KONA's own code also shows is marked.

| Fact | Rating |
|---|---|
| Microcode store: a header constant sets the loader's store size to 64K words with a comment that the real size should be 256K words. KONA's netlist has an 18-bit microcode address (`u_a[18]`, 256K words); no KONA program goes above 0xffff. | software expectation for GE11; **inferred** for KONA |
| Execution control bit 4: clear means microcode latency four, set means three (two macros name the values). KONA's writers store 1, so bit 4 is clear. | software expectation for GE11; **inferred** for KONA |
| After a program load the loader rewrites word 0 (its comment says this resets the program counter). KONA's dormant loader does the same ([ge_isa.md](../../software/ucode/ge_isa.md#engine-facts-read-from-konas-own-binaries)). | software expectation for KONA |
| Engine clock 80 MHz (12.5 ns per clock, a comment in the board-initialisation code that waits for the engine revision read). KONA's clock is unknown (see [Timing and ordering](#timing-and-ordering)). | software expectation for GE11 |
| Integer add saturates at the signed 32-bit limit: the diagnostic's add table lists 0x7fffffff + 0x7fffffff = 0x7fffffff. KONA's own test never overflows the add ([ge_ops.md](../../software/ucode/ge_ops.md#the-diagnostic-programs-instruction-test)). | software expectation for GE11; **inferred** for KONA |
| Memories: a 2K-word internal working memory that receives command data as a FIFO and doubles as scratch, a 512-word internal memory shared by all cores, and an external synchronous SRAM for context and large structures. Second-hand: taken from the test description of the IMPACT diagnostic, not re-read for this page. | **inferred** for KONA from shared routine names; sizes **unknown** until read ([ge_isa.md](../../software/ucode/ge_isa.md#engine-facts-read-from-konas-own-binaries)) |
| Two hardware threads, A and B, with per-thread flag, condition and sort registers; six output-FIFO status registers (three FIFOs times two threads). Second-hand as above; KONA's register map shows the same names ([registers.md](registers.md#registers)). | software expectation for KONA (register names); the IMPACT reading is second-hand |

Whether the IMPACT GE11 and KONA's engine are the same chip revision is **unknown**; would be settled by the revision word each platform's diagnostic expects (see [Revision differences](#revision-differences)).
