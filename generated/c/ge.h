/* generated from devices/ge/registers.toml by defs-gen - do not edit, change
 * the source */
/* SPDX-License-Identifier: BSD-3-Clause */
/* defs-gen 5 */
/* input sha256 ebec236264122b5b0b30ec3f8493c70bd441204a56cd07a4f1d91f29cbc46bea */
/* GE11 geometry-engine diagnostic and special registers of the InfiniteReality
 * pipe */
#ifndef GE_GEN_H
#define GE_GEN_H

#include <stdint.h>


/*
 * Execution control. The firmware's engine start-up writes 1 after loading
 * microcode; the diagnostic writes 0 before a reload and 1 after, so go starts
 * and stops the microcode. The other bits are named in the diagnostic's table
 * but no program sets them, so the engine's response to them is unknown: no
 * shipped software or published source depends on it. The diagnostic reads the
 * register twice as the first words of its register dump.
 */
/* execution_control: rw32, reset unknown */
#define GE_EXECUTION_CONTROL_OFFSET                  0x0u /* established */
#define GE_EXECUTION_CONTROL_INVAL_SHIFT             5 /* established */
#define GE_EXECUTION_CONTROL_INVAL_MASK              0x1u
#define GE_EXECUTION_CONTROL_INVAL_INPLACE (GE_EXECUTION_CONTROL_INVAL_MASK << GE_EXECUTION_CONTROL_INVAL_SHIFT)
#define GE_EXECUTION_CONTROL_UCLAT_SHIFT             4 /* established */
#define GE_EXECUTION_CONTROL_UCLAT_MASK              0x1u
#define GE_EXECUTION_CONTROL_UCLAT_INPLACE (GE_EXECUTION_CONTROL_UCLAT_MASK << GE_EXECUTION_CONTROL_UCLAT_SHIFT)
#define GE_EXECUTION_CONTROL_BPSTALL_SHIFT           3 /* established */
#define GE_EXECUTION_CONTROL_BPSTALL_MASK            0x1u
#define GE_EXECUTION_CONTROL_BPSTALL_INPLACE (GE_EXECUTION_CONTROL_BPSTALL_MASK << GE_EXECUTION_CONTROL_BPSTALL_SHIFT)
#define GE_EXECUTION_CONTROL_BPSET_SHIFT             2 /* established */
#define GE_EXECUTION_CONTROL_BPSET_MASK              0x1u
#define GE_EXECUTION_CONTROL_BPSET_INPLACE (GE_EXECUTION_CONTROL_BPSET_MASK << GE_EXECUTION_CONTROL_BPSET_SHIFT)
#define GE_EXECUTION_CONTROL_SSTEP_SHIFT             1 /* established */
#define GE_EXECUTION_CONTROL_SSTEP_MASK              0x1u
#define GE_EXECUTION_CONTROL_SSTEP_INPLACE (GE_EXECUTION_CONTROL_SSTEP_MASK << GE_EXECUTION_CONTROL_SSTEP_SHIFT)
#define GE_EXECUTION_CONTROL_GO_SHIFT                0 /* established */
#define GE_EXECUTION_CONTROL_GO_MASK                 0x1u
#define GE_EXECUTION_CONTROL_GO_INPLACE (GE_EXECUTION_CONTROL_GO_MASK << GE_EXECUTION_CONTROL_GO_SHIFT)

/*
 * Breakpoint address. The diagnostic reads it for the register dump and as the
 * first word of every RAM-scan transfer; no program writes it, so no shipped
 * tool sets a breakpoint. Inferred from the BPSET and BPSTALL bits: the
 * microcode address at which the engine stalls, 18 bits wide like the engine's
 * microcode address port.
 */
/* breakpoint_address: rw32, reset unknown */
#define GE_BREAKPOINT_ADDRESS_OFFSET                 0x4u /* established */
#define GE_BREAKPOINT_ADDRESS_ADDRESS_SHIFT          0 /* inferred */
#define GE_BREAKPOINT_ADDRESS_ADDRESS_MASK           0x3ffffu
#define GE_BREAKPOINT_ADDRESS_ADDRESS_INPLACE (GE_BREAKPOINT_ADDRESS_ADDRESS_MASK << GE_BREAKPOINT_ADDRESS_ADDRESS_SHIFT)

/*
 * RAM scan control, 'trashed' by a scan in the diagnostic's name. The
 * diagnostic writes 0x60000 before it dumps an engine and 0 afterwards, and
 * pulses 0x60001 then 0x60000 between scan blocks. Inferred: bits 18:17 put the
 * engine's internal RAMs on the scan path and bit 0 advances the scan one step.
 * The firmware never writes it.
 */
/* ramscan_control: rw32, reset unknown */
#define GE_RAMSCAN_CONTROL_OFFSET                    0x8u /* established */
#define GE_RAMSCAN_CONTROL_SCAN_PATH_SHIFT           17 /* inferred */
#define GE_RAMSCAN_CONTROL_SCAN_PATH_MASK            0x3u
#define GE_RAMSCAN_CONTROL_SCAN_PATH_INPLACE (GE_RAMSCAN_CONTROL_SCAN_PATH_MASK << GE_RAMSCAN_CONTROL_SCAN_PATH_SHIFT)
#define GE_RAMSCAN_CONTROL_STEP_SHIFT                0 /* inferred */
#define GE_RAMSCAN_CONTROL_STEP_MASK                 0x1u
#define GE_RAMSCAN_CONTROL_STEP_INPLACE (GE_RAMSCAN_CONTROL_STEP_MASK << GE_RAMSCAN_CONTROL_STEP_SHIFT)

