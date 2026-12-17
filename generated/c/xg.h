/* generated from devices/xg/registers.toml by defs-gen - do not edit, change
 * the source */
/* SPDX-License-Identifier: BSD-3-Clause */
/* defs-gen 5 */
/* input sha256 c4b661920f23e6e4562271c823946aaad43274c45c698aebdb2115d134170932 */
/* XG crosstalk widget registers of the InfiniteReality pipe */
#ifndef XG_GEN_H
#define XG_GEN_H

#include <stdint.h>


/* enum mapram_pagesize: Page-size codes the 6.5-base driver maps shifts 12, 14,
 * 16 and 20 to, as that driver's expectation and not chip behaviour. The later
 * driver writes only code 1, the 16 KB page. */
#define XG_MAPRAM_PAGESIZE_KB4                       0 /* established */
#define XG_MAPRAM_PAGESIZE_KB16                      1 /* established */
#define XG_MAPRAM_PAGESIZE_KB64                      2 /* established */
#define XG_MAPRAM_PAGESIZE_MB1                       3 /* established */

/*
 * Generic widget identification word. The attach code reads it and keeps the
 * revision; the part and manufacturer are the pair the driver registers for.
 * Layout from the generic widget identification layout (Linux). Bit 0 is not
 * named there; the published Crossbow identification register reads 1 in bit 0,
 * so 1 is expected here too (inferred).
 */
/* widget_id: r32, reset unknown */
#define XG_WIDGET_ID_OFFSET                          0x4u /* established */
#define XG_WIDGET_ID_REVISION_SHIFT                  28 /* established */
#define XG_WIDGET_ID_REVISION_MASK                   0xfu
#define XG_WIDGET_ID_REVISION_INPLACE (XG_WIDGET_ID_REVISION_MASK << XG_WIDGET_ID_REVISION_SHIFT)
#define XG_WIDGET_ID_PART_SHIFT                      12 /* established */
#define XG_WIDGET_ID_PART_MASK                       0xffffu
#define XG_WIDGET_ID_PART_INPLACE (XG_WIDGET_ID_PART_MASK << XG_WIDGET_ID_PART_SHIFT)
#define XG_WIDGET_ID_MANUFACTURER_SHIFT              1 /* established */
#define XG_WIDGET_ID_MANUFACTURER_MASK               0x7ffu
#define XG_WIDGET_ID_MANUFACTURER_INPLACE (XG_WIDGET_ID_MANUFACTURER_MASK << XG_WIDGET_ID_MANUFACTURER_SHIFT)

/*
 * Crosstalk link status and counters. Named and masked in the diagnostic's
 * table; the driver never reads it. Inferred: the roles follow the names.
 */
/* xt_stat: r32, reset unknown */
#define XG_XT_STAT_OFFSET                            0xcu /* established */
#define XG_XT_STAT_REC_CNT_SHIFT                     24 /* inferred */
#define XG_XT_STAT_REC_CNT_MASK                      0xffu
#define XG_XT_STAT_REC_CNT_INPLACE (XG_XT_STAT_REC_CNT_MASK << XG_XT_STAT_REC_CNT_SHIFT)
#define XG_XT_STAT_TX_CNT_SHIFT                      16 /* inferred */
#define XG_XT_STAT_TX_CNT_MASK                       0xffu
#define XG_XT_STAT_TX_CNT_INPLACE (XG_XT_STAT_TX_CNT_MASK << XG_XT_STAT_TX_CNT_SHIFT)
#define XG_XT_STAT_LLP_MAXRETRY_SHIFT                8 /* inferred */
#define XG_XT_STAT_LLP_MAXRETRY_MASK                 0x1u
#define XG_XT_STAT_LLP_MAXRETRY_INPLACE (XG_XT_STAT_LLP_MAXRETRY_MASK << XG_XT_STAT_LLP_MAXRETRY_SHIFT)
#define XG_XT_STAT_LLP_SEQNUM_RETRY_SHIFT            7 /* inferred */
#define XG_XT_STAT_LLP_SEQNUM_RETRY_MASK             0x1u
#define XG_XT_STAT_LLP_SEQNUM_RETRY_INPLACE (XG_XT_STAT_LLP_SEQNUM_RETRY_MASK << XG_XT_STAT_LLP_SEQNUM_RETRY_SHIFT)
#define XG_XT_STAT_LLP_CHKBIT_RETRY_SHIFT            6 /* inferred */
#define XG_XT_STAT_LLP_CHKBIT_RETRY_MASK             0x1u
#define XG_XT_STAT_LLP_CHKBIT_RETRY_INPLACE (XG_XT_STAT_LLP_CHKBIT_RETRY_MASK << XG_XT_STAT_LLP_CHKBIT_RETRY_SHIFT)
#define XG_XT_STAT_LLP_SIZE_SHIFT                    5 /* inferred */
#define XG_XT_STAT_LLP_SIZE_MASK                     0x1u
#define XG_XT_STAT_LLP_SIZE_INPLACE (XG_XT_STAT_LLP_SIZE_MASK << XG_XT_STAT_LLP_SIZE_SHIFT)
#define XG_XT_STAT_PENDING_SHIFT                     0 /* inferred */
#define XG_XT_STAT_PENDING_MASK                      0x1fu
#define XG_XT_STAT_PENDING_INPLACE (XG_XT_STAT_PENDING_MASK << XG_XT_STAT_PENDING_SHIFT)

/*
 * Widget control register. The adaptor reset writes the base value with the
 * interrupt target, crossbar credits and widget number, reads it back to push
 * the write out, and later sets the interrupt enable. So the driver turns on
 * map RAM parity and Guava-bus parity and keeps the bad-packet, strobe,
 * classic-mode and forced-parity test bits off. The low fields match the
 * generic widget control layout.
 */
