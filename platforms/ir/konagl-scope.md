# What an OpenGL driver for the pipe needs: a scope list for `konagl.dll`

A list of what a Windows OpenGL client driver for an InfiniteReality pipe has to supply, judged from what IRIX 6.5.30m's GL stack does: `libGL.so` and the KONA build of `libGLcore.so` in the process, and the kernel's `kona.a` and `rrm.o` underneath. It is a map of work and of what is already read, not a design and not a full answer. Every row points at the page that holds the evidence.

Ratings follow [AGENTS.md](../../AGENTS.md): established, observed, software expectation, inferred, approximation, unknown. "Minimum" is always **inferred**: no shipped software is a minimal driver, so a minimum is what the shipped paths suggest is enough.

Exposure: no IRIX source was read for this page. It rests on pages of this repository and on the shipped binaries they cite.

## 1. The shape of the stack

| Layer in IRIX | What it does | What `konagl.dll` has to cover | Rating |
|---|---|---|---|
| Shared GL layer (`libGL`, the non-KONA half of `libGLcore`) | the GL state machine on the host: error flags, name tables, display lists, pixel-store state, the dispatch tables, evaluators | all of it, written afresh. The KONA code only fills function tables (`__glKonCreateContext` installs five context functions) and sends tokens. The shipped dispatch for immediate mode is `__glkonim_dispatchState`, 472 words, and 505 GL entry points are mapped to their token senders (199 established, 102 inferred, 204 located only) | established ([gl-command-map.md](../../software/opengl/gl-command-map.md), [opengl.md](../../software/opengl/opengl.md#who-calls-them-the-contexts-function-table)) |
| KONA part of `libGLcore` | turns each GL call into a token and its payload words stored to one mapped FIFO address; reads nothing back from it. Heavy work (transform, lighting, clipping, rasterisation setup) runs on the pipe | the token senders for every call the driver exports, with the word counts and packed forms in [GE.h](../../devices/ge/GE.h) and [command-table.md](../../formats/token/command-table.md) | established |
| Kernel driver | contexts, drawables and clips, swap, DMA, memory for the pipe's per-engine data, flow control, interrupts | a Windows kernel-mode part with the same duties, reached by the DLL through IOCTLs. The DLL must not touch the pipe's registers or write privileged tokens itself | established for the duties ([kernel.md](../../software/kernel/kernel.md)); inferred for the split |

## 2. Minimum command set for clear, triangle and swap

Tokens a first working path sends, from the sender map (addresses are the sender's, in `libGLcore.so`, N32, 6.5.30m). Nothing on this list was run.

| Call | Token | Sender | Rating |
|---|---|---|---|
| first make-current of a context | `HP_BUFFER_CONFIG` (1, ten words) then `HP_PACK` (2, one word, 0), and an `RRM_SETDISPLAYMODE` request | `kona_writeconfig` called from `MakeCurrentRead` 0x0d9488c0 | established ([opengl.md](../../software/opengl/opengl.md#buffer-configuration-kona_writeconfig-kona_readconfig)) |
| `glViewport`, `glScissor` | 0xe3, and 0x0c with a state-select word | `__glkonim_Viewport` 0x0da66da0, `__glkonim_Scissor` 0x0da66350 | inferred (first word read, payload path-dependent) |
| `glMatrixMode`, `glLoadIdentity`, `glLoadMatrixf` | 0xe4 with a select, 0xd2, 0xd3 with 16 floats | 0x0da66b20, 0x0da669f0, 0x0da66a00 | established for 0xd2 and 0xd3, inferred for 0xe4 |
| `glClearColor`, `glClearDepth`, `glClear` | 0x1d, 0x1f, 0x1a | 0x0d95d6a0, 0x0d95d830, 0x0d94f880 | established for 0x1a, inferred for the other two |
| `glShadeModel`, `glDepthFunc`, `glEnable`, `glDrawBuffer` | 0xc0, 0xce, 0x24 with the capability, 0xc4 | 0x0da663a0, 0x0da66950, 0x0d94e080, 0x0da66690 | established for 0xc0 and 0xc4, inferred for 0xce and 0x24 |
| `glBegin` and `glEnd`, vertices | 0x57 plus the mode (0x5b triangles), 0x71; `HP_COLOR4F` 0x6b, `HP_VERTEX3F` 0x90 | 0x0d94dbb0, 0x0d94dbf0, 0x0da653e0, 0x0da65bf0 | established for 0x71, 0x6b and 0x90, inferred for the begin forms |
| `glFlush`, `glFinish` | 0xc7, 0xc6 | 0x0d94dc70, 0x0d94dc10 | established for 0xc7, inferred for 0xc6 (path-dependent) |
| `SwapBuffers` | no token from the library: ioctl `RRM_SWAPBUF` (1005); the kernel sends the swap-control token | `SwapBuffers`, [swap-and-retrace-completion.md](swap-and-retrace-completion.md) | established |

Between begin and end the X tokens are refused and the vector forms of colour, normal and vertex send two words per doubleword store ([GE.h](../../devices/ge/GE.h)). Pixel, texture, display-list and vertex-array paths are separate sets: `DRAWPIXELS` (8 header words), `DRAWTEXELS` (20), `BITMAP`, and the list-DMA tokens (the first command-group token in a display-list argument block is 456, `IDMACOPYLIST_LDMA`). The 32 display-list compilers are not yet read for the o32 and 64-bit builds ([questions](../../questions/README.md)).

## 3. Microcode and firmware

- **A GL context never loads microcode.** The kernel does not load firmware, and the generic download ioctl does nothing for this board. The loader is the user program `gfxinit`: four files in the order `arm1.u` (the ARM firmware), `geif.u` (the engine handler table), `ged1b.u` (the distributor program) and `ge11.u` (the engine program), then the section directory, then `HH_ARM_UNSTALL`. **Established** ([non-irix-driver.md section 1](non-irix-driver.md#1-loading-the-arm-firmware), [arm1_firmware.md](../../software/ucode/arm1_firmware.md)). `libGLcore` calls the kernel only with the ioctls of section 4, none of which loads code (established by the scan in [opengl.md](../../software/opengl/opengl.md#which-functions-call-the-kernel)).
- So the load belongs to the display miniport and runs once per pipe, before any GL client. The order of reset, load, start and the pipe's own start-up is [non-irix-driver.md sections 1, 6 and 7](non-irix-driver.md) and [desktop-startup-packets.md](desktop-startup-packets.md). **Established** for IRIX's order.
- The ARM brings up a default display and frame buffer by itself before it reads a host token. **Established** (`init` 0x0c004148, `DoDGRqstAutoInit` 0x0c004674).

## 4. Kernel services a context needs

The ioctls the library sends (from the scan in [opengl.md](../../software/opengl/opengl.md#which-functions-call-the-kernel), all established as the library's own use):

| Number | Name | Used for |
|---|---|---|
| 102 | `GFX_GETBOARDINFO` | board name, RM and texture counts; the strings behind `GL_RENDERER` |
| 1005 | `RRM_SWAPBUF` | buffer swap |
| 1008 | `RRM_SETDISPLAYMODE` | the frame-buffer configuration of a context |
| 1009 | `RRM_MESSAGE` | the hyperpipe code |
| 10000, 10001 | DMA read, DMA write | pixel and histogram read-back; display lists and large images |
| 10002, 10003 | start and finish select-feed | selection and feedback |
| 10010, 10011, 10014, 10015 | memory allocate, free, realloc, share | the per-engine data of a context |
| 10017 | check pipe | state queries |
| 10018 | DMA pool | display lists |

The X server alone sends `RRM_VALIDATECLIP` (1011) and the display-mode and cursor requests. A GL window needs its clip validated through the same rendering-manager path, so the Windows side needs an equivalent for the window manager's clip changes (**inferred**).

## 5. Context handling

- **Per context, in the DLL:** allocate the context, call the memory ioctls for the per-engine data, send `BUFFER_CONFIG`, `PACK` and the display mode on first make-current, send `READBUFFER_CONFIG` when the read drawable changes. **Established** ([opengl.md](../../software/opengl/opengl.md#who-calls-them-the-contexts-function-table)). Losing or destroying a context sends nothing.
- **Per context, in the kernel:** one rendering node with a context slot, a 64 KB save area and a return-data page. Switching sends deactivate, waits for the pipe's event, then load for a context seen before or init for a new one, then clip and bank packets and the activate token (`CONTEXT_*` 0x1f7 to 0x1fd, `RDATA_SETUP` 0x1f2, `VALIDATE_CLIP` 0x1f3). The DLL writes none of them: no instruction in `libGLcore` loads those constants. **Established** ([x-tokens-and-gl-contexts.md](x-tokens-and-gl-contexts.md), [kernel.md](../../software/kernel/kernel.md#rendering-node-drawable-and-private-record)).
- **The FIFO mapping is a fault-validated page.** A client's mapping of the command page is filled on first touch and unmapped when another node becomes current, so a client's writes always run under its own context. The Windows equivalent needs the same guarantee, by a mapping policy or a kernel-side lock. **Established** for IRIX; the Windows mechanism is open.
- **Flow control.** Many writers need the Hub credit layer or a lock ([non-irix-driver.md section 4](non-irix-driver.md#4-flow-control)). Not applicable to a driver that serialises all writers.
- **What does not survive a switch:** the texture load and bind id tables are reset at every activation, so every texture must be bound again. **Established** ([x-tokens-and-gl-contexts.md](x-tokens-and-gl-contexts.md)).

## 6. Display and pixel-format setup

- **Not the GL driver's job:** video formats, channels and combinations, gamma, cursor, colour maps and display ids are the X server's and `setmon`'s ([framebuffer-depth-and-visuals.md](framebuffer-depth-and-visuals.md), [textport.md](textport.md)). A GL-only Windows driver needs the miniport to do them at start-up; the ARM's default stream is enough for a first picture ([desktop-startup-packets.md](desktop-startup-packets.md)).
- **Pixel formats.** The rows themselves are in [konavis-visuals.md](../../software/xsgi/konavis-visuals.md). The visual tables of `konavis.so` (`imp8`, `imp8c` and `imp9`, one per board set family) are the list of formats the pipe offers per depth class: the 8-bit, 12-bit, 16-bit, 24-bit and 30-bit colour modes, overlay and popup planes, double buffer, stereo, depth, stencil, accumulation and multisample sizes. A WGL pixel-format table is built from the same capability lists. The depth class (Small to Extra-Large) is a memory budget fixed by the combination, not chosen per context. **Established** ([framebuffer-depth-and-visuals.md](framebuffer-depth-and-visuals.md)). Which rows suit a given NT desktop depth is **inferred**.
- **Swap and sync.** A swap is the kernel's `RRM_SWAPBUF` plus the display-mode byte bit 0 rewritten at the retrace; the completion path and the swap-barrier groups are [swap-and-retrace-completion.md](swap-and-retrace-completion.md) and [swap-ready-and-swap-barrier.md](../../devices/dg/swap-ready-and-swap-barrier.md). **Established.**

## 7. Not covered by this list, and open

- Texture management (`TexImage` bind, sub-load, clip-map, the 513-entry id tables), display lists beyond the DMA tokens, vertex arrays through the unpack module, evaluators and the pixel paths. They are tokens and words, documented in [command-table.md](../../formats/token/command-table.md) sections 7.10 to 7.16, but they are most of the work and this list does not size them.
- Selection, feedback and read-back return data through the return page and DMA: [command-cut-short.md](command-cut-short.md) and [opengl.md](../../software/opengl/opengl.md).
- Whether the Windows kernel part can use the Hub's credit layer or must poll, and how a mapped FIFO behaves on a non-IRIX host: unknown ([non-irix-driver.md](non-irix-driver.md#what-stays-unknown)).
- Byte order of the data words on a little-endian host: [devices/xg](../../devices/xg/README.md#byte-order-lanes-and-sys_end).

## Still unknown, and what would settle it

- **Which of the 505 mapped calls a first Windows application needs.** Unknown. A list of the calls a target application makes, intersected with [gl-command-map.tsv](../../software/opengl/gl-command-map.tsv), would give the set.
- **Which of the minimum tokens are enough on their own.** Inferred only. What would settle it: a run of the token list on a model of the pipe, or on a pipe.
- **How the Windows window manager's clip and move events map to `RRM_VALIDATECLIP` and the window-id test.** Unknown: IRIX's X server owns both. [display-id-painting.md](display-id-painting.md) holds the pipe side.
- **The o32 and 64-bit builds of the senders and the list compilers.** Not read; the N32 build is the reference.