/*
 * Write/sync FIFO control. The diagnostic writes 13 (disable set, water mark 6)
 * just before reading the diagnostic registers of a stopped engine and reads it
 * back later. Inferred: disable turns the write-sync FIFO off so a drain or
 * scan is not held up by it, and wm is the FIFO's water mark. The firmware
 * leaves it at its reset value.
 */
/* write_sync_fifo: rw32, reset unknown */
#define GE_WRITE_SYNC_FIFO_OFFSET                    0xcu /* established */
#define GE_WRITE_SYNC_FIFO_WM_SHIFT                  1 /* established */
#define GE_WRITE_SYNC_FIFO_WM_MASK                   0x1fu
#define GE_WRITE_SYNC_FIFO_WM_INPLACE (GE_WRITE_SYNC_FIFO_WM_MASK << GE_WRITE_SYNC_FIFO_WM_SHIFT)
#define GE_WRITE_SYNC_FIFO_DISABLE_SHIFT             0 /* established */
#define GE_WRITE_SYNC_FIFO_DISABLE_MASK              0x1u
#define GE_WRITE_SYNC_FIFO_DISABLE_INPLACE (GE_WRITE_SYNC_FIFO_DISABLE_MASK << GE_WRITE_SYNC_FIFO_DISABLE_SHIFT)

/*
 * Diagnostic select. The firmware's engine start-up and the diagnostic's
 * microcode load both set its output bit just before setting go; output is its
 * only named field. Inferred: the register picks the internal signals the
 * engine drives on its diagnostic pins and bit 8 turns that output on. Bit 5 is
 * unknown: no program sets it.
 */
/* diag_sel: rw32, reset unknown */
#define GE_DIAG_SEL_OFFSET                           0x10u /* established */
#define GE_DIAG_SEL_OUTPUT_SHIFT                     8 /* established */
#define GE_DIAG_SEL_OUTPUT_MASK                      0x1u
#define GE_DIAG_SEL_OUTPUT_INPLACE (GE_DIAG_SEL_OUTPUT_MASK << GE_DIAG_SEL_OUTPUT_SHIFT)

/*
 * Enable mask, two three-bit fields. The diagnostic only reads it and nothing
 * writes it, so the engines run with the reset mask. Which units the bits
 * enable is unknown: no shipped software or published source depends on it.
 */
/* enable_mask: rw32, reset unknown */
#define GE_ENABLE_MASK_OFFSET                        0x14u /* established */
#define GE_ENABLE_MASK_ENABMSK_B_SHIFT               4 /* established */
#define GE_ENABLE_MASK_ENABMSK_B_MASK                0x7u
#define GE_ENABLE_MASK_ENABMSK_B_INPLACE (GE_ENABLE_MASK_ENABMSK_B_MASK << GE_ENABLE_MASK_ENABMSK_B_SHIFT)
#define GE_ENABLE_MASK_ENABMSK_A_SHIFT               0 /* established */
#define GE_ENABLE_MASK_ENABMSK_A_MASK                0x7u
#define GE_ENABLE_MASK_ENABMSK_A_INPLACE (GE_ENABLE_MASK_ENABMSK_A_MASK << GE_ENABLE_MASK_ENABMSK_A_SHIFT)

/*
 * Command-memory and output-FIFO tag control. The firmware writes 0x4930 for a
 * Gray-decoded board id of 8 or more and 0x9b60 below that, and the diagnostic
 * clears it and then writes the same two values. Decoded, the trims in the
 * order write width, write delay, clock width, clock delay (wtrim_wd,
 * wtrim_dly, ctrim_wd, ctrim_dly) are (3, 2, 2, 2) for 0x4930 and (6, 6, 6, 4)
 * for 0x9b60, so newer boards get shorter strobes. Inferred: the trims set the
 * width and delay of the write and clock strobes of the tag RAM.
 */
