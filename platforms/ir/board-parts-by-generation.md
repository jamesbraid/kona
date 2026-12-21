# Board parts and printed names by InfiniteReality generation

Which boards and part numbers published inventories show for each InfiniteReality generation, which tool prints which name, and why two names for one board can both be right. The rules that choose the board-set number are in [ir2e-ir3-products.md](ir2e-ir3-products.md#q1-board-set-value-in-block-word-0-which-value-means-which-product) and [ir4-against-ir3.md](ir4-against-ir3.md#1-the-board-set-number-and-who-reads-it); the identity-word fields are in [section 12.3 of the product page](ir2e-ir3-products.md#123-board-identity-words-scan-chain-ids-printed-on-the-brd-line). This page holds the parts table and the naming rules those pages do not.

Ratings: **established** is a verbatim line of a published `hinv`, `gfxinfo` or `configmon` capture or a published manual; a read of a shipped binary is a **software expectation**. **Observed** and **inferred** are as in [AGENTS.md](../../AGENTS.md), and so are **approximation** and **unknown**. **Reported** is a figure taken from a summary of a capture that was not re-opened: unverified, and at most `located` in this repository's grading. **Inferred** gives its reasoning. Nothing here was read from hardware.

Captures used: a rack Onyx2 with one InfiniteReality3 pipe (`gfxinfo -v`, `hinv -vm`, `configmon -h`, Nekonomicon thread 16285), a deskside Onyx2 with an InfiniteReality2 pipe (IRIXNet thread 4352), two Onyx 350 InfiniteReality4 systems (IRIXNet thread 3009 and a published `hinv` walkthrough), and an Onyx 3000 `hinv -vm` (Nekonomicon thread 16719632). Manuals: InfiniteReality4 Addendum 007-4525-001, Onyx2 InfiniteReality3 Upgrade Errata 007-3784-001, Onyx2 Deskside Owner's Guide 007-3454-005.

## Parts by generation

| Generation | Board set | GE (name, part) | RM (name, part) | TM (name, part) | DG | Texture per RM |
|---|---|---|---|---|---|---|
| InfiniteReality2 (Onyx2) | 1 | GE14-4 `030-1129-002` rev F, software expectation (deskside, no Ktown record) | two RM7, `030-1054-001` | TM7 `030-1053-001` | DG5-2 `030-1087-001` | 64 MB (code 2) |
| InfiniteReality2E | 4 | GE16-4 `030-1398-001` rev B and rev E, reported | RM9 `030-1402-001` rev B, reported | TM7-64 `030-1053-001`, reported | DG5-2 `030-1055-001`, reported | 64 MB |
| InfiniteReality3 (rack, one RM) | 5 | GE16-4 `030-1398-001` rev E, software expectation | name `RM9` on `030-1402-001` rev E | `030-1588-001` | DG5-2 `030-1242-001` rev D; GVO option `030-1184-002` rev B; Ktown `030-1067-001` rev F | 256 MB (code 4) |
| InfiniteReality3 (Onyx 3000, I-brick and X-brick pipes, two RMs) | 5 | GE16-4 `030-1398-002` rev B, established | name `RM10` on `030-1402-002` | `030-1588-002` | DG5-2 `030-1242-001` with TVO `030-1511-004` on one pipe, `030-1055-001` on the other; KTOWN2 `030-1593-001` rev H on the I-brick pipe | 256 MB |
| InfiniteReality4 (Onyx 350) | 6 | GE16-4 `030-1398-002` rev B, established (a `030-1800-001` rev K is reported) | name `RM10` on `030-1651-004` and `-005`, four RMs | TM9-1024 `030-1650-004` and `-005` | DG5-2 `030-1242-001` rev K; TVO `030-1511-004` rev C; KTOWN2 `030-1593-001` rev H | 1024 MB (code 6) |

Reality (set 2) uses GE14-2 `030-1051-002`, RM8-16 `030-1130-001` and DG5-2 `030-1055-001` (reported), prints 16 or 64 MB per RM, and is covered here only for its set number.

Consequences for a driver or an inventory writer:

- IR2E and IR3 share the GE16-4 part and the RM part `030-1402-001`. They differ in the RM type bits, the TM part and the DG5 part.
- IR3 and IR4 share the DG5-2 part `030-1242-001` and differ in revision.
- Every RM record in a pipe is read on its own, so the firmware's mixing errors are the only constraint between slots.
- The DG5 option board (GVO, TVO, DPLEX, DVP) is a separate one-wire record (`DGOPT`) and a separate field of the display identity word. DG5-2 and DG5-8 differ in the channel-count bits (2 against 8); the DG5-8 sample prints no option line, with option field 7.

## What gfxinfo printed for the inventory memory fields

Two published `gfxinfo -v` captures give printed values for inventory fields that the table above does not carry. Both are second-hand posts. The mapping from each printed line to a configuration-record field (`befram`, `colmap`, `extgamma`, per-RM `texram`) is inferred, and the units the record stores are unknown.

| Printed line | IR3 rack Onyx2 (Nekonomicon thread 16285, 2007-12-03) | IR2 deskside Onyx2 (IRIXNet thread 4352, 2024-07-21) |
|---|---|---|
| back-end FIFO RAM | "4MB external BEF ram, 32bit path" | same line |
| colour map | "32K cmap" | "32K cmap" |
| external gamma | none printed (not a zero, the line is absent) | "64K external gamma" |
| texture memory per RM slot | "256MB/-/-/-", with "1 RM10 board (of 1) 1/0/0/0" | "64MB/64MB/-/-", with "2 RM7 boards (of 2) 1/1/0/0" |

A "-" is `gfxinfo`'s marker for an absent board. **Established** for what each capture printed (the line is verbatim in a published post). No frame-buffer byte size can be derived: the depth class is printed as a name only ("Small" on the rack machine at a 1920x1200 managed desktop, "Medium" on the deskside at 1600x1200).

## Which tool prints which name

- **`gfxinfo`'s RM name follows the board set, not the board.** Software expectation (`gfxinit` 6.5.30, the RM name routine; the summary lines of the captures agree): set 0 prints RM6, set 2 RM8, set 5 RM10, set 6 RM11; sets 1, 3 and 4 print RM7, or RM9 when every populated slot's one-wire name field reads `RM9` and its flag bit 2 is clear. The captures agree: the IR3 pipe prints "1 RM10 board", the IR4 pipe "4 RM11 boards", the IR2 pipe "2 RM7 boards".
- **`configmon` and `hinv -m` print the name stored on each board.** Established (captures). On the IR3 rack the GE record reads `GE16-4` (`030-1398-001` rev E), the Ktown `KTOWN` (`030-1067-001` rev F) and the RM record `RM9` (`030-1402-001` rev E; `configmon` only, `hinv -vm` prints just the GE and Ktown lines). On the IR4 Onyx 350 the verbose `gfxinfo` page reads `GE16-4`, `KTOWN2`, `RM10` (parts `030-1651-004` and `-005`), `TM9-1024`, `DG5-2` and `TVO`.
- **So RM9 against RM10 is not a disagreement.** `gfxinfo` prints `RM10` because the pipe firmware saw an RM slot of type `0xb` and stored board set 5. `configmon` prints `RM9` because the physical board's stored name is `RM9`. One generation later the IR4 summary says `RM11` while the board's own name is `RM10`. **Inferred** for `configmon`: it reports the name the node PROM copied from each board's one-wire page into the hardware inventory; no `configmon` binary was read.
- **The kernel's board name is the host's, not the generation's.** `gfxinfo` prints `KONAL` on IP27 hosts and `KONAD` on IP35 hosts in every capture, whatever the generation ([ip35-attach.md](ip35-attach.md#which-members-differ)). The two IR2/IR3 captures also agree on `4 GEs (of 4), occmask = 0x0f`; the channel count (8 against 2) follows the display identity word, not the generation.
- **One name per host build of `kona.a`.** The name is a string in `kona_edtinit.o`, so the host kernel being linked chooses it:

  | Host | Board name | Where it is read | Rating |
  |---|---|---|---|
  | IP19 (R4400 Onyx and Challenge) | `KONA` | `usr/cpu/sysgen/IP19boot/kona.a` of IRIX 6.5.22 (SHA-256 `be0cab5e3ea4a98bddb40edeb8a6f6d8786af029a70f433a03ee13de570ec685`), member `kona_edtinit.o`, `.rodata` +0x70 (member file offset +0x12c8) | Established |
  | IP21 (R8000 Onyx, TFP) | `KONAT` | the IRIX 6.5.5 driver source defines it for the IP21 build; no `kona.a` for IP21 is on any medium held, and the 6.5.22 IP21 installation kernel lacks the graphics driver (no `kona` string in it, against 630 lines in the IP19 and IP25 ones) | Established for the source, **unknown** in a binary and in a capture |
  | IP25 (R10000 Onyx and Challenge) | `KONAS` | `usr/cpu/sysgen/IP25boot/kona.a` of IRIX 6.5.22 (SHA-256 `2a92a1f720f474d0146c1ea7b9d7b47e194465434c95b76e7ac3d55f62cafe16`), `kona_edtinit.o`, `.rodata` +0x70 (member file offset +0x1260) | Established |
  | IP27 | `KONAL` | 6.5.30m and 6.5.22 `kona.a` | Established |
  | IP35 | `KONAD` | 6.5.30m and 6.5.22 `kona.a` | Established |

  **Established** (IRIX 6.5.22 IP19 and IP25 `kona.a`, `kona_edtinit.o` read in full, SHA-256 of the member files `60f9e3f66ac241d31e22c81ece5cbc8329ad17fbda124428ef95913bbbc2e4a4` and `28c71bf437818e8c5e02e2a74d0210b7e86b59a2defc216e2582020a45be0bb9`): in each build `kona_alloc_bdata` calls `bcopy` with the string at `.rodata` +0x70 as the source and the pipe state at +204 as the destination (the start of the board record that ioctl 102 returns), 5 bytes on IP19 (`jal` at 0x22c, source formed in its delay slot) and 6 on IP25 (`jal` at 0x1cc, source formed at 0x1d0), which is the name with its terminating zero. That is the same site and the same neighbouring strings as the IP27 and IP35 builds; no other member of any of the four archives holds a name of this shape. The IRIX 6.5.0 base-media builds (IP19 `kona.a` SHA-256 `e829ee4d42e8f920fcd7ab895aa1420b794ac5876fd2bc8747dd31d67e8cf151`, IP25 `dcf5e20bf1ffebcfaa30adcd25dd5d90e5fafc55ed8c6d35bbc5520716b678a3`, not pinned in `root/`) carry the same two strings in `.srdata` +0x38. IRIX 6.5.22 is the last release with an IP19 or IP25 kernel: the 6.5.23 and 6.5.24 install databases list `IP27boot`, `IP30boot`, `IP32boot` and `IP35boot` only. The two archives hold the first-generation host-interface members (`kona_edtinit_hip1.o`, `kona_intr_hip1.o`, `kona_mapram_hip1.o`) where the IP27 and IP35 archives hold the `_hip2` ones, and the same 28 members otherwise.

  **Software expectation:** the name a pipe prints is the string its host kernel copied, so an IP19 host prints `KONA` and an IP25 host `KONAS`. **Observed** (published captures, [published-sources.md](../../references/documents/published-sources.md)): the two `KONAS` posts that show a CPU line show IP25, and no post pairs `KONA` with a CPU line. The IP19 and IP25 builds are therefore both read, not only inferred from the captures. `KONAT`: the 6.2 install database and the extracted 6.5.0 and 6.5.22 media list `gfx.o`, `gfxs.a` and `rrm.o` for IP21 and no `kona.a`, so whether any IRIX release ever shipped the InfiniteReality driver for an IP21 host is **unknown**. The 6.5.0 and 6.5.22 `usr/gfx/arch/` directories hold `IP19KONA` and `IP25KONA` but no `IP21KONA`, while the earlier RealityEngine family has `IP19REV`, `IP21RET` and `IP25RES` (**established**, listings); the suffixes T and S of `KONAT` and `KONAS` repeat those of `RET` and `RES` (**inferred** pattern, consistent with the source's assignment of `KONAT` to IP21). An IP21 `usr/cpu/sysgen/IP21boot/kona.a` from a patch for 6.2 or from a 6.5.x overlay disc not held here, or a `gfxinfo` or `hinv` post from a TFP Onyx with a `KONAT` pipe, would settle it. The userland ksync library of the 6.5.0 base media lists `KONA`, `KONAT`, `KONAS` and `KONAL` with the same class word as board names it accepts (`usr/lib32/mips3/libksync.so.1`, SHA-256 `67582ac55b93222cb2fcc825419213c5d51b6c099585a1603826b3c874c08f4b`, not pinned in `root/`; name records at 0x07d123dc to 0x07d12400, each a name pointer, the class word 8 and the word 2: **established**), so `KONAT` is a pipe name of this family and not a typo.
- **The kernel driver formats no text.** Software expectation (`KONAinfo`, `kona_info.o`, 6.5.30 and 6.5-base): ioctl 102 copies out up to 0x7a0 bytes of the board record from the pipe state unchanged ([kernel.md](../../software/kernel/kernel.md)), so every printed name above is composed in user space.
- **Which board a pipe's `0x8800` read comes from** is unknown; see the product page's [attach probe section](ir2e-ir3-products.md#q5-what-the-pipe-returns-for-the-0x8800-and-0xb00-selectors).

**Unknown:** whether the physical RM generation of part `030-1402-001` differs between its IR2E and IR3 uses. The same part appears in IR2E reports at rev B with a 64 MB TM7 (`030-1053-001`) and in the IR3 capture at rev E with a 256 MB TM (`030-1588-001`), and the firmware sees RM type 6 on one and `0xb` on the other. Either the RM revision or the attached TM sets the type bits. Would be settled by a capture that pairs the RM one-wire page name with the `rm0:` identity words for both uses.

## InfiniteReality4, published

**Established, published** (007-4525-001 PDF pp. 2-4): an IR4 pipe is a GE16-4, a DG5 with at least two channels (DG5-2) and the RM11. As an upgrade it replaces the GE, DG and RM at pipe-component level and needs IRIX 6.5.17 or later. Texture goes from 256 MB to 1024 MB per pipe and the frame buffer from 80 MB to 2.5 GB per RM11; a pipe still has one GE and one DG5 and one, two or four RMs. The Onyx 3000 and 300 hosts use Ktown2; the Onyx2 deskside uses none.

**Software expectation, software:** the firmware makes an IR4 pipe board set 6 (RM type `0xe`) and the kernel makes it set 6 (display-bus field 2). The IR4 pipe has its own scan-chain layout. Whether the 6.5.17 kernel is the first to contain set 6, and 6.5.7 the first to contain set 5, is **unknown**: only 6.5.30 binaries were read. Would be settled by the `kona.a` and `gfxinit` of IRIX 6.5.7 and 6.5.17 overlays.

## Deskside with an InfiniteReality3 or 4 set

The answer is in [the RM page's enclosure paragraphs](../../devices/rm/README.md): the published deskside guide says nothing about IR3, the IR4 addendum covers the deskside, and no shipped software refuses a pipe by enclosure. One public 2025 forum post (unverified, [published-sources.md](../../references/documents/published-sources.md)) reports a GE16-4 (an IR2E pipe) at `/hw/module/1/slot/io4/kona` on a four-CPU, two-node machine: the base-I/O PROM (6.156) is said to have rejected the pipe's EEPROM state word `0x2020202` and printed `kl_graphics_install: installation failed`, and after a manual `startgfx` `gfxinfo` recognised the whole pipe. The machine is not stated to be a deskside, so that it is one is **inferred**. **Unknown:** the base-I/O PROM's EEPROM check for a GE16-4 with an IR3 or IR4 RM, and any public deskside IR3 or IR4 inventory. Would be settled by a `hinv -m` and `gfxinfo -v` from a deskside (`4P1G5` midplane) with `GE16-4` and RM type `0xb` or `0xe`, or by decompressing the base-I/O PROM and reading its KONA install path.