/* xt_ctrl: rw32, reset unknown */
#define XG_XT_CTRL_OFFSET                            0x24u /* established */
#define XG_XT_CTRL_FORCE_PERR_GUAVA_OUT_SHIFT        28 /* established */
#define XG_XT_CTRL_FORCE_PERR_GUAVA_OUT_MASK         0x1u
#define XG_XT_CTRL_FORCE_PERR_GUAVA_OUT_INPLACE (XG_XT_CTRL_FORCE_PERR_GUAVA_OUT_MASK << XG_XT_CTRL_FORCE_PERR_GUAVA_OUT_SHIFT)
#define XG_XT_CTRL_FORCE_PERR_GUAVA_IN_SHIFT         27 /* established */
#define XG_XT_CTRL_FORCE_PERR_GUAVA_IN_MASK          0x1u
#define XG_XT_CTRL_FORCE_PERR_GUAVA_IN_INPLACE (XG_XT_CTRL_FORCE_PERR_GUAVA_IN_MASK << XG_XT_CTRL_FORCE_PERR_GUAVA_IN_SHIFT)
#define XG_XT_CTRL_XTALK_CLASSIC_MODE_SHIFT          26 /* established */
#define XG_XT_CTRL_XTALK_CLASSIC_MODE_MASK           0x1u
#define XG_XT_CTRL_XTALK_CLASSIC_MODE_INPLACE (XG_XT_CTRL_XTALK_CLASSIC_MODE_MASK << XG_XT_CTRL_XTALK_CLASSIC_MODE_SHIFT)
#define XG_XT_CTRL_DMA_DEST_ID_SHIFT                 22 /* established */
#define XG_XT_CTRL_DMA_DEST_ID_MASK                  0xfu
#define XG_XT_CTRL_DMA_DEST_ID_INPLACE (XG_XT_CTRL_DMA_DEST_ID_MASK << XG_XT_CTRL_DMA_DEST_ID_SHIFT)
#define XG_XT_CTRL_GUAVA_ENA_PAR_SHIFT               21 /* established */
#define XG_XT_CTRL_GUAVA_ENA_PAR_MASK                0x1u
#define XG_XT_CTRL_GUAVA_ENA_PAR_INPLACE (XG_XT_CTRL_GUAVA_ENA_PAR_MASK << XG_XT_CTRL_GUAVA_ENA_PAR_SHIFT)
#define XG_XT_CTRL_CLR_LLP_STATS_SHIFT               20 /* established */
#define XG_XT_CTRL_CLR_LLP_STATS_MASK                0x1u
#define XG_XT_CTRL_CLR_LLP_STATS_INPLACE (XG_XT_CTRL_CLR_LLP_STATS_MASK << XG_XT_CTRL_CLR_LLP_STATS_SHIFT)
#define XG_XT_CTRL_MAPRAM_BAD_PAR_SHIFT              19 /* established */
#define XG_XT_CTRL_MAPRAM_BAD_PAR_MASK               0x1u
#define XG_XT_CTRL_MAPRAM_BAD_PAR_INPLACE (XG_XT_CTRL_MAPRAM_BAD_PAR_MASK << XG_XT_CTRL_MAPRAM_BAD_PAR_SHIFT)
#define XG_XT_CTRL_MAPRAM_ENA_PAR_SHIFT              18 /* established */
#define XG_XT_CTRL_MAPRAM_ENA_PAR_MASK               0x1u
#define XG_XT_CTRL_MAPRAM_ENA_PAR_INPLACE (XG_XT_CTRL_MAPRAM_ENA_PAR_MASK << XG_XT_CTRL_MAPRAM_ENA_PAR_SHIFT)
#define XG_XT_CTRL_INTERRUPT_ENA_SHIFT               17 /* established */
#define XG_XT_CTRL_INTERRUPT_ENA_MASK                0x1u
#define XG_XT_CTRL_INTERRUPT_ENA_INPLACE (XG_XT_CTRL_INTERRUPT_ENA_MASK << XG_XT_CTRL_INTERRUPT_ENA_SHIFT)
#define XG_XT_CTRL_F_BAD_PKT_SHIFT                   16 /* established */
#define XG_XT_CTRL_F_BAD_PKT_MASK                    0x1u
#define XG_XT_CTRL_F_BAD_PKT_INPLACE (XG_XT_CTRL_F_BAD_PKT_MASK << XG_XT_CTRL_F_BAD_PKT_SHIFT)
#define XG_XT_CTRL_LLP_XBAR_CRD_SHIFT                12 /* established */
#define XG_XT_CTRL_LLP_XBAR_CRD_MASK                 0xfu
#define XG_XT_CTRL_LLP_XBAR_CRD_INPLACE (XG_XT_CTRL_LLP_XBAR_CRD_MASK << XG_XT_CTRL_LLP_XBAR_CRD_SHIFT)
#define XG_XT_CTRL_CLR_RLLP_CNT_SHIFT                11 /* established */
#define XG_XT_CTRL_CLR_RLLP_CNT_MASK                 0x1u
#define XG_XT_CTRL_CLR_RLLP_CNT_INPLACE (XG_XT_CTRL_CLR_RLLP_CNT_MASK << XG_XT_CTRL_CLR_RLLP_CNT_SHIFT)
#define XG_XT_CTRL_CLR_TLLP_CNT_SHIFT                10 /* established */
#define XG_XT_CTRL_CLR_TLLP_CNT_MASK                 0x1u
#define XG_XT_CTRL_CLR_TLLP_CNT_INPLACE (XG_XT_CTRL_CLR_TLLP_CNT_MASK << XG_XT_CTRL_CLR_TLLP_CNT_SHIFT)
#define XG_XT_CTRL_SYS_END_SHIFT                     9 /* established */
#define XG_XT_CTRL_SYS_END_MASK                      0x1u
#define XG_XT_CTRL_SYS_END_INPLACE (XG_XT_CTRL_SYS_END_MASK << XG_XT_CTRL_SYS_END_SHIFT)
#define XG_XT_CTRL_MAX_TRANS_SHIFT                   4 /* established */
#define XG_XT_CTRL_MAX_TRANS_MASK                    0x1fu
#define XG_XT_CTRL_MAX_TRANS_INPLACE (XG_XT_CTRL_MAX_TRANS_MASK << XG_XT_CTRL_MAX_TRANS_SHIFT)
#define XG_XT_CTRL_WIDGET_ID_SHIFT                   0 /* established */
#define XG_XT_CTRL_WIDGET_ID_MASK                    0xfu
#define XG_XT_CTRL_WIDGET_ID_INPLACE (XG_XT_CTRL_WIDGET_ID_MASK << XG_XT_CTRL_WIDGET_ID_SHIFT)

