# The TVO option board (HD GVO) on a DG5-2

What the shipped software tells us about the TVO option board of the InfiniteReality3 and 4 display generator, which the published guides call the HD GVO (high-definition graphics-to-video out) when it is combined with a video breakout box: how it is detected, what the firmware writes to the display bus for it, the serial command packets it sends to the breakout box, and what the host software checks. First configuration only: IRIX 6.5.30m installs of the X modules, `setmon`, `gfxinfo`, `irsaudit` and `ircombine`, and the display-generator firmware `arm1.u`. It is the TVO counterpart of [gvo-option.md](gvo-option.md); the GVO and the TVO are different boards with different channel ids.

Grades: **established** (read in full from a routine or table, cited; for software this is what the software requires or does, not what hardware does), **inferred** (reasoned, with the reason), **unknown** with what would settle it. No hardware was used. Addresses are ARM addresses of `arm1.u` 6.5.30m (listing in [arm1.s](../../software/ucode/arm1.s)) unless a file is named; display-bus words are the ARM address minus 0x600000, divided by 4.

## 1. Names

- **Established, published** (*Onyx 3000 Series Graphics System Hardware Owner's Guide*, 007-4264-002, Table 2-1, printed p. 43): a DG5-2 comes as "TVO (HD-GVO) daughterboard", "two high-resolution video outputs and two high-definition graphics TMDS video outputs (TVO)". So TVO is the daughterboard, HD-GVO its marketing name.
- **Established, published** (*Flashing the VBOB for Use with HD GVO (DG5-2/TVO)*, 007-4636-001, pp. 1-2): HD GVO is the "DG5-2/TVO board set and TOI option": the graphics board set is joined by TMDS cables to a video breakout box (VBOB) whose firmware must be the HD GVO one, not the DMediaPro DM5 one, and whose `TOI` daughtercard is removed while the firmware is flashed. `gfxinfo` prints "TVO option detected" on such a system. The breakout box guide (007-4243-003, p. 9) lists an optional dual-link TMDS input and names HD GVO and DM5 as products that bring the DVI option with them.
- **Established** (`usr/gfx/setmon`, `usr/lib/X11/dyDDX/konal.so` strings): the shipped tools write the board as "TVO/HDGVO" ("TVO/HDGVO only works with 2 channel systems", "Onyx does not support TVO/HDGVO option board"), and `HDGVO` alone in the format rules (section 6). `usr/gfx/gfxinfo` prints "TVO option detected". `hinv` has no TVO line (the IRIX 6.5.30 `hinv` has no string for it).
- **Established** (`usr/gfx/ircombine`, parser at 0x10073e94, and the shipped manual page, [section on slots](README.md#slot-numbers-of-the-option-channels)): two channel names exist. `tvo` is combination slot 13; `hdgvo` is slot 14 and the manual page calls it "the tvo board combined with vbob acting as hdgvo". Slot 14 is the only slot whose channel gets the breakout box commands (section 5).

So there is one option board, the TVO, and two uses of it. "HD GVO" is the TVO with a breakout box; this page treats the host-visible hardware as the TVO plus the serial control channel it shares with the breakout box.

## 2. Detection

- **Identity word (established, [setup-tools.md](../../software/userland/setup-tools.md), [ir2e-ir3-products.md](../../platforms/ir/ir2e-ir3-products.md)).** Bits 21-19 of the display board's identity word are 3 for a TVO (6 GVO, 7 none). The published IR4 capture reads `f9191002` (observed on an Onyx 350). The channel count is bits 18-16 plus one: 2.
- **Option mask (established).** `dgGetBoardConfig` turns type 3 into the mask 0x40 (request 18); the X module logs it as "opt mask". In the X module's per-screen record builder (`konal.so` 0x1474490, [README](README.md#where-the-records-channel-count-and-option-type-come-from)) mask 0x40 adds one channel whose physical id is 0x5e.
- **Firmware table (established; decoded again here from `arm1.u` file offset 0x41618, 17 entries of four big-endian words: id, board-type mask, board type, flags).** The entries for board type 3 are ids 0x5e, 0x5f and 0x60, mask 0x7e, flags 0. The comparison entries: ids 0x1e, 0x1f, 0x20 are type 2 (flags bit 31), 0x2e to 0x31 type 1, 0xc9, 0xca and 0xd9 type 5, 0xc6, 0xc7 and 0xe6 type 6 (flags 0xc0000000), 0xde type 4. So the TVO has three video-output chips, ids 0x5e, 0x5f and 0x60, whose register blocks are at bus 0x200 + 0x100 x id, that is 0x5e00, 0x5f00 and 0x6000 ([VOC registers](README.md#voc-registers)). This answers the earlier open item of which option board the id group 0x5e-0x60 belongs to: it is the TVO, by its board type 3, by `dgMakeTvoFetal` (below) and by `dgConfigureHDGVO` being called for channel 0x5e.
- **Identity records (established, published captures; observed).** DG board 030-1242-001 with a separate option record named TVO, part 030-1511 (rev C, dash 004, seen in a published Onyx 350 `gfxinfo -vv`; [published-sources.md](../../references/documents/published-sources.md)). `irsaudit` checks "NIC name field must be TVO." and the part "030-1511" ([video-bus.md](video-bus.md)), and refuses "Invalid configuration: DG5-8 + TVO".
- **Rules the X module applies (established, [README](README.md#the-hardware-description-and-the-option-rules)).** The combination checker refuses a TVO on a class 0 (first-generation Onyx) target and on any target whose channel count is not 2.
- **Kernel (established by absence).** The kernel's list of display-bus accesses (cursor, swap strobe and video-DAC blocks, [What the driver can reach](README.md#what-the-driver-can-reach)) has none of the words this page names (0x8400, 0x6300, 0xa000, 0xa001); the kernel does not detect or drive the board.

## 3. Initialisation and mode

- **`dgMakeTvoFetal` (established, 0x0c00a548-0x0c00a5ac).** Clears bits 12-11 of the firmware's saved copy of the option mode word and sets bit 11 (value 1 in the two-bit field), stores the word to ARM 0x621000 (display-bus 0x8400), and then starts the serial-bus controller at bus address 0xa000 (`i2c_init`, 0x0c00d6fc). It is called from `DoDGRqstFetal` and `DoDGRqstXServerVideoInit` for board type 3 ([request table](../../software/ucode/dg_requests.md)). The GVO writes the same field value 1 to the same word; DPLEX and DVP write 2 ([gvo-option.md](gvo-option.md)).
- **No logic download (established by absence).** The only X module loaders are `LoadXilinx`, which feeds the GVO's `dgo.mcs` (type 0 only), and `LoadPabXilinx` for the Sirius option; the module names no TVO or HD GVO logic file, and `usr/gfx/ucode/KONA` holds none. The board's configuration therefore comes from somewhere the host does not drive, or is fixed; which is **unknown** (a netlist or the board's configuration device would settle it).
- **Clock.** `irsaudit` carries "Programming the TVO PLL for voc %d" and a scan-chain register named `TVO_CONTROL_REG`; the TVO diagnostics (`TEST_tvoconn`, `TEST_tvoregs`, `TEST_tvo_vocreg`, `TEST_tvo_vocspreg`, `TEST_tvo_voccpbuf`, `TEST_tvo_vocdblbuf`) are boundary-scan and VOC register tests ([irsaudit.md](../../software/diags/irsaudit.md)), not display-bus accesses of the run-time stack. No display-bus clock register of the TVO is written by the firmware.

## 4. Per-format register writes

- **Pixel mux (established, `DoDGRqstLoadFormat` 0x0c00b6e8-0x0c00b728).** For channels 0x5e-0x60 the firmware read-modify-writes ARM 0x618c00 (display-bus 0x6300), one word, with delay loops around the store, from the format record's word 25 (`VideoClockRatioDenominator`, [the LoadFormat table](README.md#the-loadformat-request-383-words)): the low six bits become 0x20 for 1, 0x0c for 2 and 0x1f for any other value, and bit 6 is cleared in every case; the other bits are kept. What the bits select downstream is **unknown**; the three values are presumably the three pixels-per-clock settings (**inferred** from the divisor).
- **Serial programming trigger (established, 0x0c00b770-0x0c00b7a0).** After the load, when the channel is 0x5e and the record's word 275 is nonzero, the firmware sets the channel record's flag word at +0x180 to 1 and calls `dgConfigureHDGVO` (section 5). Word 275 is the "copies another channel" flag that `ircombine`'s `hdgvo` channel sets, so a bare `tvo` channel (slot 13) is **inferred** to carry no serial programming ([README](README.md#loading-a-combination-channel)).
- **Data format (established, `DoDGRqstDataFormat` 0x0c00c280, request 88).** For ids 0x5e-0x60: bits 12-11 of the mode word are set to 1 and written to 0x8400 as above, then one serial packet is sent to slave 0xee: length 3, 0x01, 0x99 and one byte chosen from the data format code, which must be 3 to 9, by this table: 3 gives 7, 4 gives 3, 5 gives 4, 6 gives 1, 7 gives 2, 8 gives 5, 9 gives 6. Any other code sends no data byte. The meaning of the codes is **unknown**; for the GVO the codes are pixel formats ([gvo-option.md](gvo-option.md)).

## 5. The serial channel

**The controller (established, `i2c_init` 0x0c00d6fc, `i2c_start` 0x0c00de40, `i2c_stop` 0x0c00df58, `i2c_sendbyte` 0x0c00dfb4, `i2c_recvbyte` 0x0c00e054).** It sits at display-bus 0xa000 (data word) and 0xa001 (control and status word). Init writes 0x80 to the control word, sleeps, and writes 0x50 to the data word. A transfer starts by writing 0xc1 to the control word, the slave address to the data word and 0xc5 to the control word; a byte is a store to the data word followed by polling the status word, up to 30000 reads, until bit 7 is clear, then reading bit 3: clear means acknowledged (the routine returns 1), set means no acknowledge (0); a stop writes 0xc3 to the control word. Every step is separated by a sleep of 22000 ticks and short delay loops. **Inferred** from the values (0x80, 0xc1, 0xc3 and 0xc5 are the usual enable, start and stop codes, status bit 7 busy and bit 3 last-bit-received) that this is an I2C bus controller of the PCF8584 kind; no source names the part.

**What it talks to (inferred).** The slave addresses are 0xee for writes and 0xef for reads; the packets below are the breakout box's command set (the request names are `VBOBCommand` and `GetVBOBReply`), carried to the box inside the display cables' serial channel (**inferred**: the same bus carries the monitor's DDC channel, `irsaudit` "DG5 - Test I2C Bus/DDC Display Data Channel", and the TMDS cables carry DDC). The VPro stack drives the DMediaPro DM5 with the same framing to the same slave pair, and with the command bytes 0x98, 0x99, 0x9b, 0xa0, 0xa2, 0xa4 and 0xa9 among others; its 0xa0 and 0xa4 requests carry the same (index, value) pairs as transactions 4 to 6 and 8 here, case by case for high and standard definition. That is **established** from the VPro repository's DM5 page (the kernel's message builder and the X module's loader were read in full); that one device sits behind both is **inferred**.

**Framing (established).** `DoDGRqstVBOBCommand` (request 91, 0x0c011d8c): start to 0xee, a length byte equal to payload word 0 plus 2, a zero byte, payload word 1 (the command), then payload word 0 bytes from word 2 onward, stop. `dgConfigureHDGVO` (0x0c00caa4) instead sends, in each transaction, a length byte, then a one byte (0x01) in the position where the VBOB command has the zero byte, then the command. What the byte after the length means (0 or 1) is **unknown**.

**The nine configuration transactions (established, read in full from the listing).** `dgConfigureHDGVO` takes the format record (the 383-word LoadFormat payload; the offsets are word n at +4n). Each transaction is a start to 0xee, the bytes below, a stop. "Info" is the format-info block of `dgSendHDGVOFormatInfo` (0x0c00cea4): word 22 (total pixels per line), word 24 (active pixels per line), word 21 (total lines), then word 303 (field 0's line count, plus 1 when the total is 525), each high byte first, then a tail chosen by the total lines T: for 525: 01, 0a, word 304 high, word 304 low, 10, 11; for 625: 01, 39, word 304 high, low, 16, 17; for 750: 02, low byte of T, 00, 00, 19, 00; for 1125 with two fields per frame (word 20 equal to 2): 02, 34, word 304 high, low, 14, 14; for 1125 otherwise: 04, low byte of T, 00, 00, 29, 00; any other T sends nothing after the four words. "SD" means T is 525 or 625, "HD" any other value.

| # | Bytes after the slave address |
|---|---|
| 1 | 10, 01, 98, Info |
| 2 | 12, 01, a2, then 06 for SD or 05 for HD, Info, then 01 for SD, otherwise 04 when the frame rate (word 19) is 59.94, 29.97 or 23.976 and 05 for any other rate |
| 3 | 03, 01, 9a, then 02 for SD or 01 for HD |
| 4 | 04, 01, a0, 02, then 02 for SD or 01 for HD |
| 5 | 04, 01, a0, 03, then 02 for SD or 01 for HD |
| 6 | 04, 01, a4, then 03 for SD or 01 for HD, 07 |
| 7 | 04, 01, a4, then 04 for SD or 02 for HD, 08 |
| 8 | 04, 01, a4, then 01, 09 for SD or 03, 0a for HD |
| 9 | 04, 01, a4, then 02, 09 for SD or 04, 0a for HD |

The length bytes agree with the byte counts (transaction 1 has 2 + 8 + 6 = 16 bytes after the length; transaction 2 has 3 + 14 + 1 = 18). The frame rate test compares word 19, the rate times 65536, with 3928227, 1964113 and 1571291. **Unknown:** what each command byte (0x98, 0x9a, 0xa0, 0xa2, 0xa4, 0x99) does in the box; the second byte after 0xa4 (7 to 0xa) reads as a register or channel index. **Inferred** from the same bytes in the DM5 driver that they are the chip's register numbers.

**Phase and blank (established).** The horizontal-phase and vertical-phase requests (0x0c011780 and 0x0c011a4c) for channel 0x5e, when its record flag +0x180 is 1, send `DoDGRqstVBOBCommand` the payload 5, 0xa3, a mode byte (2 when the total lines are at most 625 in the horizontal handler and at most 600 in the vertical one, else 1), the high and low bytes of a line phase, and the high and low bytes of the pixel phase divided by 100; on the wire that is 07, 00, a3 and five bytes. The channel-blank routine (`dgBlankChannel`, call at 0x0c007024) sends command 0x9b for the same channel; its count and value bytes were not decoded. The inconsistent 625 and 600 thresholds are as found.

**Reply (established, request 92, 0x0c011e0c).** Start to 0xef, two one-byte reads, a stop; if the first byte is 0 or 0xef there is no reply; otherwise a second read of that many bytes (at most 0x28) with the last read not acknowledged. Who calls request 92 and what the bytes mean is not shown by any held software (**unknown**).

## 6. Software rules and formats

- **Formats (established, `usr/gfx/ucode/KONA/dg4/vfo`).** Eleven `HDGVO_*.vfo` files: 720x486_5994i, 720x576_50i, 1280x720_5994p and _60p, 1920x1080_2398p, _2398psf, _24p, _24psf, _50i, _5994i and _60i. The X module and `setmon` name the 625-line one `HDGVO_720x576_5994i.vfo`, which is not on the media (the media file is `_50i`); whether a 625-line HD GVO load fails is **unknown**. `usr/diags/IR/data/tvo.vfo` is a diagnostic format.
- **`setmon` rules (established, strings only; the conditions were not traced).** "HDGVO must be set to external sync source" and "HDGVO %s output must have %s as external sync format": an HD GVO combination needs the external sync source and a particular sync format for each output ([combination-files.md](combination-files.md) shows `640x486_30i` for the 720x486 file). "TVO/HDGVO only works with 2 channel systems".
- **Inferno (inferred, carried from the stonewire notes).** Inferno's installer builds `<W>x<H>+720x486_30f_hdgvo` combinations from `HDGVO_720x486_5994i.vfo` when it exists; `VideoPreviewDevice hdgvo` selects the output.

## 7. What a model must supply

1. Identity word option type 3 on a two-channel DG5-2, so the firmware's table finds VOCs 0x5e-0x60 and the X module adds channel 0x5e (a VOC whose register 0x31 reads back what was written, [gvo-option.md](gvo-option.md)).
2. Display-bus words 0x8400 and 0x6300 as read-write storage.
3. A serial controller at 0xa000 and 0xa001 whose status reads "not busy, acknowledged" after each byte, or each byte times out after 30000 polls. `dgConfigureHDGVO` and the format-info sender test no byte's return value (read in full), so a failing bus slows the load by the timeouts and sleeps but does not stop it.
4. An answer to the reply read only if a caller is modelled; none is held.

## What stays open

| Open | Settled by |
|---|---|
| What the command bytes 0x98 to 0xa9 and the zero or one byte do in the breakout box | the box's firmware (`vbob_a.bin`-class images are not shipped in the held packages) or a capture of the bus |
| How the board is configured (no logic download) and its clock programming | a netlist or board photograph of part 030-1511 |
| Meaning of the pixel-mux low bits and of data format codes 3 to 9 | the GVO-like format table in the X module's data-format caller |
| Whether `HDGVO_720x576_5994i.vfo` is an error | a trace of a 625-line load |
| Who sends the reply request | the X module's callers of request 92 |
| Whether a TVO fits an Onyx2 IR2 pipe | the Onyx2 guides do not list it; a capture would |
