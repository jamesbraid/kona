# The window packets: bank, swap and clip

What the host writes to tell the pipe where a window is, which of its two buffers is on display and when to swap, with the value each word takes and what the firmware does with it. First configuration (IP27 Onyx2, one InfiniteReality2 pipe, IRIX 6.5.30m). Read from `kona.a` (`kona_video.o` `KONAschedswapbuf` +0x6e8, `kona_context.o` `kona_act_pcx` +0x124 and `KONAvalidateclip` +0xec8), `rrm.o` (`RRM_SwapBuf`, `RRM_LoadDisplayMode`, `RRM_MGR_SwapBuf`, `validate_pane_clip`, `bind_pane`; listing in [software/kernel/disasm/rrm](../../software/kernel/disasm/rrm/rrm.text.s)), `kona.so` (`konValidateClip`) and `arm1.u` (listing in [arm1.s](../../software/ucode/arm1.s)). The packet framing is the kick sequence of [kona_kern.h](../../software/kernel/include/kona_kern.h): kick 0x30000 before the token, 0x10000 before the payload, 0 at the end, with the flow-control attach around each.

Ratings follow [AGENTS.md](../../AGENTS.md): established, observed, software expectation, inferred, approximation, unknown.

## The bank packet

`VALIDATE_BANK` (token 500, 0x1f4), two payload words: the draw pane's displayed bank and the read pane's. Each is the halfword at +18 of its pane record, sign-extended; the pane's `p_displaybank`. **Established** (`KONAschedswapbuf`, `kona_act_pcx`, `KONAvalidateclip`).

**The value is 0 or 1.** Every writer of the halfword stores a boolean: `bind_pane` clears it; `validate_pane_clip`, `RRM_LoadDisplayMode` and `RRM_MGR_SwapBuf` set it to 1 when bit 2 (0x4) of the window's hardware-independent mode word is set and 0 otherwise (`xori 4`, `sltiu 1`); and `RRM_SwapBuf` flips it, `bank ^= 1`, on every swap of a window whose connection has bit 3 (0x8) of its flag word set, then stores the argument's mode word at +32 with bit 2 set when the new bank is 1. **Established** (`rrm.o`: `bind_pane`, `validate_pane_clip`, `RRM_LoadDisplayMode`, `RRM_MGR_SwapBuf`, `RRM_SwapBuf`). So "bank" is the parity of swaps: 0 is the window's initial display state and each swap toggles it.

**What the pipe does** (**established**, `arm_validate_bank` 0x0c013d30, `resolve_banks` 0x0c01392c). It refuses the token unless the privileged-host bit is set. It stores word 1 at state byte 0x1dc and word 2 at 0x1f0 (the "draw" and "read" labels for the two sides are inferred from the pane order), then re-resolves the buffers. `resolve_banks` exchanges the buffer-select bits of the draw buffer mask (byte 0x1f5), bit 0 with bit 1 and bit 2 with bit 3 (`0x0c013988` to `0x0c0139ac`), only when byte 0x1dc is nonzero and state word 0x7e4 lies in 0x400 to 0x408 (`0x0c013970` to `0x0c013984`); otherwise the mask is used as it is. The `db` byte 0x1cf does not gate the exchange. Word 0x7e4 is stored by `arm_drawbuffer` (`0x0c013bb8`) from the token's first payload word, and the range is that of the OpenGL draw-buffer enumerants (0x400 is GL_FRONT_LEFT, 0x408 GL_FRONT_AND_BACK; inferred), so the exchange follows the draw-buffer selection and not the buffer configuration. That byte 0x1dc is a "draw bank", that bank 1 means the back buffer is the one being drawn to, and that the exchange keeps a draw to the back buffer off the displayed buffer are all **inferred** labels from the firmware's own names and values. The read side picks one of two plane-base bytes (0x1f6 or 0x1fe pairs) by the exclusive-or of the read bank and byte 0x1f4. It then writes the pixel-processor registers 0x1c02 (the draw selection, the chosen plane-base byte from bit 18) and 0x1c00 (the read base, shifted left by 11) and a trigger write to 0x1408 (the words 0x01351c02, 0x01341c00 and 0x01681408 in `resolve_banks`); with an overlay level (`lvl` nonzero) and double buffering it also writes 0x1c00 with 0x40 or 0x80 for the left buffers. That bits 0 and 1 of the mask are the left front and left back buffers is **inferred** from the draw-buffer enumerants `arm_drawbuffer` tests.

