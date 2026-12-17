# Textport: the command port

The textport is the console path the pipe uses before any X server or GL client
runs. Its command port is the flow-controlled window offset `0xc10000`
(`XG_FC_GFX`, see [xg page](../../devices/xg/README.md)). The kernel driver writes
to it with the routines in
[kernel.md](../../software/kernel/kernel.md#textport-drawing-kona_setcolor-kona_mapcolor-kona_point-kona_box-kona_unblank-kona_movechar-kona_bitmap-kona_tportinit),
and the pipe's EEPROM boot program answers it, as read in
[tport.md](../../software/ucode/tport.md#textport-command-handler).

This page only lines the two sides up. Every sender fact is read from the
kernel objects and every receiver fact from `tport.bin`, both in the 6.5.30m
files the cited pages already document, and is graded there. A second sender,
the node PROM, is not covered: no PROM image is among the files this
workspace reads, so nothing about how the PROM drives the port is recorded.

## Wire shape

**Established** (the kernel senders, `kona_tport.o` 0x0-0xccc, and the pipe's
handler, `tport.bin` +0xed40). A command is one word `1`, then a sub-command
number, then that sub-command's operands. There is no count word; the
operand count is fixed for each number except 10, which has its own header.

| Number | Kernel sender and operands | Pipe handler (`tport.bin`) |
|---|---|---|
| 1 | `kona_unblank`: `1, 1, 0` | blank or unblank channel 0 by the flag (+0xeba4) |
| 2 | `kona_setcolor`: `1, 2, color` | set the drawing colour index (+0xeb48) |
| 3 | `kona_mapcolor`: `1, 3, index, r<<2, g<<2, b<<2` | define a colour-table entry (+0xeb50) |
| 4 | `kona_movechar`: `1, 4, x, y` | set the text position (+0xebb8) |
| 5 | `kona_box`: `1, 5`, low edges lowered by one and clamped at zero | order each pair, draw a rectangle (+0xeb70) |
| 6 | `kona_point`: `1, 6, x, y` | draw one primitive in the current colour (+0xeb64) |
| 7 | none: no kernel routine sends it | move the hardware cursor to x, y (+0xebac) |
| 8 | `kona_tportinit`: `1, 8, xsize, ysize` | reinitialise the console for that size (+0xec6c) |
| 9 | `kona_alive`: `1, 9, 0`; one reply word, `0x1234abcd` | mailbox check, reports `0x1234abcd` or `0xdeadbabe` (+0xec94) |
| 10 | `kona_bitmap`: `1, 10`, six header words, then packed bitmap words | draw a 1-bit glyph at the text position (+0xebc4) |
| 12 | `get_graphics_info`: `1, 12, 0`; five reply words | five-interrupt configuration report (+0xeca8) |

Sub-command 7 is the only one of these the kernel never sends. The pipe-side
reading above makes it a cursor move, so its role is not open; why the kernel
does not use it is.

## Bitmap (number 10)

The header is six words: width, height, x origin, y origin, x advance and y
advance, each a sign-extended halfword of the caller's glyph record. The
packing of the bitmap words that follow is **established** in the `kona_bitmap`
entry of [kernel.md](../../software/kernel/kernel.md#textport-drawing-kona_setcolor-kona_mapcolor-kona_point-kona_box-kona_unblank-kona_movechar-kona_bitmap-kona_tportinit).

## Reply words

The reply loop is `receive_armdata` in `kona_tport.o` (0xce8, **established**
0xd2c-0xd88, see [kernel.md](../../software/kernel/kernel.md#textport-control-and-discovery-kona_alive-receive_armdata-kona_getdesc-get_graphics_info-kona_earlyinit-find_konapipe)).
For each word it polls window `0x800238` for bit `0x10`, then reads `0x800240`,
writes 0 to `0x800240` and writes `0x10` to `0x800238`. A timeout returns
-1 and leaves the words already read in the buffer.

## The PROM as a second sender

**Established** (IO6 PROM image, unpacked `io6prom` segment, board function table at 0xae860): the PROM waits for `HH_GFIFO_LEVEL & 0x7fe` to read zero (at most about 5000 reads, no delay), stores each command to `0xc10000`, and attaches no flow control, kicks nothing and reads no reply. It sends sub-commands 1, 2, 3, 4, 5, 6, 8 and 10 with the kernel's operands, and also sub-command 7 with both coordinates rounded down to a multiple of 4. Details and the kernel's character-cell order are in [the non-IRIX driver page](non-irix-driver.md#2-textport-behaviour).

## What the IRIX 6.5.7 PROM's pipe text driver source says

Aliases: stand-alone PROM textport driver, `kona_box` fill rule, `kona_alive`, `check_pipe_sync` from the host, `kona_initpipe`, drain rate of the pipe, textport box edges, 10-bit colour map entry.

**Established** (IRIX 6.5.7 source of the stand-alone PROM's InfiniteReality text driver, read in full; it agrees with the shipped IO6 PROM sender read above and with the kernel's `kona_tport.o`).

| Question | Answer |
|---|---|
| Which box edges does the pipe's textport box draw? | The driver's callers pass rectangles that include both corners. The pipe's own box routine leaves out the left column and the bottom row, so the driver lowers the two low coordinates by one before sending (clamped at zero) and sends the high coordinates unchanged. Net effect on the screen: columns x1 to x2 and rows y1 to y2, all inclusive. This is the stated reason for the "low edges minus one" in the table above, not an inference from the binaries. |
| Does an emulator's textport fill rule rest on this driver? | The fact (the pipe omits the left column and bottom row of the box it is given) is written in the PROM driver source and also read independently from the shipped PROM and kernel senders and from `tport.bin`'s `tp_draw_box`, so a model can cite either. Yes: the fill rule in the QEMU `sgi-origami` branch's `hw/misc/sgi-kona.c` (columns x0 + 1 to x1, rows y0 + 1 to y1, the sender's low edges lowered by one and clamped) was introduced by commit 40d739f6c01d (2026-10-30, "hw/misc/sgi-kona: leave out a textport box's left column and bottom row"), and its comment cites this driver and the shipped textport firmware. The pipe-side fact is established; that the model's commit exists is a statement about the emulator, not the pipe. |
| What colour range does a colour-map entry take? | The driver's callers use 8-bit components; the driver shifts each left by two because the pipe's routine expects 10-bit components. The pipe then masks to 12 bits (above). |
| Does anything wait for the pipe to drain? | Before every command the driver polls `HH_GFIFO_LEVEL` under the level mask until it reads zero, at most 5000 reads with no delay, then sends the command regardless. No drain rate appears anywhere in the source; the bound is the only figure. |
| How does the PROM check the pipe is alive? | It empties the FIFO as above, writes 0 to `HH_ARM_MBOX`, sends `1, 9, 0` (the pipe's mailbox self-check) and busy-waits 10 ticks, then polls the ARM bit of `HH_INTR_STATUS` with a 2-tick wait between polls: at most 100 polls from the install probe and 5000 by default. A tick is `DELAY(1500)` microseconds in the source, so about 15 ms before the first poll, about 0.3 s total at 100 polls and about 15 s at 5000. On a hit it reads `HH_ARM_MBOX`, writes 0 to it and writes the ARM bit back to `HH_INTR_STATUS`. Success means the reply word equals the success code (`0x1234abcd` by the pipe-side reading above); a timeout, or any other word, means not alive. (The tick figure is computed from the source's own delay macro; not measured.) |
| What do the five words of the configuration report (sub-command 12) hold? | In order: number of geometry engines, number of raster boards, number of channels, screen width, screen height. The driver sends `1, 12, 0`, waits 200 ticks (about 0.3 s), receives five words, and keeps only the last two; a negative width or height falls back to 1280 and 1024. |
| What does an alive check do when the engines never answer? | Nothing on the host side beyond the bounded poll above. The pipe's own wait for the engine mailbox is in [tport.md](../../software/ucode/tport.md) (`tp_check_mailbox`, up to 0x0f000000 loops) and [arm1_firmware.md](../../software/ucode/arm1_firmware.md) (`check_pipe_sync`). |

## Open

- Which sub-commands the PROM's character routine sends per character, and in what order: the generic console layer above the board
  function table was not followed.
- Which of the first three reply words of sub-command 12 the pipe fills from where: their roles (geometry engines, raster boards, channels) are
  established by the PROM driver source above, but the kernel reads and discards them.
- A separate reading claims the kernel's `get_graphics_info` checks reply words
  1 and 2 for a negative value and never reads words 3 and 4. The disassembly in
  `software/kernel/disasm/kona_tport/kona_tport.text.s` (`glabel
  get_graphics_info`) does not show that: it loads word 3 as the width and
  word 4 as the height, with 1280 and 1024 as the fallbacks, as
  [kernel.md](../../software/kernel/kernel.md) says. That reading is not used here.
