# Quick answers: where the common InfiniteReality questions are settled

Each row is a question people have asked of this repository, the short answer with its rating, and the page that holds the evidence. Ratings are established, observed, software expectation, inferred, approximation and unknown, as in the other pages. Where the answer is unknown, the page named says what was tried and what would settle it.

## Host interface, flow control and interrupts

| Question | Answer | Page |
|---|---|---|
| Does the pipe translate a DMA packet's address through the map RAM, and which widget do host reads and writes target? | Inferred yes: the map RAM translates the addresses the pipe issues; the destination is the interrupt-target number in bits 25:22 of the widget control word. | [XG registers](../../devices/xg/registers.md) |
| What do reads of the interrupt-enable register (0x800230) and of the 0x6c XG error register return? | The kernel never reads the enable register. It reads 0x6c on an XG error interrupt; the healthy value is inferred zero. | [HIP, reading the enable register](../../devices/hip/README.md) |
| What is the credit register's unit, and is the FIFO depth known? | One doubleword (8 bytes): the driver's `kona_dwcredits` tunable (initial value 101) is multiplied by 8 into a byte size and divided by 8 again for the credit total, which is capped at 101. Arithmetic established, unit inferred from the name and the Odyssey tunable file. The FIFO depth is unknown. | [non-irix-driver.md](non-irix-driver.md) |
| What is the pipe status register at 0x8003a8 and the watchdog around it? | A 4-bit write-1-to-clear register resetting to 0 is the recommended model; the kernel's half-second watchdog reads and clears it. | [HIP, retrace interrupt writes](../../devices/hip/README.md) |
| Why do three failures (mopup, bad state, return area) show up together? | All need the ARM to run host tokens; the return-area layout is established by the installed header. | [startup-failures.md](startup-failures.md) |
| What do the death-reason numbers mean? | Listed with their names, 0 to 24 (25 is a later kernel addition). | [startup-failures.md](startup-failures.md) |
| What completes a swap, and when does the sequence id change? | No swap interrupt exists; the video interrupt and the sequence-id register complete it. The hardware timing of the change is unknown. | [swap-and-retrace-completion.md](swap-and-retrace-completion.md) |
| What does an interrupt-delivery model need for the Onyx2 pipe? | Interrupts go to the hub address programmed at reset. | [architecture.md](architecture.md) |

## Start-up, identity and the PROM

| Question | Answer | Page |
|---|---|---|
| Does the node PROM download microcode? What starts the EEPROM program? | No microcode. The PROM resets the host interface so the ARM boots from the EEPROM, only when the pipe does not answer. Established. | [microcode-load.md](microcode-load.md) |
| What differs between the first and second host generations, and how does a pipe identify itself on Xtalk? | Everest host-interface chip versus the XG widget; part 0xc102, subsystem 0, one-wire record at widget offset 0x98. Established. | [architecture.md](architecture.md) |
| Must the one-wire serials be independent of the machine id? | The PROM reads them as inventory text and never compares them with the machine id, so nothing in it ties them together. Established for the PROM; the kernel's use is on the XG page. | [XG PROM classifier](../../devices/xg/prom-classifier.md) |
| Does the IP35 PROM need more than part 0xc102 and subsystem 0? | Not for the IP27 source; inferred the same for 6.210. A pipe with no bridge above it is not settled. | [XG PROM classifier](../../devices/xg/prom-classifier.md) |
| What names the board set 3? | The 6.5.5 header names it for an eight-chip raster set on an Xtalk host; nothing we hold stores it. | [ir2e-ir3-products.md](ir2e-ir3-products.md) |
| What does the first-generation command-page store at offset 12 do? | `ireeprom` uses offset 12 for the first-generation class, which is also its fallback for an unrecognised board; the pipe's reaction is unknown. | [pipe tool functions](../../software/userland/pipe-tool-functions.md) |
| Does the flash identify word change between calls? | Unknown on hardware; software only needs the same value twice. | [setup tools](../../software/userland/setup-tools.md) |