/* cm_ofifo_tag: rw32, reset unknown */
#define GE_CM_OFIFO_TAG_OFFSET                       0x18u /* established */
#define GE_CM_OFIFO_TAG_PULSE_EN_SHIFT               16 /* established */
#define GE_CM_OFIFO_TAG_PULSE_EN_MASK                0x1u
#define GE_CM_OFIFO_TAG_PULSE_EN_INPLACE (GE_CM_OFIFO_TAG_PULSE_EN_MASK << GE_CM_OFIFO_TAG_PULSE_EN_SHIFT)
#define GE_CM_OFIFO_TAG_CTRIM_DLY_SHIFT              13 /* established */
#define GE_CM_OFIFO_TAG_CTRIM_DLY_MASK               0x7u
#define GE_CM_OFIFO_TAG_CTRIM_DLY_INPLACE (GE_CM_OFIFO_TAG_CTRIM_DLY_MASK << GE_CM_OFIFO_TAG_CTRIM_DLY_SHIFT)
#define GE_CM_OFIFO_TAG_CTRIM_WD_SHIFT               10 /* established */
#define GE_CM_OFIFO_TAG_CTRIM_WD_MASK                0x7u
#define GE_CM_OFIFO_TAG_CTRIM_WD_INPLACE (GE_CM_OFIFO_TAG_CTRIM_WD_MASK << GE_CM_OFIFO_TAG_CTRIM_WD_SHIFT)
#define GE_CM_OFIFO_TAG_WTRIM_DLY_SHIFT              7 /* established */
#define GE_CM_OFIFO_TAG_WTRIM_DLY_MASK               0x7u
#define GE_CM_OFIFO_TAG_WTRIM_DLY_INPLACE (GE_CM_OFIFO_TAG_WTRIM_DLY_MASK << GE_CM_OFIFO_TAG_WTRIM_DLY_SHIFT)
#define GE_CM_OFIFO_TAG_WTRIM_WD_SHIFT               4 /* established */
#define GE_CM_OFIFO_TAG_WTRIM_WD_MASK                0x7u
#define GE_CM_OFIFO_TAG_WTRIM_WD_INPLACE (GE_CM_OFIFO_TAG_WTRIM_WD_MASK << GE_CM_OFIFO_TAG_WTRIM_WD_SHIFT)
#define GE_CM_OFIFO_TAG_CFG_SHIFT                    0 /* established */
#define GE_CM_OFIFO_TAG_CFG_MASK                     0x1u
#define GE_CM_OFIFO_TAG_CFG_INPLACE (GE_CM_OFIFO_TAG_CFG_MASK << GE_CM_OFIFO_TAG_CFG_SHIFT)

/*
 * Microcode error flags, twenty one-bit flags each named for a microcode fault.
 * The diagnostic reads it in its register dump and no program writes it.
 * Inferred: the engine latches a bit when its program commits that fault, which
 * is why a dump of a hung engine includes it.
 */
