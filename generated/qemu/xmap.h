/* generated from devices/xmap/registers.toml by defs-gen - do not edit, change
 * the source */
/* SPDX-License-Identifier: BSD-3-Clause */
/* defs-gen 5 */
/* input sha256 4f82a6ccfea15fc36054de7106a59fe71123a82df6c79783e29fefa2bea8772f */
/* XMAP registers and the words written through them */
/* Names are KONA_XMAP_*; name source: ours. */
/* A register-indexed space has _INDEX numbers, not byte offsets. */
#ifndef HW_KONA_XMAP_REGS_H
#define HW_KONA_XMAP_REGS_H

#include "hw/core/registerfields.h"

#define KONA_XMAP_CURSOR_CHANNEL_INDEX 256 /* established */
FIELD(KONA_XMAP_CURSOR_CHANNEL, CHANNEL, 0, 5) /* established */

#define KONA_XMAP_CURSOR_BASE_INDEX 257 /* established */
FIELD(KONA_XMAP_CURSOR_BASE, BASE, 0, 17) /* established */

#define KONA_XMAP_CURSOR_POS_INDEX 258 /* established */
FIELD(KONA_XMAP_CURSOR_POS, Y, 13, 13) /* established */
FIELD(KONA_XMAP_CURSOR_POS, X, 0, 13) /* established */

#define KONA_XMAP_CURSOR_MODE_INDEX 259 /* established */
FIELD(KONA_XMAP_CURSOR_MODE, MODE, 0, 9) /* established */
#define KONA_XMAP_CURSOR_MODE_MODE_OFF 0 /* established */
#define KONA_XMAP_CURSOR_MODE_MODE_CROSSHAIR 1 /* established */
#define KONA_XMAP_CURSOR_MODE_MODE_GLYPH 2 /* established */

#define KONA_XMAP_COPY_STROBE_INDEX 260 /* established */
FIELD(KONA_XMAP_COPY_STROBE, FORCE_CURSOR_POS, 2, 1) /* inferred */
FIELD(KONA_XMAP_COPY_STROBE, COPY, 0, 1) /* established */

#define KONA_XMAP_SUBST_ENABLE_INDEX 261 /* inferred */
FIELD(KONA_XMAP_SUBST_ENABLE, ENABLE, 0, 1) /* inferred */

#define KONA_XMAP_SUBST_LOW_INDEX 262 /* established */

#define KONA_XMAP_SUBST_HIGH_INDEX 263 /* established */
FIELD(KONA_XMAP_SUBST_HIGH, MODE, 10, 2) /* established */
FIELD(KONA_XMAP_SUBST_HIGH, COLOUR_HIGH, 0, 10) /* inferred */

#define KONA_XMAP_READ_SELECT_INDEX 264 /* inferred */
FIELD(KONA_XMAP_READ_SELECT, CHIP, 0, 2) /* inferred */

#define KONA_XMAP_UNREAD_09_INDEX 265 /* unknown */

#define KONA_XMAP_CRC_STATUS_INDEX 266 /* established */
FIELD(KONA_XMAP_CRC_STATUS, DONE, 1, 1) /* inferred */

#define KONA_XMAP_BOARD_COUNT_INDEX 267 /* established */
FIELD(KONA_XMAP_BOARD_COUNT, CODE, 0, 2) /* established */
#define KONA_XMAP_BOARD_COUNT_CODE_ONE_BOARD 0 /* established */
#define KONA_XMAP_BOARD_COUNT_CODE_TWO_BOARDS 1 /* established */
#define KONA_XMAP_BOARD_COUNT_CODE_FOUR_BOARDS 2 /* established */

#define KONA_XMAP_DISPLAY_ID_COMPARE_ADDR_INDEX 268 /* inferred */
FIELD(KONA_XMAP_DISPLAY_ID_COMPARE_ADDR, ADDR, 0, 6) /* inferred */

#define KONA_XMAP_IMAGE_PROCESSOR_DELAY_INDEX 269 /* inferred */
FIELD(KONA_XMAP_IMAGE_PROCESSOR_DELAY, DELAY, 0, 9) /* inferred */

#define KONA_XMAP_PIPE_DELAY_INDEX 270 /* inferred */
FIELD(KONA_XMAP_PIPE_DELAY, DELAY, 0, 3) /* inferred */

#define KONA_XMAP_LIST_CHUNK_CONFIG_INDEX 271 /* inferred */
FIELD(KONA_XMAP_LIST_CHUNK_CONFIG, FIXED, 5, 5) /* inferred */
FIELD(KONA_XMAP_LIST_CHUNK_CONFIG, CHUNK_SIZE, 0, 5) /* inferred */

