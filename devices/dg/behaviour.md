# DG: start-up values, bring-up, errors, ordering, revisions and wiring

The facts a driver writer needs beyond the register list: what state the board is in after the firmware's start-up, in what order it is brought up, how the firmware and the host software react to bad input, which revisions behave differently, and where the quirks are. Everything here concerns the DG4/DG5 board of an InfiniteReality pipe as the IRIX 6.5.30m software drives it (first configuration: one IP27 Onyx2, one pipe). Labels follow [AGENTS.md](../../AGENTS.md): established, inferred, unknown. A driver or firmware reading is established, not a measurement of the chips.

Detail pages: [README.md](README.md) (kernel, firmware window, requests), [display-channels.md](display-channels.md) (the channel probe and the combination load), [DG.h](DG.h) (every address and field), [registers.toml](registers.toml).

## Reset values and power-up state

**Established** (`DoDGRqstFetal` 0x0c008cb0 and the `dgMake*Fetal` helpers, `arm1.u`; [DG.h](DG.h) quotes each address): the board has no reset register ([start-up and reset](README.md#start-up-and-reset-as-the-arm-firmware-performs-them)). The firmware writes a fixed default into each chip at every start of `arm1.u`. These are the values software leaves behind, not hardware power-on values.

| Block (display-bus address) | Start-up value | Source routine |
|---|---|---|
| display-id mode table, `0x00`-`0x3f` | `0x20` (entry 0 is rewritten at the end, last row of the `DoDGRqstFetal` writes below) | `DoDGRqstFetal` 0x0c008d8c |
| display-id mode table, `0x40`-`0x5f` | 0 | `DoDGRqstFetal` 0x0c008dec |
| display-id mode table, `0x60`-`0x7e` | not written | `DoDGRqstFetal` stops at `0x5f` |
| display-id mode table, `0x7f` | not written at start-up; each retrace sequence leaves 6 | `arm_retrace_seqid` 0x0c013f5c |
| swap control `0x80` | bit 0 clear, bit 1 set | `DoDGRqstFetal` 0x0c009458 |
| frame-manager `0x90` bits 4-0 | from the option type: on a DG4, 1 for types 1 and 2 and 0 for 7; on a DG5, 2 for 3 and 6, 1 for 4 and 5 and 0 for 7 | `DoDGRqstFetal` 0x0c00940c |
| XMAP gamma memory page 0 | for n = 0, 1, 2: n << 12 to bus `0x118`, then 0 to 4095 to `0x11b` (an identity ramp in three colours) | `DoDGRqstFetal` 0x0c008e20-0x0c008ec8 |
| bus word `0x1711` | `0xff` | `DoDGRqstFetal` ([arm1_functions.md](../../software/ucode/arm1_functions.md)) |
| swap-ready drive | DG4: 1 to `0x1920`; DG5: `0x5800` to `0x8400`, then 1 to `0x8001` | `DoDGRqstFetal` 0x0c009488-0x0c0095c0 |
| display-id mode word 0, rewritten last | `0xffffffff`, then 0 | `DoDGRqstFetal` 0x0c0095c0-0x0c009604 |
| XMAP registers 0x0, 0x3, 0x5-0x9, 0x10 | 0 | `dgMakeXmapFetal` 0x0c0097d4 |
| XMAP 0xc (display-id compare) | 2 | 0x0c0099c0 |
| XMAP 0xd, 0xe (image-processor and pipe delay) | `0xa5`, 6 when the board-type word is 2, else `0x64`, 3 | 0x0c009a18-0x0c009aa4 |
| XMAP 0xf (fast-list configuration) | `0x339` (chunk size 25) | 0x0c009b30 |
| VOC registers 7 (initial levels) and `0x8f` (field dominance) | 0 | `dgMakeVocFetal` 0x0c009de8, 0x0c009fd0 |
| VOC `0x8a` (FIFO control) | `0x2301` | `dgResetVocFifo` 0x0c0110c8 |
| video DAC mode | 6, a wait of 1000 loop passes, then 7 | `dgMakeVDacFetal` 0x0c00a124-0x0c00a14c |
| video DAC pixel mask (index `0x004`) | `0xff` | 0x0c00a390 |
| video DAC command registers (index 5, 6) | `0x88`, `0xe4` | 0x0c00a1e4 |
| video DAC cursor control (index `0x204`) | 0 | 0x0c00a3e0 |
| video DAC colour map | a 256-entry ramp, each byte shifted left 2 ORed with itself shifted right 6 | 0x0c00a2d0-0x0c00a350 |
| encoder colour-map address and data | 0, in a 256-pass loop | `dgMakeEncoderFetal` 0x0c00a44c |
| raster-bus index `0x420` (retrace tag) | 0 | `init_dg_board` 0x0c003d3c |

The ids from 0x60 up are unused: the X server's ids stop at 95 ([display-id painting](../../platforms/ir/display-id-painting.md)), and 0x7f is only the retrace push slot ([retrace sequence](README.md#retrace-sequence)). Their power-on contents are covered by the unknown below.

Per channel, the default state rebuild resets the channel record to: source channel = itself, copy count 0, vertical-phase offset -1, both reset ratios 0, field mode 0, first name word and date stamp 0, the resize copy (GetResize words 4-7) to 0, 0, 1280, 1024, enabled and requester-enabled bits clear, gamma map 0 ([channel records and GetResize](display-channels.md#what-the-arm-keeps-per-channel-and-what-getresize-returns)).

**Unknown: the power-on state of any of these registers before the firmware's first write** (the chips are not read before they are written; no shipped software or published source depends on it). The video DAC rows have a published power-on state ([dac](../dac/README.md#start-up-values)). Would be settled by a published description of the XMAP, VOC or frame-manager part: one Library search for the part names found none, and the netlists carry pins but no reset behaviour. **Unknown:** what `HH_SEQID` reads after a hardware reset and before `init_dg_board` runs; the test is in [first tag, hardware tag](README.md#first-tag-hardware-tag-and-the-activation-window-6521f-and-6530m-konaa-ip27).

## Bring-up sequence

**Established**, in order, for a pipe that has just been powered (sources named in each step; the host-side half is in [non-irix-driver](../../platforms/ir/non-irix-driver.md#6-from-a-freshly-started-arm-to-the-first-fill)):

1. **Power-up program.** `tport.bin` runs from the flash and runs the stored combination before the PROM's textport draws ([stored combination at power-up](../../formats/token/feedback-records-and-power-up-combination.md#2-the-stored-video-combination-at-power-up)). Its start-up reads the same flash header as `arm1.u`.
2. **Firmware load.** `gfxinit` loads `arm1.u` and releases the ARM ([loading the ARM firmware](../../platforms/ir/non-irix-driver.md#1-loading-the-arm-firmware)).
3. **ARM start** (`init` 0x0c004108, `init_dg_board` 0x0c003d3c): geometry-board set-up; the display generator's default state (as request 17, which empties every channel's format name and date stamp); raster-board set-up; then display set-up: scan-chain configuration (`init_dg_jtag`), blank every channel, run the stored combination or the built-in fallback ([stored combination and fallback](display-channels.md#the-stored-combination-and-the-built-in-fallback)), record the board mask, copy the combination's managed width, height and depth code into the configuration block at +0x84, +0x88 and +0x8c, and only then enter the token loop. No token reaches this start-up code. When the ARM's control register reports a simulator, the display steps are skipped.
4. **Kernel attach**: the board-set probe at bus address 0x8800 and the interrupt enable ([attach](../xg/README.md), [interrupts](README.md#interrupts)).
5. **X server.** `konInit` unblanks the pipe (`konBlankScreen(0, ...)` sends TempBlankAllChannels with 0, which takes one off the [blank counter](display-channels.md)), loads the cursor logo with X load cursor and ioctl 0x2715, builds the colour maps and sends the display-id table entries and the gamma tables ([desktop start-up packets](../../platforms/ir/desktop-startup-packets.md), [channel probe](display-channels.md#the-video-initialisers-channel-probe)). A second pass at `XServerVideoInit` (0x53) re-reads the flash and runs only the commands the first pass skipped for option-board channels, plus five that run in both passes.
6. **Combination load** by the X server on a live load ([order](display-channels.md#the-combination-load-order)).

**Established** (absence of a precondition): the display requests were read for the order the firmware itself uses ([firmware stream](README.md#the-firmwares-own-stream-for-one-pipe)); whether a request sent out of that order is refused is **unknown**, with the route given there.

## Byte order

**Established.** The display bus is a space of 32-bit words addressed by word ([firmware window](README.md#the-firmwares-display-bus-window)); the host reaches it through two 32-bit registers and the firmware through ARM addresses 0x00600000 + 4 x A, so no register carries a byte lane. Fields inside a word are numbered by bit. The DAC and encoder ports are 8 bits wide and take multi-byte values low byte first (the cursor position and the colour-map index: [DAC cursor](../dac/dac-cursor.md), [dac](../dac/README.md#byte-order-and-write-order)). The `.vfo` and `.cmb` container is big-endian ([combination files](combination-files.md#1-file-structure-and-what-the-larger-set-adds)). The X server stores bulk data words with 8-byte stores at the data slot, most significant word first, as a big-endian host writes them (**inferred** from `KonSeqData4_ip19` 0x427648 in `kona.so`; the pipe was not seen to receive one). Byte-swapping between the host and the pipe is the host-interface chip's `SYS_END` setting ([byte order, lanes and SYS_END](../xg/README.md#byte-order-lanes-and-sys_end)); nothing on the display board swaps.

**Unknown:** whether a little-endian host reaches the display bus in the same word order. Would be settled by the `SYS_END` reading in the XG page and a driver for a little-endian host, of which none is held.

## Error behaviour

All established, from the firmware or host code named; none is a measurement of a chip.

- **Display requests.** `arm_video_cmd` reads the request number, that many payload words and a checksum word. The checksum is the number plus the payload words; on a mismatch the firmware prints "DG: Expected checksum %d, got %d" and drops the request ([arm_video_cmd](../../software/ucode/arm1_firmware.md), [dg_requests.md](../../software/ucode/dg_requests.md)). A stored image is checked whole before any command runs: every number below 93 and every checksum right, else the whole image is refused and the fallback combination runs ([display-channels.md](display-channels.md#the-stored-combination-and-the-built-in-fallback)).
- **Error flag.** A handler may raise the display generator's error flag; the stored-image runner clears it first and stops with "Error executing stored video command" when a handler raises it. `SetupFrameBuffer` raises it when the managed area does not fit ([SetupFrameBuffer](display-channels.md#setupframebuffer-on-the-arm)).
- **Out-of-range values.** The firmware prints and continues: "illegal nFieldsPerFrame" (fields per frame outside 1-8), "illegal nPixelsPerClock" (clock ratio denominator not 1, 2 or 4), "illegal pixel depth", an eye code above 3 in the field table is an error. An option mask the X module does not know stops its channel build ("illegal options present"; "Vegematic detected but not yet supported!" for mask 0x2).
- **Channel not present.** The X server's channel probe treats a channel whose GetChannelConfig reply has present-bit 0 clear as fatal ("channel %d reported not present!"). A channel request naming a channel the board lacks is unchecked in the firmware: GetVampire's channel word indexes a table without a bound check, and GetChannelGammaMap takes the channel without one.
- **Kernel retrace timeout.** A swap or retrace record that the pipe does not complete within the timeout (0x78 = 120 ticks of the driver's own half-second watchdog, 60 s, not a kernel clock tick: [retrace completion](../../platforms/ir/swap-and-retrace-completion.md)) is completed with a timed-out flag, logging tag 2103 for a swap and 2104 for a genlock completion ([Retrace sequence](README.md#retrace-sequence)).
- **Degenerate cursor rectangle.** The DAC-cursor scaling divides by the rectangle's width and height with a trapping divide; a zero-size rectangle stops the kernel thread ([Cursor](README.md#cursor)).
- **Null gamma shadow.** The X server's gamma loader logs "NULL gamma shadow (%d)" and stops walking the channels, so later channels get no load.
- **Unexpected interrupt causes.** The kernel's interrupt dispatcher logs or kills the pipe (`kona_die`) per cause bit; the table is in [the host-interface page](../hip/README.md#host-interface-interrupts-kona_intr_handler) and the display bits are in [Interrupts](README.md#interrupts).
- **Bad flash image.** A wrong magic word (not `0xfacefeed`) or a word count of 0x8000 or more is refused, "flashprom combo image failed to load" is printed and the fallback runs.
- **Sync wait bounds.** The firmware's wait on a VOC PLL status bit is capped at 99 polls and its wait on the master VOC frame bit at 1,000,000 ticks of the free-running counter, which counts host-interface clock cycles at a nominal 45-60 MHz, so each wait is bounded at about 17-22 ms, a little over one 60 Hz frame (the exact clock is unknown: [HA_RTC](../../software/ucode/arm1_firmware.md)); on expiry it goes on ([timing](#timing-and-ordering)).

**Unknown: what the chips do on an out-of-range register value** (no shipped software or published source depends on it, since the firmware masks or rejects such values first). Would be settled by a published description of the VOC, XMAP and frame-manager parts, none held.

## Timing and ordering

**Established** unless marked.

- **Cursor state is applied once per video interrupt**, not at ioctl time ([Cursor](README.md#cursor)). Position and image are latched in the driver and written in the interrupt handler under the same lock.
- **Swap ordering.** `RETRACE_SEQID` travels in the command stream behind everything drawn before it, and the display-bus writes of a swap (`DISPMODE`, `SWAP_CNTRL`) are made by the engine in stream order ([Buffer swap](README.md#buffer-swap-and-retrace-wait), [display-bus window](README.md#the-firmwares-display-bus-window)).
- **Per-channel load order** ([core sequence](README.md#the-firmwares-own-stream-for-one-pipe)): DisableChannel and blanking on, then format, Vampire, Resize, placement, sync and output controls, blanking off, then EnableChannel. The frame-buffer request comes first when the managed area changes.
- **Delay loops.** Every firmware access to the display bus sits between two short delay loops of three iterations of a stack counter; the DAC mode write is followed by a 1000-pass wait.
- **Clock programming.** A VOC PLL load writes two eight-word parameter sets to register `0x73` through slot register `0x71`, with dividers reduced by one; programming then waits for register `0x70` bit 0 (99 polls) before it writes bits 4, 3 and 1 of the control register, and register `0x81` bits 0-1 select the clock source. What the clock chip does with each code is **unknown** (README's LoadFormat section lists the routes tried). A published description of the VOC's clock synthesis, or a measurement of the video clock for one loaded code against the solver's frequency, would settle it; neither is held.
- **Master synchronisation.** Channels line up with the master VOC by waiting for bit 7 of its status register to rise and then fall, each wait bounded by 1,000,000 ticks of the free-running counter (about 17-22 ms, [error behaviour](#error-behaviour)). **Inferred:** the bit pulses once per frame.
- **Swap rate.** Every channel of a combination must have the same swap rate within about 2 percent: 60 Hz for 525-line formats and interlaced NTSC, 50 Hz for 625-line, 60 Hz frame rate for 120 Hz stereo and 180 Hz field-sequential formats (published, 007-3279-003 PDF p. 61-62; the shipped checker's rules are in [DAC limits and bandwidth](README.md#combination-limits-infinitereality-video-format-combiner-users-guide-007-3279-003)).
- **Swap rate and the video interrupt.** The Onyx2 InfiniteReality technical report (August 1998, section 7.13.3.1, printed p. 46) states that the swap rate is the 60 Hz field rate for interlaced NTSC and the 60 Hz frame rate for 120 Hz stereo and 180 Hz field-sequential colour (published; that the display generator's video interrupt follows the swap rate is not shown, **unknown**; would be settled by a read of what raises HH_INTR_STATUS bit 3 in a published description of the video output chip).
- **Genlock phase.** Horizontal phase is in hundredths of a pixel; vertical phase is lines ([algorithms](#algorithms)).
- **Unknown:** whether `HH_SEQID` changes at the write or at the next vertical retrace, and the exact point in the frame at which the video cause is raised ([Retrace sequence](README.md#retrace-sequence) gives the test).

## Revision differences

All **established** from the software that branches on the revision, unless marked; which silicon revision each branch matches is not stated by the software.

- **Board sets.** The kernel's attach probe at 0x8800 picks the board set: bit 10 of the first DAC word set gives board set 2 (inventory type 19); else the low two bits of the probe word give 1 board set 5 (type 22), 2 board set 6 (type 23); 0 and 3 leave the board set and type as they were ([registers.md](registers.md)). The firmware's board-type word (the values 2 and 6 are special-cased) changes the XMAP delays, the swap-ready write address (0x1920 on type 0, 0x8001 otherwise) and the XMAP clock-select address (0x1900 or 0x8000), the raster-board chip count (10 or 20 per scan chain) and the frame-buffer budget ([SetupFrameBuffer](display-channels.md#setupframebuffer-on-the-arm)).
- **Old XMAP.** An XMAP identity word whose top nibble is zero marks the oldest chip revision; the kernel then clears bits 1-0 of the cursor x coordinate, so the XMAP cursor moves in steps of four pixels ([Cursor](README.md#cursor)). `init_dg_board` prints "external gamma forced to internal for down rev XMAP" and ignores a request for external gamma on such a chip. The identity word is supplied by the configuring client (configuration ioctl 10006), not read from the chip.
- **Old VOC.** The revision is the display board's, not a chip's: bits 4-1 of the identity word the firmware reads over the scan chain at start-up, kept at word 0x48 of its board block and decoded through a Gray-code table (`nGreyDecode`: code 0 gives 0, 1 gives 1, 2 gives 3, 3 gives 2, and so on). On a DG4 (board-type word 0) with a decoded revision below 1, that is code 0, the format load ORs `0x60000` (initial-level bits 18 and 17, the HSYNC and VSYNC tri-state bits, which disables the horizontal and vertical sync outputs) into VOC register 7 and, the first time, prints "rev %d DG4 disables H & V sync outputs" (**established**, `DoDGRqstLoadFormat` 0x0c00aba0-0x0c00abec; the table read from the image's data). The diagnostic's two register layouts use the VOC chip's own boundary-scan revision instead ([VOC revisions](../voc/README.md#revision-differences)); how the two revision fields relate is **unknown**, and the display board revision and the chip revision may differ ([LoadFormat](README.md#the-loadformat-request-383-words)).
- **DG4 against DG5, 2-VOC against 8-VOC.** The firmware carries scan-chain descriptions of the 2- and 8-VOC DG4 boards and of a later DG5 board; the DG5-8 adds the VIO5H daughterboard for eight channels ([firmware data](README.md#firmware-data-and-board-identification), [published board names](README.md#channels-and-boards-owners-guides-ir4-addendum)). The option-board numbering differs by board set ([record's option type](README.md#where-the-records-channel-count-and-option-type-come-from)).
- **Kernel builds.** The retrace and swap code is the same in the 6.5.21f and 6.5.30m `kona.a` on IP27 ([first tag](README.md#first-tag-hardware-tag-and-the-activation-window-6521f-and-6530m-konaa-ip27)); the IP35 kernel twins are not read for display differences (**unknown**; would be settled by reading `kona_video.o` of the IP35 build against the IP27 one).
- **Option boards.** GVO, TVO, DPLEX, DVP and Sirius differences are in [gvo-option.md](gvo-option.md), [tvo-option.md](tvo-option.md) and [video-bus.md](video-bus.md).

## Software expectations

| Software | What it expects of the display generator | Where |
|---|---|---|
| IRIX kernel (`kona_video.o`) | cursor, swap and retrace through the address and data port; one video interrupt per frame or field | [Cursor](README.md#cursor), [Buffer swap](README.md#buffer-swap-and-retrace-wait) |
| X server modules (`kona.so`, `konal.so`) | a probe that answers GetBoardConfig, GetChannelConfig and GetResize; formats and combinations loaded by display requests; gamma and colour maps by tokens 0x12e and 0x12f | [display-channels.md](display-channels.md) |
| `setmon`, `ircombine`, `gfxinfo`, `ireeprom` | the same requests; a stored combination at flash 0x20000 | [setup-tools](../../software/userland/setup-tools.md) |
| ARM firmware `arm1.u`, `tport.bin` | the display bus as the access table lists it | [display-bus window](README.md#the-firmwares-display-bus-window) |
| PROM textport | a sync probe reply of `0x1234abcd` and the graphics-info reply; colour-map and box commands | [textport](../../platforms/ir/textport.md) |
| `irsaudit` | the XMAP, DAC and VOC registers it reads back after writing; bits 3 and 9 of the interrupt status | [irsaudit](../../software/diags/irsaudit.md) |
| Linux, OpenBSD | no display-generator support; widget identity only | [AGENTS.md](../../AGENTS.md) |

## Pixel formats and arithmetic

- **Output formats** (**established, published**, Montrym): the display generator's output formats, at the deserialiser stage, are RGBA10, RGB12, L16, stereo field-sequential and colour indexes. The per-channel format the combination names is RGB10 (default), RGBA10, RGB12, a 24-bit Z and field-sequential; only the Sirius Video channel really outputs RGBA10, any other channel puts the 10-bit alpha on the blue port when "Alpha On Blue" is on, and then gamma is bypassed for that channel ([pixel formats](README.md#combination-limits-infinitereality-video-format-combiner-users-guide-007-3279-003)).
- **On the video bus**: transfer size 10 or 12 bits a component, optional alpha, 12 only for RGB ([The video requester](README.md#the-video-requester)); tiles of 160 x 8 pixels, groupxels of four.
- **Colour path** (**established** for the widths, **inferred** for the widening): 10-bit colour-map entries (red 29:20, green 19:10, blue 9:0), a 12-bit gamma index and output, a truncation to the DAC's inputs ([Display chain rounding](../dac/display-chain-rounding.md#summary), [Colour maps and gamma tables](README.md#colour-maps-and-gamma-tables)).
- **Cursor**: two 64-bit planes per row, colours 10:10:10 ([Cursor memory](README.md#cursor-memory), [DAC cursor](../dac/dac-cursor.md#4-which-colour-does-each-2-bit-value-select)).
- **Display ids**: the id's colour-map base, mode and flags are in the XMAP page ([display-id table](../xmap/README.md#display-id-table-and-window-id-planes)).
- **Dither** is a per-channel control (`.cmb` field at channel +324, LoadFormat word 27); the fixed noise pattern the hardware adds is **unknown: no shipped software or published source depends on it** (routes tried: the firmware's requester code, the `.vof` list; would be settled by a published description of the video output chip).

## Algorithms

- **Cursor channel choice and DAC-cursor scaling**: [Choosing the cursor channel](README.md#choosing-the-cursor-channel), [Cursor](README.md#cursor).
- **Requester split**: [The video requester](README.md#the-video-requester).
- **Combination bandwidth and DAC-rate checks**: [Combination limits](README.md#combination-limits-infinitereality-video-format-combiner-users-guide-007-3279-003), [tools/combination_bandwidth.py](../../tools/combination_bandwidth.py).
- **Horizontal phase** (**established** arithmetic, `DoDGRqstHPhase` 0x0c0115c0; roles **inferred**). With phase h in hundredths of a pixel, line length L and pixel group P: s = (100 L - h) mod 100 L; the coarse count c = s / 100 / P goes to edge slot 0 and (c + 3) mod (L / P) to edge slot 1; the fine part, 255 x (100 P - r) / 100 P with r = s - 100 P c, goes to the gain DAC. Vertical phase is v plus the channel offset, wrapped by the frame's line count, into VOC register 8 bits 25-13; the request word carries a sign in bit 20, the magnitude in bits 19-0 and channel + 1 in bits 31-22.
- **Gamma-load addressing** and the **display-id packing**: [Colour maps and gamma tables](README.md#colour-maps-and-gamma-tables), [XMAP page](../xmap/README.md).
- **Genlock line ratio** and the **LoadFormat clock words**: [LoadFormat table](README.md#the-loadformat-request-383-words), [Genlock parameters](README.md#genlock-parameters-command-25).

## Errata and driver workarounds

- **The first retrace tag is 0 and completes on any video interrupt.** The kernel and firmware give the first tag handed out 0; with `HH_SEQID` at 0 a tag-0 record completes on the first video interrupt, before the pipe has processed its token. A hole in `kona_retrace_activate`, which stores the timeout handle after the token is queued without the lock, can then call a cleared callback slot ([activation window](README.md#first-tag-hardware-tag-and-the-activation-window-6521f-and-6530m-konaa-ip27); inferred to hold on hardware).
- **Cursor priority comment.** The 6.5.5 header says higher-priority channels get the cursor; the code compares numerically and the smaller number wins ([Choosing the cursor channel](README.md#choosing-the-cursor-channel)).
- **The "five channels" prose slip.** The Onyx2 guides say the VIO5H outputs five high-resolution channels; the connector tables and the software say eight in all ([published board names](README.md#channels-and-boards-owners-guides-ir4-addendum)).
- **Earlier misreading.** A cursor in DAC mode writes its position bytes to `0xb02 + 0x100 n`, not to a display-bus address 0x22 ([DAC cursor](../dac/dac-cursor.md#2-what-is-display-bus-address-0x22)).
- **Down-rev XMAP.** External gamma is forced to internal ([revisions](#revision-differences)).
- **Old XMAP cursor.** Four-pixel steps on the oldest revision ([revisions](#revision-differences)).
- **Ignored fields.** `SyncSource`, `SyncMethod` and `HalfLineInterp` are read from a combination and never sent ([Loading a combination channel](README.md#loading-a-combination-channel)).
- **Unknown:** whether the SGI release notes list hardware errata for the DG4 or DG5. Would be settled by the release notes of the IRIX 6.5 line; the Library holds none for the early 6.5 updates.

## Board wiring

**Established** (diagnostic netlists, `dg4_2voc` and the `fpln_*` set): the host-interface chip's 8-bit video-controller bus reaches the bridge chip `fm0` through its `dg4_dat[8]` pins; `fm0` drives the chip selects `voc_sel_l[9]`, `xmap_sel_l`, `vdac_sel_l[8]`, `gdac_sel_l[5]`, `enc_sel_l`, `fast_sel_l` and `slow_rdy_in`, takes the swap handshake `do_swap[10]`, `swap_rdy_in` and `swap_rdy_out`, the per-VOC video requests and the interrupts `int1` and `int2` and `voc_intr_l`. The full account, the board composition and the option-board chips are in [The far side of the video-controller port](README.md#the-far-side-of-the-video-controller-port). `vint[2]` carries the interrupts back to the host-interface chip. The swap-ready line is in [swap-ready-and-swap-barrier.md](swap-ready-and-swap-barrier.md#1-the-line-and-its-hardware), genlock and the sync connectors in [genlock-and-lock-status.md](genlock-and-lock-status.md#3-the-timing-reference-on-the-dg5-itself), the option-board connectors in [gvo-option.md](gvo-option.md), [tvo-option.md](tvo-option.md) and [video-bus.md](video-bus.md#1-the-board-and-its-identity). The DG5 front panel (S-Video, two composite, StereoView, genlock in and loop-through, swap ready) is the published list in [published board names](README.md#channels-and-boards-owners-guides-ir4-addendum). **Unknown:** the pin-level wiring of the 8-VOC variant's extra video output controllers and the decode that turns an address into a chip select; would be settled by the netlist set of the 8-VOC board read for its select nets (the nets are named; the decode logic is not in the netmaps, so a published board schematic would be needed).
