/* generated from devices/fm/registers.toml by defs-gen - do not edit, change
 * the source */
/* SPDX-License-Identifier: BSD-3-Clause */
/* defs-gen 5 */
/* input sha256 f91d40fec3a25563becd01e417371e0f7406207c9331c4754256022069c6899f */
/* frame-manager registers on the display bus */
#ifndef FM_GEN_H
#define FM_GEN_H

#include <stdint.h>


/* swap_strobe: w32, space fm_regs, reset unknown */
#define FM_SWAP_STROBE_OFFSET                        0x80u /* established */
#define FM_SWAP_STROBE_STROBE_SHIFT                  0 /* established */
#define FM_SWAP_STROBE_STROBE_MASK                   0x3u
#define FM_SWAP_STROBE_STROBE_INPLACE (FM_SWAP_STROBE_STROBE_MASK << FM_SWAP_STROBE_STROBE_SHIFT)

/*
 * formerly voc_did. Ten swap slots at 0x81-0x8a: the firmware's slot loop
 * writes bus address 0x81 plus the slot number for ten slots. Slot n takes the
 * display id of a swap for the window bound to channel slot n (slots 0-7 are
 * the eight video outputs); that 0x89 and 0x8a serve the option channels is
 * inferred.
 */
/* video_output_display_id: w32, space fm_regs, reset unknown */
#define FM_VIDEO_OUTPUT_DISPLAY_ID_OFFSET            0x81u /* established */
#define FM_VIDEO_OUTPUT_DISPLAY_ID_COUNT             10
#define FM_VIDEO_OUTPUT_DISPLAY_ID_STRIDE            1
#define FM_VIDEO_OUTPUT_DISPLAY_ID_DID_SHIFT         0 /* established */
#define FM_VIDEO_OUTPUT_DISPLAY_ID_DID_MASK          0x3fu
#define FM_VIDEO_OUTPUT_DISPLAY_ID_DID_INPLACE (FM_VIDEO_OUTPUT_DISPLAY_ID_DID_MASK << FM_VIDEO_OUTPUT_DISPLAY_ID_DID_SHIFT)

/*
 * formerly xwindow
 */
/* frame_window_control: w32, space fm_regs, reset unknown */
#define FM_FRAME_WINDOW_CONTROL_OFFSET               0x8bu /* established */
#define FM_FRAME_WINDOW_CONTROL_RESET_RATIO_SHIFT    22 /* established */
#define FM_FRAME_WINDOW_CONTROL_RESET_RATIO_MASK     0x1u
#define FM_FRAME_WINDOW_CONTROL_RESET_RATIO_INPLACE (FM_FRAME_WINDOW_CONTROL_RESET_RATIO_MASK << FM_FRAME_WINDOW_CONTROL_RESET_RATIO_SHIFT)
#define FM_FRAME_WINDOW_CONTROL_SYNC_SOURCE_SHIFT    20 /* established */
#define FM_FRAME_WINDOW_CONTROL_SYNC_SOURCE_MASK     0x3u
#define FM_FRAME_WINDOW_CONTROL_SYNC_SOURCE_INPLACE (FM_FRAME_WINDOW_CONTROL_SYNC_SOURCE_MASK << FM_FRAME_WINDOW_CONTROL_SYNC_SOURCE_SHIFT)
#define FM_FRAME_WINDOW_CONTROL_X1_INV_SHIFT         10 /* established */
#define FM_FRAME_WINDOW_CONTROL_X1_INV_MASK          0x3ffu
#define FM_FRAME_WINDOW_CONTROL_X1_INV_INPLACE (FM_FRAME_WINDOW_CONTROL_X1_INV_MASK << FM_FRAME_WINDOW_CONTROL_X1_INV_SHIFT)
#define FM_FRAME_WINDOW_CONTROL_X0_INV_SHIFT         0 /* established */
#define FM_FRAME_WINDOW_CONTROL_X0_INV_MASK          0x3ffu
#define FM_FRAME_WINDOW_CONTROL_X0_INV_INPLACE (FM_FRAME_WINDOW_CONTROL_X0_INV_MASK << FM_FRAME_WINDOW_CONTROL_X0_INV_SHIFT)

/*
 * formerly did_range. The diagnostic writes size_a = 64 and size_b = 32, the
 * lengths of the normal display-id table (64 entries from bus 0x00) and the
 * overlay table (32 entries from bus 0x40) it defines for the image processor,
 * so size_a is the normal table and size_b the overlay table (inferred from the
 * sizes; what the chip does with them is unknown).
 */