#define KONA_XMAP_READBACK_ENABLE_INDEX 272 /* inferred */

#define KONA_XMAP_READBACK_ADDR_INDEX 273 /* inferred */
FIELD(KONA_XMAP_READBACK_ADDR, ADDR, 0, 19) /* inferred */

#define KONA_XMAP_READBACK_DATA_INDEX 274 /* inferred */

#define KONA_XMAP_INDIRECT_ADDR_INDEX 280 /* established */
FIELD(KONA_XMAP_INDIRECT_ADDR, FLAG, 18, 1) /* unknown */
FIELD(KONA_XMAP_INDIRECT_ADDR, PAGE, 14, 4) /* established */
FIELD(KONA_XMAP_INDIRECT_ADDR, COLOUR, 12, 2) /* established */
#define KONA_XMAP_INDIRECT_ADDR_COLOUR_RED 0 /* established */
#define KONA_XMAP_INDIRECT_ADDR_COLOUR_GREEN 1 /* established */
#define KONA_XMAP_INDIRECT_ADDR_COLOUR_BLUE 2 /* established */
FIELD(KONA_XMAP_INDIRECT_ADDR, ENTRY, 0, 12) /* established */

#define KONA_XMAP_CMAP_DATA_INDEX 281 /* established */
FIELD(KONA_XMAP_CMAP_DATA, RED, 20, 10) /* established */
FIELD(KONA_XMAP_CMAP_DATA, GREEN, 10, 10) /* established */
FIELD(KONA_XMAP_CMAP_DATA, BLUE, 0, 10) /* established */

#define KONA_XMAP_UNUSED_1A_INDEX 282 /* unknown */

#define KONA_XMAP_GAMMA_DATA_INDEX 283 /* established */
FIELD(KONA_XMAP_GAMMA_DATA, ENTRY, 0, 12) /* established */

#define KONA_XMAP_DISPLAY_ID_DATA_INDEX 284 /* established */
FIELD(KONA_XMAP_DISPLAY_ID_DATA, CMAP_BASE, 7, 17) /* established */
FIELD(KONA_XMAP_DISPLAY_ID_DATA, PLANES_MINUS_1, 3, 4) /* established */
FIELD(KONA_XMAP_DISPLAY_ID_DATA, LUMINANCE, 2, 1) /* established */
FIELD(KONA_XMAP_DISPLAY_ID_DATA, GREY, 1, 1) /* established */

#define KONA_XMAP_CHANNEL_SETUP_INDEX 285 /* established */
FIELD(KONA_XMAP_CHANNEL_SETUP, ALPHA_TO_BLUE, 6, 1) /* established */
FIELD(KONA_XMAP_CHANNEL_SETUP, NO_GAMMA, 5, 1) /* established */
FIELD(KONA_XMAP_CHANNEL_SETUP, EXT_GAMMA, 4, 1) /* established */
FIELD(KONA_XMAP_CHANNEL_SETUP, GAMMA_PAGE, 0, 4) /* established */

#define KONA_XMAP_TABLE_CLOSE_INDEX 286 /* inferred */

#define KONA_XMAP_FLUSH_INDEX 287 /* inferred */

#define KONA_XMAP_CHIP_SELECT_COUNT 0x4u /* established */
#define KONA_XMAP_CMAP_LOAD_PIECE_WORDS 0x200u /* established */
#define KONA_XMAP_CURSOR_COLOUR_WORD 0x100u /* established */
#define KONA_XMAP_CURSOR_CROSSHAIR_BLOCK 0x269cu /* established */
#define KONA_XMAP_CURSOR_HOT_SPOT_CROSSHAIR 0x20u /* established */
#define KONA_XMAP_CURSOR_IMAGE_WORDS 0x100u /* established */
#define KONA_XMAP_CURSOR_POS_BIAS 0x20u /* inferred */
#define KONA_XMAP_CURSOR_PRIORITY_NONE 0x20u /* established */
#define KONA_XMAP_CURSOR_SLOTS 0x27u /* established */
#define KONA_XMAP_CURSOR_SLOT_WORDS 0x104u /* established */
#define KONA_XMAP_DID_ENTRIES 0x80u /* established */
#define KONA_XMAP_EXT_GAMMA_ENTRIES 0x400u /* established */
#define KONA_XMAP_EXT_GAMMA_MARKER 0xdeadfeedu /* established */
#define KONA_XMAP_GAMMA_ENTRIES_PER_PAGE 0x1000u /* established */
#define KONA_XMAP_GAMMA_PAGES 0x10u /* established */
#define KONA_XMAP_TRAILING_FLUSH_WRITES 0x3u /* established */

#endif /* HW_KONA_XMAP_REGS_H */
