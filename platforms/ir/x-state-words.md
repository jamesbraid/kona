# The X_LOADGC and X_PIX_SETUP words for a plain 8-bit and a 24-bit visual

The 13 graphics-context words (token 0x129) and 7 pixel set-up words (token 0x136) the X server sends for a plain 8-bit and a 24-bit visual, what each means, and how a driver that is not IRIX builds them for its own drawing state. It answers one question from the NT design and completes the part of [non-irix-driver.md](non-irix-driver.md#3-x-pixel-grammar) that said the words could only be replayed. The field-by-field register layouts are already in [command-table.md](../../formats/token/command-table.md#78-x-graphics-context-load-token-0x129-thirteen-words-and-its-companion-loads); this page adds the values and the rules that produce them.

Ratings follow [AGENTS.md](../../AGENTS.md): established, observed, software expectation, inferred, approximation, unknown. No hardware was read.

## How the values were obtained

The words are produced by shipped code, so the code was run rather than transcribed. [tools/x_state_words.py](../../tools/x_state_words.py) maps `kona.so`, `konal.so`, `konad.so` or `konas.so` (IRIX 6.5.30m, `usr/lib/X11/dyDDX/`) into an emulator, calls `kon_loadPixmapGC` (`kona.so` 0x501690) with the arguments `konDrawImage` (0x552f40) passes, and prints the stores into the FIFO; with `--gc` it calls `kon_parseGC` (`kona.so` 0x537a80), which `konValidateWindowGC` (0x553d40) calls to build a solid-fill context. Nothing is stubbed except `bzero`. The tool reads the 6.5.30 overlay-media builds (`konal.so` sha256 `c57b4f11...`), which are not byte-identical to the installed `konal.so` that [devices/dg/README.md](../../devices/dg/README.md) names (`37c26ff4...`); the function offsets in the tool are for the media builds, and the installed build was not run. **Established:** all four modules print the same 13 + 7 payload words for both visuals (`konal`, `konad` and `konas` put the token word in the stream first, `kona` stores to FIFO + 32 x token). The 24-bit write path was also read by hand in the `kona.so` listing and agrees. The colour and plane-mask formulas below were checked against the emulated function on random inputs (40 colours, 20 plane masks) with no mismatch.

`konDrawImage` calls the loader as `kon_loadPixmapGC(alu, planemask, kind, flags, buffer, 1, width, height, bit offset, drawable, fifo)` (**established**: the call follows the 0x8000-byte DMA test in `konDrawImage`): `alu` is the X raster op (**inferred** from its use: it becomes the logic-op code in `bl`), `kind` is 0 for an image write and carries 0x10 when the band goes by DMA, `flags` is the window's visual flag word (word +8 of the visual's 20-byte record, copied into the window private at +20 by `konValidateWindowPriv` 0x448120), `buffer` is 1 unless the window is double-buffered (then 2 or 3), `drawable` supplies the depth byte (`+2`), `fifo` is the command pointer. The 20-byte records are in `konavis.so`; the two visuals here are

| Visual | flag word | in the tables |
|---|---|---|
| 8 planes, any class (PseudoColor is the usual one) | `0x01020001` | the six `imp8` and `imp8c` tables |
| 24 planes TrueColor, 8 bits per component | `0x20002001`; `0x20082001` is a second entry whose bit `0x80000` makes the draw-buffer field of `op` 5 | the six `imp8` and `imp8c` tables |

Other main-plane words exist (`0x01120001` 8 bit, `0x02020001` 12 bit, `0x10030001` 16-bit gray, `0x80006001` 30-bit RGB10, `0x4000a001` 24-bit DirectColor); the tool prints any of them. Overlay, underlay and popup planes (low nibble 2, 4 or 8) take other branches and are not covered.

## The words

Window not double-buffered, alu copy (3), all planes writable, a 16 x 16 transfer at bit offset 0. Payload words, in wire order.

| X_LOADGC word | name | 24-bit RGB (`0x20002001`) | 8-bit (`0x01020001`) | meaning |
|---|---|---|---|---|
| 0 | `fg_h` | 0 (the pixmap loader), else the colour | 0, else the colour | foreground colour, high half |
| 1 | `fg_l` | 0 | 0 | foreground colour, low half |
| 2 | `bg_h` | 0 | 0 | background colour, high half |
| 3 | `bg_l` | 0 | 0 | background colour, low half |
| 4 | `wmask0` | `0xffffff` | `0xf00fff` | plane write mask, red 11:0 and green 23:12 |
| 5 | `wmask1` | `0xffffff` | `0` | plane write mask, blue 11:0 and alpha 23:12 |
| 6 | `cfg` | `0x2804` | `0x180c` | colour format bits 5:2 (1 = RGBA12, 3 = CI16), read format bits 13:11 (5 and 3) |
| 7 | `op` | `0x60001` | `0x40001` | draw buffer 3:0 (1), read-back format 17:14 (8 and 0), read base 23:18 (1) |
| 8 | `addr` | 1 | 1 | colour base address, the first 6-bit field |
| 9 | `bl` | 6 | 6 | logic-op code in bits 4:1: 3, copy |
| 10 | `ifmt` | 8 | 5 | bus pixel-format code: 8 RGBA8, 5 I16 |
| 11 | `colfmt` | 0 | 1 | luminance-alpha colour flag for the texture filter |
| 12 | `pixfmt` | 0 | 1 | luminance-alpha pixel flag |