**When it is sent.**

- In every swap, first of the swap's packets (`KONAschedswapbuf`).
- At a context switch-in, unless the incoming node's connection is the manager (the X server): `kona_act_pcx`.
- Outside a switch, by `KONAvalidateclip`, always.
- A host that sends the buffer configuration must send a bank packet after it, or the pipe uses bank 0 for both sides ([buffer-configuration.md](buffer-configuration.md)).

## The swap path

For an ordinary double-buffered swap on a pipe with no network and no swap group, mode other than 1 (**established**, `RRM_SwapBuf`, `KONAschedswapbuf`; the group, network and mode 1 variations are in [the DG chapter](../../devices/dg/README.md#buffer-swap-and-retrace-wait) and [swap-and-retrace-completion.md](swap-and-retrace-completion.md)):

1. The library sends no token. `SwapBuffers` in `libGLcore` makes the ioctl `RRM_SWAPBUF` (1005); the kernel flips the bank, as above, and calls `KONAschedswapbuf`.
2. `VALIDATE_BANK` (500), two words, the pane banks after the flip.
3. `HP_GED_NOP` (370, 0x172), one word, 0.
4. `DISPMODE` (486, 0x1e6), three words: the pane's display id (pane +20, the `swapbufid` the X server registered), the swap index, and the mode byte kept at pipe state +4360 + index. The byte is rebuilt first: bit 0 is the draw pane's bank when the index is below 64, bit 1 is that bank shifted left by one when the index is 64 or more, the other bits are those the X server loaded with `RRM_LOADDISPLAYMODE`.
5. `RETRACE_SEQID` (487, 0x1e7), one word, a sequence number N from the counter at pipe state +3528, sent after the retrace record is queued (`kona_retrace_activate`).
6. The pipe reaches the marker in stream order; the next video interrupt reads `HH_SEQID`, completes the swap and wakes the window's sleepers.

No other token carries a swap. A swap group adds `SWAP_CNTRL` (0x1db) with 0 or 1 and, in mode 2, `HP_TBUS_1` (0xe2) twice with 0x478478; a multi-pipe member adds `HP_DPLEX_SWAP` (0x166, payload 1) before step 4. **Established** (devices/dg). What the display hardware does with each bit of the mode byte is **unknown: no shipped software or published source depends on it**, routes tried as listed in the DG chapter.

## The clip packets

`VALIDATE_CLIP` (token 499, 0x1f3), eleven words, and `VALIDATE_READCLIP` (token 494, 0x1ee), three words, describe a window's position, its visible rectangle and the buffers it owns. Both need the privileged stream. They are sent at a context switch-in when the pane's serial number differs from the node's cached copy (`kona_act_pcx`, and only when bit 1 of the node's flag halfword is set for the draw clip), and outside a switch by `KONAvalidateclip` on the same test. **Established.**

### The eleven words

The words are the clip record `RRM_VALIDATECLIP` (1011) the X server filled in (`konValidateClip` in `kona.so`, [opengl.md](../../software/opengl/opengl.md#clips-rrm_validateclip-1011)), in the order `kona_act_pcx` sends them. The firmware pops them in that order and keeps them as 16-bit halves in its state block (`arm_validate_clip` 0x0c018168). **Established.**

| Word | Record field | Value the X server gives | What the firmware does | State |
|---|---|---|---|---|
| 1 | `xorg` | window x in screen pixels | 0x864 | |
| 2 | `yorg` | screen height - window y - window height (bottom-left origin) | 0x866 | |
| 3 | `xsize` | width in the low 16 bits, guard margin in the high 16 bits | low half to 0x868, high half to 0x88c | |
| 4 | `ysize` | height in the low 16 bits, margin in the high 16 bits | low half to 0x86a, high half to 0x88e | |
| 5-8 | piece 0 | {x, y, width, height}; the X server sends one piece equal to {xorg, yorg, width, height}, or the whole screen when the window is obscured and screen flag 0x2 is set | 0x86c, 0x86e, 0x870, 0x872, then `resolve_scissor` | |
| 9 | `fboffset` | halfword +30 of the GLX window private, or 0 | the change from the stored value is added to the six plane-base bytes 0x1d6-0x1db; stored at 0x874 | |
| 10 | `wid` | the window id the X server allocated | table below | |
| 11 | `obscured` | 0 when the clip is one rectangle equal to the window, else 1 | stored at 0x878; nonzero sets bit 0 of the clip register value | |

**The margin** is the amount the X server enlarges the window by on each side for the geometry stage: c = trunc(sqrt(s^2 - w*h/4 + 2^21) - s - 1) with s = (w + h)/4, reduced to (3840 - w) / 2 and (2184 - h) / 2 when w + 2c would pass 3840, and the same with the axes exchanged for the height ([opengl.md](../../software/opengl/opengl.md#clips-rrm_validateclip-1011)). The firmware keeps both halves and `resolve_viewport` (0x0c01872c) subtracts each from 0x800, with half the window size, to form the lower limit of a viewport-fit test. **Established** for the arithmetic and the read; the use is **inferred** to be a guard band. Computed from those formulas for a full-screen 1280 x 1024 window: c = 872, so words 3 and 4 are 0x03680500 and 0x03680400 (**computed**, not observed on a pipe).

**The window offset the firmware derives** (**established**, 0x0c018340-0x0c0183e0). With W the low half of word 3 and H the low half of word 4, it writes `PG_WIN_OFFSET_X` (0x807) = -(((0x80f - (xorg + W / 2)) & ~0x1f) / 2) and `PG_WIN_OFFSET_Y` (0x808) = -(((0x803 - (yorg + H / 2)) & ~0x7) / 2), the centre of the window against 0x800 in 32-pixel and 8-pixel steps. The clip rectangle is piece 0, clamped to the managed width and height at state 0x40 and 0x42.

**The window id** (word 10, **established**, 0x0c0183e8-0x0c018544). The firmware turns it into a pair (id field, mask field):

| `wid` | id field | mask field |
|---|---|---|
| 0 to 0x3e | `wid` | 0x3f |
| 0x3f | 0x800 | 0x800 |
| 0x40 to 0x5f | (`wid` - 0x40) << 6 | 0x7c0 |
| -1 (the null clip) | 0x3f | 0x3f |
| above 0x5f, or below -1 | 0x3f, after the message "arm_validate_clip called with bogus wid = %d" | 0x3f |

and writes the clip register `IMP_CLIP` (0x1c06) with `((id << 1) & 0x1ffe) | ((mask << 13) & 0x1ffe000)`, with bit 0 set when word 11 is nonzero. What the three ranges are on the display side (ordinary window ids, the one reserved id, and the 32 ids that select a group by mask) is **inferred** from the mask values; no shipped software names them. The null clip the kernel builds (`KONAsetnullclip`: size and origin 0, `wid` -1, `obscured` 1) therefore selects id 0x3f with the obscured bit.

**What stays unknown.** The values of `xorg`, `yorg`, `wid` and `fboffset` for a given window come from the X server's own bookkeeping (the display-id allocator, `FindBestID`, was not read; see [display-id-painting.md](display-id-painting.md)), so a Windows driver must allocate its own ids from the ranges above and keep `fboffset` consistent with the plane layout of [buffer-configuration.md](buffer-configuration.md). What `fboffset` counts is **inferred** to be words in the per-pixel record from its use as a delta on the plane-base bytes; no software states its unit.

### The three-word read clip

`VALIDATE_READCLIP` words are the read drawable's `xorg`, `yorg` and `fboffset` (`kona_act_pcx` sends clip record words +8, +12 and +60). The firmware stores the first two at 0x886 and 0x888 and adds the change in the third to the fourteen read-side plane-base bytes (0x1ea-0x1ef and 0x1f6-0x1fd) before storing it at 0x88a (`arm_validate_readclip` 0x0c018574). **Established.** It is sent only when the read pane's serial changed; a window that is its own read drawable needs only the draw clip, since the same words reach both from one record.
