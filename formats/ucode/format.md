<!-- generated from formats/ucode/format.toml by defs-gen - do not edit, change the source -->
<!-- SPDX-License-Identifier: BSD-3-Clause -->
<!-- defs-gen 5 -->
<!-- input sha256 bebc3f18a60bbe227e87e717630447f6bef74a7a3204b0e2cf93f54d90cf35d3 -->

# microcode file headers and the host load of the pipe's ARM memory

Header words of the shipped microcode files, the tags the host loader and the ARM firmware key on, the section directory the loader writes after the files, and the host-interface values of the load sequence. Established from the shipped graphics loader and the parsed files: what the loader writes, not what the silicon does with it.

Unit `ucode`, macro prefix `UCODE`.
Default source: IRIX 6.5.30m usr/gfx/gfxinit kona_loaducode 0x1000ca5c and helpers 0x1000b414-0x1000c690; usr/gfx/ucode/KONA files parsed.

Every item has a grade: established, inferred or unknown. A grade says how the item was derived from its source; it does not claim the item was measured on silicon.

## Words

| Word | Width | Grade | Source |
|---|---|---|---|
| `CONTAINER_WORD0` | 32 | established | IRIX 6.5.30m usr/gfx/gfxinit kona_loaducode 0x1000ca5c and helpers 0x1000b414-0x1000c690; usr/gfx/ucode/KONA files parsed |
| `DIRECTORY_FLAGS` | 32 | established | IRIX 6.5.30m usr/gfx/gfxinit kona_loaducode 0x1000ca5c and helpers 0x1000b414-0x1000c690; usr/gfx/ucode/KONA files parsed |

### Word `CONTAINER_WORD0`

Word 0 of ged1b.u, ge11.u and ge.u.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 31:16 | `tag` | established |  | IRIX 6.5.30m usr/gfx/gfxinit kona_loaducode 0x1000ca5c and helpers 0x1000b414-0x1000c690; usr/gfx/ucode/KONA files parsed | Selects the loader branch: 0x4590 skip, 0x4591 distributor, 0x4593 engine. |
| 15:0 | `version` | established |  | IRIX 6.5.30m usr/gfx/gfxinit kona_loaducode 0x1000ca5c and helpers 0x1000b414-0x1000c690; usr/gfx/ucode/KONA files parsed | 3 in every file read; the loader never compares it. |

### Word `DIRECTORY_FLAGS`

Directory header word +12. The ARM tests bit 5 to set or clear a byte of its own state; no other bit has a reader.

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 5 | `leather` | established |  | IRIX 6.5.30m usr/gfx/gfxinit kona_loaducode 0x1000ca5c and helpers 0x1000b414-0x1000c690; usr/gfx/ucode/KONA files parsed | Copied by init_ged into the byte at ARM 0xcf9. |

## Constants