/* ucode_error: r32, reset unknown */
#define GE_UCODE_ERROR_OFFSET                        0x1cu /* established */
#define GE_UCODE_ERROR_AALU_WR_SHIFT                 19 /* established */
#define GE_UCODE_ERROR_AALU_WR_MASK                  0x1u
#define GE_UCODE_ERROR_AALU_WR_INPLACE (GE_UCODE_ERROR_AALU_WR_MASK << GE_UCODE_ERROR_AALU_WR_SHIFT)
#define GE_UCODE_ERROR_CMD_UC_TAG_SHIFT              18 /* established */
#define GE_UCODE_ERROR_CMD_UC_TAG_MASK               0x1u
#define GE_UCODE_ERROR_CMD_UC_TAG_INPLACE (GE_UCODE_ERROR_CMD_UC_TAG_MASK << GE_UCODE_ERROR_CMD_UC_TAG_SHIFT)
#define GE_UCODE_ERROR_PCC_CNFL_SHIFT                17 /* established */
#define GE_UCODE_ERROR_PCC_CNFL_MASK                 0x1u
#define GE_UCODE_ERROR_PCC_CNFL_INPLACE (GE_UCODE_ERROR_PCC_CNFL_MASK << GE_UCODE_ERROR_PCC_CNFL_SHIFT)
#define GE_UCODE_ERROR_MSK_OVFL_SHIFT                16 /* established */
#define GE_UCODE_ERROR_MSK_OVFL_MASK                 0x1u
#define GE_UCODE_ERROR_MSK_OVFL_INPLACE (GE_UCODE_ERROR_MSK_OVFL_MASK << GE_UCODE_ERROR_MSK_OVFL_SHIFT)
#define GE_UCODE_ERROR_RD_SPREG_SHIFT                15 /* established */
#define GE_UCODE_ERROR_RD_SPREG_MASK                 0x1u
#define GE_UCODE_ERROR_RD_SPREG_INPLACE (GE_UCODE_ERROR_RD_SPREG_MASK << GE_UCODE_ERROR_RD_SPREG_SHIFT)
#define GE_UCODE_ERROR_WR_SPREG_SHIFT                14 /* established */
#define GE_UCODE_ERROR_WR_SPREG_MASK                 0x1u
#define GE_UCODE_ERROR_WR_SPREG_INPLACE (GE_UCODE_ERROR_WR_SPREG_MASK << GE_UCODE_ERROR_WR_SPREG_SHIFT)
#define GE_UCODE_ERROR_INVAL_ADR_SHIFT               13 /* established */
#define GE_UCODE_ERROR_INVAL_ADR_MASK                0x1u
#define GE_UCODE_ERROR_INVAL_ADR_INPLACE (GE_UCODE_ERROR_INVAL_ADR_MASK << GE_UCODE_ERROR_INVAL_ADR_SHIFT)
#define GE_UCODE_ERROR_ERAM_SWITCH_SHIFT             12 /* established */
#define GE_UCODE_ERROR_ERAM_SWITCH_MASK              0x1u
#define GE_UCODE_ERROR_ERAM_SWITCH_INPLACE (GE_UCODE_ERROR_ERAM_SWITCH_MASK << GE_UCODE_ERROR_ERAM_SWITCH_SHIFT)
#define GE_UCODE_ERROR_ERAM_WR_SHIFT                 11 /* established */
#define GE_UCODE_ERROR_ERAM_WR_MASK                  0x1u
#define GE_UCODE_ERROR_ERAM_WR_INPLACE (GE_UCODE_ERROR_ERAM_WR_MASK << GE_UCODE_ERROR_ERAM_WR_SHIFT)
#define GE_UCODE_ERROR_ERAM_RD_SHIFT                 10 /* established */
#define GE_UCODE_ERROR_ERAM_RD_MASK                  0x1u
#define GE_UCODE_ERROR_ERAM_RD_INPLACE (GE_UCODE_ERROR_ERAM_RD_MASK << GE_UCODE_ERROR_ERAM_RD_SHIFT)
#define GE_UCODE_ERROR_ERAM_HIST_SHIFT               9 /* established */
#define GE_UCODE_ERROR_ERAM_HIST_MASK                0x1u
#define GE_UCODE_ERROR_ERAM_HIST_INPLACE (GE_UCODE_ERROR_ERAM_HIST_MASK << GE_UCODE_ERROR_ERAM_HIST_SHIFT)
#define GE_UCODE_ERROR_ERAM_LUT_SHIFT                8 /* established */
#define GE_UCODE_ERROR_ERAM_LUT_MASK                 0x1u
#define GE_UCODE_ERROR_ERAM_LUT_INPLACE (GE_UCODE_ERROR_ERAM_LUT_MASK << GE_UCODE_ERROR_ERAM_LUT_SHIFT)
#define GE_UCODE_ERROR_ELUT_ADR_SHIFT                7 /* established */
#define GE_UCODE_ERROR_ELUT_ADR_MASK                 0x1u
#define GE_UCODE_ERROR_ELUT_ADR_INPLACE (GE_UCODE_ERROR_ELUT_ADR_MASK << GE_UCODE_ERROR_ELUT_ADR_SHIFT)
#define GE_UCODE_ERROR_RD_OFIFO_SHIFT                6 /* established */
#define GE_UCODE_ERROR_RD_OFIFO_MASK                 0x1u
#define GE_UCODE_ERROR_RD_OFIFO_INPLACE (GE_UCODE_ERROR_RD_OFIFO_MASK << GE_UCODE_ERROR_RD_OFIFO_SHIFT)
#define GE_UCODE_ERROR_FPU_OPR_SHIFT                 5 /* established */
#define GE_UCODE_ERROR_FPU_OPR_MASK                  0x1u
#define GE_UCODE_ERROR_FPU_OPR_INPLACE (GE_UCODE_ERROR_FPU_OPR_MASK << GE_UCODE_ERROR_FPU_OPR_SHIFT)
#define GE_UCODE_ERROR_CMD_TAG_SHIFT                 4 /* established */
#define GE_UCODE_ERROR_CMD_TAG_MASK                  0x1u
#define GE_UCODE_ERROR_CMD_TAG_INPLACE (GE_UCODE_ERROR_CMD_TAG_MASK << GE_UCODE_ERROR_CMD_TAG_SHIFT)
#define GE_UCODE_ERROR_CRD_CNFL_SHIFT                3 /* established */
#define GE_UCODE_ERROR_CRD_CNFL_MASK                 0x1u
#define GE_UCODE_ERROR_CRD_CNFL_INPLACE (GE_UCODE_ERROR_CRD_CNFL_MASK << GE_UCODE_ERROR_CRD_CNFL_SHIFT)
#define GE_UCODE_ERROR_FPU_OP_SHIFT                  2 /* established */
#define GE_UCODE_ERROR_FPU_OP_MASK                   0x1u
#define GE_UCODE_ERROR_FPU_OP_INPLACE (GE_UCODE_ERROR_FPU_OP_MASK << GE_UCODE_ERROR_FPU_OP_SHIFT)
#define GE_UCODE_ERROR_WSC_CNFL_SHIFT                1 /* established */
#define GE_UCODE_ERROR_WSC_CNFL_MASK                 0x1u
#define GE_UCODE_ERROR_WSC_CNFL_INPLACE (GE_UCODE_ERROR_WSC_CNFL_MASK << GE_UCODE_ERROR_WSC_CNFL_SHIFT)
#define GE_UCODE_ERROR_ECDATA_CNFL_SHIFT             0 /* established */
#define GE_UCODE_ERROR_ECDATA_CNFL_MASK              0x1u
#define GE_UCODE_ERROR_ECDATA_CNFL_INPLACE (GE_UCODE_ERROR_ECDATA_CNFL_MASK << GE_UCODE_ERROR_ECDATA_CNFL_SHIFT)

/*
 * Status of the first output FIFO, half A: a seven-bit write pointer and a
 * seven-bit read pointer. The diagnostic reads it in its register dump of
 * sixteen reads and copies the 64-byte result on without splitting the fields,
 * so no shipped code decodes the pointers. Inferred: seven-bit pointers mean
 * 128 entries, and the difference is how many words wait to leave the engine on
 * that path.
 */