/*
 * Generic widget request-timeout register. The adaptor reset writes 0 here
 * between two reads of the error status and nothing else touches it; the name
 * and the reading (0 stops an old pending-request timer from raising a new
 * error while the reset clears the status) come from the generic widget layout.
 */
/* req_timeout: rw32, reset unknown */
#define XG_REQ_TIMEOUT_OFFSET                        0x2cu /* inferred */

/*
 * Upper half of the interrupt destination, named from the generic widget
 * layout. The adaptor reset writes the interrupt target's crossbar id in bits
 * 19:16 and bits 47:32 of the address the interrupt service returned in bits
 * 15:0; the XG then sends its interrupt packets to that node.
 */
/* intdest_upper: rw32, reset unknown */
#define XG_INTDEST_UPPER_OFFSET                      0x34u /* inferred */
#define XG_INTDEST_UPPER_TARGET_ID_SHIFT             16 /* established */
#define XG_INTDEST_UPPER_TARGET_ID_MASK              0xfu
#define XG_INTDEST_UPPER_TARGET_ID_INPLACE (XG_INTDEST_UPPER_TARGET_ID_MASK << XG_INTDEST_UPPER_TARGET_ID_SHIFT)
#define XG_INTDEST_UPPER_ADDRESS_HI_SHIFT            0 /* established */
#define XG_INTDEST_UPPER_ADDRESS_HI_MASK             0xffffu
#define XG_INTDEST_UPPER_ADDRESS_HI_INPLACE (XG_INTDEST_UPPER_ADDRESS_HI_MASK << XG_INTDEST_UPPER_ADDRESS_HI_SHIFT)

/*
 * Lower half of the interrupt destination, named from the generic widget
 * layout: address bits 31:0, written once by the adaptor reset from the same
 * interrupt-service result, before the upper half. Together they give the hub
 * address each interrupt packet from the pipe is written to.
 */
/* intdest_lower: rw32, reset unknown */
#define XG_INTDEST_LOWER_OFFSET                      0x3cu /* inferred */

/*
 * The three interrupt vectors. The adaptor reset writes the second vector's
 * barrier bit with three vector numbers: the XG's own error interrupt, the
 * geometry-engine interrupt and the host-interface interrupt each reach the hub
 * with their own vector. That the barrier bit orders the interrupt behind the
 * DMA writes before it is inferred.
 */
/* xt_intrvec: rw32, reset unknown */
#define XG_XT_INTRVEC_OFFSET                         0x5cu /* established */
#define XG_XT_INTRVEC_XG_INTR_VEC_SHIFT              18 /* established */
#define XG_XT_INTRVEC_XG_INTR_VEC_MASK               0xffu
#define XG_XT_INTRVEC_XG_INTR_VEC_INPLACE (XG_XT_INTRVEC_XG_INTR_VEC_MASK << XG_XT_INTRVEC_XG_INTR_VEC_SHIFT)
#define XG_XT_INTRVEC_BARRIER_VEC1_SHIFT             17 /* established */
#define XG_XT_INTRVEC_BARRIER_VEC1_MASK              0x1u
#define XG_XT_INTRVEC_BARRIER_VEC1_INPLACE (XG_XT_INTRVEC_BARRIER_VEC1_MASK << XG_XT_INTRVEC_BARRIER_VEC1_SHIFT)
#define XG_XT_INTRVEC_INTR_VEC1_SHIFT                9 /* established */
#define XG_XT_INTRVEC_INTR_VEC1_MASK                 0xffu
#define XG_XT_INTRVEC_INTR_VEC1_INPLACE (XG_XT_INTRVEC_INTR_VEC1_MASK << XG_XT_INTRVEC_INTR_VEC1_SHIFT)
#define XG_XT_INTRVEC_BARRIER_VEC0_SHIFT             8 /* established */
#define XG_XT_INTRVEC_BARRIER_VEC0_MASK              0x1u
#define XG_XT_INTRVEC_BARRIER_VEC0_INPLACE (XG_XT_INTRVEC_BARRIER_VEC0_MASK << XG_XT_INTRVEC_BARRIER_VEC0_SHIFT)
#define XG_XT_INTRVEC_INTR_VEC0_SHIFT                0 /* established */
#define XG_XT_INTRVEC_INTR_VEC0_MASK                 0xffu
#define XG_XT_INTRVEC_INTR_VEC0_INPLACE (XG_XT_INTRVEC_INTR_VEC0_MASK << XG_XT_INTRVEC_INTR_VEC0_SHIFT)

