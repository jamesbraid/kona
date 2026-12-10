/* generated from formats/ucode/format.toml by defs-gen - do not edit, change
 * the source */
/* SPDX-License-Identifier: BSD-3-Clause */
/* defs-gen 5 */
/* input sha256 67f00b40dbf7adf8fddb2c308a732b9052cd36aef0a0846621fa5d7f36a77a6f */
/* microcode file headers and the host load of the pipe's ARM memory */
#ifndef UCODE_GEN_H
#define UCODE_GEN_H

#include <stdint.h>


/*
 * Word 0 of ged1b.u, ge11.u and ge.u.
 */
/* word CONTAINER_WORD0: 32 bits */
#define UCODE_CONTAINER_WORD0_WIDTH                  32 /* established */
#define UCODE_CONTAINER_WORD0_TAG_SHIFT              16 /* established */
#define UCODE_CONTAINER_WORD0_TAG_MASK               0xffffu
#define UCODE_CONTAINER_WORD0_TAG_INPLACE (UCODE_CONTAINER_WORD0_TAG_MASK << UCODE_CONTAINER_WORD0_TAG_SHIFT)
#define UCODE_CONTAINER_WORD0_VERSION_SHIFT          0 /* established */
#define UCODE_CONTAINER_WORD0_VERSION_MASK           0xffffu
#define UCODE_CONTAINER_WORD0_VERSION_INPLACE (UCODE_CONTAINER_WORD0_VERSION_MASK << UCODE_CONTAINER_WORD0_VERSION_SHIFT)

/*
 * Directory header word +12. The ARM tests bit 5 to set or clear a byte of its
 * own state; no other bit has a reader.
 */
/* word DIRECTORY_FLAGS: 32 bits */
#define UCODE_DIRECTORY_FLAGS_WIDTH                  32 /* established */
#define UCODE_DIRECTORY_FLAGS_LEATHER_SHIFT          5 /* established */
#define UCODE_DIRECTORY_FLAGS_LEATHER_MASK           0x1u
#define UCODE_DIRECTORY_FLAGS_LEATHER_INPLACE (UCODE_DIRECTORY_FLAGS_LEATHER_MASK << UCODE_DIRECTORY_FLAGS_LEATHER_SHIFT)

#define UCODE_AIF_HEADER_BYTES                       0x80u /* established */
/* established */
#define UCODE_AIF_RO_LOAD_BIAS                       0xf8000000u
#define UCODE_AIF_WORD_DEBUG_SIZE                    0x7u /* established */
#define UCODE_AIF_WORD_ENTRY_OFFSET                  0x3u /* established */
#define UCODE_AIF_WORD_IMAGE_BASE                    0xau /* established */
#define UCODE_AIF_WORD_RO_SIZE                       0x5u /* established */
#define UCODE_AIF_WORD_RW_BASE                       0xdu /* established */
#define UCODE_AIF_WORD_RW_SIZE                       0x6u /* established */
#define UCODE_AIF_WORD_ZERO_SIZE                     0x8u /* established */
#define UCODE_CHUNK_HEADER_BYTES                     0x8u /* established */
#define UCODE_CONTAINER_CODE_OFFSET_WORD             0x3u /* established */
#define UCODE_CONTAINER_HEADER_BYTES                 0x2cu /* established */
#define UCODE_DIRECTORY_BYTES                        0xe0u /* established */
#define UCODE_DIRECTORY_FLAGS_DEFAULT                0x82u /* established */
#define UCODE_DIRECTORY_OCCMASK_DEFAULT              0xfu /* established */
#define UCODE_DIRECTORY_RECORDS_MAX                  0xau /* established */
#define UCODE_LOAD_ARM_ICU_CTRL                      0x200050u /* established */
/* established */
#define UCODE_LOAD_DIRECTORY_ARM_ADDR                0x40953d8u
/* established */
#define UCODE_LOAD_END_ARM_ADDR                      0x414e630u
/* established */
#define UCODE_LOAD_GEIF_ARM_ADDR                     0x40954b8u
#define UCODE_LOAD_ORDER_ARM1                        0x1u /* established */
#define UCODE_LOAD_ORDER_GE11                        0x4u /* established */
#define UCODE_LOAD_ORDER_GED1B                       0x3u /* established */
#define UCODE_LOAD_ORDER_GEIF                        0x2u /* established */
/* established */
#define UCODE_LOAD_RO_ARM_ADDR                       0x4000000u
/* established */
#define UCODE_LOAD_RW_ARM_ADDR                       0x4040260u
#define UCODE_LOAD_TFIFO_HI                          0x5u /* established */
#define UCODE_LOAD_VERIFY_RETRIES                    0x4u /* established */
/* established */
#define UCODE_LOAD_ZERO_ARM_ADDR                     0x4067edcu
#define UCODE_TAG_DIAG_ENGINE                        0x4590u /* established */
#define UCODE_TAG_DISTRIBUTOR                        0x4591u /* established */
#define UCODE_TAG_ENGINE                             0x4593u /* established */
#define UCODE_TAG_SLOT_TABLE                         0x4592u /* established */

#endif /* UCODE_GEN_H */