/* ofifo0_a_status: r32, reset unknown */
#define GE_OFIFO0_A_STATUS_OFFSET                    0x20u /* established */
#define GE_OFIFO0_A_STATUS_RD_PTR_SHIFT              7 /* established */
#define GE_OFIFO0_A_STATUS_RD_PTR_MASK               0x7fu
#define GE_OFIFO0_A_STATUS_RD_PTR_INPLACE (GE_OFIFO0_A_STATUS_RD_PTR_MASK << GE_OFIFO0_A_STATUS_RD_PTR_SHIFT)
#define GE_OFIFO0_A_STATUS_WR_PTR_SHIFT              0 /* established */
#define GE_OFIFO0_A_STATUS_WR_PTR_MASK               0x7fu
#define GE_OFIFO0_A_STATUS_WR_PTR_INPLACE (GE_OFIFO0_A_STATUS_WR_PTR_MASK << GE_OFIFO0_A_STATUS_WR_PTR_SHIFT)

/*
 * Status of the first output FIFO, half B: a seven-bit write pointer and a
 * seven-bit read pointer. The diagnostic reads it in its register dump of
 * sixteen reads and copies the 64-byte result on without splitting the fields,
 * so no shipped code decodes the pointers. Inferred: seven-bit pointers mean
 * 128 entries, and the difference is how many words wait to leave the engine on
 * that path.
 */
/* ofifo0_b_status: r32, reset unknown */
#define GE_OFIFO0_B_STATUS_OFFSET                    0x24u /* established */
#define GE_OFIFO0_B_STATUS_RD_PTR_SHIFT              7 /* established */
#define GE_OFIFO0_B_STATUS_RD_PTR_MASK               0x7fu
#define GE_OFIFO0_B_STATUS_RD_PTR_INPLACE (GE_OFIFO0_B_STATUS_RD_PTR_MASK << GE_OFIFO0_B_STATUS_RD_PTR_SHIFT)
#define GE_OFIFO0_B_STATUS_WR_PTR_SHIFT              0 /* established */
#define GE_OFIFO0_B_STATUS_WR_PTR_MASK               0x7fu
#define GE_OFIFO0_B_STATUS_WR_PTR_INPLACE (GE_OFIFO0_B_STATUS_WR_PTR_MASK << GE_OFIFO0_B_STATUS_WR_PTR_SHIFT)

/*
 * Status of the second output FIFO, half A: a seven-bit write pointer and a
 * seven-bit read pointer. The diagnostic reads it in its register dump of
 * sixteen reads and copies the 64-byte result on without splitting the fields,
 * so no shipped code decodes the pointers. Inferred: seven-bit pointers mean
 * 128 entries, and the difference is how many words wait to leave the engine on
 * that path.
 */
/* ofifo1_a_status: r32, reset unknown */
#define GE_OFIFO1_A_STATUS_OFFSET                    0x28u /* established */
#define GE_OFIFO1_A_STATUS_RD_PTR_SHIFT              7 /* established */
#define GE_OFIFO1_A_STATUS_RD_PTR_MASK               0x7fu
#define GE_OFIFO1_A_STATUS_RD_PTR_INPLACE (GE_OFIFO1_A_STATUS_RD_PTR_MASK << GE_OFIFO1_A_STATUS_RD_PTR_SHIFT)
#define GE_OFIFO1_A_STATUS_WR_PTR_SHIFT              0 /* established */
#define GE_OFIFO1_A_STATUS_WR_PTR_MASK               0x7fu
#define GE_OFIFO1_A_STATUS_WR_PTR_INPLACE (GE_OFIFO1_A_STATUS_WR_PTR_MASK << GE_OFIFO1_A_STATUS_WR_PTR_SHIFT)

/*
 * Status of the second output FIFO, half B: a seven-bit write pointer and a
 * seven-bit read pointer. The diagnostic reads it in its register dump of
 * sixteen reads and copies the 64-byte result on without splitting the fields,
 * so no shipped code decodes the pointers. Inferred: seven-bit pointers mean
 * 128 entries, and the difference is how many words wait to leave the engine on
 * that path.
 */
/* ofifo1_b_status: r32, reset unknown */
#define GE_OFIFO1_B_STATUS_OFFSET                    0x2cu /* established */
#define GE_OFIFO1_B_STATUS_RD_PTR_SHIFT              7 /* established */
#define GE_OFIFO1_B_STATUS_RD_PTR_MASK               0x7fu
#define GE_OFIFO1_B_STATUS_RD_PTR_INPLACE (GE_OFIFO1_B_STATUS_RD_PTR_MASK << GE_OFIFO1_B_STATUS_RD_PTR_SHIFT)
#define GE_OFIFO1_B_STATUS_WR_PTR_SHIFT              0 /* established */
#define GE_OFIFO1_B_STATUS_WR_PTR_MASK               0x7fu
#define GE_OFIFO1_B_STATUS_WR_PTR_INPLACE (GE_OFIFO1_B_STATUS_WR_PTR_MASK << GE_OFIFO1_B_STATUS_WR_PTR_SHIFT)