/*
 * Widget configuration. The attach code first requires bits 2:0 (subsystem) to
 * be zero, then reads it for the map RAM size code (a nonzero code is read once
 * more); the entry count is that code shifted left by 15, with 0 meaning 8. The
 * node PROM also reads the subsystem field. No shipped code found reads the map
 * RAM type field.
 */
/* config: r32, reset unknown */
#define XG_CONFIG_OFFSET                             0x64u /* established */
#define XG_CONFIG_MAPRAM_TYPE_SHIFT                  6 /* established */
#define XG_CONFIG_MAPRAM_TYPE_MASK                   0x3u
#define XG_CONFIG_MAPRAM_TYPE_INPLACE (XG_CONFIG_MAPRAM_TYPE_MASK << XG_CONFIG_MAPRAM_TYPE_SHIFT)
#define XG_CONFIG_MAPRAM_SIZE_SHIFT                  3 /* established */
#define XG_CONFIG_MAPRAM_SIZE_MASK                   0x7u
#define XG_CONFIG_MAPRAM_SIZE_INPLACE (XG_CONFIG_MAPRAM_SIZE_MASK << XG_CONFIG_MAPRAM_SIZE_SHIFT)
#define XG_CONFIG_SUBSYSTEM_SHIFT                    0 /* established */
#define XG_CONFIG_SUBSYSTEM_MASK                     0x7u
#define XG_CONFIG_SUBSYSTEM_INPLACE (XG_CONFIG_SUBSYSTEM_MASK << XG_CONFIG_SUBSYSTEM_SHIFT)

/*
 * Error status, one bit per error. The error handler reads it and logs one
 * message per set bit, bits 0 to 30 in order; which bit prints which message is
 * established. The adaptor reset reads it, writes 0 to req_timeout, reads it
 * again and writes the value back; that the bits are write-one-to-clear is
 * inferred from that sequence. Guava is the driver's word for the other side of
 * a bus the XG talks to; which chip it names is unknown.
 */