## Textport

| Question | Answer | Page |
|---|---|---|
| What are the textport sub-commands called, and what are the reply words of the information query? | Named by the PROM driver; the query returns engine count, raster count, channel count, width and height. Established. | [textport.md](textport.md), [tport.md](../../software/ucode/tport.md) |
| Does the textport box include its right and top edges? | The PROM passes inclusive rectangles and lowers the low edge by one so the pipe's exclusive rule matches. Established for the PROM. Silicon rule: unknown. | [textport.md](textport.md), [box-edge-rule.md](box-edge-rule.md) |
| How long may the host wait for the alive check or a FIFO drain? | 5000 polls of 2 ticks, 100 for the install probe; the drain poll gives up after 5000 reads. | [textport.md](textport.md) |
| What happens when the engines never answer a pipe check? | The pipe waits up to 0x0f000000 loops; the host's waits are bounded. | [textport.md](textport.md) |

## Display generator and options

| Question | Answer | Page |
|---|---|---|
| Which board drives the video bus, and what is the 196-word pattern? | The Sirius (PAB2) option board; the 196-word pattern is on the page. | [video-bus.md](../../devices/dg/video-bus.md) |
| How are the video forms of copy and read-pixels enabled? | See the enable path on the same page. | [video-bus.md](../../devices/dg/video-bus.md) |
| How are DG5-2 channel formats loaded, and how does the GVO take its pixels? | Per combination file; the option channel is its own source. | [combination files](../../devices/dg/combination-files.md), [GVO option](../../devices/dg/gvo-option.md) |
| DG4 with a GVO, DIVO and DMS buffer pools, head 0 after Inferno's Start | Unknown; sources not held. | [GVO option](../../devices/dg/gvo-option.md), [video bus](../../devices/dg/video-bus.md), [combination files](../../devices/dg/combination-files.md) |
| Which bits does a window id use, and what is the placement word 9? | Bit positions and examples are in the table. Compare polarity is inferred. | [display-id-painting.md](display-id-painting.md) |

## Tokens, pixels and GL