| Constant | Value | Grade | Source | Description |
|---|---|---|---|---|
| `AIF_HEADER_BYTES` | 0x80 | established | IRIX 6.5.30m usr/gfx/gfxinit kona_loaducode 0x1000ca5c and helpers 0x1000b414-0x1000c690; usr/gfx/ucode/KONA files parsed | arm1.u and arm1_kpm.u start with a 128-byte AIF header that is not loaded. |
| `AIF_RO_LOAD_BIAS` | 0xf8000000 | established | IRIX 6.5.30m usr/gfx/gfxinit kona_loaducode 0x1000ca5c and helpers 0x1000b414-0x1000c690; usr/gfx/ucode/KONA files parsed | The loader adds this to the image base, modulo 2^32, to get the ARM address it stores the read-only segment at (0x0c000000 becomes 0x04000000). |
| `AIF_WORD_DEBUG_SIZE` | 0x7 | established | IRIX 6.5.30m usr/gfx/gfxinit kona_loaducode 0x1000ca5c and helpers 0x1000b414-0x1000c690; usr/gfx/ucode/KONA files parsed | Size of the debug table; never loaded. |
| `AIF_WORD_ENTRY_OFFSET` | 0x3 | established | IRIX 6.5.30m usr/gfx/gfxinit kona_loaducode 0x1000ca5c and helpers 0x1000b414-0x1000c690; usr/gfx/ucode/KONA files parsed | AIF header word 3: entry offset, 0x2c. The loader also uses it as the byte length of the boot copy. |
| `AIF_WORD_IMAGE_BASE` | 0xa | established | IRIX 6.5.30m usr/gfx/gfxinit kona_loaducode 0x1000ca5c and helpers 0x1000b414-0x1000c690; usr/gfx/ucode/KONA files parsed | Link address of the read-only segment, 0x0c000000 in arm1.u. |
| `AIF_WORD_RO_SIZE` | 0x5 | established | IRIX 6.5.30m usr/gfx/gfxinit kona_loaducode 0x1000ca5c and helpers 0x1000b414-0x1000c690; usr/gfx/ucode/KONA files parsed |  |
| `AIF_WORD_RW_BASE` | 0xd | established | IRIX 6.5.30m usr/gfx/gfxinit kona_loaducode 0x1000ca5c and helpers 0x1000b414-0x1000c690; usr/gfx/ucode/KONA files parsed | Link address of the read-write segment, 0x04040260 in arm1.u. |
| `AIF_WORD_RW_SIZE` | 0x6 | established | IRIX 6.5.30m usr/gfx/gfxinit kona_loaducode 0x1000ca5c and helpers 0x1000b414-0x1000c690; usr/gfx/ucode/KONA files parsed |  |
| `AIF_WORD_ZERO_SIZE` | 0x8 | established | IRIX 6.5.30m usr/gfx/gfxinit kona_loaducode 0x1000ca5c and helpers 0x1000b414-0x1000c690; usr/gfx/ucode/KONA files parsed |  |
| `CHUNK_HEADER_BYTES` | 0x8 | established | IRIX 6.5.30m usr/gfx/gfxinit kona_loaducode 0x1000ca5c and helpers 0x1000b414-0x1000c690; usr/gfx/ucode/KONA files parsed | Each chunk is {A, byte count B, B bytes}; a chunk with B = 0 ends the list. |
| `CONTAINER_CODE_OFFSET_WORD` | 0x3 | established | IRIX 6.5.30m usr/gfx/gfxinit kona_loaducode 0x1000ca5c and helpers 0x1000b414-0x1000c690; usr/gfx/ucode/KONA files parsed | Header word that holds the file offset of the first chunk; the loader seeks to it. |
| `CONTAINER_HEADER_BYTES` | 0x2c | established | IRIX 6.5.30m usr/gfx/gfxinit kona_loaducode 0x1000ca5c and helpers 0x1000b414-0x1000c690; usr/gfx/ucode/KONA files parsed | Eleven big-endian words. The loader requires its read of the header to return exactly this many bytes. |
| `DIRECTORY_BYTES` | 0xe0 | established | IRIX 6.5.30m usr/gfx/gfxinit kona_loaducode 0x1000ca5c and helpers 0x1000b414-0x1000c690; usr/gfx/ucode/KONA files parsed | A 16-word header and room for ten 4-word records. |
| `DIRECTORY_FLAGS_DEFAULT` | 0x82 | established | IRIX 6.5.30m usr/gfx/gfxinit kona_loaducode 0x1000ca5c and helpers 0x1000b414-0x1000c690; usr/gfx/ucode/KONA files parsed | Header +12 unless KONA_LEATHER says otherwise. |
| `DIRECTORY_OCCMASK_DEFAULT` | 0xf | established | IRIX 6.5.30m usr/gfx/gfxinit kona_loaducode 0x1000ca5c and helpers 0x1000b414-0x1000c690; usr/gfx/ucode/KONA files parsed | Header +4 unless KONA_OCCMASK says otherwise. |
| `DIRECTORY_RECORDS_MAX` | 0xa | established | IRIX 6.5.30m usr/gfx/gfxinit kona_loaducode 0x1000ca5c and helpers 0x1000b414-0x1000c690; usr/gfx/ucode/KONA files parsed |  |
| `LOAD_ARM_ICU_CTRL` | 0x200050 | established | IRIX 6.5.30m usr/gfx/gfxinit kona_loaducode 0x1000ca5c and helpers 0x1000b414-0x1000c690; usr/gfx/ucode/KONA files parsed | ARM register the loader sets to 1 first (host access, bit 0) and clears to 0 last. |
| `LOAD_DIRECTORY_ARM_ADDR` | 0x40953d8 | established | IRIX 6.5.30m usr/gfx/gfxinit kona_loaducode 0x1000ca5c and helpers 0x1000b414-0x1000c690; usr/gfx/ucode/KONA files parsed | Zero-init address plus zero-init size, for the reference arm1.u. |
| `LOAD_END_ARM_ADDR` | 0x414e630 | established | IRIX 6.5.30m usr/gfx/gfxinit kona_loaducode 0x1000ca5c and helpers 0x1000b414-0x1000c690; usr/gfx/ucode/KONA files parsed | End of the last ge11.u chunk for the reference files. |
| `LOAD_GEIF_ARM_ADDR` | 0x40954b8 | established | IRIX 6.5.30m usr/gfx/gfxinit kona_loaducode 0x1000ca5c and helpers 0x1000b414-0x1000c690; usr/gfx/ucode/KONA files parsed | Directory address plus 224; each later file follows the previous one with no padding. |
| `LOAD_ORDER_ARM1` | 0x1 | established | IRIX 6.5.30m usr/gfx/gfxinit kona_loaducode 0x1000ca5c and helpers 0x1000b414-0x1000c690; usr/gfx/ucode/KONA files parsed |  |
| `LOAD_ORDER_GE11` | 0x4 | established | IRIX 6.5.30m usr/gfx/gfxinit kona_loaducode 0x1000ca5c and helpers 0x1000b414-0x1000c690; usr/gfx/ucode/KONA files parsed |  |
| `LOAD_ORDER_GED1B` | 0x3 | established | IRIX 6.5.30m usr/gfx/gfxinit kona_loaducode 0x1000ca5c and helpers 0x1000b414-0x1000c690; usr/gfx/ucode/KONA files parsed |  |
| `LOAD_ORDER_GEIF` | 0x2 | established | IRIX 6.5.30m usr/gfx/gfxinit kona_loaducode 0x1000ca5c and helpers 0x1000b414-0x1000c690; usr/gfx/ucode/KONA files parsed |  |
| `LOAD_RO_ARM_ADDR` | 0x4000000 | established | IRIX 6.5.30m usr/gfx/gfxinit kona_loaducode 0x1000ca5c and helpers 0x1000b414-0x1000c690; usr/gfx/ucode/KONA files parsed | ARM address of arm1.u's read-only segment in the reference file. |
| `LOAD_RW_ARM_ADDR` | 0x4040260 | established | IRIX 6.5.30m usr/gfx/gfxinit kona_loaducode 0x1000ca5c and helpers 0x1000b414-0x1000c690; usr/gfx/ucode/KONA files parsed |  |
| `LOAD_TFIFO_HI` | 0x5 | established | IRIX 6.5.30m usr/gfx/gfxinit kona_loaducode 0x1000ca5c and helpers 0x1000b414-0x1000c690; usr/gfx/ucode/KONA files parsed | Written to HH_TFIFO_HI (0x3b0) just before the final unstall. |
| `LOAD_VERIFY_RETRIES` | 0x4 | established | IRIX 6.5.30m usr/gfx/gfxinit kona_loaducode 0x1000ca5c and helpers 0x1000b414-0x1000c690; usr/gfx/ucode/KONA files parsed | Verify pass: rewrites of one mismatching word before it reports failure. |
| `LOAD_ZERO_ARM_ADDR` | 0x4067edc | established | IRIX 6.5.30m usr/gfx/gfxinit kona_loaducode 0x1000ca5c and helpers 0x1000b414-0x1000c690; usr/gfx/ucode/KONA files parsed | Read-write address plus read-write size. |
| `TAG_DIAG_ENGINE` | 0x4590 | established | IRIX 6.5.30m usr/gfx/gfxinit kona_loaducode 0x1000ca5c and helpers 0x1000b414-0x1000c690; usr/gfx/ucode/KONA files parsed | Container tag of ge.u and the diagnostic engine files. The loader's container reader prints a notice and skips a chunk list with this tag. |
| `TAG_DISTRIBUTOR` | 0x4591 | established | IRIX 6.5.30m usr/gfx/gfxinit kona_loaducode 0x1000ca5c and helpers 0x1000b414-0x1000c690; usr/gfx/ucode/KONA files parsed | Container tag of ged1b.u and the directory record tag of its two chunks. |
| `TAG_ENGINE` | 0x4593 | established | IRIX 6.5.30m usr/gfx/gfxinit kona_loaducode 0x1000ca5c and helpers 0x1000b414-0x1000c690; usr/gfx/ucode/KONA files parsed | Container tag of ge11.u and the directory record tag of its two chunks. |
| `TAG_SLOT_TABLE` | 0x4592 | established | IRIX 6.5.30m usr/gfx/gfxinit kona_loaducode 0x1000ca5c and helpers 0x1000b414-0x1000c690; usr/gfx/ucode/KONA files parsed | Directory record tag of geif.u. The file itself has no header. |

## Test vectors

A vector is a value recorded from a source. An example only shows the layout.

| Target | Value | Kind | Decoded |
|---|---|---|---|
| `CONTAINER_WORD0` | 0x45930003 | example | tag=17811, version=3 |
| `DIRECTORY_FLAGS` | 0x82 | example | leather=0 |