/* err_stat: rw32, reset unknown */
#define XG_ERR_STAT_OFFSET                           0x6cu /* established */
#define XG_ERR_STAT_XTALK_WRITE_FULL_INPUT_SHIFT     30 /* established */
#define XG_ERR_STAT_XTALK_WRITE_FULL_INPUT_MASK      0x1u
#define XG_ERR_STAT_XTALK_WRITE_FULL_INPUT_INPLACE (XG_ERR_STAT_XTALK_WRITE_FULL_INPUT_MASK << XG_ERR_STAT_XTALK_WRITE_FULL_INPUT_SHIFT)
#define XG_ERR_STAT_GUAVA_WRITE_TOO_FEW_SHIFT        29 /* established */
#define XG_ERR_STAT_GUAVA_WRITE_TOO_FEW_MASK         0x1u
#define XG_ERR_STAT_GUAVA_WRITE_TOO_FEW_INPLACE (XG_ERR_STAT_GUAVA_WRITE_TOO_FEW_MASK << XG_ERR_STAT_GUAVA_WRITE_TOO_FEW_SHIFT)
#define XG_ERR_STAT_IDMA_RESPONSE_BAD_TNUM_SHIFT     28 /* established */
#define XG_ERR_STAT_IDMA_RESPONSE_BAD_TNUM_MASK      0x1u
#define XG_ERR_STAT_IDMA_RESPONSE_BAD_TNUM_INPLACE (XG_ERR_STAT_IDMA_RESPONSE_BAD_TNUM_MASK << XG_ERR_STAT_IDMA_RESPONSE_BAD_TNUM_SHIFT)
#define XG_ERR_STAT_IDMA_RESPONSE_SIZE_SHIFT         27 /* established */
#define XG_ERR_STAT_IDMA_RESPONSE_SIZE_MASK          0x1u
#define XG_ERR_STAT_IDMA_RESPONSE_SIZE_INPLACE (XG_ERR_STAT_IDMA_RESPONSE_SIZE_MASK << XG_ERR_STAT_IDMA_RESPONSE_SIZE_SHIFT)
#define XG_ERR_STAT_ODMA_FIFO_OVERFLOW_SHIFT         26 /* established */
#define XG_ERR_STAT_ODMA_FIFO_OVERFLOW_MASK          0x1u
#define XG_ERR_STAT_ODMA_FIFO_OVERFLOW_INPLACE (XG_ERR_STAT_ODMA_FIFO_OVERFLOW_MASK << XG_ERR_STAT_ODMA_FIFO_OVERFLOW_SHIFT)
#define XG_ERR_STAT_CMD_FIFO_OVERFLOW_SHIFT          25 /* established */
#define XG_ERR_STAT_CMD_FIFO_OVERFLOW_MASK           0x1u
#define XG_ERR_STAT_CMD_FIFO_OVERFLOW_INPLACE (XG_ERR_STAT_CMD_FIFO_OVERFLOW_MASK << XG_ERR_STAT_CMD_FIFO_OVERFLOW_SHIFT)
#define XG_ERR_STAT_GFX_DWORD_CREDIT_UDF_SHIFT       24 /* established */
#define XG_ERR_STAT_GFX_DWORD_CREDIT_UDF_MASK        0x1u
#define XG_ERR_STAT_GFX_DWORD_CREDIT_UDF_INPLACE (XG_ERR_STAT_GFX_DWORD_CREDIT_UDF_MASK << XG_ERR_STAT_GFX_DWORD_CREDIT_UDF_SHIFT)
#define XG_ERR_STAT_GFX_DWORD_CREDIT_OVF_SHIFT       23 /* established */
#define XG_ERR_STAT_GFX_DWORD_CREDIT_OVF_MASK        0x1u
#define XG_ERR_STAT_GFX_DWORD_CREDIT_OVF_INPLACE (XG_ERR_STAT_GFX_DWORD_CREDIT_OVF_MASK << XG_ERR_STAT_GFX_DWORD_CREDIT_OVF_SHIFT)
#define XG_ERR_STAT_GFX_CACHELINE_CREDIT_UDF_SHIFT   22 /* established */
#define XG_ERR_STAT_GFX_CACHELINE_CREDIT_UDF_MASK    0x1u
#define XG_ERR_STAT_GFX_CACHELINE_CREDIT_UDF_INPLACE (XG_ERR_STAT_GFX_CACHELINE_CREDIT_UDF_MASK << XG_ERR_STAT_GFX_CACHELINE_CREDIT_UDF_SHIFT)
#define XG_ERR_STAT_GFX_CACHELINE_CREDIT_OVF_SHIFT   21 /* established */
#define XG_ERR_STAT_GFX_CACHELINE_CREDIT_OVF_MASK    0x1u
#define XG_ERR_STAT_GFX_CACHELINE_CREDIT_OVF_INPLACE (XG_ERR_STAT_GFX_CACHELINE_CREDIT_OVF_MASK << XG_ERR_STAT_GFX_CACHELINE_CREDIT_OVF_SHIFT)
#define XG_ERR_STAT_XTALK_RSP_CREDIT_UDF_SHIFT       20 /* established */
#define XG_ERR_STAT_XTALK_RSP_CREDIT_UDF_MASK        0x1u
#define XG_ERR_STAT_XTALK_RSP_CREDIT_UDF_INPLACE (XG_ERR_STAT_XTALK_RSP_CREDIT_UDF_MASK << XG_ERR_STAT_XTALK_RSP_CREDIT_UDF_SHIFT)
#define XG_ERR_STAT_XTALK_RSP_CREDIT_OVF_SHIFT       19 /* established */
#define XG_ERR_STAT_XTALK_RSP_CREDIT_OVF_MASK        0x1u
#define XG_ERR_STAT_XTALK_RSP_CREDIT_OVF_INPLACE (XG_ERR_STAT_XTALK_RSP_CREDIT_OVF_MASK << XG_ERR_STAT_XTALK_RSP_CREDIT_OVF_SHIFT)
#define XG_ERR_STAT_XTALK_REQ_CREDIT_UDF_SHIFT       18 /* established */
#define XG_ERR_STAT_XTALK_REQ_CREDIT_UDF_MASK        0x1u
#define XG_ERR_STAT_XTALK_REQ_CREDIT_UDF_INPLACE (XG_ERR_STAT_XTALK_REQ_CREDIT_UDF_MASK << XG_ERR_STAT_XTALK_REQ_CREDIT_UDF_SHIFT)
#define XG_ERR_STAT_XTALK_REQ_CREDIT_OVF_SHIFT       17 /* established */
#define XG_ERR_STAT_XTALK_REQ_CREDIT_OVF_MASK        0x1u
#define XG_ERR_STAT_XTALK_REQ_CREDIT_OVF_INPLACE (XG_ERR_STAT_XTALK_REQ_CREDIT_OVF_MASK << XG_ERR_STAT_XTALK_REQ_CREDIT_OVF_SHIFT)
#define XG_ERR_STAT_GUAVA_BUS_PARITY_SHIFT           16 /* established */
#define XG_ERR_STAT_GUAVA_BUS_PARITY_MASK            0x1u
#define XG_ERR_STAT_GUAVA_BUS_PARITY_INPLACE (XG_ERR_STAT_GUAVA_BUS_PARITY_MASK << XG_ERR_STAT_GUAVA_BUS_PARITY_SHIFT)
#define XG_ERR_STAT_GUAVA_BUS_DATA_PARITY_SHIFT      15 /* established */
#define XG_ERR_STAT_GUAVA_BUS_DATA_PARITY_MASK       0x1u
#define XG_ERR_STAT_GUAVA_BUS_DATA_PARITY_INPLACE (XG_ERR_STAT_GUAVA_BUS_DATA_PARITY_MASK << XG_ERR_STAT_GUAVA_BUS_DATA_PARITY_SHIFT)
#define XG_ERR_STAT_GUAVA_BUS_CMD_PARITY_SHIFT       14 /* established */
#define XG_ERR_STAT_GUAVA_BUS_CMD_PARITY_MASK        0x1u
#define XG_ERR_STAT_GUAVA_BUS_CMD_PARITY_INPLACE (XG_ERR_STAT_GUAVA_BUS_CMD_PARITY_MASK << XG_ERR_STAT_GUAVA_BUS_CMD_PARITY_SHIFT)
#define XG_ERR_STAT_MAPRAM_INVALID_SHIFT             13 /* established */
#define XG_ERR_STAT_MAPRAM_INVALID_MASK              0x1u
#define XG_ERR_STAT_MAPRAM_INVALID_INPLACE (XG_ERR_STAT_MAPRAM_INVALID_MASK << XG_ERR_STAT_MAPRAM_INVALID_SHIFT)
#define XG_ERR_STAT_MAPRAM_PARITY_SHIFT              12 /* established */
#define XG_ERR_STAT_MAPRAM_PARITY_MASK               0x1u
#define XG_ERR_STAT_MAPRAM_PARITY_INPLACE (XG_ERR_STAT_MAPRAM_PARITY_MASK << XG_ERR_STAT_MAPRAM_PARITY_SHIFT)
#define XG_ERR_STAT_GFIFO_OVERFLOW_SHIFT             11 /* established */
#define XG_ERR_STAT_GFIFO_OVERFLOW_MASK              0x1u
#define XG_ERR_STAT_GFIFO_OVERFLOW_INPLACE (XG_ERR_STAT_GFIFO_OVERFLOW_MASK << XG_ERR_STAT_GFIFO_OVERFLOW_SHIFT)
#define XG_ERR_STAT_XTALK_REQUEST_SHIFT              10 /* established */
#define XG_ERR_STAT_XTALK_REQUEST_MASK               0x1u
#define XG_ERR_STAT_XTALK_REQUEST_INPLACE (XG_ERR_STAT_XTALK_REQUEST_MASK << XG_ERR_STAT_XTALK_REQUEST_SHIFT)
#define XG_ERR_STAT_XTALK_RESPONSE_SHIFT             9 /* established */
#define XG_ERR_STAT_XTALK_RESPONSE_MASK              0x1u
#define XG_ERR_STAT_XTALK_RESPONSE_INPLACE (XG_ERR_STAT_XTALK_RESPONSE_MASK << XG_ERR_STAT_XTALK_RESPONSE_SHIFT)
#define XG_ERR_STAT_XTALK_READ_REQ_TIMEOUT_SHIFT     8 /* established */
#define XG_ERR_STAT_XTALK_READ_REQ_TIMEOUT_MASK      0x1u
#define XG_ERR_STAT_XTALK_READ_REQ_TIMEOUT_INPLACE (XG_ERR_STAT_XTALK_READ_REQ_TIMEOUT_MASK << XG_ERR_STAT_XTALK_READ_REQ_TIMEOUT_SHIFT)
#define XG_ERR_STAT_XTALK_BAD_COMMAND_SHIFT          7 /* established */
#define XG_ERR_STAT_XTALK_BAD_COMMAND_MASK           0x1u
#define XG_ERR_STAT_XTALK_BAD_COMMAND_INPLACE (XG_ERR_STAT_XTALK_BAD_COMMAND_MASK << XG_ERR_STAT_XTALK_BAD_COMMAND_SHIFT)
#define XG_ERR_STAT_XTALK_ADDRESS_SHIFT              6 /* established */
#define XG_ERR_STAT_XTALK_ADDRESS_MASK               0x1u
#define XG_ERR_STAT_XTALK_ADDRESS_INPLACE (XG_ERR_STAT_XTALK_ADDRESS_MASK << XG_ERR_STAT_XTALK_ADDRESS_SHIFT)
#define XG_ERR_STAT_GUAVA_BAD_INTERRUPT_SHIFT        5 /* established */
#define XG_ERR_STAT_GUAVA_BAD_INTERRUPT_MASK         0x1u
#define XG_ERR_STAT_GUAVA_BAD_INTERRUPT_INPLACE (XG_ERR_STAT_GUAVA_BAD_INTERRUPT_MASK << XG_ERR_STAT_GUAVA_BAD_INTERRUPT_SHIFT)
#define XG_ERR_STAT_GUAVA_BAD_COMMAND_SHIFT          4 /* established */
#define XG_ERR_STAT_GUAVA_BAD_COMMAND_MASK           0x1u
#define XG_ERR_STAT_GUAVA_BAD_COMMAND_INPLACE (XG_ERR_STAT_GUAVA_BAD_COMMAND_MASK << XG_ERR_STAT_GUAVA_BAD_COMMAND_SHIFT)
#define XG_ERR_STAT_GUAVA_VALID_WHEN_IDLE_SHIFT      3 /* established */
#define XG_ERR_STAT_GUAVA_VALID_WHEN_IDLE_MASK       0x1u
#define XG_ERR_STAT_GUAVA_VALID_WHEN_IDLE_INPLACE (XG_ERR_STAT_GUAVA_VALID_WHEN_IDLE_MASK << XG_ERR_STAT_GUAVA_VALID_WHEN_IDLE_SHIFT)
#define XG_ERR_STAT_GUAVA_PIO_CMD_OVF_SHIFT          2 /* established */
#define XG_ERR_STAT_GUAVA_PIO_CMD_OVF_MASK           0x1u
#define XG_ERR_STAT_GUAVA_PIO_CMD_OVF_INPLACE (XG_ERR_STAT_GUAVA_PIO_CMD_OVF_MASK << XG_ERR_STAT_GUAVA_PIO_CMD_OVF_SHIFT)
#define XG_ERR_STAT_GUAVA_PIO_DATA_OVF_SHIFT         1 /* established */
#define XG_ERR_STAT_GUAVA_PIO_DATA_OVF_MASK          0x1u
#define XG_ERR_STAT_GUAVA_PIO_DATA_OVF_INPLACE (XG_ERR_STAT_GUAVA_PIO_DATA_OVF_MASK << XG_ERR_STAT_GUAVA_PIO_DATA_OVF_SHIFT)
#define XG_ERR_STAT_GUAVA_OVERLAP_SHIFT              0 /* established */
#define XG_ERR_STAT_GUAVA_OVERLAP_MASK               0x1u
#define XG_ERR_STAT_GUAVA_OVERLAP_INPLACE (XG_ERR_STAT_GUAVA_OVERLAP_MASK << XG_ERR_STAT_GUAVA_OVERLAP_SHIFT)