| Question | Answer | Page |
|---|---|---|
| Edit or delete a display list, and the pipe memory types | No pipe token; host work plus the memory ioctls. | [GL token catalogue](../../software/opengl/gl-token-catalogue.md) |
| What does the host see only because a geometry-engine program ran? | The deactivate-done event and the feedback records; the rest is host-interface state. | [GE](../../devices/ge/README.md) |
| What does the pipe do without a buffer-configuration token, and what do FORCE, SYS_END and the ARM stall do? | X drawing works without it; GL is unknown. FORCE and SYS_END effects are unknown; the ARM stall halts the processor so the host can read its memory. | [buffer-configuration.md](buffer-configuration.md), [command-cut-short.md](command-cut-short.md), [reset-and-interrupts.md](reset-and-interrupts.md), [HIP](../../devices/hip/README.md) |
| Which GL calls are always allowed without an encoded entry? | The packed colour forms are the only ones accepted between begin and end; `Get` calls are encoded as pipe reads or answered by the host. | [GL command map](../../software/opengl/gl-command-map.md) |
| What do the kernel context tokens report back? | Only deactivate (GE event 0x101) and mop-up (GE event 0x103) report completion, through the GE event record and interrupt; the other four are not answered. No status word comes back and the kernel polls no register. Established. | [context-tokens.md](context-tokens.md#how-completion-and-status-come-back) |
| How is the bank validated, and which pixel formats and visuals exist? | See the bank-validate section and the budget rule. | [window-packets.md](window-packets.md), [framebuffer-depth-and-visuals.md](framebuffer-depth-and-visuals.md) |
| Fog, polygon mode, smoothing, polyline word 4, colour scale, sub-pixel snap | Established layouts with the unknowns listed. | [fog and smoothing](../../formats/token/fog-polymode-smoothing.md), [word 4](../../formats/token/gc-word4-polylines.md), [raster rules](../../devices/rm/raster-rules.md), [raster reference](../../devices/rm/raster-reference.md) |
| What completes a push-attributes wait, and what does the stuck client write at 0x8003a8? | The return-data completion word; the writes are not explained by any library. | [push-attrib-rdata.md](../../formats/token/push-attrib-rdata.md) |

## Power-up state, depth and sizes

| Question | Answer | Page |
|---|---|---|
| What does the textport colour map hold at power-up? | The EEPROM program's start screen loads entries 0 to 2, and the first console print installs entries 0xff6 (dark grey), 0xff7 (white) and 0xff8 (red). Established for those. The power-up value of every other entry, and whether it is black, is unknown: no shipped software depends on it. | [tport.md](../../software/ucode/tport.md) |
| What does the display-id mode table hold at power-up? | Unknown: no shipped software depends on it. The only bulk write seen is the fatal-error path, which writes 0x20 to the first 0x40 entries. | [DG registers](../../devices/dg/registers.md) |
| What do the mode-byte bits mean? | Bit 3 and bit 4 select colour-index and direct-colour pixels as the X server loads them (software contract, established from the sender); what the hardware does with each bit beyond that is unknown. | [command-table.md](../../formats/token/command-table.md) |
| How fast does the pipe drain its FIFO? | Unknown: no software states a rate. The PROM gives up after 5000 level reads. | [textport.md](textport.md) |
| What width and rounding does the geometry engine's colour output use? | A 4095.998 multiplier (constant 0x457ffff8) into the 12-bit colour path; the final rounding is the open point listed on the page. | [raster-reference.md](../../devices/rm/raster-reference.md) |
| Is Medium the right depth for one RM at 1280x1024, as in the Inferno 6.2.5 profile on an Onyx2? | Yes by the budget rule: one RM gives 16 words per pixel, which is the Medium threshold, and the published one-RM capture agrees. Established for the rule; that Inferno loads that 1280x1024 combination is inferred, and what its real host reported is unknown (a `gfxinfo` transcript would settle it). | [framebuffer-depth-and-visuals.md](framebuffer-depth-and-visuals.md#inferno-625-on-an-onyx2-with-one-rm-medium-or-small) |
| Where does the board memory size come from? | Texture memory per pipe from the texture board identity (16, 64, 256 or 1024 MB by product) and frame buffer per RM from the depth rule. | [architecture.md](architecture.md), [ir2e-ir3-products.md](ir2e-ir3-products.md) |
| Does anything refuse a GE16-4 and RM10 board set on a deskside midplane? | No. The node PROM tests the XG part and subsystem only, never the GE or RM board identity or the enclosure (established for the 6.5.7 PROM source, inferred for 6.5.30), the driver and tools hold no enclosure string (established), and the published IR4 addendum lists the deskside as a target of the GE16-4 pipe upgrade. That the RM10 itself shipped in a deskside is unknown. | [RM page](../../devices/rm/README.md#board-sets-and-pipe-configurations) |
| How long does the engine take between a kick and the completion interrupt? | The pipe does nothing separate: the ARM posts the event when it reaches the command in stream order, so the wait is the time to consume the queued work (link at a published 400 MB/s on Onyx2, then drawing; a 21 MB picture is about 52 ms). Inferred. The real per-pixel rate is unknown. | [GE engine events](../../devices/ge/README.md#what-the-engine-does-between-a-kick-and-the-completion-event) |
| How does the pipe handle CREATE, SUBMIT and DELETE? | CREATE touches nothing on the pipe, SUBMIT is plain FIFO writes plus a context switch-in (initialise or image load, then activate), DELETE is one mop-up token and a wait for GE event 0x103. The Hub request-buffer entry is the Hub's per-CPU page, credit and bias registers, not a pipe structure. Established. | [context-tokens.md](context-tokens.md#create-submit-and-delete-how-the-pipe-sees-them) |