| X_PIX_SETUP word | name | write (kind 0) 24 / 8-bit | copy (kind 1) | read (kind 2) | meaning |
|---|---|---|---|---|---|
| 0 | `kind` | 0 / 0 | 1 | 2 | transfer kind in 3:0; bit 4 set means the rows come by DMA (**inferred**) |
| 1 | `src` | 2 / 0 | 2 / 1 | 2 / 1 | engine pixel-output module: source pixel is 1, 2, 4 or 8 bytes for 0 to 3 |
| 2 | `dst` | 2 / 1 | 2 / 1 | 2 / 0 | destination size code: 0 8-bit, 1 16-bit, 2 32-bit conversion |
| 3 | `shift` | 8 / 8 | 0 | -8 (`0xfffffff8`) / 8 | source shift handed to the engine set-up |
| 4 | `width` | pixels | | | transfer width |
| 5 | `height` | rows | | | transfer height |
| 6 | `bitoffset` | bit offset of the first pixel in the host row (0 for aligned data) | | | |

So a 24-bit image write is `0, 2, 2, 8, w, h, 0` and an 8-bit image write `0, 0, 1, 8, w, h, 0`. All of this is **established** as what the shipped code emits; the meaning column is as graded in [command-table.md](../../formats/token/command-table.md#79-x-pixel-packings-set-up-write-read-copy-and-finish) (registers established, a few bit roles inferred).

**Colour words for a solid fill (`kon_parseGC`, window not double-buffered).** **Established**, checked on random inputs:

- 24-bit: the colour is the pixel value with red in bits 23:16, green in 15:8 and blue in 7:0. With `rep(c) = (c << 4) | (c >> 4)` for an 8-bit component, `fg_h = rep(R) << 8 | (rep(G) >> 5) & 0x7f` and `fg_l = rep(B) << 14 | (rep(G) & 0x1f) << 27 | 0x1ffe`. So white is `0xfff7f`, `0xfbffdffe`; black is 0, `0x1ffe`. The background words are packed the same way. The constant `0x1ffe` fills bits 12:1 of the low word (**inferred:** alpha 1.0; no shipped code names the field).
- 8-bit: `fg_h = index << 12`, `fg_l = 0x1ffe`; the background the same.
- Plane mask: 24-bit `wmask0 = rep(R) | rep(G) << 12`, `wmask1 = rep(B) | 0xfff000`, so alpha is always writable. 8-bit `wmask0 = 0xf00000 | (mask8 << 4) | 0xf`, `wmask1 = 0`. For the pixmap loader these are computed from its plane-mask argument the same way.

**The solid-fill words and the pixmap words agree.** `kon_parseGC` takes the draw buffer and read buffer as its third and fourth arguments (`konValidateWindowGC` passes 1 and 1, or 2 where the window's double-buffer private says so; **established**, the tail of that function). With 1 and 1 its `cfg`, `op`, `addr`, `bl`, `ifmt`, `colfmt` and `pixfmt` equal the pixmap loader's for both visuals; only words 0 to 3 differ (a pixmap transfer sends zero colours). With other buffer values `op` takes the draw buffer in 3:0 and, for read buffer 1 or 2 (and 3 in the 8-bit set), the read buffer in bits 23:18; in the 24-bit set `cfg` bit 12 is set when the read buffer is 2 (the 8-bit `cfg` has it set already), and a read buffer of 3 changes nothing there. A driver therefore needs one 13-word template per hardware pixel mode.

## What each word depends on

- **On the framebuffer mode, not the X visual:** `cfg` (colour format, read format), `op` (read-back format), `ifmt`, `colfmt`, `pixfmt` and the plane-mask layout say how the pipe stores and reads a pixel in the mode the combination configured (RGBA12, CI16, RGB10 for the 30-bit visual, whose `cfg` is 0 and `ifmt` 9). They must match what the miniport set up.
- **On the transfer:** only `kind`, `width`, `height`, `bitoffset` and, through the table index, `src`, `dst` and `shift`.
- **On the colour:** words 0 to 3, and the plane mask.
- **Constant here:** `addr` 1, `bl` 6 (copy), the draw buffer 1.

**Can another visual's words be used for text?** Not blindly. Words 6, 10, 11 and 12 and the colour packing change with the pixel mode (the 24-bit set against the 8-bit set differs in all of them), and writing CI-format words into an RGBA12 framebuffer, or the reverse, would store pixels in the wrong format. **Inferred:** a *solid fill* only needs words 0 to 9 right for the mode, because `ifmt`, `colfmt` and `pixfmt` select the host-transfer format of a pixel write and the texture-filter flags, which a box does not use; but no shipped code shows a box with the wrong `ifmt`, so a miniport should record the words for its own mode (the NT design's plan) and not borrow.

## What the firmware does with the set-up words

**Established** (`arm_x_pix_setup` 0x0c034ac4 and `X_PixSetupGE` 0x0c035244 read in full, `CompGedReg` 0x0c034bf0 and `CompPixGedReg` 0x0c034cfc read to the register-list code): the handler reads the seven words, keeps width and height at r8 + 0x904 and 0x908 and bit 4 of word 0 at 0x934, and calls `X_PixSetupGE(src, dst, shift)`. For modules 0 to 3 it writes engine control word 0xd with 8, 16 or 32 minus the shift (modules 0, 1, 2) and word 0xe with the shift, picks the converter group by `dst` (0 `cvmg_8`, 1 `cvmg_16`, 2 `cvmg_32`) and the output routine slot (0x16f for `dst` 0 and 1, 0x170 for 2), and writes engine word 0x161 with 0x24, 0x44 or 0x84 by module. So the 24-bit write is a 32-bit source, 32-bit conversion, field width 24 (0xd = 32 - 8), and the 8-bit write is a 1-byte source converted to 16-bit lanes with the index at bits 15:8 (0xd = 8 - 8 = 0, shift 8), which fits the CI16 lane layout the colour format in `cfg` names (**inferred**; the lane offset is the shift in [command-table.md](../../formats/token/command-table.md#78-x-graphics-context-load-token-0x129-thirteen-words-and-its-companion-loads)). `CompGedReg` then computes the distributor's unpacker, reorderer and transfer-unit registers from the source size (1, 2, 4, 8 bytes for modules 0 to 3) and writes them; `CompTF` acts for kinds 1 and 2 and `XSetPacker` (0x0c035830, not re-read for this page) for kind 2 only. The count of pixel words that `X_PIX_WRITE` passes through is in [command-cut-short.md](command-cut-short.md#1-how-the-pipe-finds-the-end-of-a-command).

## Graphics-context words for every visual and plane

**Source and rating.** The X server's graphics-context builders (`kon_parseGC` 0x537a80, `kon_loadGeomGC` 0x52f810, `kon_loadPixmapGC` 0x501690 and `kon_drawDid` 0x4715c0 in `kona.so`; the `konal.so` builders at 0x541d1c-0x542204 and 0x53a058-0x53a438) were evaluated on chosen inputs. The tables are **established** for those builders and **inferred** where noted. Each builder takes the destination window's format word (window private +0x14) and two buffer selectors from its double-buffer private.

**Visual format word, display ID and plane set** (read from the private records of `konSmVisuals_imp8` in `konavis.so`; the visual-to-plane-set meaning is inferred, strongly):

| Visuals | Format word | Display ID | Plane set |
|---|---|---|---|
| 2-plane PseudoColor | 0x1000008 | 0x3f | popup, pixel 0 transparent |
| 2-, 4-, 8-plane PseudoColor, transparent overlay | 0x1000002, 0x2000002, 0x4000002 | 0x40 | overlay, pixel 0 transparent |
| the same, opaque | the above with 0x40000 | 0x41 | overlay |
| 15-bit TrueColor overlay | 0x8002002, 0x8042002 | 0x42, 0x43 | overlay |
| 8-bit classes | 0x1020001 | 0 plus the colour map's number | main, colour index |
| 12-bit classes | 0x2020001, 0x20a0001 | 6 | main, colour index |
| 16-bit StaticGray | 0x10030001, 0x100b0001 | 9 | main, colour index |
| 24-bit TrueColor | 0x20002001, 0x20082001 | 0xa | main, RGB |
| 24-bit DirectColor | 0x4000a001 | 0xb | main, RGB |
| 30-bit TrueColor | 0x80006001, 0x80086001 | 0xc | main, RGB |

The server's overlay-visual property lists the overlay and popup visuals (IDs 0x20-0x28, 0x2f-0x32, 0x47, 0x48 on the pipe examined); its opaque entries are those whose format word has bit 0x40000. The property orders popup over overlay over main, with pixel 0 transparent for the popup and the transparent overlay visuals.

**Colour words** (established for every format above). Read C = fg_h << 32 | fg_l as four 13-bit fields, each a 12-bit value above a zero bit: field k = (C >> (13k + 1)) & 0xfff. Field 3 is red (fg_h bits 19:8), field 2 green (fg_h 6:0 and fg_l 31:27), field 1 blue (fg_l 25:14), field 0 alpha (fg_l 12:1), which every colour form writes as 0xfff (the 0x1ffe). Words 2 and 3 carry the background the same way.

| Format | Value | Write mask (word 4, word 5) |
|---|---|---|
| main colour index, depth d | v = p << (16-d); fg_h = (v & 0xfff0) << 4 \| (v & 0xf) << 3 | m = pm << (16-d) \| ((1 << (16-d)) - 1); word 4 = (m >> 4) & 0xfff \| (m & 0xf) << 20; word 5 = 0 |
| overlay index | v = p, packed the same | m = pm \| (0xffff & ~((1 << d) - 1)), packed the same |
| popup index | v = p, packed the same | word 4 = (pm & 3) << 20 |
| 15-bit overlay | v = p << 1 \| 1, packed the same | m = pm << 1 \| 1, packed the same |
| 24-bit TrueColor | each byte b to b << 4 \| b >> 4 in fields 3, 2, 1 | word 4 = green << 12 \| red; word 5 = 0xfff000 \| blue |
| 24-bit DirectColor | each byte to b << 4 | each mask byte to m << 4 |
| 30-bit TrueColor | each 10-bit component to c << 2 \| c >> 8 (red 29:20, green 19:10, blue 9:0) | each mask component widened the same way; word 4 = green << 12 \| red, word 5 = 0xfff000 \| blue |

A colour index is recoverable as v = (fg_h >> 4) & 0xfff0 \| (fg_h >> 3) & 0xf, its mask as m = (w4 & 0xfff) << 4 \| (w4 >> 20) & 0xf. The mask covers the fill bits below a main-plane index and the bits above an overlay index, so a write clears them. Word 4 bit 31 is set for FillOpaqueStippled, and for FillTiled when the GC private holds a tile at +0x88 (0x539818-0x539874). The glyph form of a 30-bit GC stores +0x24 = 0xfff0 with blue's widened bits 11:8 and +0x28 = blue's bits 7:0 in 31:24, green in 23:12 and red in 11:0, the same as the 24-bit TrueColor glyph layout.

**The other words** (established by running each builder). cfg is shown for `kon_parseGC`, `kon_loadGeomGC`, `kon_loadPixmapGC`:

| Target | cfg | op | addr | ifmt | colfmt, pixfmt |
|---|---|---|---|---|---|
| main colour index | 0x180c, 0xc, 0x180c | 0x40001 | 1 | 5 | 1, 1 |
| main 24-bit RGB | 0x2804, 0x4, 0x2804 | 0x60001 | 1 | 8 | 0, 0 |
| main 30-bit RGB | 0, 0, 0 | 0x64001 | 1 | 9 | 0, 0 |
| overlay index | 0x182c, 0x2c, 0x102c | 1 | 0 | 5 | 1, 1 |
| 15-bit overlay | 0x1828, 0x28, 0x1028 | 1 | 0 | 5 | 1, 1 |
| popup | 0x1820, 0x20, 0x1020 (image writes) or 0x1008 (copies and reads) | 1; 0x10001 with 0x1008 | 0 | 5 | 1, 1 |
| display IDs (`kon_drawDid`) | 8 | 1 | 0 | 0 | 1, 1 |

- `kon_loadGeomGC` sends ifmt 0 and takes its sixth argument as op (1 for overlay and popup callers seen). The 30-bit geometry GC is cfg 0, op 1, ifmt 0; the 30-bit glyph GC is op 0x64001, ifmt 0. bl is the X logic function times two (0x5397d4-0x5397f8).
- op bits 1:0 are the first buffer selector and bits 23:18 the second (main planes only). A second selector of 2 turns cfg 0x2804 into 0x3804, and a first selector of 2 turns the overlay's 0x182c into 0x1830. A TrueColor glyph with second selector 2 has cfg 0x3804 and op 0xa0001 or 0xa0002.
- Format bit 0x80000 sets op bit 2: `kon_parseGC` (konal.so 0x542e98-0x542ec0) ORs the buffer selector's two bits, shifted left by 2, into the selector it later places in op bits 1:0, so bits 3:2 repeat bits 1:0 (a 24-bit TrueColor window sends op 0x60005). What the repeat selects: unknown. Which selector value is the front buffer: unknown.
- Inferred: cfg & 0x3c selects the plane set (0xc main colour index, 0x4 main 24-bit RGB, 0x8 display IDs, 0x2c and 0x30 the two overlay buffers, 0x28 15-bit overlay, 0x20 popup), because it agrees across the three builders while bits 13:11 do not. Exceptions: the 30-bit target (cfg 0, told apart by ifmt 9) and the popup pixmap form for copies and reads. What cfg bits 13:11 and the other op bits mean to the pipe: unknown.
- Popup index: `kon_loadPixmapGC` keeps the low nibble of its third argument as an index (0x5016f8-0x501700). Index 0 gives cfg 0x1020, op 1 and word 4 = (pm & 3) << 20 (0x5021b0-0x5021e4). A non-zero index gives cfg 0x1008, op 0x10001 and the mask in word 5. `konDrawImage` passes mode 0 or 0x10, so popup image writes use 0x1020. `konCopyRect` passes 1 (0x542c58) and `konReadImage` 2 (0x4b240c, 0x4b260c), so popup copies and reads use 0x1008, which shares cfg 0x8 with the display-ID GC; op bit 16 and ifmt 5 tell them apart.
- **Both overlay buffers at once.** In `kon_loadGeomGC`'s overlay branch, selector 3 repeats the foreground and background byte in the high byte, builds the mask over both bytes and sets the plane set to 0x28 (konal.so 0x53a1c8-0x53a2fc); selector 1 gives 0x2c, any other value 0x30 (0x53a308-0x53a438). `kon_loadClearGC` (0x52c2e0) sends whole-screen clip and position, then calls `kon_loadGeomGC` with logic function argument 3, mask all ones and colours 0. Its one caller, the routine whose error string is "konClearLayer() not a known layer" (0x4ba37c-0x4ba47c), passes for layer 1 the 8-bit overlay format 0x4000002 (with 0x100000 when a screen-private bit is set) and selector 3, for layer 2 the popup format 0x1000008 and selector 1, for layer 0 the TrueColor format 0x20002001 and 0xf. So `0 0x1ffe 0 0x1ffe 0xf00fff 0 0x28 3 0 6 0 1 1` clears both overlay buffers to index 0, and was seen sent by the X server (observed on a guest run) when an overlay window closed. 0x28 is therefore two forms: this one with selector 3, and the 15-bit overlay's with selector 1. Which byte of the word belongs to which buffer: unknown.
- **15-bit form.** `kon_loadGeomGC` tests format bit 0x2000 before the overlay branch; such a format gets v = p << 1 | 1, m = pm << 1 | 1 and plane set 0x28 whatever its selector (0x53a058-0x53a10c). The always-set bit 0 and its transparency: unknown.
- **Scanout, inferred.** A main-plane pixel shows, for a colour-index display ID with mode n and base B, the colour-map entry at B + (v >> (15 - n)); for a TrueColor ID (0xa, 0xc) its own fields, 8-bit red being field 3 >> 4. Overlay and popup values are separate planes, indexed by their low bits through the maps of IDs 0x40 and 0x41 (bases 0x2a00, 0x2b00) and 0x3f (base 0x2810). The GC words for a transparent and an opaque overlay visual are identical, so how the pipe separates them per pixel is unknown; would be settled by a pipe capture of both overlay kinds drawn with the same index.

## Reading one frame-buffer word (token 0x138 with the word-read GC)

**Sender (established; `kon_loadImpWordGC` konal.so 0x4626a0, kona.so 0x462a10).** For plane selector s the GC words are: foreground and background 0, masks 0xffffff and 0xffffff, cfg 0x1008, op (s << 18) & 0xfc0000 | 0x28001 (word 8 addr = s & 0x3f), bl 6, ifmt 0xa, colfmt 1, pixfmt 1. For selector 0: `0x1008 0x28001 0 6 0xa 1 1` after the four colour words and two masks. The set-up is mode 2 (read), packing 2 and 2, shift 0, width, height, pad 0, so a one-pixel read is `2 2 2 0 1 1 0`, followed by `0x138 x y`. A start-up read of one word at (640, 512) with selector 1 was observed from the shipped X server on a guest. `konReadFBBlock` (kona.so 0x52e460) uses the same GC with its selector and writes the set-up inline; its buffer holds four bytes per pixel, rows dense. `konReadImage` instead calls `kon_loadPixmapGC` with mode 2, sends 0x138 and copies dense rows from the return page at byte 8 (kona.so 0x4b2860-0x4b28e4); it has a second path through ioctl 0x2710 that was not traced.

**Reply decode (established for the reader at konal.so 0x434070-0x435238).** The reader passes selector 1, or 2 when the window private's byte at +2 is 1, and branches on the window format word:

- main colour index (low nibble 1, bit 0x2000 clear): one word. With format bit 0x10000 set, bits 31:24 are a grey level replicated to red, green and blue. Otherwise index = word >> (32 - d) for depth d, looked up in the server's colour map. Bits 15:8 become alpha only when the caller asks for alpha.
- main TrueColor (bit 0x2000 set), bit 0x4000 set: one word, red 31:24, green 23:16, blue 15:8.
- main TrueColor, bit 0x4000 clear: two words, selectors s and s + 1. With the +2 byte 0 (selectors 1 and 2) red, green and blue come from the first word in the same bits and the second is read and unused (0x434830-0x434918). With the byte 1 (selectors 2 and 3) they come from the second word and the first supplies alpha in bits 15:8 (0x434708-0x4347f0). What the byte means: unknown.
- low nibble 2 (16-bit): one read of selector 0 (0x434c44). TrueColor takes five bits each of red, green, blue from bits 31:27, 26:22, 21:17 and bit 16 as the alpha flag (0x434cb4-0x434d0c). Colour index takes the index from bits 31:24, or 23:16 with the +2 byte 1.
- low nibble 8 (overlay): selector 0, a two-bit index in bits 15:14 (0x4352a4).

What the pipe puts in the low bits of each word, and its reply for the other selectors: unknown; would be settled by a capture of a real pipe answering 0x138 for each selector.

## Pipes of board set 2 (IR and IR2, the `imp9` visual table)

Does the sender above apply to the pipes of board set 2, the ones this repository calls Reality (IR and IR2), as against sets 5 and 6 (IR3 and IR4, the `imp8c` table)? **Yes, the same code sends the words, and the 8-bit and 24-bit main-plane words are the same.** What differs is the visual table, the overlay and underlay words, and the display-id layout.

**Same code (established).** All four modules (`kona.so`, `konal.so`, `konad.so`, `konas.so`) carry one `kon_loadPixmapGC` and, in `kona.so`, one `kon_parseGC`. Neither reads the board set. The board set enters the X server only through `konInit`, which picks `konVisualInfo_imp9` for set 2 ([ir4-against-ir3.md](ir4-against-ir3.md#1-the-board-set-number-and-who-reads-it)) and sets bit 4 of the screen record's flag word at +148. The only reader of that bit found is `kon_drawDid` (a scan of every load at +148 followed by a test of bit 1, 2 or 4 in the committed listings finds no other), which chooses the id layout A of [display-id-painting.md](display-id-painting.md#the-thirteen-words). Token 0x129 is routed to the engine in the firmware's token map (`icu_map.tsv`, `mgebi_XLoadGC`), which is one file for every board set.

**The flag words (established, read from the file).** [tools/visual_flag_words.py](../../tools/visual_flag_words.py) reads the 20-byte private record of every row of the three tables in `konavis.so` (6.5.30m, `konVisualInfo_imp8` at 0x42e228, `_imp8c` at 0x444ed0 and `_imp9` at 0x450728; each is four 40-byte entries, one per depth class). In all 213 `imp9` rows the flag word, word +8 of the record, has bit 20 (0x100000) set. In the 481 `imp8` rows and the 490 `imp8c` rows (counted per depth entry; Large and Extra-Large share rows) it is never set. Every `imp9` flag word is, with that bit cleared, a flag word that `imp8` or `imp8c` also has for the same plane count and class. So 8-bit main-plane records read 0x01120001 instead of 0x01020001, 24-bit TrueColor 0x20102001 and 0x20182001 instead of 0x20002001 and 0x20082001, 30-bit 0x80106001 and 0x80186001, and the overlay and underlay records 0x01100002, 0x01140002, 0x02100002, 0x04100002 and the popup 0x01100008 against 0x01000002, 0x01040002, 0x02000002, 0x04000002 and 0x01000008.

**What the extra bit changes (established by running the shipped code).** Running `kon_loadPixmapGC` as above in `kona.so` (and, for the main-plane rows, `konal.so`), with the `imp8c` and the `imp9` flag word of each visual, for a write, a copy and a read (kinds 0, 1 and 2, plane mask 3):

| Visual | `imp8c` flags | `imp9` flags | Result |
|---|---|---|---|
| 8-bit main plane | 0x01020001 | 0x01120001 | the same 13 + 7 words for all three kinds |
| 24-bit TrueColor main plane | 0x20002001 | 0x20102001 | the same 13 + 7 words for all three kinds |
| 2-, 4- and 8-plane overlay or underlay (low nibble 2) | 0x01000002, 0x02000002, 0x04000002 | 0x01100002, 0x02100002, 0x04100002 | `op` (word 7) is 0x00000001 and becomes 0x00010001: bits 17:14, the read-back format code, 0 and 4. All other words equal, for all three kinds |
| 2-plane popup (low nibble 8) | 0x01000008 | 0x01100008 | a write sends the same words. A copy or a read moves the plane mask from word 5 (0x0000000c for mask 3) to word 4 (0x00000c00) and changes the `op` code from 4 (0x00010001) to 0 (0x00000001) |

So the template of this page is valid for IR and IR2 for the two main-plane visuals. The bit has tests in six loaders (`kon_loadPixmapGC`, `kon_parseGC`, `kon_loadNfbBitmapGC`, `kon_loadNfbOpaqueBitmapGC`, `kon_loadCopyWindowGC`, `kon_loadGeomGC`), each of them in the overlay, underlay or popup branch. In `kon_loadPixmapGC` its three tests (a scan of every `0x100000` test in the function) are all in the nibble 2, 4 and 8 branches; the other five loaders were read at the test only, and the same shape is **inferred** for their main-plane branches. The popup difference is the same two-word choice as layouts A and B of the id painter (the id and mask in word 0 and 4, or in 1 and 5), and `imp9` takes the A side in both places: **inferred** to be one hardware difference between set 2 and the later sets. What the read-back format code 4 means is **unknown**; it is a raster-register field ([command-table.md](../../formats/token/command-table.md#78-x-graphics-context-load-token-0x129-thirteen-words-and-its-companion-loads)).

**Other differences in the table.** The `imp9` table has only three depth classes: Small 91 visuals, Medium 67, none for the Large class (entry 2 holds a count of 0), and Extra-Large 55. `konInit` refuses to start for a depth code whose count is 0 ([framebuffer-depth-and-visuals.md](framebuffer-depth-and-visuals.md#the-visual-tables-and-how-a-depth-picks-one)), so a set-2 pipe whose budget lands in the Large class cannot start the X server. That a set-2 pipe's budget cannot land there is not shown (**unknown**; the budget thresholds are the ones of that page).

### Still unknown, and what would settle it

- Whether the engine handler for token 0x129 (`mgebi_XLoadGC`, `ge.u` 0x4cf4 to 0x4d13) or the RM7 and RM6 raster registers differ from the later boards in the fields these words fill: the handler was not read for any dependence on the board set, and no RM6 or RM7 register description is held. A read of the handler for loads of the revision words, or an RM6/RM7 register description, would settle it.
- Whether the other five loaders carry the bit only in overlay branches: the main-plane branches of `kon_parseGC` and the four others were not read in full. Running each with both flag words, as done for `kon_loadPixmapGC` above, would settle it; `kon_parseGC` runs in the existing tool with `--gc`.
- What the read-back format code 4 selects: the raster board's register description.

## What the NT design should do

1. At start-up the miniport writes its own pixel mode into the pipe (through the buffer-configuration and display tokens) and records the matching 13-word template from the table above for that mode: for the 24-bit RGBA12 mode `0x2804`, `0x60001`, 1, 6, 8, 0, 0 in words 6 to 12 and the masks `0xffffff`, `0xffffff`; for CI8 `0x180c`, `0x40001`, 1, 6, 5, 1, 1 and the masks `0xf00fff`, 0.
2. The HAL's STOP backend fills words 0 to 3 from the text colours with the packing above, sends `X_LOADGC`, `X_LOADPOS` and `X_LOADCLIP` and then either fills (`X_BOX`, which needs no `X_PIX_SETUP`) or writes cells with `X_PIX_SETUP`, `X_PIX_WRITE`, `X_PIX_FINISH`. The fill route cuts the unknowns to the 13-word template and the box edge convention; the image route also needs the 7 words above. Both are what IRIX sends for the same mode.

## What stays unknown

| Question | What would settle it |
|---|---|
| The meaning of the read-back format code in `op` bits 17:14 (8 for RGBA12 and RGBA8 reads, 0 for CI) beyond being a raster-register field | the raster board's register description, or a trace of what `0x1c02` selects |
| Whether bits 12:1 of `fg_l`, constant `0xfff`, are the alpha component, and the single bit 0 and bit 13 | the image-processor's colour-register layout; no shipped software names it |
| Whether a fill with a wrong `ifmt`, `colfmt` or `pixfmt` is harmless | a model of the raster path; no shipped sender does it |
| The bits of the visual flag word other than the ones the loader tests (low nibble plane group, `0x2000` colour, `0x4000` 10-bit components, `0x10000` the 16-bit luminance shift, `0x80000` adds 4 to the draw buffer) | a read of every flag-word consumer in `konal.so`; only the pixmap loader and `kon_parseGC` were read here |
| The 16-bit luminance and the colour-index main-plane shift tables that start-up fills in | the start-up code that builds them (unchanged from [command-table.md](../../formats/token/command-table.md)) |

## What the X server sends for glyphs, image transfers and reply waits

All of this is read from the IRIX 6.5.30 X server modules (`kona.so`, `konal.so`) and `Xsgi`; ratings are **software expectation** unless marked, and what each form paints on the pipe was not observed (**inferred** from which words each sender fills).

**Glyph and mono-image graphics-context words.** Every glyph and mono-image sender sends the 13-word load-GC token, then the pixel-setup token with a one-bit source packing. For colour-index windows with depth `d`, `v(p) = p << (16 - d)` and `P(v) = ((v >> 4) & 0xfff) | ((v & 0xf) << 20)` (so `P(v(p)) = p << 4` at depth 8).

| Loader (`kona.so`) | Callers | Words 0, 1 | Words 2, 3 | Source packing |
|---|---|---|---|---|
| `kon_loadBitmapGC` 0x4f3a80, `kon_loadImgBitmapGC` 0x52ebd0, `kon_loadNfbBitmapGC` 0x4396e0 | solid glyph blits, image-text glyphs, `konDrawMonoImage` | `0xfff0`, `P(v(fg))` | 0, 0 | 4 |
| `kon_loadNfbOpaqueBitmapGC` 0x44cb10 | `konDrawOpaqueMonoImage` only | `v(fg)`, 0 | `v(bg)`, 0 | 5 |

Packing 4: a set bit paints the foreground index `((w1 & 0xfff) << 4 | (w1 >> 20) & 0xf) >> (16 - d)` and a clear bit leaves the pixel alone (inferred). Packing 5: a set bit paints `v(fg) >> (16 - d)` and a clear bit `v(bg) >> (16 - d)`. `cfg` and `op` do not choose between them. `konImageGlyphBlt` (X image text, opaque by definition) first fills the glyph box with X box token `0x154` under `kon_loadImgRectGC` (0x4a9480), which swaps the GC's background words into words 0 and 1, then sends the glyphs under `kon_loadImgBitmapGC`, which also masks word 4 to 24 bits and sends word 9 as 6. `kon_parseGC` (0x538a64-0x538b08) keeps `0xfff0`, `P(v(fg))`, `v(fg)` and `v(bg)` at GC-private offsets +0x24, +0x28, +0x2c, +0x30; a second format case (0x538e8c-0x538ef8) keeps `P(p << 1)` and `p << 1 | 1`. 24-bit TrueColor (0x538384-0x5385b0) widens each foreground byte to 12 bits (`b << 4 | b >> 4`) and keeps `0xfff0` with blue bits 11:8 in bits 3:0, and word 1 as blue 7:0 in bits 31:24, green in 23:12, red in 11:0, with `cfg` 0x2804, `op` 0x60001, `ifmt` 0 and destination packing 2. Mono images under the geometry configuration send `cfg` 0xc, `op` 1, `addr` 1, `ifmt` 0 and `colfmt` and `pixfmt` 1. Popup-plane glyphs (menus) send `cfg` 0x1820, word 1 the popup pixel in `P(v)` without the depth shift, write mask 0x300000, `addr` 0, `ifmt` 0 and destination packing 1; popup 8-bit images use source packing 0, `cfg` 0x1020, `ifmt` 5, destination packing 1, no shift.

**Image write by DMA** (`konDrawImage` 0x552f40). For an image over 0x8000 bytes, when a screen-private field allows it, the sequence is: clip `0x12b` and position `0x12a` for the whole screen, the pixmap GC `0x129`, pixel setup `0x136` with bit 0x10 set in the mode word (the only word saying the data comes by DMA), pixel write `0x139` with x in the slot and y as data and no image words, ioctl `0x2711` with one descriptor and no command records (the kernel sleeps until the pipe completes it), and `0x13a 0` afterwards whether or not the ioctl failed. The DMA total is `height x 4 x ceil((pad + bpp x width) / 32)` with `pad = (pointer & 3) x 8`, starting at `pointer & ~3`. The per-line count is the whole total with gap 0 when the client's rows are packed, else one row with the client's extra stride as the gap: per-line count and gap describe host memory layout, not image width, which `0x136` gives. A worked packet: `0x1eb 0x17 0x99c8 0x10000 0x10000 0 0x100` for a 256 by 256 8-bit image. `0x136` packing and shift by window: 8-bit colour index 0, 1, 8; 24-bit TrueColor 2, 2, 8; `konWriteFBSubBlock` (one plane per ioctl) 2, 2, 0. That the pipe reads the bytes as the programmed-I/O data words is **inferred**.

**Image read** (`konReadImage`). `row_bytes = width x (drawable bits per pixel >> 3)` (0x4b21f8-0x4b2210), so a 16-bit drawable returns 2 bytes per pixel. Capacity is rounded up to 4 bytes but the payload is copied from return-page byte 8 as consecutive unpadded rows. The programmed-I/O path is chosen when the rounded total is at most 0x2000 bytes or the width is below 8 pixels; otherwise ioctl `0x2710` (0x4b2318-0x4b2330).

**Waiting for a video reply** (`_GetDGRply` 0x51b9b0). The wait ends when word 0 of the return page goes non-zero, when `sginap` returns non-zero in either the 200,000-yield loop or the long-nap loop (0x51bb20; a signal interrupting the nap, by the IRIX manual, which was not retrieved), or when the check-pipe ioctl `0x2721` returns non-zero from the 3,001st long nap on. Whatever the exit, it clears word 0 and parses words 2 onward (0x51bbc4-0x51bbe0); an out-of-range or unexpected reply id is reported through `ErrorF` and the routine returns, so an unanswered reply is not fatal.

**QueryMonitorName in the X server.** Video command 0x50 is sent by the routine at 0x4a0b60, which the video initialiser installs at +0x34 of the record it hands to `XSGIvcScreenInit` (0x4eb970-0x4eb97c). It range-checks the channel against the count at +4, sends one data word (the channel's physical number, at record +0x3bc + 4 x channel), waits for reply 25 (68 bytes), copies reply bytes 4 to 67 into the channel's 0x48-byte record with `strncpy`, clears byte 63 (a name is at most 63 characters) and stores reply word 0 at the record's +0x44; a zero reply gives an empty name and a zero word. `Xsgi`'s `XvcExtensionInit` (0x1007ee4c) calls it once per channel, for every channel when `/var/X11/Xvc/chantab` cannot be opened and otherwise only for channel records whose +0x40 is 1 (**inferred**); `ProcSGIvcQueryMonitorName` later answers from that cache without calling it.

**Board-information fallbacks** (`vfmtActualHWToKonaTarget`, `konal.so` 0x4277f0). The raster-manager count (information +0x80, block +0x58) keeps 1, 2 and 4; anything else prints "unknown rm count, assuming 1 rm", uses 1, then prints "0 or unknown # rms, assuming 1 rm" (0x427a78-0x427b2c). The pixel depth (information +0xb4, block +0x8c) keeps 0 to 3; anything else prints "unknown rm pixel depth, assuming small" and uses 0 (0x427b34-0x427be4).