/*
 * FIFO water marks. The adaptor reset reads it and writes it back with the two
 * command-FIFO marks kept and the output-DMA marks set, so the driver chooses
 * where output DMA stalls and resumes and leaves the command marks at the
 * chip's own values (unknown: no shipped software or published source depends
 * on them). The driver's low mark (0x40) is above its high mark (0x3f); whether
 * the diagnostic table's low and high names are swapped is unknown, and a
 * description of the XG would settle it.
 */
/* hi_lo_water: rw32, reset unknown */
#define XG_HI_LO_WATER_OFFSET                        0x74u /* established */
#define XG_HI_LO_WATER_CMD_HIWATER_SHIFT             22 /* established */
#define XG_HI_LO_WATER_CMD_HIWATER_MASK              0x3fu
#define XG_HI_LO_WATER_CMD_HIWATER_INPLACE (XG_HI_LO_WATER_CMD_HIWATER_MASK << XG_HI_LO_WATER_CMD_HIWATER_SHIFT)
#define XG_HI_LO_WATER_CMD_LOWATER_SHIFT             16 /* established */
#define XG_HI_LO_WATER_CMD_LOWATER_MASK              0x3fu
#define XG_HI_LO_WATER_CMD_LOWATER_INPLACE (XG_HI_LO_WATER_CMD_LOWATER_MASK << XG_HI_LO_WATER_CMD_LOWATER_SHIFT)
#define XG_HI_LO_WATER_ODMA_HIWATER_SHIFT            8 /* established */
#define XG_HI_LO_WATER_ODMA_HIWATER_MASK             0xffu
#define XG_HI_LO_WATER_ODMA_HIWATER_INPLACE (XG_HI_LO_WATER_ODMA_HIWATER_MASK << XG_HI_LO_WATER_ODMA_HIWATER_SHIFT)
#define XG_HI_LO_WATER_ODMA_LOWATER_SHIFT            0 /* established */
#define XG_HI_LO_WATER_ODMA_LOWATER_MASK             0xffu
#define XG_HI_LO_WATER_ODMA_LOWATER_INPLACE (XG_HI_LO_WATER_ODMA_LOWATER_MASK << XG_HI_LO_WATER_ODMA_LOWATER_SHIFT)