/*
 * Status of the third output FIFO, half A: a seven-bit write pointer and a
 * seven-bit read pointer. The diagnostic reads it in its register dump of
 * sixteen reads and copies the 64-byte result on without splitting the fields,
 * so no shipped code decodes the pointers. Inferred: seven-bit pointers mean
 * 128 entries, and the difference is how many words wait to leave the engine on
 * that path.
 */
/* ofifo2_a_status: r32, reset unknown */
#define GE_OFIFO2_A_STATUS_OFFSET                    0x30u /* established */
#define GE_OFIFO2_A_STATUS_RD_PTR_SHIFT              7 /* established */
#define GE_OFIFO2_A_STATUS_RD_PTR_MASK               0x7fu
#define GE_OFIFO2_A_STATUS_RD_PTR_INPLACE (GE_OFIFO2_A_STATUS_RD_PTR_MASK << GE_OFIFO2_A_STATUS_RD_PTR_SHIFT)
#define GE_OFIFO2_A_STATUS_WR_PTR_SHIFT              0 /* established */
#define GE_OFIFO2_A_STATUS_WR_PTR_MASK               0x7fu
#define GE_OFIFO2_A_STATUS_WR_PTR_INPLACE (GE_OFIFO2_A_STATUS_WR_PTR_MASK << GE_OFIFO2_A_STATUS_WR_PTR_SHIFT)

/*
 * Status of the third output FIFO, half B: a seven-bit write pointer and a
 * seven-bit read pointer. The diagnostic reads it in its register dump of
 * sixteen reads and copies the 64-byte result on without splitting the fields,
 * so no shipped code decodes the pointers. Inferred: seven-bit pointers mean
 * 128 entries, and the difference is how many words wait to leave the engine on
 * that path.
 */
/* ofifo2_b_status: r32, reset unknown */
#define GE_OFIFO2_B_STATUS_OFFSET                    0x34u /* established */
#define GE_OFIFO2_B_STATUS_RD_PTR_SHIFT              7 /* established */
#define GE_OFIFO2_B_STATUS_RD_PTR_MASK               0x7fu
#define GE_OFIFO2_B_STATUS_RD_PTR_INPLACE (GE_OFIFO2_B_STATUS_RD_PTR_MASK << GE_OFIFO2_B_STATUS_RD_PTR_SHIFT)
#define GE_OFIFO2_B_STATUS_WR_PTR_SHIFT              0 /* established */
#define GE_OFIFO2_B_STATUS_WR_PTR_MASK               0x7fu
#define GE_OFIFO2_B_STATUS_WR_PTR_INPLACE (GE_OFIFO2_B_STATUS_WR_PTR_MASK << GE_OFIFO2_B_STATUS_WR_PTR_SHIFT)

/*
 * Output FIFO control, 'trashed' by a RAM scan in the diagnostic's name. The
 * firmware writes 0xce0 when a configuration flag allows it and 0x8e0
 * otherwise; the diagnostic writes the same pair on microcode load, and writes
 * 0x801 or 0xc01 to all eight engines to enable bypass. Inferred: bits 11:10
 * follow the board configuration and bit 0 alone puts the output FIFOs in
 * bypass for a diagnostic. Bits 9:1 are unknown: both normal values carry the
 * same bits 7:5, and a read of the FIFO control logic would settle the rest.
 */
/* ofifo_control: rw32, reset unknown */
#define GE_OFIFO_CONTROL_OFFSET                      0x38u /* established */
#define GE_OFIFO_CONTROL_BOARD_CONFIG_SHIFT          10 /* inferred */
#define GE_OFIFO_CONTROL_BOARD_CONFIG_MASK           0x3u
#define GE_OFIFO_CONTROL_BOARD_CONFIG_INPLACE (GE_OFIFO_CONTROL_BOARD_CONFIG_MASK << GE_OFIFO_CONTROL_BOARD_CONFIG_SHIFT)
#define GE_OFIFO_CONTROL_BYPASS_SHIFT                0 /* inferred */
#define GE_OFIFO_CONTROL_BYPASS_MASK                 0x1u
#define GE_OFIFO_CONTROL_BYPASS_INPLACE (GE_OFIFO_CONTROL_BYPASS_MASK << GE_OFIFO_CONTROL_BYPASS_SHIFT)

/*
 * Working-RAM write pointer. The production microcode writes 0x380 to it at
 * start-up and so does the diagnostic microcode; no other engine word touches
 * it. Inferred: the boot value of the pointer where command words land. Context
 * save carries the FIFO bounds but not this word, which fits a pointer the
 * input hardware advances itself. Number and name are from the diagnostic's
 * special-register table. Numbers 0x40 and up are inferred to be per-core
 * copies and lower numbers shared by the cores of one engine.
 */
/* wram_wrptr: rw32, space ge_special, reset unknown */
#define GE_WRAM_WRPTR_OFFSET                         0x0u /* established */

/*
 * One bound of the input FIFO in working RAM: written 0x43 at start-up and
 * whenever the FIFO is rebuilt, reloaded and saved with the context. Inferred.
 * Number and name are from the diagnostic's special-register table. Numbers
 * 0x40 and up are inferred to be per-core copies and lower numbers shared by
 * the cores of one engine.
 */
/* wram_fifo_hi: rw32, space ge_special, reset unknown */
#define GE_WRAM_FIFO_HI_OFFSET                       0x1u /* established */

