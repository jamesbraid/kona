# Microcode files and the host load

The shipped microcode files, their formats, and exactly what the host does to put them into the pipe, for a driver that loads the same files from the user's own IRIX 6.5.30m media. [non-irix-driver.md](non-irix-driver.md#1-loading-the-arm-firmware) has the short version and the directory table; this page adds the file inventory with hashes, the field-by-field container layouts, the store-by-store sequence, the verify pass and the error behaviour. The register and word layouts are in [formats/ucode/format.toml](../../formats/ucode/format.md).

Ratings follow the six the QEMU manual-page rules use. **Established** here means bytes of a file we hold, parsed in full (sizes, hashes, header fields, chunk lists). **Software expectation** means what the shipped loader does, read from its disassembly: it says what the host writes, not what the silicon does with it. **Inferred** has its reasoning given. **Unknown** gives the routes tried. **Observed** and **approximation** do not occur: nothing here was run on a pipe, and no hardware was read.

Sources: `usr/gfx/gfxinit` of 6.5.30m (the same file as `gfxinfo`, N32; `kona_loaducode` 0x1000ca5c and its helpers 0x1000b414-0x1000c690), the files under `usr/gfx/ucode/KONA/` and `usr/diags/IR/ucode/`, and `arm1.u` (via [arm1.md](../../software/ucode/arm1.md)). Only 6.5.30m is held, so every release column below says 6.5.30m; the 6.5.0 and 6.5.22 differences are in [irsaudit-releases.md](../../software/diags/irsaudit-releases.md#the-microcode) and [data-files.md](../../software/diags/data-files.md).

## 0. Who loads what, and when

Aliases: stock PROM download, EEPROM-resident program, `tport.bin` boot image, pipe start before IRIX, `ge11` and `arm1` load.

**The node PROM downloads no microcode. Established** (the stand-alone PROM's pipe driver in IRIX 6.5.7, read in full, and the shipped IO6 PROM sender, [non-irix-driver.md](non-irix-driver.md#2-textport-behaviour)). Its writes to the pipe are the reset sequence below, textport commands through the command port, one flow-control write at the widget, and reads of the EEPROM state. It never programs the ARM or the engines. For each pipe it finds:

1. Before registering the pipe in the hardware inventory it sends the textport alive check ([textport.md](textport.md#what-the-irix-657-proms-pipe-text-driver-source-says)). A pipe that answers is registered as it is and is not reset.
2. A pipe that does not answer has its EEPROM state word read through the indirect port ([hip page](../../devices/hip/README.md#identity-words-in-the-pipes-eeprom-area)). Only the good state registers the pipe; any other value prints "Found Bad KONA eeprom" and the pipe gets no graphics console.
3. A pipe that does not answer and has a good EEPROM is started: `HH_INTR_INFO` = 0, `HH_RESET` = 3, a read-back, `HH_RESET` = 2, then a wait of about 15 ms. The ARM boots from the EEPROM (location 0), not from anything the host stored. The PROM then sends the configuration query and the textport initialise command.

So before IRIX loads the four files of section 1, the pipe runs the EEPROM-resident program (`tport.bin`, [tport.md](../../software/ucode/tport.md)): a display-only program with a console, a colour table and cursor handling, and no geometry path. IRIX's loader (sections 3 to 5) then loads `arm1.u` and the engine files. Whether `arm1.u` replaces the EEPROM program entirely or shares its load addresses is the open point in [feedback-records-and-power-up-combination.md](../../formats/token/feedback-records-and-power-up-combination.md#2-the-stored-video-combination-at-power-up). The Everest (first-generation host) variant of the PROM driver does the same; only the register window it writes through differs.

## 1. The files

All of these are big-endian data. Nothing in any of them is a little-endian host structure.

**The four files the host loads** (`usr/gfx/ucode/KONA/`, IRIX 6.5.30m). Established: sizes and SHA-256 from the files; software expectation: the loader and ordering.

| File | Bytes | SHA-256 | What it is | Load order |
|---|---:|---|---|---|
| `arm1.u` | 465452 | `8431a8e3184c858f9426355dadf3368950e7858d425fee0b4c9d3450ab54e857` | ARM firmware, AIF image with a debug table | 1 |
| `geif.u` | 2048 | `c077a24af259d0a9e23d4b15cd460bfb48f352d557d1ec94e722776ed2fd5952` | 1024 big-endian halfwords, the engine command-slot table; no header | 2 |
| `ged1b.u` | 14411 | `41c4b5724774fe427399d8e44fd342ee2c6c521a88c21c4e3b56d59398fa97bb` | distributor program and table, container tag 0x4591 | 3 |
| `ge11.u` | 1275741 | `95724af2dc9dc5be2917f1b80927b7a43da2b1d0121b879bc0361303c6bd0e7c` | geometry-engine program, container tag 0x4593 | 4 |

**Shipped beside them and not loaded by `gfxinit`.** The loader names exactly the four files above (string table at 0x10027d98-0x10027db0, `KONA/arm1.u`, `KONA/geif.u`, `KONA/ged1b.u`, `KONA/ge11.u`), so the rest is for other tools or for display work.

| File | Bytes | SHA-256 | Role |
|---|---:|---|---|
| `ge.u` | 2526129 | `89066cc1dc88d87fbc5a5d2a12eca36e8901107c83b29fe76f02796b8261cbce` | the same program as `ge11.u` with each instruction expanded to a 32-byte record, container tag 0x4590. Handed to the loader's container reader it is skipped (section 3) |
| `ge.hex` | 1563025 | `6258b8ae9e67dd328c765f6d59793cf9f5e79a8d0f2cf30414ef32eff86aa626` | the same program as text, one 72-bit word per line; `kpm` names it |
| `ge_symbols` | 67100 | `67126e0f66aea9361c8c205bc9db435441597210c73ad4720835fc9d01e26328` | 1100 label addresses of the program |
| `arm1_kpm.u` | 7176 | `0938c672c1bf6b5af716d4972cfb4ddb7f9ba97c7be6893775d070a327930e48` | small ARM image for the pipe monitor, AIF header, no debug table |
| `ge_kpm.hex` | 4650 | `617b3f0afd02ae0e20aa58648b1a3377d4e6298393bc414ee03eaaef8e57622f` | 186-line engine program for the pipe monitor |
| `tport.bin` | 127889 | `ba8efd1cc0f830680e68948908d3da0d637fb43b5765c1eb4e3bc6f03097584a` | the textport program, in the form `ireeprom` writes to the board's flash: a 20-byte header (first word 0xbadc0ffe), a 128-byte AIF header, then the image. Not host-loadable by the sequence below |
| `dg4/`, `dgo1/dgo.mcs`, `vof/` | n/a | per file | display-board data: combination files, video-format objects, the option board's configuration. They are loaded by the video tools, not into the ARM ([dg.md](../../software/ucode/dg.md)) |

**The diagnostic copies** (`usr/diags/IR/ucode/`, 6.5.30m). Used only by `irsaudit` and `hyper`; a driver does not load them. The diagnostic `geif.u`, `ge.u` and `ge.hex` differ from the production ones.

| File | Bytes | SHA-256 |
|---|---:|---|
| `arm1.u` | 40072 | `cc20b24f7c1e4da996beb71a053b1247576af619bf923dd80221ffc888be6438` |
| `arm1_nic.u` | 13400 | `872331fc9285edfa1f7ba8ef9224152aa5324dd117997cbc66dc83d1c1016b9d` |
| `diag_arm_init.u` | 520 | `da008146e38bf9a0c98da0eadbb2dd34737c0565c3e85acabb54b1772f37636b` |
| `ge.u` | 571281 | `c3676bf1ca0f3edf0844ad28bdb0adc885ebae376d241d7741ea0e47d2da364f` |
| `ge.hex` | 363650 | `ae8bfbf6f406005841632add6080d77cf2a8b94cb2a2753194bea846ec03fadd` |
| `ge_diag_init.u` | 12082 | `7e407147118cf628093a563c5563665c04ca046bf17a63cbf93e744160431858` |
| `ge_diag_init.hex` | 7075 | `66ef30c611850ef60f736397a4f43765e74a2731b371455cbedafe17d5f38393` |
| `geif.u` | 2048 | `67596e208eb62491729b20e6b861b8da39a43d7de1065b0a3c949b14fc0e9ed9` |
| `dgo.mcs` | 93912 | `518cd70fa8b714748db380cec7c3340637cbdec4f1847981546cc1b2c4bbf38c` |

**Raster and texture boards have no microcode file.** Established (negative result): neither tree holds a file named for an RM or TM board, `gfxinit` names four files only, and the RM tests of `irsaudit` read scan-chain netlists (`rm7.chain` and the others), which are test data, not firmware. How the raster boards are set up is therefore done by the ARM through the raster-bus registers ([arm1_firmware.md](../../software/ucode/arm1_firmware.md#start-up)), not by a host load. **Unknown:** whether `kpm`'s own loader (it prints "Failure in loading ARM. File arm1.u missing or corrupt" and names `ge.hex`) does anything the `gfxinit` loader does not; it was not read.

Releases: the four loaded files are 6.5.30m here. The 6.5.0 sizes and hash prefixes are in [irsaudit-releases.md](../../software/diags/irsaudit-releases.md#the-microcode); they differ in size for all four, so a driver must take the four files from one install and never mix releases. Whether an ARM firmware of one release accepts engine files of another was not tested and no shipped code checks it (section 4).

## 2. Container layouts

**`arm1.u` and `arm1_kpm.u`: AIF.** Established, parsed. A 128-byte header, then three segments, then a debug table that is never loaded.

| Header word (byte offset) | `arm1.u` | Meaning |
|---|---|---|
| 0, 1 (0, 4) | 0xe1a00000 | no-ops |
| 2 (8) | 0xeb00000c | branch to the header's own zero-init stub; not executed by a host load |
| 3 (0xc) | 0x2c | entry offset; the loader also uses it as the length of the boot copy |
| 4 (0x10) | 0xef000011 | exit software interrupt |
| 5 (0x14) | 0x40248 | read-only size |
| 6 (0x18) | 0x27c7c | read-write size |
| 7 (0x1c) | 0x9ae8 | debug size (not loaded) |
| 8 (0x20) | 0x2d4fc | zero-init size |
| 9 (0x24) | 1 | debug type |
| 10 (0x28) | 0x0c000000 | image base (link address) |
| 11 (0x2c) | 0 | workspace |
| 12 (0x30) | 0x120 | address mode |
| 13 (0x34) | 0x04040260 | read-write link address |

File layout: read-only segment at file offset 0x80, read-write segment at 0x80 + 0x40248 = 0x402c8, debug table at 0x402c8 + 0x27c7c = 0x67f44, ending at 465452 exactly. The two sizes the host sees (read-only, read-write) and the zero-init size come from the header at run time; nothing is hard-coded in the loader.

**`ged1b.u`, `ge11.u` (and `ge.u`): the tagged container.** Established, parsed. Eleven big-endian words, then data. There is no checksum word (full-file parse in the integrity paragraph below).

| Word (byte offset) | `ged1b.u` | `ge11.u` | Meaning |
|---|---|---|---|
| 0 (0) | 0x45910003 | 0x45930003 | high halfword: tag (the loader dispatches on it); low halfword: version 3, never read |
| 1, 2 (4, 8) | 0x2c, 0x42 | 0x2c, 0x45 | offset and length of the build string |
| 3, 4 (0xc, 0x10) | 0x6e, 0x16e4 | 0x71, 0xb72c4 | offset and length of the code area; the loader seeks to the offset in word 3 |
| 5, 6 (0x14, 0x18) | 0x1752, 0x1d18 | 0xb7335, 0x7e160 | line table (debug) |
| 7, 8 (0x1c, 0x20) | 0x346a, 0x24 | 0x135495, 0x11e | file-offset table (debug) |
| 9, 10 (0x24, 0x28) | 0x348e, 0x3bd | 0x1355b3, 0x21aa | file-name table (debug) |

The tables tile the file exactly: the last table ends at 0x384b in `ged1b.u` (file size 14411) and at 0x13775d in `ge11.u` (1275741). The code area is a list of chunks, each `{A: 32-bit, B: 32-bit byte count, B bytes}`, ending with a chunk whose B is 0:

| File | Chunk | File offset of the 8-byte chunk header | A | B (bytes) | Data starts at |
|---|---|---|---|---|---|
| `ged1b.u` | 1 | 0x6e | 0 | 0xe8c | 0x76 |
| `ged1b.u` | 2 | 0xf02 | 0x1000 | 0x840 | 0xf0a |
| `ged1b.u` | end | 0x174a | 0x1840 | 0 | |
| `ge11.u` | 1 | 0x71 | 0 | 0x22ad0 | 0x79 |
| `ge11.u` | 2 | 0x22b49 | 0x24000 | 0x947dc | 0x22b51 |
| `ge11.u` | end | 0xb732d | 0xb87dc | 0 | |

A is a byte address in the engine's own space: in `ge11.u`, instruction address times 12 (0x22ad0 / 12 = 0x2e3b, 0x24000 / 12 = 0x3000, the two ranges of `ge.hex`). The terminating chunk's A is not used. `ge.u` has the same eleven-word header with tag 0x4590 and chunks (0, 0x5c780), (0x60000, 0x18bfa0), end.

**`geif.u`.** Established. 2048 bytes, no header, 1024 big-endian halfwords ([ge.md](../../software/ucode/ge.md#command-dispatch-table-geifu)).

**The section directory** is not a file. The loader builds it in a 224-byte buffer and writes it into ARM memory after the other files; the layout (16-word header, ten 4-word records) is in [non-irix-driver.md](non-irix-driver.md#1-loading-the-arm-firmware). The four loaded files produce five records, in the order they are stored: tag 0x4592 (`geif.u`), 0x4591 twice (`ged1b.u` chunks), 0x4593 twice (`ge11.u` chunks). Header +4 is 15 and +12 is 0x82 unless the options say otherwise.

**Checksums and integrity fields.** Established, from a parse of every byte of the containers: `ged1b.u`, `ge11.u`, `ge.u` and the diagnostic `ge.u` and `ge_diag_init.u` are the 44-byte header, the build string, the chunk list (each 8-byte chunk header and body, ending with the zero-length chunk) and the three debug tables, laid end to end. There are no gaps, no overlaps and no trailing bytes, and the last table (the file-name text) ends at the last byte of each file; the declared code length equals the chunk bodies plus the 8-byte chunk headers (24 bytes, or 16 in `ge_diag_init.u`, which has two). Line-table and file-offset-table sizes divide exactly into their record sizes (`ge11.u`: 64556 records of 8 bytes, 143 offsets). So no checksum, CRC or signature field exists in any of those containers. `arm1.u` is the 128-byte AIF header plus the three declared sizes, ending at the last byte of the file (128 + 0x40248 + 0x27c7c + 0x9ae8 = 465452), and `geif.u` is exactly 1024 halfwords; the AIF header has no checksum word. What the full parse cannot exclude is a sum stored inside an opaque program image (the ARM code and data, the engine instruction words): its absence there is **inferred**, because neither the loader (which only copies and, with verify on, compares against the file) nor the ARM's tag lookup (`find_ucode`) computes or reads one. The only integrity check in the loader is the verify pass of section 3. It is off by default (**established**, traced below). The ARM side checks a record's tag only (`find_ucode`). The AIF `0xef000011` word and the container's low "version" halfword are never compared. **Unknown:** nothing else in the shipped software validates the files; a corrupt load is caught only by the verify pass or by the ARM misbehaving.

## 3. The host sequence, store by store

Software expectation, from `kona_loaducode` 0x1000ca5c and its helpers. Offsets are host-interface register offsets (`HH_*`, [HIP.h](../../devices/hip/HIP.h)); `gfxinit` reaches them through the user mapping at window offset 0x4000 + the register offset (ioctl 113), and every store is followed by a `sync` instruction, so each is an ordered uncached 32-bit write. There is no delay, no poll and no read-back anywhere in the loader unless verify is on. The routine returns the OR of the four file results and stops there on any failure: the ARM is then left stalled with host access on, and `gfxinit` does not start the pipe.

**What happens around the load** (`gfxinit` 0x100063d0, ioctl numbers in order; the kernel side is in [xg](../../devices/xg/README.md#pipe-reset-konainitialize-and-the-credit-wait-path) and [startup-failures.md](startup-failures.md)):

| Step | What | Register effect |
|---|---|---|
| 1 | ioctl 113 (privileged mapping), ioctl 103 (attach), ioctl 110 (map the pipe) | the kernel's `kona_attach` has run the XG reset unless the textport is active |
| 2 | `kona_diagnose` hook | reads the pipe's death word only |
| 3 | **ioctl 106, `KONAinitialize`: the reset before the load** | `kona_reset_adaptor`; `HH_RESET` 0x300 = 1, read, 0, read; `HH_INTR_ENABLE` 0x230 = 0x100; `HH_INTR_INFO` 0x220 = 0x8000; map RAM rewrite; flow-control reset |
| 4 | the load hook, `kona_loaducode` | table below |
| 5 | **ioctl 107, `KONAstart`: no reset after the load** | `HH_INTR_STATUS` 0x238 read (bit 8 aborts); `HH_INTR_ENABLE` = 0xf7c; flow attach (`XG_GFX_DET` = 34); packets `PIPE_SETUP` |
| 6 | the post-start hook | the configuration read ([non-irix-driver.md](non-irix-driver.md#7-reading-the-board-configuration)) |
| 7 | ioctl 104 (detach) | |

The load itself:

| # | Stores (window register offset) | Notes |
|---|---|---|
| L0 | read options; build the directory header: +4 = occupancy mask (15), +12 = flags (0x82) | `/etc/config/gfxinit.options` then the environment, as in [non-irix-driver.md](non-irix-driver.md#1-loading-the-arm-firmware) |
| L1 | `HH_ARM_CTRL` 0x308 = 1 | host access to ARM memory. `HH_ARM_STALL` 0x320 is **not** written |
| L2 | `HH_ARM_ADDRESS` 0x3e8 = 0x200050, `HH_ARM_DATA` 0x3f0 = 1 | ARM register 0x200050 (`HA_ICU_CTRL`) bit 0 |
| L3 | file 1: open, read the 128-byte header; read the read-only segment (size word 5) and the read-write segment (word 6) into two buffers | the path is `<dir>KONA/<name>`: first a directory the caller passes (**inferred** to be the `ucode_dir` setting, a name in the loader's string table), then `/usr/gfx/ucode/` |
| L4 | read-only segment: `HH_ARM_ADDRESS` = 0x04000000 (header word 10 plus 0xf8000000, modulo 2^32), then 65682 stores to `HH_ARM_DATA_INCR` 0x3f8, one word each, address auto-advancing by 4 | 0x40248 bytes |
| L5 | read-write segment: `HH_ARM_ADDRESS` = 0x04040260 (header word 13), 40735 stores to 0x3f8 | 0x27c7c bytes |
| L6 | zero-init: `HH_ARM_ADDRESS` = 0x04067edc (read-write address + size), 46399 stores of 0 to 0x3f8 | 0x2d4fc bytes; this makes the section-directory address 0x040953d8 |
| L7 | boot copy: `HH_ARM_ADDRESS` = 0, 11 stores to 0x3f8 | the **first 0x2c bytes of the read-only segment** (file offsets 0x80-0xab, the ARM reset stub), not the file's first 0x2c bytes, which are the AIF header. The length is header word 3 |
| L8 | `geif.u`: whole file at 0x040954b8 | 512 stores; directory record tag 0x4592 |
| L9 | `ged1b.u`: container header (44 bytes, read must return 44), seek to word 3, then per chunk read A and B and B bytes; chunks 1 and 2 at 0x04095cb8 and 0x04096b44 | tag must be 0x4591; at most two chunks (a third prints "unexpected GED section"); record {0x4591, ARM address, A, B} |
| L10 | `ge11.u`: chunks at 0x04097384 and 0x040b9e54 | tag must be 0x4593; record {0x4593, ARM address, A / 3, B} |
| L11 | directory: record count stored at +8, then 224 bytes at 0x040953d8 | five records. This is the last data written |
| L12 | `HH_TFIFO_HI` 0x3b0 = 5; `HH_ARM_ADDRESS` = 0x200050; `HH_ARM_DATA` = 0; `HH_ARM_CTRL` = 0; `HH_ARM_UNSTALL` 0x328 = 1 | host access off, then the ARM runs. The `HH_ARM_CTRL` = 0 write is in the loader and in `ireeprom` (stores at 0x10002928) |

Files are placed one after another with no padding: each file's ARM address is the previous end (geif 0x040954b8, then +0x800, +0xe8c, +0x840, +0x22ad0, +0x947dc), ending at 0x0414e630. Total stored: 1369668 bytes, 342417 word stores; "Load Complete: Arm Data Loaded" (printed at verbosity 2 or higher) reports 0xb9258, the bytes from the directory to that end. `ARM code+data using 596K of SDRAM` is the zero-init end minus 0x04000000 in KiB.

**The verify pass** (`KONA_VERIFYUCODE` nonzero, helper 0x1000b584, called after every write above including the directory). Software expectation: `HH_ARM_ADDRESS` is set to the section start; each word is read from `HH_ARM_DATA_INCR` and compared with the file word. On a mismatch it rewrites that word (`HH_ARM_ADDRESS` = the word's address, `HH_ARM_DATA` 0x3f0 = the word, then reads 0x3f8) and compares again, at most four rewrites. It prints "host != arm_mem -- fixed on attempt N" or "-- failed to fix" and returns the number of attempts counted over all words; any nonzero result makes the load fail. With the option off the helper returns 0 at once (it tests the flag first, 0x1000b5a0, and branches to its return). **Default (established, `gfxinit`):** the flag is the global at `$gp`-31280 (0x10027834 in `.sbss`). `kona_loaducode` stores zero to it at 0x1000caa8, before it calls the option reader at 0x1000c690 (call at 0x1000cacc). Across the whole binary exactly three instructions store to the flag: that zero store, a store at 0x1000c7e8 and a store at 0x1000c9a4; every other reference is a load. The 0x1000c7e8 store is on the environment path and runs only when `getenv("KONA_VERIFYUCODE")` returns non-null (the `getenv` call at 0x1000c718 and the branch at 0x1000c720 to 0x1000c7cc, which converts the string with `strtol` and stores the result). The 0x1000c9a4 store is on the options-file path and runs only for a file line whose name is `kona_verifyucode` (the name compare at 0x1000c98c, branch at 0x1000c990). The file path is entered only when the access check on `/etc/config/gfxinit.options` (0x1000c6a8-0x1000c6c4) says the file is readable (an access-style call with mode 4; the callee is an imported function, so that reading is **inferred**). So with no file and no variable the flag stays 0 and verify is off; any value that converts to nonzero turns it on, and the message "Verification of ucode loaded into ARM enabled!" is printed at 0x1000cb0c-0x1000cb20 when it is nonzero. There is no read of the ARM-side registers and no checksum.

**Handshake and poll.** None in the loader. The first sign that the ARM is alive is the banner on the mailbox (`HH_INTR_STATUS` bit 4, [hip](../../devices/hip/README.md#the-arms-text-channel-and-start-up-readiness)) and then the configuration reply ([startup-failures.md](startup-failures.md#3-kona-return-area-did-not-go-valid)).

**Error behaviour.** Software expectation: a missing or short file, a failed 44-byte header read, a bad tag ("bad magic for <file>") or a verify failure returns -1 or a nonzero count; the loader frees its buffers and goes on to the next file, so all four are attempted. A tag of 0x4590 prints "ge11 ucode internal magic number found, ignoring" and skips the chunk, so a mistaken `ge.u` loads nothing.

## 4. What this means for a driver

1. Copy the order: reset (`HH_RESET` pulse) first, host access on, the four files, the directory last, then the final unstall. Keep the `sync` after each store.
2. Take the segment sizes from the AIF header and the chunk lists from the containers; do not hard-code the 6.5.30m numbers.
3. Load the first 0x2c bytes of the read-only segment, not the AIF header, at ARM 0.
4. Run the verify pass while bringing a port up. It is the only integrity check there is.
5. Do not load the diagnostic or monitor files, `ge.u` or `tport.bin`.

## Unknowns

| Question | Routes tried | What would settle it |
|---|---|---|
| Whether the ARM tolerates engine files of another release | loader, `find_ucode`, the directory (tags only) | a run with mixed files, or the engine program's version word |
| What `kpm`'s loader does differently | strings only | read `kpm`'s ARM load routine |
| What holds the ARM between the reset pulse and the unstall | loader (no stall write), `ireeprom` | [non-irix-driver.md](non-irix-driver.md#what-stays-unknown) |