/*
 * Flow-control attach register. A sender attaches by writing its transaction
 * number shifted left by one (17 gives 0x22) and detaches by writing 1, reading
 * it back at once; every packet sender brackets its writes this way. Inferred:
 * res_tnum is the crossbar transaction number on which the pipe returns
 * flow-control credits to the hub, and detach stops the credit return before
 * another process may own the pipe. The node PROM writes 0x23 here once at
 * install.
 */
/* gfx_det: rw32, reset unknown */
#define XG_GFX_DET_OFFSET                            0x7cu /* established */
#define XG_GFX_DET_RES_TNUM_SHIFT                    1 /* established */
#define XG_GFX_DET_RES_TNUM_MASK                     0x1fu
#define XG_GFX_DET_RES_TNUM_INPLACE (XG_GFX_DET_RES_TNUM_MASK << XG_GFX_DET_RES_TNUM_SHIFT)
#define XG_GFX_DET_DETACH_SHIFT                      0 /* established */
#define XG_GFX_DET_DETACH_MASK                       0x1u
#define XG_GFX_DET_DETACH_INPLACE (XG_GFX_DET_DETACH_MASK << XG_GFX_DET_DETACH_SHIFT)

/*
 * Available cache-line credits, read by the diagnostic through the user I/O
 * window; named in its table. Inferred from the name: how many cache-line
 * credits the pipe has left to return.
 */
/* gfx_avcc: r32, reset unknown */
#define XG_GFX_AVCC_OFFSET                           0x84u /* established */
#define XG_GFX_AVCC_CACHE_BLOCKS_SHIFT               0 /* established */
#define XG_GFX_AVCC_CACHE_BLOCKS_MASK                0xfffu
#define XG_GFX_AVCC_CACHE_BLOCKS_INPLACE (XG_GFX_AVCC_CACHE_BLOCKS_MASK << XG_GFX_AVCC_CACHE_BLOCKS_SHIFT)

/*
 * Available doubleword credits, read by the diagnostic like gfx_avcc.
 */
/* gfx_avdwc: r32, reset unknown */
#define XG_GFX_AVDWC_OFFSET                          0x8cu /* established */
#define XG_GFX_AVDWC_DW_CREDITS_SHIFT                0 /* established */
#define XG_GFX_AVDWC_DW_CREDITS_MASK                 0xfffu
#define XG_GFX_AVDWC_DW_CREDITS_INPLACE (XG_GFX_AVDWC_DW_CREDITS_MASK << XG_GFX_AVDWC_DW_CREDITS_SHIFT)

/*
 * Map RAM address register, read by the diagnostic. Inferred from the name: the
 * 18-bit entry number a map RAM access selects.
 */
/* map_addr: rw32, reset unknown */
#define XG_MAP_ADDR_OFFSET                           0x94u /* established */
#define XG_MAP_ADDR_ADDR_SHIFT                       0 /* established */
#define XG_MAP_ADDR_ADDR_MASK                        0x3ffffu
#define XG_MAP_ADDR_ADDR_INPLACE (XG_MAP_ADDR_ADDR_MASK << XG_MAP_ADDR_ADDR_SHIFT)

/*
 * One-wire serial-number port, named in the diagnostic's table. The node PROM
 * drives the same bit layout at 0x98, the offset the widget header names for
 * it, with 32-bit accesses; whether 0x98 and this 0x9c are one register is
 * unknown, and a read of both on a pipe, or the chip's register description,
 * would settle it.
 */