/*
 * The other bound of the input FIFO, written 0x435 by every routine that writes
 * wram_fifo_hi, always with it. Inferred. Number and name are from the
 * diagnostic's special-register table. Numbers 0x40 and up are inferred to be
 * per-core copies and lower numbers shared by the cores of one engine.
 */
/* wram_fifo_lo: rw32, space ge_special, reset unknown */
#define GE_WRAM_FIFO_LO_OFFSET                       0x2u /* established */

/*
 * Named vertex count in the diagnostic's table (the double T is its spelling).
 * No engine word addresses it and no shipped software depends on it. Number and
 * name are from the diagnostic's special-register table. Numbers 0x40 and up
 * are inferred to be per-core copies and lower numbers shared by the cores of
 * one engine.
 */
/* vertex_countt: rw32, space ge_special, reset unknown */
#define GE_VERTEX_COUNTT_OFFSET                      0x3u /* established */

/*
 * Chip identity. No engine instruction reaches it. The diagnostic's version
 * routine reads a RAM word, not this register. No shipped software or published
 * source depends on its value. Number and name are from the diagnostic's
 * special-register table. Numbers 0x40 and up are inferred to be per-core
 * copies and lower numbers shared by the cores of one engine.
 */
/* chip_id: rw32, space ge_special, reset unknown */
#define GE_CHIP_ID_OFFSET                            0x4u /* established */

/*
 * Named UST access in the diagnostic's table; the engine programs never select
 * it, so no handler stamps anything with the engine's time. No shipped software
 * depends on it. Number and name are from the diagnostic's special-register
 * table. Numbers 0x40 and up are inferred to be per-core copies and lower
 * numbers shared by the cores of one engine.
 */
/* ust_access: rw32, space ge_special, reset unknown */
#define GE_UST_ACCESS_OFFSET                         0x5u /* established */

/*
 * Chip revision. Neither engine program touches it; no shipped software or
 * published source depends on it. Number and name are from the diagnostic's
 * special-register table. Numbers 0x40 and up are inferred to be per-core
 * copies and lower numbers shared by the cores of one engine.
 */
/* chip_rev: rw32, space ge_special, reset unknown */
#define GE_CHIP_REV_OFFSET                           0x6u /* established */

/*
 * Diagnostic pin register, unreached by engine code; the firmware picks the
 * diagnostic output through diag_sel instead. Number and name are from the
 * diagnostic's special-register table. Numbers 0x40 and up are inferred to be
 * per-core copies and lower numbers shared by the cores of one engine.
 */
/* diag_pin: rw32, space ge_special, reset unknown */
#define GE_DIAG_PIN_OFFSET                           0x7u /* established */

/*
 * Pixel-path format word: pixel set-up handlers copy their first command
 * operand into it, and the context save and restore carry it. Inferred: a
 * format word the host picks per transfer. Number and name are from the
 * diagnostic's special-register table. Numbers 0x40 and up are inferred to be
 * per-core copies and lower numbers shared by the cores of one engine.
 */
/* comp_format: rw32, space ge_special, reset unknown */
#define GE_COMP_FORMAT_OFFSET                        0x8u /* established */

/*
 * Mode word set by the pixel set-up handlers from their second operand and by
 * the dispatcher, saved with the context. Inferred: per-command state set
 * together with comp_format and lut_mode, not a rounding mode fixed at boot.
 * Number and name are from the diagnostic's special-register table. Numbers
 * 0x40 and up are inferred to be per-core copies and lower numbers shared by
 * the cores of one engine.
 */
/* fpu_mode: rw32, space ge_special, reset unknown */
#define GE_FPU_MODE_OFFSET                           0x9u /* established */

/*
 * Lookup-table mode on the pixel path. Its resting value is 0x14, written at
 * start-up and at the end of an RGB stream; the colour-table and histogram
 * modules change it. Inferred: the mode of the lookup-table step. Number and
 * name are from the diagnostic's special-register table. Numbers 0x40 and up
 * are inferred to be per-core copies and lower numbers shared by the cores of
 * one engine.
 */
/* lut_mode: rw32, space ge_special, reset unknown */
#define GE_LUT_MODE_OFFSET                           0xau /* established */

/*
 * Shared mode flags, initialised beside flag_glob_hi and the per-thread flag
 * words, loaded and read back by the dispatcher, read by lighting and feedback
 * modules and restored from the context. Inferred: a word of mode bits set by
 * state commands and tested by per-vertex code. Number and name are from the
 * diagnostic's special-register table. Numbers 0x40 and up are inferred to be
 * per-core copies and lower numbers shared by the cores of one engine.
 */
/* flag_glob_lo: rw32, space ge_special, reset unknown */
#define GE_FLAG_GLOB_LO_OFFSET                       0xbu /* established */

/*
 * Face-cull state of the current primitive: every primitive entry handler
 * writes it as the primitive starts, the triangle modules read it and the cull
 * loop rewrites it. Inferred. Number and name are from the diagnostic's
 * special-register table. Numbers 0x40 and up are inferred to be per-core
 * copies and lower numbers shared by the cores of one engine.
 */