/* display_id_range: w32, space fm_regs, reset unknown */
#define FM_DISPLAY_ID_RANGE_OFFSET                   0x8cu /* inferred */
#define FM_DISPLAY_ID_RANGE_ARG_D_SHIFT              19 /* unknown */
#define FM_DISPLAY_ID_RANGE_ARG_D_MASK               0x1fu
#define FM_DISPLAY_ID_RANGE_ARG_D_INPLACE (FM_DISPLAY_ID_RANGE_ARG_D_MASK << FM_DISPLAY_ID_RANGE_ARG_D_SHIFT)
#define FM_DISPLAY_ID_RANGE_ARG_C_SHIFT              13 /* unknown */
#define FM_DISPLAY_ID_RANGE_ARG_C_MASK               0x3fu
#define FM_DISPLAY_ID_RANGE_ARG_C_INPLACE (FM_DISPLAY_ID_RANGE_ARG_C_MASK << FM_DISPLAY_ID_RANGE_ARG_C_SHIFT)
#define FM_DISPLAY_ID_RANGE_SIZE_B_SHIFT             7 /* inferred */
#define FM_DISPLAY_ID_RANGE_SIZE_B_MASK              0x3fu
#define FM_DISPLAY_ID_RANGE_SIZE_B_INPLACE (FM_DISPLAY_ID_RANGE_SIZE_B_MASK << FM_DISPLAY_ID_RANGE_SIZE_B_SHIFT)
#define FM_DISPLAY_ID_RANGE_SIZE_A_SHIFT             0 /* inferred */
#define FM_DISPLAY_ID_RANGE_SIZE_A_MASK              0x7fu
#define FM_DISPLAY_ID_RANGE_SIZE_A_INPLACE (FM_DISPLAY_ID_RANGE_SIZE_A_MASK << FM_DISPLAY_ID_RANGE_SIZE_A_SHIFT)

/*
 * formerly did_status. Bit 3 is read as set while a display-id table is still
 * loading (the diagnostic's own routine name is fmDidLoadShifting). The
 * diagnostic's table tests also write 2 here before reading a table back and 0
 * after; what those writes do is unknown.
 */
/* display_id_status: rw32, space fm_regs, reset unknown */
#define FM_DISPLAY_ID_STATUS_OFFSET                  0x8du /* established */
#define FM_DISPLAY_ID_STATUS_SHIFTING_SHIFT          3 /* established */
#define FM_DISPLAY_ID_STATUS_SHIFTING_MASK           0x1u
#define FM_DISPLAY_ID_STATUS_SHIFTING_INPLACE (FM_DISPLAY_ID_STATUS_SHIFTING_MASK << FM_DISPLAY_ID_STATUS_SHIFTING_SHIFT)

/* clock_select: w32, space fm_regs, reset unknown */
#define FM_CLOCK_SELECT_OFFSET                       0x8eu /* established */
#define FM_CLOCK_SELECT_INTERNAL_SHIFT               23 /* established */
#define FM_CLOCK_SELECT_INTERNAL_MASK                0x1u
#define FM_CLOCK_SELECT_INTERNAL_INPLACE (FM_CLOCK_SELECT_INTERNAL_MASK << FM_CLOCK_SELECT_INTERNAL_SHIFT)
#define FM_CLOCK_SELECT_ARG_22_20_SHIFT              20 /* unknown */
#define FM_CLOCK_SELECT_ARG_22_20_MASK               0x7u
#define FM_CLOCK_SELECT_ARG_22_20_INPLACE (FM_CLOCK_SELECT_ARG_22_20_MASK << FM_CLOCK_SELECT_ARG_22_20_SHIFT)
#define FM_CLOCK_SELECT_Y1_INV_SHIFT                 10 /* established */
#define FM_CLOCK_SELECT_Y1_INV_MASK                  0x3ffu
#define FM_CLOCK_SELECT_Y1_INV_INPLACE (FM_CLOCK_SELECT_Y1_INV_MASK << FM_CLOCK_SELECT_Y1_INV_SHIFT)
#define FM_CLOCK_SELECT_Y0_INV_SHIFT                 0 /* established */
#define FM_CLOCK_SELECT_Y0_INV_MASK                  0x3ffu
#define FM_CLOCK_SELECT_Y0_INV_INPLACE (FM_CLOCK_SELECT_Y0_INV_MASK << FM_CLOCK_SELECT_Y0_INV_SHIFT)

/* intr_state: w32, space fm_regs, reset unknown */
#define FM_INTR_STATE_OFFSET                         0x8fu /* inferred */

/*
 * Raster-board configuration. Write bits 7:5 (boards) and 4:0 (option, 0, 1 or
 * 2 from the scan-chain-detected option); read bits 10:8 (stuffing, the
 * board-count read code: 0 four boards, 1 two, 3 or 5 one, 7 none).
 */
/* raster_config: rw32, space fm_regs, reset unknown */
#define FM_RASTER_CONFIG_OFFSET                      0x90u /* established */
#define FM_RASTER_CONFIG_STUFFING_SHIFT              8 /* established */
#define FM_RASTER_CONFIG_STUFFING_MASK               0x7u
#define FM_RASTER_CONFIG_STUFFING_INPLACE (FM_RASTER_CONFIG_STUFFING_MASK << FM_RASTER_CONFIG_STUFFING_SHIFT)
#define FM_RASTER_CONFIG_BOARDS_SHIFT                5 /* established */
#define FM_RASTER_CONFIG_BOARDS_MASK                 0x7u
#define FM_RASTER_CONFIG_BOARDS_INPLACE (FM_RASTER_CONFIG_BOARDS_MASK << FM_RASTER_CONFIG_BOARDS_SHIFT)
#define FM_RASTER_CONFIG_OPTION_SHIFT                0 /* inferred */
#define FM_RASTER_CONFIG_OPTION_MASK                 0x1fu
#define FM_RASTER_CONFIG_OPTION_INPLACE (FM_RASTER_CONFIG_OPTION_MASK << FM_RASTER_CONFIG_OPTION_SHIFT)

#endif /* FM_GEN_H */
