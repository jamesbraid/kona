# The visual tables of `konavis.so`, row by row

The pixel formats the X server exports for an InfiniteReality pipe, per pixel-depth class and board-set family. [framebuffer-depth-and-visuals.md](../../platforms/ir/framebuffer-depth-and-visuals.md) says how a depth class is chosen and what the tables hold in outline; this page lists them. Read from `usr/lib/X11/dyDDX/konavis.so` of IRIX 6.5.30m by [tools/konavis_visuals.py](../../tools/konavis_visuals.py), which writes one row per visual to [visuals/konavis-imp9.tsv](visuals/konavis-imp9.tsv), [visuals/konavis-imp8c.tsv](visuals/konavis-imp8c.tsv) and [visuals/konavis-imp8.tsv](visuals/konavis-imp8.tsv) and checks, for every entry, that the depth records add up to the visual count, that each depth record's count equals the number of rows with that plane count and that the capability lists number one per visual and fill the byte size the entry states. Those checks pass for all twelve entries.

Ratings follow [AGENTS.md](../../AGENTS.md): established, observed, software expectation, inferred, approximation, unknown.

## Which table a pipe uses

`konInit` picks the table by board set ([ir4-against-ir3.md](../../platforms/ir/ir4-against-ir3.md#1-the-board-set-number-and-who-reads-it)): board set 2, the Reality pipes (InfiniteReality and InfiniteReality2, the first configuration of this repository), takes `konVisualInfo_imp9`; sets 5 and 6 (IR3 and IR4) take `_imp8c`; sets 0 and 1 take `_imp8`. **Established.** Each symbol is four 40-byte entries indexed by the pipe's depth class (0 Small, 1 Medium, 2 Large, 3 Extra-Large). An entry holds the visual count, the 36-byte X visual records, the 20-byte private records, nine depth records of {depth, count} and the capability lists. For `_imp9` the Large entry is empty, so the X server does not start on a set-2 pipe whose depth class is Large ([x-state-words.md](../../platforms/ir/x-state-words.md#pipes-of-board-set-2-ir-and-ir2-the-imp9-visual-table)). **Established** for the counts and the refusal; that a set-2 budget cannot land in the Large class is not shown.

## The `imp9` table: visuals per class and X depth

Counts of rows (**established**, from the depth records and confirmed against the rows):

| X depth (planes) | Small | Medium | Large | Extra-Large |
|---|---|---|---|---|
| 1 | 0 | 0 | none | 0 |
| 2 | 3 | 3 | none | 3 |
| 4 | 2 | 2 | none | 2 |
| 8 | 8 | 8 | none | 8 |
| 12 | 20 | 14 | none | 15 |
| 15 | 2 | 2 | none | 2 |
| 16 | 15 | 9 | none | 10 |
| 24 | 17 | 10 | none | 6 |
| 30 | 24 | 19 | none | 9 |
| total | 91 | 67 | 0 | 55 |

`_imp8c` has 105, 133, 126 and 126 rows and `_imp8` 96, 133, 126 and 126, Large and Extra-Large sharing one set of rows; their per-depth counts are in the TSV files and in [framebuffer-depth-and-visuals.md](../../platforms/ir/framebuffer-depth-and-visuals.md#the-visual-tables-and-how-a-depth-picks-one).

## The pixel formats, by what the X record says

A visual is two views of one format: the X visual record the X protocol sees, and the capability list the GLX layer reads. The X records of `_imp9`, which are the same in every depth class (**established**):

| Planes | Class | Bits per RGB value | Colormap entries | Masks (red, green, blue) | What it is |
|---|---|---|---|---|---|
| 2 | PseudoColor | 10 | 4 | none | overlay (and popup, flag word 0x01100008) planes |
| 4 | PseudoColor | 10 | 16 | none | overlay planes |
| 8 | PseudoColor | 10 | 256 | none | the 8-bit main plane (flag word 0x01120001) and 8-plane overlay (0x04100002) |
| 8 | Static, Gray, Direct, TrueColor | 10 | 256 (8 for Direct and TrueColor) | 0x3, 0x1c, 0xe0 (3/3/2) for Static, Direct and TrueColor, none for Gray | the other X classes on the 8-bit main plane |
| 12 | six classes | 10 | 4096 (16 for TrueColor, DirectColor) | 0xf, 0xf0, 0xf00 (4/4/4) | 12-plane main plane, flag word 0x02120001; the 34 PseudoColor rows are the 16-bit-component GL formats below |
| 15 | TrueColor | 10 | 32 | 0x7c00, 0x3e0, 0x1f (5/5/5) | 5/5/5/1 overlay-style rows, flag word 0x08102002 |
| 16 | StaticGray | 10 | 20736 | none | GL-only formats with 16-bit components (below) |
| 24 | TrueColor, DirectColor | 8 | 256 | 0xff0000, 0xff00, 0xff | the 24-bit main plane, flag word 0x20102001 or 0x20182001 |
| 30 | TrueColor | 10 | 1024 | 0x3ff00000, 0xffc00, 0x3ff | the 10/10/10 main plane, flag word 0x80106001 or 0x80186001 |

The colormap-entry value of the 16-plane rows (20736) is what the file holds; what it means for a StaticGray visual was not traced (**unknown**). The "bits per RGB value" halfword is 10 on every row except 24-plane, where it is 8 (**established**).

## The pixel formats, by what the capability lists say

Every GLX-capable row carries `RedSize`, `GreenSize`, `BlueSize` or only `RedSize` with `AlphaBuffer`, and optional `MaxDisplayBuffers`, `Stereo`, `DepthBuffer`, `StencilBuffer`, `AccRedSize`, `NumMultisamples`, `NumNondisplayBuffers`, `Caveats`, `FrameBufferLayer`, `HWRGB` and `PbufferCapable`. A name present with value 0 is a capability the row lists; a name absent is not listed (the value of `OpenGLCapable` is 0 on every row that carries it). For `_imp9` the colour formats are (**established**, from [visuals/konavis-imp9.tsv](visuals/konavis-imp9.tsv); component sizes are what the lists say, not the X record):

| Family (X planes, class) | Component sizes in the list | Rows Small / Medium / Extra-Large | Double buffer (`MaxDisplayBuffers` 2) | Stereo listed | Depth bits | Stencil bits | Accumulation (`AccRedSize`) | Multisamples | Aux (`NumNondisplayBuffers`) |
|---|---|---|---|---|---|---|---|---|---|
| 24 TrueColor | red, green, blue, alpha all 12 | 16 / 9 / 5 | 7 / 5 / 1 | 7 / 4 / 0 | 31, 32 | 1, 8 (1 only in Extra-Large) | 32 (none in Extra-Large) | none | 0, 1 (0 in Extra-Large) |
| 30 TrueColor | red, green, blue 10, no alpha | 24 / 19 / 9 | 12 / 11 / 4 | 10 / 8 / 1 | 15, 16, 31, 32 | 1, 8 | 32 (none in Extra-Large) | 4 (none in Extra-Large) | 0, 1 |
| 12 PseudoColor and 16 StaticGray | red 16, alpha 16 (blue and green not listed) | 15 / 9 / 10 each | 8 / 5 / 4 | 10 / 4 / 1 | 31, 32 | 1, 8 | 32 | none | 0, 1 |
| 15 TrueColor | 5, 5, 5, alpha 1 | 2 / 2 / 2 | none | none | none | none | none | none | none |
| 8 PseudoColor (GL-capable row) | none | 1 / 1 / 1 | none | none | 32 | 8 | none | none | none |

Overlay, popup and X-only rows (planes 2 and 4, the 8-plane Static, Gray, Direct and True classes, the 12-plane non-GL classes and the 24-plane DirectColor row) carry no component sizes. `FrameBufferLayer` is 1 on the 2-, 4- and 8-plane overlay rows and the 15-plane rows, 2 on the one popup row and 0 elsewhere; the 2- and 4-plane rows also carry `Caveats` 0x800d (**established**). `Caveats` 0x800d is the value of the published GLX non-conformant-visual rating constant ([framebuffer-depth-and-visuals.md](../../platforms/ir/framebuffer-depth-and-visuals.md)); on the 30-plane rows it appears only on the four-sample rows.

Reading each family as a pixel format (**inferred**; the tables state sizes, not what the pipe stores):

- The 24-plane family is the main RGBA format. A GLX client sees 12/12/12/12 in the list while an X client sees 8/8/8 in the record; why the two differ was not traced ([framebuffer-depth-and-visuals.md](../../platforms/ir/framebuffer-depth-and-visuals.md#the-visual-tables-and-how-a-depth-picks-one) records the same for `_imp8c`).
- The 30-plane family is 10/10/10 with no alpha, the only family with multisampling (4 samples) on a set-2 pipe.
- The 12-plane and 16-plane rows list the same 15 (Small), 9 (Medium) and 10 (Extra-Large) component lists twice, once as a 12-plane PseudoColor visual and once as a 16-plane StaticGray one. Both carry a 16-bit red size and a 16-bit alpha size. Their listing under two depths is presumably so that a GLX client reaches a format that no X TrueColor depth names; what the pipe does with a 16-bit size word is **unknown**: [buffer-configuration.md](../../platforms/ir/buffer-configuration.md) shows the firmware treats a colour size of 16 as one word per buffer, not as four 16-bit components.
- The 15-plane 5/5/5/1 rows are overlay-class rows in the 32-entry colormap.

What the NT display driver has to expose is therefore, for a set-2 pipe: the 8-bit main plane, the 24-plane RGBA family, the 30-plane family, the 2-, 4- and 8-plane overlays and the popup, each with the attribute combinations of the table for the pipe's depth class. Small has the most combinations; Medium has fewer double-buffered and stereo rows; Extra-Large has no accumulation and no multisampling, and one stereo row each in the 30-plane and the 12/16-plane families. **Inferred** that a Windows driver may present fewer rows; nothing shipped says which a client needs. The depth class is chosen by the managed area and the RM count, not by the driver ([framebuffer-depth-and-visuals.md](../../platforms/ir/framebuffer-depth-and-visuals.md#1-managed-area-allocation-and-depth)), so the table to expose is a function of the display request that was sent.

## Capability names

The 25 names (**established**): `FrameBufferLayer`, `OpenGLCapable`, `RedSize`, `GreenSize`, `BlueSize`, `AlphaBuffer`, `DepthBuffer`, `StencilBuffer`, `MaxDisplayBuffers`, `BestUpdateAction`, `Stereo`, `AccumulationBuffer`, `AccRedSize`, `AccGreenSize`, `AccBlueSize`, `AccAlphaSize`, `NondisplayBuffer1`, `NumNondisplayBuffers`, `NumMultisamples`, `PbufferCapable`, `RGBARenderOnly`, `HWRGB`, `Caveats`, `CmapGroupSize` and `TransparentPixel`. Their atom slots are filled when the screen starts and their flag word role was not read ([framebuffer-depth-and-visuals.md](../../platforms/ir/framebuffer-depth-and-visuals.md)). What `BestUpdateAction`, `HWRGB` and `RGBARenderOnly` select in the pipe is **unknown: no shipped software or published source depends on it**; routes tried: the table values, `glx.so`'s configuration filler, and the firmware (which sees none of the names).

## What is not here

How the ten words of `HP_BUFFER_CONFIG` follow from a row is in [buffer-configuration.md](../../platforms/ir/buffer-configuration.md). The `_imp8c` and `_imp8` families are the same shapes with larger row counts; they are in the TSV files and were not tabulated again.
