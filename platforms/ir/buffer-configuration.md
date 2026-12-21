# The buffer configuration token (`HP_BUFFER_CONFIG`) and what the pipe does without one

The ten payload words of token 1, where each lands in the pipe, what each decides, and what is and is not known about a pipe that has not received the token. First configuration (IP27 Onyx2, one InfiniteReality2 pipe, IRIX 6.5.30m); read from `libGLcore.so` N32 (`kona_writeconfig`, `MakeCurrentRead`) and `arm1.u` (`arm_buffer_config` 0x0c0131a0-0x0c01364c, `arm_drawbuffer` 0x0c013a60, `resolve_banks` 0x0c01392c, `arm_validate_bank` 0x0c013d30; listing in [arm1.s](../../software/ucode/arm1.s)). Plane sizes and their order are in [devices/rm/README.md](../../devices/rm/README.md#pixel-ownership-and-plane-layout-with-several-rm-boards) and are not repeated.

Ratings follow [AGENTS.md](../../AGENTS.md): established, observed, software expectation, inferred, approximation, unknown.

## The ten words

The host sender is `kona_writeconfig` ([opengl.md](../../software/opengl/opengl.md#buffer-configuration-kona_writeconfig-kona_readconfig)); it writes token 1, ten words and then `HP_PACK` (token 2, one word, 0). The firmware pops the first nine words from the FIFO port one at a time and the tenth from the last-word port, and stores each as one **byte** in the pipe's state block (`strb`, 0x0c0131e0-0x0c013228): a value above 255 is cut to its low byte, and a negative one becomes 255 or less. **Established.**

| Word | Sender field | State byte | What the firmware does with it | Grade |
|---|---|---|---|---|
| 1 | `lvl` (context +3300) | 0x1cc | zero: main planes, which start after the halfword at state 0x874 plus 1; nonzero: the overlay-style path, base plane 0 and a colour format code taken from word 3 (0 for an index size of 1 to 8, 9 for 0, 10 for above 8). The test is `ldrb`, so an underlay level written as -1 reads as nonzero | established (branch); inferred (overlay and underlay are the two nonzero cases) |
| 2 | `rsize` when the context is RGB, else 0 | 0x1cd | colour component size: under 12 or exactly 16 gives one word per colour buffer, 12 to 15 or above 16 gives one and a half (also the choice among the colour format codes 0 to 3 passed to `SetFbState`) | established |
| 3 | `isize` when the context is colour index, else 0 | 0x1ce | nonzero selects colour-index mode: the index write mask (1 << size) - 1 is stored at state 0x7d8 and its low halfword at 0x7dc-0x7dd, the plane count of the first buffer changes and the multisample layout takes the index size as its colour size | established |
| 4 | `db` | 0x1cf | buffers per window: 1 single, 2 double (with `st`: 3 or 4); also the default draw and read buffer, and the gate of `glDrawBuffer` to a back buffer | established |
| 5 | `st` | 0x1d0 | doubles the colour buffers (left and right); also the gate of the stereo buffer enumerants in `arm_drawbuffer` | established |
| 6 | `ms` | 0x1d1 | sample count S: plane sizes use S, 3S/4 and 3S/2, and `init_multisample` is called with it | established |
| 7 | `zb` | 0x1d2 | depth size in bits, rounded up to a multiple of 8 by `(x + 7) & ~7` (15 becomes 16, 23 becomes 24, 31 becomes 32); 0 means no depth plane; 16, 24 and 32 select the depth format (the tests are against 0x10 and 0x20) | established |
| 8 | `ss` | 0x1d3 | stencil size: 1 shares the depth word, above 1 takes a plane of max(1, S/4) words | established |
| 9 | `acc` | 0x1d4 | zero: no accumulation plane (and none in colour-index mode); nonzero: 3 words for a colour size under 12, 4 for 12 and above (2 or 4 for 16, by mode byte 0xcf1). The size value itself is not tested further | established |
| 10 | `aux` | 0x1d5 | number of auxiliary buffers: `arm_drawbuffer` refuses `GL_AUXi` with i at or above it (invalid operation) | established |

`HP_READBUFFER_CONFIG` (token 4) takes the same ten words and stores them at 0x1e0-0x1e9 (`arm_readbuffer_config`, 0x0c013650); word 7 is rounded the same way (0x1e6). **Established.**

After the stores the handler computes the plane bases into bytes 0x1d6-0x1db (colour, then stencil, depth, multisample and accumulation bases), writes the pixel-processor layout registers, calls `init_multisample`, and sets the default buffers: with `db` nonzero the draw and read buffer enumerants at state 0x7e4 and 0x7e8 become 0x405 (back) and bytes 0x1f4 and 0x1f5 become 1 and 2; with `db` zero they become 0x404 (front), 0 and 1. It ends with `late_state_init`, `resolve_banks` and `SetFbState`. **Established.** `resolve_banks` uses the two display-bank bytes that `HP_VALIDATE_BANK` sets ([window-packets.md](window-packets.md#the-bank-packet)), so a configuration that arrives before the first bank packet uses bank 0 for both sides (the bytes are zero after `CONTEXT_INIT`, **inferred** from `context_init` clearing the block).

## Where the values come from

`kona_writeconfig` reads them from fixed fields of the GL context (the offsets in the table above's first column are the library's, from its debug print). How the fields are filled from a chosen visual is done by the shared GL layer, which this repository has read only as far as the sender; so the mapping from a visual row to the ten words is **inferred** from the field abbreviations (`rgb`, `ci`, `isize`, `rsize`, `db`, `st`, `zb`, `ss`, `acc`, `ms`, `aux`) and the capability names of [the visual tables](../../software/xsgi/konavis-visuals.md): `rsize` is the red size of the list, `db` is a `MaxDisplayBuffers` of 2, `st` is a listed `Stereo`, `zb` the `DepthBuffer`, `ss` the `StencilBuffer`, `acc` the `AccRedSize`, `ms` the `NumMultisamples` and `aux` the `NumNondisplayBuffers`. Under that reading the combinations a set-2 pipe can be sent are, as words 1 to 10:

| Format (X planes) | Words |
|---|---|
| 24-plane RGBA, double buffered, 32-bit depth, 8-bit stencil, 32-bit accumulation, one aux | 0 12 0 1 0 0 32 8 32 1 |
| 24-plane RGBA, single buffered, no depth | 0 12 0 0 0 0 0 0 0 0 |
| 30-plane RGB, double buffered, four samples, 16-bit depth | 0 10 0 1 0 4 16 0 0 0 |
| 8-plane colour index main plane with 32-bit depth and 8-bit stencil | 0 0 8 0 0 0 32 8 0 0 |
| 2-plane overlay | 1 0 2 0 0 0 0 0 0 0 |

The values of each field the tables allow: red size 5, 10, 12 or 16; index size 2, 4 or 8 (the 12-bit index rows list 16 as a red size); depth 0, 15, 16, 31 or 32; stencil 0, 1 or 8; accumulation 0 or 32; samples 0 or 4; aux 0 or 1 (**established** for the table values, from [visuals/konavis-imp9.tsv](../../software/xsgi/visuals/konavis-imp9.tsv)). A depth of 31 is what the table says; the firmware rounds it to 32. The 16-bit red size conflicts with the firmware's use of 16 as a one-word colour (four 16-bit components would not fit in one word), so what a size of 16 means in the library's field is **unknown: no shipped software or published source depends on it**; routes tried: the sender, the firmware's size tests, the table values. A pipe configured with a 16-bit red size should be treated as undefined until that is settled.

## Does the pipe draw before it receives one?

**For X drawing: yes, and no configuration is needed.** The X server's start-up, fill and paint paths never send token 1 or 2 ([desktop-startup-packets.md](desktop-startup-packets.md)); the pixel mode comes from the display request, the stored combination and the graphics-context words. **Inferred** (the X server was read along those paths, not in full) that no X path sends it.

**For GL drawing: unknown.** What was read: the ten bytes are stored by `arm_buffer_config` and nowhere else (11 stores, 0x0c0131e0-0x0c013238); `context_init` clears the block; 111 loads of the bytes appear in the image (every load at byte offsets 0x1cc to 0x1d5 from `r8` in the `arm1.s` listing: 105 `ldrb`, 5 `ldrneb`, 1 `ldreqb`), 21 of them inside `arm_buffer_config` itself and 90 in other handlers; no handler tests them as "configured"; the one library sender is `MakeCurrentRead`, on a context's first make-current ([opengl.md](../../software/opengl/opengl.md#who-calls-them-the-contexts-function-table)). Two things in the firmware do consult the bytes and refuse: `arm_drawbuffer` raises invalid operation for a back buffer while `db` is 0 and for an auxiliary buffer while `aux` is 0. Nothing read refuses a vertex or a clear. So a draw before the token is not rejected by any handler read, and what it draws depends on the pixel-processor layout registers, which are set from the bytes only inside `arm_buffer_config`; their reset values are not shown by software (routes tried: the stores above, `context_init`, `reset_imps`, the senders of the token). A host that sends the token before the first GL draw, as the library does, never needs the answer. **Unknown** for the pipe itself, **established** for the IRIX sender's order.

## What the NT driver takes from this

- Send `HP_BUFFER_CONFIG` and `HP_PACK` once per GL context, on its first bind, before any GL draw, and again only when the context's visual changes; the kernel context switch does not resend it (the pipe saves it with the context).
- Send `HP_READBUFFER_CONFIG` when the read drawable differs from the draw drawable.
- Send values that fit a byte, with `zb` and the other sizes as the visual lists them.
- Send `HP_VALIDATE_BANK` after the configuration, or accept bank 0 as the displayed bank for the first frame.

## Medium-table configuration words and multisample visuals (the `imp8` tables)

**Software expectation** (`konavis.so` capability tables and `glx.so`; the layout match to the client context is **inferred**, the copy was not traced). The GLX server module copies each visual's capability values unchanged into its mode record, whose layout matches the client context's fields at +0xc90, so the Medium table's ten configuration words carry: RGB size 5, 10, 12 or 16; index size 2, 4, 8 or 12; samples 0, 4 or 8; depth 0, 15, 16 or 23; stencil 0, 1 or 8; accumulation (AccRedSize) 0 or 25; auxiliary buffers (NumNondisplayBuffers) 0 or 1. `glGetIntegerv` reads the same fields (GL_SAMPLES_SGIS at +0xcd8, GL_ACCUM_RED_BITS at +0xc9c, GL_AUX_BUFFERS at +0xce0; table at `libGLcore.so` 0xda82b10). Example rows: `0 10 0 1 0 4 15 1 25 1`, `0 10 0 1 0 8 16 0 25 0` and `0 12 0 1 0 4 15 1 25 0`. These differ from the `imp9` values above (depth 31 or 32, accumulation 32, samples 0 or 4).

Visuals that combine multisampling with accumulation, by `imp8` table (a `MaxDisplayBuffers` of 2 is read as double-buffered, **inferred** from the name):

| Table | Visuals | With multisample and accumulation | Of those, double-buffered with a depth buffer |
|---|---|---|---|
| `konSmCapabilityInfo_imp8` (small) | 96 | 1: single-buffered 10-bit RGB, 4 samples, no depth buffer | 0 |
| `konMedCapabilityInfo_imp8` (medium) | 133 | 36 | 12, including 10-bit RGB with 8 samples and a 15- or 16-bit depth buffer |
| `konLgCapabilityInfo_imp8` (large) | 126 | 60 | 24, including 10-bit RGB with 8 samples, 23-bit depth and an 8-bit stencil |