/* cull: rw32, space ge_special, reset unknown */
#define GE_CULL_OFFSET                               0xcu /* established */

/*
 * View-volume clip codes of the primitive in progress, written by the primitive
 * entry handlers and read by the frustum clipping code. Inferred. Number and
 * name are from the diagnostic's special-register table. Numbers 0x40 and up
 * are inferred to be per-core copies and lower numbers shared by the cores of
 * one engine.
 */
/* clip_homo: rw32, space ge_special, reset unknown */
#define GE_CLIP_HOMO_OFFSET                          0xdu /* established */

/*
 * User clip-plane codes, kept beside clip_homo and tested before user-plane
 * clipping. Inferred. Number and name are from the diagnostic's
 * special-register table. Numbers 0x40 and up are inferred to be per-core
 * copies and lower numbers shared by the cores of one engine.
 */
/* clip_user: rw32, space ge_special, reset unknown */
#define GE_CLIP_USER_OFFSET                          0xeu /* established */

/*
 * Second word of shared mode flags, paired with flag_glob_lo in every
 * initialiser; clipping rewrites it in place and feedback, evaluator and
 * context-save code read it. Inferred. Number and name are from the
 * diagnostic's special-register table. Numbers 0x40 and up are inferred to be
 * per-core copies and lower numbers shared by the cores of one engine.
 */
/* flag_glob_hi: rw32, space ge_special, reset unknown */
#define GE_FLAG_GLOB_HI_OFFSET                       0xfu /* established */

/*
 * Result of the cull loop's per-pass flag-setting XOR, stored on every pass; no
 * engine word reads it by number. Inferred: it gathers the loop's result for a
 * reader outside the instruction stream. Number and name are from the
 * diagnostic's special-register table. Numbers 0x40 and up are inferred to be
 * per-core copies and lower numbers shared by the cores of one engine.
 */
/* cull_accum: rw32, space ge_special, reset unknown */
#define GE_CULL_ACCUM_OFFSET                         0x1cu /* established */

/*
 * Number of the core within the engine, the first private register; printed by
 * the diagnostic from a saved core record (inferred role). Number and name are
 * from the diagnostic's special-register table. Numbers 0x40 and up are
 * inferred to be per-core copies and lower numbers shared by the cores of one
 * engine.
 */
/* core_id: rw32, space ge_special, reset unknown */
#define GE_CORE_ID_OFFSET                            0x40u /* established */

/*
 * Floating-point condition bits of thread A that branches test. Inferred from
 * the name; established as one of the private words the diagnostic lists from a
 * core's saved state. Number and name are from the diagnostic's
 * special-register table. Numbers 0x40 and up are inferred to be per-core
 * copies and lower numbers shared by the cores of one engine.
 */
/* fpu_cond_a: rw32, space ge_special, reset unknown */
#define GE_FPU_COND_A_OFFSET                         0x41u /* established */

/*
 * Per-thread flag word of thread A, beside the shared flag words (inferred from
 * the name); shown among the private registers in a dump of a stopped core.
 * Number and name are from the diagnostic's special-register table. Numbers
 * 0x40 and up are inferred to be per-core copies and lower numbers shared by
 * the cores of one engine.
 */
/* flag_thrd_a: rw32, space ge_special, reset unknown */
#define GE_FLAG_THRD_A_OFFSET                        0x42u /* established */

/*
 * Thread B's flag word, inferred to hold that thread's condition results.
 * Number and name are from the diagnostic's special-register table. Numbers
 * 0x40 and up are inferred to be per-core copies and lower numbers shared by
 * the cores of one engine.
 */
/* flag_thrd_b: rw32, space ge_special, reset unknown */
#define GE_FLAG_THRD_B_OFFSET                        0x43u /* established */

/*
 * Primitive-sorting state of thread A (inferred from the name), such as the
 * vertex order a triangle setup keeps. Number and name are from the
 * diagnostic's special-register table. Numbers 0x40 and up are inferred to be
 * per-core copies and lower numbers shared by the cores of one engine.
 */
/* sort_thrd_a: rw32, space ge_special, reset unknown */
#define GE_SORT_THRD_A_OFFSET                        0x44u /* established */

/*
 * Thread B's sorting state, by its name (inferred). Number and name are from
 * the diagnostic's special-register table. Numbers 0x40 and up are inferred to
 * be per-core copies and lower numbers shared by the cores of one engine.
 */
/* sort_thrd_b: rw32, space ge_special, reset unknown */
#define GE_SORT_THRD_B_OFFSET                        0x45u /* established */

/*
 * Thread-B partner of fpu_cond_a, inferred from the name; the highest private
 * register number in the diagnostic's table. Number and name are from the
 * diagnostic's special-register table. Numbers 0x40 and up are inferred to be
 * per-core copies and lower numbers shared by the cores of one engine.
 */
/* fpu_cond_b: rw32, space ge_special, reset unknown */
#define GE_FPU_COND_B_OFFSET                         0x4cu /* established */

#define GE_DIAG_BASE                                 0x40000u /* established */
#define GE_OFIFO_ENTRIES                             0x80u /* inferred */
#define GE_SPECIAL_WINDOW_BASE                       0xfffe0000u /* inferred */

#endif /* GE_GEN_H */
