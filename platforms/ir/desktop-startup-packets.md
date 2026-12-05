# From a started ARM to the first desktop fill: the packets in order

The list a non-IRIX driver follows after it has loaded the firmware, with the words of each packet, which of them IRIX's kernel sends for the X server, and what no shipped software sets up at all. It answers the Windows NT driver design's request for the start-up sequence (buffer configuration, frame-buffer request, colour-map and gamma contents, entry for display id 0). Most of the sequence was already read; this page puts it in one order, adds three facts, corrects one earlier statement and says what stays unknown. The step-by-step reading is in [non-irix-driver.md](non-irix-driver.md#6-from-a-freshly-started-arm-to-the-first-fill); this page does not repeat its derivations.

Labels are **established** (read in full, with address), **inferred** (reasoning given) or **unknown** (routes tried, and what would settle it). IRIX 6.5.30m, one InfiniteReality2 pipe on an IP27 host, unless a row says otherwise. No hardware was read and nothing here was run on a pipe.

## Short answer

| The design's question | Answer | Label |
|---|---|---|
| Buffer-configuration words for the managing context | There are none for the desktop. `HP_BUFFER_CONFIG` (token 1) and `HP_PACK` (2) are sent by the OpenGL library once per GL context ([opengl.md](../../software/opengl/opengl.md#buffer-configuration-kona_writeconfig-kona_readconfig)); `kon_InitHW` and the fill and paint paths read never send them. The desktop's pixel mode comes from the `X_INIT` depth word, the stored combination and the 13 `X_LOADGC` words | established for the library's sender; inferred that the X server sends none anywhere (the fill, paint and start-up paths read are not the whole module) |
| The frame-buffer set-up request | The firmware sends it itself before it reads a host token (1280 x 1024, depth word -1), from the built-in stream or the stored combination ([devices/dg](../../devices/dg/README.md#the-firmwares-own-stream-for-one-pipe)). A driver sends it only to change the managed area | established |
| Identity colour map | None is loaded at start-up. The X server loads one entry: entry 0 of display id 0's colour map, to black | established |
| Identity gamma | Nothing in `arm1.u` branches to `arm_x_loadgamma`, and display request 75 only records three state words ([below](#gamma)), so the firmware is not seen loading the gamma RAM. The X server's own identity test is that each of the three 4096-entry tables holds its index (0 to 4095) | established for both readings; inferred that the firmware loads nothing (a store by an unnamed routine is not excluded); the power-up contents of the gamma RAM are **unknown** |
| Entry for display id 0 | The word `0x16003c` with mode byte `0x8` from the server's compiled-in table, sent as part of the 96-id replay. The textport's own entry is `0x80050` and is overwritten by the replay | established |
| Which packets the kernel adds | `PIPE_SETUP`, `RDATA_SETUP`, `GETCONFIG` and the display-mode packet; the X server cannot be left to send them | established for the first three, inferred for the display-mode path of request 1017 |

## The packets

Token numbers are the pipe's. Words are payload words after the token, in wire order. "Plain stream" framing is the one in [command-cut-short.md](command-cut-short.md#1-how-the-pipe-finds-the-end-of-a-command). Steps 1 to 3 are register stores, not packets, and are in [non-irix-driver.md](non-irix-driver.md#1-loading-the-arm-firmware).

| Step | Sender | Packet and words | Label |
|---|---|---|---|
| 1 | kernel attach | widget set-up and `HH_RESET` pulse, map RAM filled ([xg](../../devices/xg/README.md#pipe-reset-konainitialize-and-the-credit-wait-path)) | established |
| 2 | `gfxinit` | firmware load: four files, directory last, then `HH_ARM_UNSTALL` | established |
| 3 | firmware | `init` runs `dgAutoInit` (frame buffer, gamma state, formats, channel enables), waits for the engines, then reads host tokens; commands written earlier queue in the FIFO | established |
| 4 | kernel `KONAstart` | `PIPE_SETUP` 0x1f1: three words, the event page's address pair (pipe state +2592 and +2596) and 0x4000 | established ([kernel.md](../../software/kernel/kernel.md)) |
| 5 | `gfxinit` | `RDATA_SETUP` 0x1f2: `A >> 12`, `(A & 0xfff) \| 0x9000`, 16384 for a mapped 16 KiB page `A`; then `GETCONFIG` 0x1e9: one word, 0. The reply is a count word 0x1de and 478 words ([section 7](non-irix-driver.md#7-reading-the-board-configuration)) | established |
| 6 | X server `kon_InitHW` | `X_INIT` 0x128: screen width, screen height, the pipe's depth word (the board record's depth class). The pipe answers through the return page with a count of 3, then width, height and depth, and the server waits for the page's first word to go non-zero | established |
| 7 | X server, for each of the 96 display ids | the kernel's display-mode request 1017 with the cached `hwd` and `hwi` words, then `X_LOADXMAP_DID` 0x132: the id, then `((base << 7) & 0xffff80) \| (((planes - 1) & 0xf) << 3) \| (grey << 1) \| (luminance << 2)`. The cached values are the compiled-in table of [non-irix-driver.md](non-irix-driver.md#6-from-a-freshly-started-arm-to-the-first-fill) (id 0 is `0x16003c`, mode byte 0x8; ids 1 to 5 are the same shape with bases 0x2d00 to 0x3100; 6 to 8 are 12-plane; id 63 is `0x140808`, mode 0x1; 64 and 65 are overlays) | established; **inferred** that request 1017 reaches the `DISPMODE` packet (0x1e6: 0, id, mode byte) that [devices/dg](../../devices/dg/README.md#buffer-swap-and-retrace-wait) gives for the sibling display-mode ioctl |
| 8 | X server | `X_LOADCMAP` 0x12e: 0x2c00 (id 0's colour-map base), 1, 0: entry 0 black | established |
| 9 | X server, when a window first takes an id | `X_LOADXMAP_DID` for the window's mode (`konValidateMode`), a colour-map install when its colour map is installed, and the display-id paint of [display-id-painting.md](display-id-painting.md) | established |
| 10 | first fill | `X_LOADCLIP` 0x12b: 1, 0, 0, width, height; `X_LOADPOS` 0x12a: 0, 0, width, height; `X_LOADGC` 0x129: the 13 words of [x-state-words.md](x-state-words.md); `X_BOX` 0x154: two words, (x1, y1) then (x2, y2) | established; the box edge rule is open ([questions](../../questions/README.md), high-edge rule of `X_BOX` and `X_RECT`) |

### Gamma

`arm1.u` has no call to `arm_x_loadgamma` (0x0c03d6fc): the listing holds the label and no branch-and-link to it, so the handler runs only when a host token selects it. **Established** that no call or branch to it exists in the listing. The only other routines with gamma in their names are display requests 15, 16, 75 and 76, which store a map index and three state words and write no table (**established**); that no unnamed routine stores to the gamma RAM was not searched for, so "the firmware loads no gamma" is **inferred**. The built-in start-up stream sends request 75 with the word `0x3fd9999a` three times: **inferred** to be the single-precision float 1.7 for each colour, from the width of the word, the module's use of the same constant in `xsetmon` and the combination files' stored gamma of 1.7; the request itself records it and nothing in the firmware reads it back. So after the start-up the gamma RAM holds whatever the board powers up with, and the desktop shows pixel values unchanged only if the driver loads the tables.

The identity the IRIX server looks for: `konReloadAllGammas` ([opengl.md](../../software/opengl/opengl.md#konreloadallgammas)) loads three 4096-entry tables per map and marks the map an identity ramp when its blue table reads 0 to 4095 in order (**established** for the test, which looks at blue only). A driver that loads entry `i` with value `i` in all three tables, through the first form of `X_LOADGAMMA` with the address and page words of [command-table.md section 7.3](../../formats/token/command-table.md#73-gamma-address-written-to-0x118-before-gamma-data), is loading what the server calls identity. That this is unity at the video-output chips is **inferred**: the 12-bit output is truncated to its top 8 bits there ([dac](../../devices/dac/display-chain-rounding.md)).

**Correction.** [non-irix-driver.md section 6](non-irix-driver.md#6-from-a-freshly-started-arm-to-the-first-fill) says the initial gamma comes from the combination's gamma maps. The stream and the stored-combination loader send display requests only, and the requests store no table, so the firmware does not supply initial gamma contents. The section is corrected in this change.

## What a driver must still decide

| Question | State | What would settle it |
|---|---|---|
| Which words step 10's graphics-context template takes on a Reality (IR, IR2) pipe | the template of [x-state-words.md](x-state-words.md) was produced with the visual flag words of the `imp8` and `imp8c` tables, the sets IR3 and IR4 use. Whether the `imp9` table, which Reality uses, carries the same flag words was not compared. **Unknown** for IR and IR2; established for the sets read | the `imp9` tables in `konavis.so` read for their 24-plane and 8-plane flag words |
| Whether the colour map takes part for a 24-plane window, or only the gamma | the mode byte's bit 2 ("RGB below 24 bits") is set for narrower RGB and clear at 24 bits ([opengl.md](../../software/opengl/opengl.md#display-modes-x_loadxmap_did-and-rrm_loaddisplaymode-1017)); what the XMAP does with it stays unknown there | the XMAP data path, or a read-back of a 24-plane window under two colour-map contents |
| Which display id the root window takes | `FindBestID` is read ([opengl.md](../../software/opengl/opengl.md#the-display-id-allocator)): it prefers a shared id of matching modes, else a matching id, else the colour map's own id. The server's `cmapDID` choice for the default colormap was not read | `cmapDID` and the colormap slot allocator behind `nfbInstallHWColormap` |
| Whether step 7's replay is needed if nothing else sets an id | nothing in the module skips it | a run against a model of the XMAP |
| Which display-request set gives an 8-bit or 24-bit desktop on another size | not a packet: the managed area and depth class come from display request 8, which the firmware sends itself. Changing them needs the combination loader of [devices/dg](../../devices/dg/README.md#loading-a-combination-channel) | see [framebuffer-depth-and-visuals.md](framebuffer-depth-and-visuals.md) |

## Routes tried

The committed listings and pages for `kona.so`, `konal.so`, `konad.so`, `konas.so`, `arm1.u`, `gfxinit` and the kernel archives, and Library queries by file and symbol name, which found IRIX documentation PDFs and vendor-source headers and no description of the start-up (a full-text query of the whole Library was incomplete: its mail backend was down). The IRIX source tree read holds only the PROM's textport start-up for the Everest hosts and the kernel's widget constants; neither says anything about the desktop sequence.