/* nic: rw32, reset unknown */
#define XG_NIC_OFFSET                                0x9cu /* established */
#define XG_NIC_PULSE_SHIFT                           10 /* established */
#define XG_NIC_PULSE_MASK                            0x3ffu
#define XG_NIC_PULSE_INPLACE (XG_NIC_PULSE_MASK << XG_NIC_PULSE_SHIFT)
#define XG_NIC_SAMPLE_SHIFT                          2 /* established */
#define XG_NIC_SAMPLE_MASK                           0xffu
#define XG_NIC_SAMPLE_INPLACE (XG_NIC_SAMPLE_MASK << XG_NIC_SAMPLE_SHIFT)
#define XG_NIC_DONE_SHIFT                            1 /* established */
#define XG_NIC_DONE_MASK                             0x1u
#define XG_NIC_DONE_INPLACE (XG_NIC_DONE_MASK << XG_NIC_DONE_SHIFT)
#define XG_NIC_RD_DATA_SHIFT                         0 /* established */
#define XG_NIC_RD_DATA_MASK                          0x1u
#define XG_NIC_RD_DATA_INPLACE (XG_NIC_RD_DATA_MASK << XG_NIC_RD_DATA_SHIFT)

/*
 * Link-level error counters, named in the diagnostic's table; the driver never
 * reads it. Inferred: the counters' roles follow their names.
 */
/* xt_llp_log: r32, reset unknown */
#define XG_XT_LLP_LOG_OFFSET                         0xa4u /* established */
#define XG_XT_LLP_LOG_CHKBIT_ERR_CNT_SHIFT           10 /* inferred */
#define XG_XT_LLP_LOG_CHKBIT_ERR_CNT_MASK            0x3ffu
#define XG_XT_LLP_LOG_CHKBIT_ERR_CNT_INPLACE (XG_XT_LLP_LOG_CHKBIT_ERR_CNT_MASK << XG_XT_LLP_LOG_CHKBIT_ERR_CNT_SHIFT)
#define XG_XT_LLP_LOG_SEQNUM_ERR_CNT_SHIFT           0 /* inferred */
#define XG_XT_LLP_LOG_SEQNUM_ERR_CNT_MASK            0x3ffu
#define XG_XT_LLP_LOG_SEQNUM_ERR_CNT_INPLACE (XG_XT_LLP_LOG_SEQNUM_ERR_CNT_MASK << XG_XT_LLP_LOG_SEQNUM_ERR_CNT_SHIFT)

/*
 * One page map RAM entry. The driver writes the page-size code and the 4 KB
 * frame number when it maps a page, and the invalid bit with the entry number
 * when it initialises the table, so DMA addresses the pipe issues are
 * translated through this table. The parity bit is the chip's (map RAM parity
 * is enabled in xt_ctrl).
 */
/* word MAP_RAM_ENTRY: 32 bits */
#define XG_MAP_RAM_ENTRY_WIDTH                       32 /* established */
#define XG_MAP_RAM_ENTRY_ODD_PARITY_SHIFT            31 /* established */
#define XG_MAP_RAM_ENTRY_ODD_PARITY_MASK             0x1u
#define XG_MAP_RAM_ENTRY_ODD_PARITY_INPLACE (XG_MAP_RAM_ENTRY_ODD_PARITY_MASK << XG_MAP_RAM_ENTRY_ODD_PARITY_SHIFT)
#define XG_MAP_RAM_ENTRY_PAGESIZE_SHIFT              29 /* established */
#define XG_MAP_RAM_ENTRY_PAGESIZE_MASK               0x3u
#define XG_MAP_RAM_ENTRY_PAGESIZE_INPLACE (XG_MAP_RAM_ENTRY_PAGESIZE_MASK << XG_MAP_RAM_ENTRY_PAGESIZE_SHIFT)
#define XG_MAP_RAM_ENTRY_INVALID_SHIFT               28 /* established */
#define XG_MAP_RAM_ENTRY_INVALID_MASK                0x1u
#define XG_MAP_RAM_ENTRY_INVALID_INPLACE (XG_MAP_RAM_ENTRY_INVALID_MASK << XG_MAP_RAM_ENTRY_INVALID_SHIFT)
#define XG_MAP_RAM_ENTRY_PPN_SHIFT                   0 /* established */
#define XG_MAP_RAM_ENTRY_PPN_MASK                    0xfffffffu
#define XG_MAP_RAM_ENTRY_PPN_INPLACE (XG_MAP_RAM_ENTRY_PPN_MASK << XG_MAP_RAM_ENTRY_PPN_SHIFT)

#define XG_CLIENT_REGS                               0x800000u /* established */
#define XG_CTRL_RESET_VALUE                          0x240200u /* established */
#define XG_FC_CLIENT_REGS                            0xc00000u /* established */
#define XG_FC_GFX                                    0xc10000u /* established */
#define XG_GFX_DET_TNUM                              0x11u /* established */
#define XG_MAP_RAM_BASE                              0x100000u /* established */
#define XG_MAP_RAM_END                               0x200000u /* established */
/* established */
#define XG_MAP_RAM_INVALID_INIT                      0x10000000u
#define XG_ODMA_WATERMARKS_VALUE                     0x3f40u /* established */
/* established */
#define XG_TPORT_CTRL_BASE_TARGET_10                 0x2a40200u
/* established */
#define XG_TPORT_CTRL_BASE_TARGET_11                 0x2e40200u
/* established */
#define XG_TPORT_CTRL_BASE_TARGET_9                  0x2640200u
#define XG_TPORT_ERR_STAT_WRITE                      0x800000u /* established */
#define XG_WIDGET_MFR                                0x2aau /* established */
#define XG_WIDGET_PART                               0xc102u /* established */

#endif /* XG_GEN_H */
