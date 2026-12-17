/* generated from devices/fm/registers.toml by defs-gen - do not edit, change
 * the source */
/* SPDX-License-Identifier: BSD-3-Clause */
/* defs-gen 5 */
/* input sha256 aeeabf706232b3b866e3196ed8b5711a81275d2ef47cab57cc7d9494ea96b2aa */
/* frame-manager registers on the display bus */
/* Names are KONA_FM_*; name source: ours. */
/* A register-indexed space has _INDEX numbers, not byte offsets. */
#ifndef HW_KONA_FM_REGS_H
#define HW_KONA_FM_REGS_H

#include "hw/core/registerfields.h"

#define KONA_FM_SWAP_STROBE_INDEX 128 /* established */
FIELD(KONA_FM_SWAP_STROBE, STROBE, 0, 2) /* established */

#define KONA_FM_VIDEO_OUTPUT_DISPLAY_ID_INDEX 129 /* established */
#define KONA_FM_VIDEO_OUTPUT_DISPLAY_ID_COUNT 10
#define KONA_FM_VIDEO_OUTPUT_DISPLAY_ID_STRIDE 1
FIELD(KONA_FM_VIDEO_OUTPUT_DISPLAY_ID, DID, 0, 6) /* established */

#define KONA_FM_FRAME_WINDOW_CONTROL_INDEX 139 /* established */
FIELD(KONA_FM_FRAME_WINDOW_CONTROL, RESET_RATIO, 22, 1) /* established */
FIELD(KONA_FM_FRAME_WINDOW_CONTROL, SYNC_SOURCE, 20, 2) /* established */
FIELD(KONA_FM_FRAME_WINDOW_CONTROL, X1_INV, 10, 10) /* established */
FIELD(KONA_FM_FRAME_WINDOW_CONTROL, X0_INV, 0, 10) /* established */

#define KONA_FM_DISPLAY_ID_RANGE_INDEX 140 /* inferred */
FIELD(KONA_FM_DISPLAY_ID_RANGE, ARG_D, 19, 5) /* unknown */
FIELD(KONA_FM_DISPLAY_ID_RANGE, ARG_C, 13, 6) /* unknown */
FIELD(KONA_FM_DISPLAY_ID_RANGE, SIZE_B, 7, 6) /* inferred */
FIELD(KONA_FM_DISPLAY_ID_RANGE, SIZE_A, 0, 7) /* inferred */

#define KONA_FM_DISPLAY_ID_STATUS_INDEX 141 /* established */
FIELD(KONA_FM_DISPLAY_ID_STATUS, SHIFTING, 3, 1) /* established */

#define KONA_FM_CLOCK_SELECT_INDEX 142 /* established */
FIELD(KONA_FM_CLOCK_SELECT, INTERNAL, 23, 1) /* established */
FIELD(KONA_FM_CLOCK_SELECT, ARG_22_20, 20, 3) /* unknown */
FIELD(KONA_FM_CLOCK_SELECT, Y1_INV, 10, 10) /* established */
FIELD(KONA_FM_CLOCK_SELECT, Y0_INV, 0, 10) /* established */

#define KONA_FM_INTR_STATE_INDEX 143 /* inferred */

#define KONA_FM_RASTER_CONFIG_INDEX 144 /* established */
FIELD(KONA_FM_RASTER_CONFIG, STUFFING, 8, 3) /* established */
FIELD(KONA_FM_RASTER_CONFIG, BOARDS, 5, 3) /* established */
FIELD(KONA_FM_RASTER_CONFIG, OPTION, 0, 5) /* inferred */

#endif /* HW_KONA_FM_REGS_H */
