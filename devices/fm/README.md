# fm

Frame-manager registers on the display bus: the swap strobe, the per-channel display ids and the board-level control words.

Source: back-end definitions table, formats/token/command-table.md section 6.2.

The values are in [registers.toml](registers.toml), each graded and sourced, and the generated reference page is [registers.md](registers.md).

Also called: the frame manager, FM, the chip `fm0` of the display-generator board (netlist name; `fm2_chip_type` in the firmware's boundary-scan tables), the "bridge" between the host-interface chip's video-controller bus and the board's local bus, and the register names `FM_SWAP_CNTRL_REG`, `FM_VOC_DID_n_REG`, `FM_XWINDOW_REG` and `FM_DG4_STATUS` of the diagnostic. Its registers are display-bus addresses 0x80-0x90, plus the per-display-id mode table at 0x00-0x7f ([display-bus window](../dg/README.md#the-firmwares-display-bus-window)). `init_fm()` in the firmware returns at once; the board's start-up is the scan-chain and request code.

## Behaviour checklist

| Section | Answer |
|---|---|
| register map | [Register map](#register-map) |
| reset values | [Start-up values](#start-up-values) |
| bring-up sequence | [Start-up values](#start-up-values) |
| interrupts | [Interrupts](#interrupts) |
| DMA and descriptor formats | [DMA and descriptors](#dma-and-descriptors): there is no DMA channel or descriptor; the chip masters the board's local bus only to carry each host register access |
| byte order | [Words and byte order](#words-and-byte-order) |
| error behaviour | [Error behaviour](#error-behaviour) |
| timing and ordering | [Timing and ordering](#timing-and-ordering) |
| revision differences | [Revision differences](#revision-differences) |
| software expectations | [Software expectations](#software-expectations) |
| errata and driver workarounds | Unknown: no workaround for a frame-manager defect was found in the kernel, the firmware paths read or the X module, and none of the held InfiniteReality documents (technical report, IR4 datasheet, DVP2 option document, the diagnostic and RM/DG transcripts in the Onyx threads) mentions the chip beyond a diagnostic transcript's reset and control steps; would be settled by SGI release notes or a service note for the DG board, none of which the Library holds |
| board wiring | [Board wiring](#board-wiring) |

Not applicable (algorithms, pixel formats and arithmetic): the chip carries no pixel data and computes nothing; the swap-slot rule is a table lookup described under timing and ordering.

Checklist: complete

## Register map

Fields and grades are in [registers.md](registers.md#registers); the roles and evidence below, **established** from the firmware writers and the diagnostic unless marked.

| Address | Role |
|---|---|
| 0x00-0x7f | display-id mode table, one byte per id; the last slot (0x7f) doubles as the sequence-number push slot. The firmware stores the mode byte of the display-mode token unchanged; the X server builds it and the kernel's two senders pass it ([dg display modes](../dg/README.md#buffer-swap-and-retrace-wait)). Which table bits steer which pixels is **unknown: no shipped software or published source depends on it** ([dg](../dg/README.md#buffer-swap-and-retrace-wait) lists the routes tried); a read-back of the table after known modes, or the chip's own description, would settle it |
| 0x80 | swap control (`FM_SWAP_CNTRL_REG`, 2 bits): the kernel writes 2 once per matching buffer when a swap completes and goes on to validate the buffer without reading anything back or waiting on the chip; the firmware's bit 0 triggers the XMAP clock write and the swap-ready write. The firmware leaves bit 1 set at start-up and the kernel's value 2 is that bit alone, so bit 1 is probably the swap pulse (**inferred**); what it does inside the chip is **unknown**: no shipped software reads a result of it; would be settled by the chip's own description. The registers file grades the two-bit field `strobe` established; that covers its position and width, not what either bit does inside the chip |
| 0x81-0x8a | ten swap slots, one per channel slot (n = 0-7 at 0x81-0x88, 6 bits each); the display-mode token writes its display id to every slot whose bound window id equals the token's first word (`dgUpdateFMDidSwapTable`); 0x89 and 0x8a are the option-board slots. **Established:** the firmware's slot loop runs ten times (`dgUpdateFMDidSwapTable` 0x0c0101c0-0x0c010228, bound 10 at 0x0c010224) and the chip has ten `do_swap` pins, so all ten slots exist on a board; the register definition lists all ten. That 0x89 and 0x8a serve the option channels is **inferred** (the loop's table is indexed by channel slot, and the option channels come after the eight VOCs) |
| 0x8b | input sync source bits 21-20, board reset ratio bit 22, encoder window x0 and x1 as 1023 minus the value in bits 9-0 and 19-10, written with 0x8e |
| 0x8c | image-processor display-id range word. The diagnostic's wrapper writes 0x1040: bits 6-0 = 64 and bits 12-7 = 32, which are the lengths of the two tables it defines for the image processor, the normal table of 64 entries from bus 0x00 and the overlay table of 32 entries from bus 0x40 (`TEST_fmdid` and `TEST_fmovdid` write exactly those ranges). So bits 6-0 give the normal table size and bits 12-7 the overlay size (**inferred** from the sizes matching; what the chip does with them is **unknown**); the wrapper's other two fields (bits 18-13 and 23-19) it writes as 0 and are **unknown**; nothing reads the register |
| 0x8d | status: bit 3 is read as set while a display-id table is still loading (the registers file calls the field `shifting`, after the diagnostic's own routine `fmDidLoadShifting`, which a diagnostic test named DMA polls up to 300 times; the name is the diagnostic's, and the chip has no DMA channel, see [DMA and descriptors](#dma-and-descriptors)). The diagnostic's two table tests also write 2 to it between writing a table and reading it back and 0 afterwards; what those writes do is **unknown**. Other bits **unknown: no shipped software or published source depends on them**; would be settled by the chip's own description |
| 0x8e | master clock select bit 23 (the registers file calls it `internal`), encoder window y0 and y1, bits 22-20 a field that the encoder-letterbox routine sets to 2 and no code reads; meaning **unknown** (would be settled by the chip's own description, or a letterboxed encoder output compared with the field's value) |
| 0x8f | interrupt state: the get-interrupt-state request writes 0 after replying (**inferred** an acknowledge) |
| 0x90 | raster-board configuration: write bits 7-5 (0 four boards, 1 two, 3 one) and bits 4-0 (0, 1 or 2 from the scan-chain-detected option); read bits 10-8 (`stuffing` in the registers file) give 0 four boards, 1 two, 3 or 5 one, 7 none; the registers file names bits 4-0 `option`. **Established** (`dgGetNumRMs` 0x0c010d74, `dgSetNumRMs` 0x0c010dd0): the firmware treats read codes 3 and 5 alike as one board and never writes 5; codes 2, 4 and 6 read back as invalid (-1). `dgSetNumRMs` takes a board count, not a code: 1, 2 or 4 boards write 3, 1 or 0. A two-board call writes 0 when the read already reports two (the test at 0x0c010f58). Count 0 keeps the count the read reports; an invalid or none read then prints a message and writes one board. Any other count prints a message and writes one board. The call stores a whole word with only bits 7-5 set, so it writes 0 to bits 4-0 (0x0c010e8c-0x0c010eb4). Its one caller is `DoDGRqstFetal` (count 0, at 0x0c008d50), which writes the option back into bits 4-0 later in the same request (0x0c0093dc-0x0c00940c). Which of 3 and 5 the hardware returns for one board is **unknown**; would be settled by the chip's description or a read on a one-board pipe |

**Read-back.** Several of these registers are read as well as written. **Established:** the firmware reads 0x80, 0x8b and 0x8e before rewriting them (`DoDGRqstFetal` 0x0c00942c, `DoDGRqstInputSync` 0x0c011494, `DoDGRqstMasterClockSelect` 0x0c004cec), and reads 0x90 ([access table](../../software/ucode/dg_access.tsv)). **Established from software:** the diagnostic's register test (`TEST_fmreg`, `irsaudit` 6.5.30m at 0x100684a8, table at 0x101ffd40) expects the written bits back from 0x80 (mask 3), 0x81-0x88 (mask 0x3f) and 0x8b (mask 0x7fffff); it does not test 0x89 or 0x8a. Its bus test (`TEST_fmvcbus`, 0x100688a8) walks a one and then a zero through bits 7-0 of 0x8b and compares the whole 32-bit word, so it expects bits 31-8 to read 0 after an 8-bit value is written. The registers file marks 0x80, 0x81-0x8a, 0x8b and 0x8e `w`, but a model has to return the stored value at the addresses read above (no read of 0x89 or 0x8a was found).

The read codes at 0x90 differ from the write codes at XMAP register 0xb (0, 1, 2 for 1, 2, 4 boards); they are different registers. Per-register roles with the evidence: [command-table.md](../../formats/token/command-table.md#62-address-map-by-family), [DG.h](../dg/DG.h).

## Start-up values

**Established** (`DoDGRqstFetal` 0x0c008cb0; [dg start-up values](../dg/behaviour.md#reset-values-and-power-up-state)): the firmware writes 0x20 to the mode table at 0x00-0x3f and 0 to 0x40-0x5f, leaves the swap control with bit 0 clear and bit 1 set, and replaces 0x90 bits 4-0 with 0, 1 or 2. The same request first calls `dgSetNumRMs` with count 0 (0x0c008d50), which writes the raster-board code and 0 to bits 4-0, before the option is put there (see the register map). The ARM then runs the stored combination, whose commands write 0x8b, 0x8e and the swap slots ([bring-up](../dg/behaviour.md#bring-up-sequence)). **Unknown: the chip's power-on state before the first write** (no shipped software or published source depends on it; a Library search found no description of the part).

## Interrupts

**Established.** The bridge takes the per-VOC interrupts `voc_intr_l` and the two interrupts `int1` and `int2` and presents them as the net `vc_int1_l`, `vc_int2_l` and `vint[2]` to the host-interface chip. The firmware's `dgGetInterruptState` reads 0x90, the master VOC's status and the OR of the other present VOCs' status, and `DoDGRqstGetDGInterruptState` writes 0 to 0x8f after replying. No firmware code arms an interrupt on `fm0` ([dg Interrupts](../dg/README.md#interrupts)). What `int1` and `int2` report is **unknown: no shipped software or published source depends on it**; routes tried: the kernel handlers, the firmware, `irsaudit`'s video tests and the netlists. Would be settled by the chip's own description or by reading 0x90 and the VOC status words while forcing each cause.

## Words and byte order

**Established.** 32-bit words addressed by word; fields numbered by bit. The two window coordinates are stored as 1023 minus the value. Nothing on the board swaps bytes ([dg byte order](../dg/behaviour.md#byte-order)). The host reaches the chip over the 8-bit video-controller bus (`dg4_dat[8]`); software handles whole 32-bit words and never sees the transfers (the firmware loads and stores them in its [display-bus window](../dg/README.md#the-firmwares-display-bus-window); the diagnostic's `vcWrite` 0x1014071c and `vcRead` 0x10140bac use `HH_VC_ADDRESS` and `HH_VC_DATA` or send the access through the command stream). **Unknown:** how many 8-bit transfers carry a word and in what order; the netlists give pins only and the diagnostic's bus test walks bits 7-0 of one register, so it would be settled by the host-interface or frame-manager chip's description. The byte-lane and `SYS_END` account is in [XG byte order](../xg/README.md#byte-order-lanes-and-sys_end), and the little-endian question stays open as [dg byte order](../dg/behaviour.md#byte-order) has it.

## Error behaviour

**Unknown:** what the chip does with a write to an unlisted address or an out-of-range value. The firmware's bus-write request (`DoDGRqstVCWrite`) has no range check, so any address can be written; nothing reads back a refusal. Would be settled by a published description of the part. The only error path the software shows is the diagnostic's display-id shift check polling 0x8d bit 3.

## Timing and ordering

**Established.** Swap strobe and swap-slot writes come from the engine in stream order, behind the commands drawn before them ([dg ordering](../dg/behaviour.md#timing-and-ordering)). `dgUpdateFMDidSwapTable` records, for each of ten slots, the display-mode index when the n-th recorded drawable word equals its argument, so a swap names the drawable through the table and not through a register ([swap-ready page](../dg/swap-ready-and-swap-barrier.md)). The window coordinates in 0x8b and 0x8e are written as a pair: each is a read-modify-write at the moment the request runs, with delay loops around it and no wait for a frame, swap or acknowledge (`dgEncoderOutputLetterbox` 0x0c010230), so the software expects them to take effect at the write. Whether the chip applies them at once, at the next frame or at a swap is **unknown**; the input-sync and reset-ratio writes (0x8b bits 22-20) follow the same pattern. Would be settled by the chip's own description.

## Revision differences

**Established.** The swap-ready write goes to 0x1920 on board type 0 and to 0x8001 otherwise; the XMAP clock select goes to 0x1900 or 0x8000 the same way; 0x90's bits 4-0 come from the scan-chain-detected DG4 option ([dg revisions](../dg/behaviour.md#revision-differences)). **Established** (scan-chain tables, [arm1_scan_tables.md](../../software/ucode/arm1_scan_tables.md)): the firmware knows one frame-manager description, `fm2_chip_type` (chip code 0x22), and every DG4 and DG5, 2-VOC and 8-VOC, chain places that one; there is no `fm1` description, and the "2" is not a revision mark the firmware tells apart. Unlike the head and bridge chips (`hip1`/`hip2`) and the raster chips (`pg2`/`pg2b`), no frame-manager revision is distinguishable from software.

## Software expectations

The kernel writes 2 to 0x80 when a swap completes ([Buffer swap and retrace wait](../dg/README.md#buffer-swap-and-retrace-wait)); the firmware's `SWAP_CNTRL`, `DISPMODE`, `DPLEX_SWAP` and `X_LOADXMAP_DID` handlers write 0x80, the mode table, 0xe500 and the XMAP; `irsaudit` reads 0x8d and 0x90, writes 0x8c, 0x8d and the mode table, and writes and reads back 0x80, 0x81-0x88 and 0x8b ([register map](#register-map), [irsaudit](../../software/diags/irsaudit.md)).

## DMA and descriptors

No register in the file is an address, length or list pointer, and no firmware or kernel path starts a transfer through this chip. The host reaches it over the 8-bit video-controller bus (`dg4_dat[8]`, `dg4_rw`), and the chip turns each access into one local-bus cycle (`loc_add[16]`, `loc_dat[32]`, `loc_req_l`, `loc_rw`, `loc_clk`): it is the board's local-bus master for that access, not a data mover (**inferred** from the netlist pin list and the register-write paths in [dg](../dg/README.md); the netlist shows pins, not behaviour). Colour maps, cursor images and format tables reach the other chips as streams of register writes ([xmap](../xmap/README.md), [dac](../dac/README.md#ports-and-addresses)). The per-VOC `req`, `req_ack` and `vidreq_i_voc` lines are a request and acknowledge handshake the chip passes through ([board wiring](#board-wiring)). Whether the chip arbitrates between several simultaneous VOC requests beyond that pass-through is **unknown: no shipped software or published source depends on it**; would be settled by the chip's own description or the DG board schematic (neither is held).

## Board wiring

**Established** (netlist `dg4_2voc`, `fm0` pins). `dg4_dat[8]` and `dg4_rw` from the host-interface chip's video-controller bus; `loc_add[16]`, `loc_dat[32]`, `loc_req_l`, `loc_rw` and `loc_clk` to the board's chips; chip selects `voc_sel_l[9]`, `xmap_sel_l`, `vdac_sel_l[8]`, `gdac_sel_l[5]`, `enc_sel_l`, `fast_sel_l`; the swap handshake `do_swap[10]`, `swap_rdy_in`, `swap_rdy_out`; the video request handshake `req[10]`, `req_ack[10]`, `vidreq_i_voc[10]`; frame-buffer clocks and syncs `fb_clk`, `fb_hsync`, `fb_vsync`, `fb_oe[4]`; image-processor `imp_clk` and `impreg_load`; configuration `config[3]`, `rmpres[3]`, `sync_sel[3]`, `pal_ntsc_sel`; interrupts `int1`, `int2`, `voc_intr_l`. The pin-to-bit binding of `rmpres` and `config` to 0x90 is **inferred**: `rmpres[3]` to the three read bits 10-8 and `config[3]` to the three written bits 7-5, from the equal widths and from the one being read and the other written (`dgGetNumRMs`, `dgSetNumRMs`); the netlist lists pins without bit order, so the order inside each group is **unknown**, and a schematic would settle it. Full board account: [dg board wiring](../dg/behaviour.md#board-wiring), [far side of the port](../dg/README.md#the-far-side-of-the-video-controller-port).


## Used by

- [Display generator: how the kernel driver reaches it](../dg/README.md)
- [Swap-ready, framelock and the swap barrier](../dg/swap-ready-and-swap-barrier.md)
- [Display-generator requests one by one](../../software/ucode/dg_requests.md)
- [ARM firmware (arm1.u) functions and data, one entry per symbol](../../software/ucode/arm1_functions.md)

## Cold read

Last read at e67353d017f2 on 2026-12-24: 2 gaps fixed, 13 hardware-only, 1 model approximations listed below.

- Mode table: QEMU's KONA engine (sgi-origami d21ddde88792, engine pinned at 9cfac1c725a9) uses the X server's mode-byte fields with the XMAP display-id entry to choose the window kind; what the hardware does with each bit is unknown.
