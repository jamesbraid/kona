/* generated from devices/hip/registers.toml by defs-gen - do not edit, change
 * the source */
/* SPDX-License-Identifier: BSD-3-Clause */
/* defs-gen 5 */
/* input sha256 0e44169e053381ee1dcc0dd6abdc17e66e850eb5305c5437a1dca92581a447ad */
/* host-interface registers */
#ifndef HIP_GEN_H
#define HIP_GEN_H

#include <stdint.h>


/*
 * formerly ha_arm_ctrl
 */
/* armspace_arm_ctrl: rw32, space arm, reset unknown */
#define HIP_ARMSPACE_ARM_CTRL_OFFSET                 0x0u /* established */
#define HIP_ARMSPACE_ARM_CTRL_VALUE_SHIFT            0 /* established */
#define HIP_ARMSPACE_ARM_CTRL_VALUE_MASK             0x3u
#define HIP_ARMSPACE_ARM_CTRL_VALUE_INPLACE (HIP_ARMSPACE_ARM_CTRL_VALUE_MASK << HIP_ARMSPACE_ARM_CTRL_VALUE_SHIFT)

/*
 * formerly ha_idma_pnum
 */
/* armspace_idma_pnum: rw32, space arm, reset unknown */
#define HIP_ARMSPACE_IDMA_PNUM_OFFSET                0x10u /* established */
#define HIP_ARMSPACE_IDMA_PNUM_ABS_SHIFT             28 /* inferred */
#define HIP_ARMSPACE_IDMA_PNUM_ABS_MASK              0x1u
#define HIP_ARMSPACE_IDMA_PNUM_ABS_INPLACE (HIP_ARMSPACE_IDMA_PNUM_ABS_MASK << HIP_ARMSPACE_IDMA_PNUM_ABS_SHIFT)
#define HIP_ARMSPACE_IDMA_PNUM_PAGE_SHIFT            0 /* established */
#define HIP_ARMSPACE_IDMA_PNUM_PAGE_MASK             0xfffffffu
#define HIP_ARMSPACE_IDMA_PNUM_PAGE_INPLACE (HIP_ARMSPACE_IDMA_PNUM_PAGE_MASK << HIP_ARMSPACE_IDMA_PNUM_PAGE_SHIFT)

/*
 * formerly ha_idma_poff
 */
/* armspace_idma_poff: rw32, space arm, reset unknown */
#define HIP_ARMSPACE_IDMA_POFF_OFFSET                0x14u /* established */
#define HIP_ARMSPACE_IDMA_POFF_GBR_SHIFT             16 /* inferred */
#define HIP_ARMSPACE_IDMA_POFF_GBR_MASK              0x1u
#define HIP_ARMSPACE_IDMA_POFF_GBR_INPLACE (HIP_ARMSPACE_IDMA_POFF_GBR_MASK << HIP_ARMSPACE_IDMA_POFF_GBR_SHIFT)
#define HIP_ARMSPACE_IDMA_POFF_COHERENT_SHIFT        15 /* inferred */
#define HIP_ARMSPACE_IDMA_POFF_COHERENT_MASK         0x1u
#define HIP_ARMSPACE_IDMA_POFF_COHERENT_INPLACE (HIP_ARMSPACE_IDMA_POFF_COHERENT_MASK << HIP_ARMSPACE_IDMA_POFF_COHERENT_SHIFT)
#define HIP_ARMSPACE_IDMA_POFF_IOMEM_SHIFT           14 /* inferred */
#define HIP_ARMSPACE_IDMA_POFF_IOMEM_MASK            0x1u
#define HIP_ARMSPACE_IDMA_POFF_IOMEM_INPLACE (HIP_ARMSPACE_IDMA_POFF_IOMEM_MASK << HIP_ARMSPACE_IDMA_POFF_IOMEM_SHIFT)
#define HIP_ARMSPACE_IDMA_POFF_PSIZE_SHIFT           12 /* inferred */
#define HIP_ARMSPACE_IDMA_POFF_PSIZE_MASK            0x3u
#define HIP_ARMSPACE_IDMA_POFF_PSIZE_INPLACE (HIP_ARMSPACE_IDMA_POFF_PSIZE_MASK << HIP_ARMSPACE_IDMA_POFF_PSIZE_SHIFT)
#define HIP_ARMSPACE_IDMA_POFF_OFFSET_SHIFT          2 /* established */
#define HIP_ARMSPACE_IDMA_POFF_OFFSET_MASK           0x3ffu
#define HIP_ARMSPACE_IDMA_POFF_OFFSET_INPLACE (HIP_ARMSPACE_IDMA_POFF_OFFSET_MASK << HIP_ARMSPACE_IDMA_POFF_OFFSET_SHIFT)

/*
 * formerly ha_idma_ctrl
 */
/* armspace_idma_ctrl: rw32, space arm, reset unknown */
#define HIP_ARMSPACE_IDMA_CTRL_OFFSET                0x20u /* established */
#define HIP_ARMSPACE_IDMA_CTRL_MODE_SHIFT            0 /* established */
#define HIP_ARMSPACE_IDMA_CTRL_MODE_MASK             0x3u
#define HIP_ARMSPACE_IDMA_CTRL_MODE_INPLACE (HIP_ARMSPACE_IDMA_CTRL_MODE_MASK << HIP_ARMSPACE_IDMA_CTRL_MODE_SHIFT)

/*
 * ha_idma_status: input-DMA command queue and transfer status (irsaudit
 * TEST_idma_cntrl, TEST_idmabug)
 */
/* armspace_idma_status: r32, space arm, reset unknown */
#define HIP_ARMSPACE_IDMA_STATUS_OFFSET              0x24u /* established */
#define HIP_ARMSPACE_IDMA_STATUS_DONE_SHIFT          2 /* inferred */
#define HIP_ARMSPACE_IDMA_STATUS_DONE_MASK           0x1u
#define HIP_ARMSPACE_IDMA_STATUS_DONE_INPLACE (HIP_ARMSPACE_IDMA_STATUS_DONE_MASK << HIP_ARMSPACE_IDMA_STATUS_DONE_SHIFT)
#define HIP_ARMSPACE_IDMA_STATUS_CFULL_SHIFT         1 /* established */
#define HIP_ARMSPACE_IDMA_STATUS_CFULL_MASK          0x1u
#define HIP_ARMSPACE_IDMA_STATUS_CFULL_INPLACE (HIP_ARMSPACE_IDMA_STATUS_CFULL_MASK << HIP_ARMSPACE_IDMA_STATUS_CFULL_SHIFT)
#define HIP_ARMSPACE_IDMA_STATUS_CEMPTY_SHIFT        0 /* established */
#define HIP_ARMSPACE_IDMA_STATUS_CEMPTY_MASK         0x1u
#define HIP_ARMSPACE_IDMA_STATUS_CEMPTY_INPLACE (HIP_ARMSPACE_IDMA_STATUS_CEMPTY_MASK << HIP_ARMSPACE_IDMA_STATUS_CEMPTY_SHIFT)

/*
 * formerly ha_ldma_addr
 */
/* armspace_ldma_addr: rw32, space arm, reset unknown */
#define HIP_ARMSPACE_LDMA_ADDR_OFFSET                0x30u /* established */
#define HIP_ARMSPACE_LDMA_ADDR_ADDR_SHIFT            3 /* established */
#define HIP_ARMSPACE_LDMA_ADDR_ADDR_MASK             0x7fffffu
#define HIP_ARMSPACE_LDMA_ADDR_ADDR_INPLACE (HIP_ARMSPACE_LDMA_ADDR_ADDR_MASK << HIP_ARMSPACE_LDMA_ADDR_ADDR_SHIFT)

/*
 * formerly ha_ldma_ctrl
 */
/* armspace_ldma_ctrl: rw32, space arm, reset unknown */
#define HIP_ARMSPACE_LDMA_CTRL_OFFSET                0x3cu /* established */
#define HIP_ARMSPACE_LDMA_CTRL_VALUE_SHIFT           0 /* established */
#define HIP_ARMSPACE_LDMA_CTRL_VALUE_MASK            0x1u
#define HIP_ARMSPACE_LDMA_CTRL_VALUE_INPLACE (HIP_ARMSPACE_LDMA_CTRL_VALUE_MASK << HIP_ARMSPACE_LDMA_CTRL_VALUE_SHIFT)

/*
 * formerly ha_ldma_src
 */
/* armspace_ldma_src: rw32, space arm, reset unknown */
#define HIP_ARMSPACE_LDMA_SRC_OFFSET                 0x48u /* established */
#define HIP_ARMSPACE_LDMA_SRC_VALUE_SHIFT            0 /* established */
#define HIP_ARMSPACE_LDMA_SRC_VALUE_MASK             0x1u
#define HIP_ARMSPACE_LDMA_SRC_VALUE_INPLACE (HIP_ARMSPACE_LDMA_SRC_VALUE_MASK << HIP_ARMSPACE_LDMA_SRC_VALUE_SHIFT)

/*
 * formerly ha_icu_ctrl
 */
/* armspace_icu_ctrl: rw32, space arm, reset unknown */
#define HIP_ARMSPACE_ICU_CTRL_OFFSET                 0x50u /* established */
#define HIP_ARMSPACE_ICU_CTRL_VALUE_SHIFT            0 /* established */
#define HIP_ARMSPACE_ICU_CTRL_VALUE_MASK             0x3u
#define HIP_ARMSPACE_ICU_CTRL_VALUE_INPLACE (HIP_ARMSPACE_ICU_CTRL_VALUE_MASK << HIP_ARMSPACE_ICU_CTRL_VALUE_SHIFT)

/*
 * formerly ha_icu_divert_pc
 */
/* armspace_icu_divert_pc: rw32, space arm, reset unknown */
#define HIP_ARMSPACE_ICU_DIVERT_PC_OFFSET            0x54u /* established */
#define HIP_ARMSPACE_ICU_DIVERT_PC_VECTOR_SHIFT      2 /* established */
#define HIP_ARMSPACE_ICU_DIVERT_PC_VECTOR_MASK       0x3ffffffu
#define HIP_ARMSPACE_ICU_DIVERT_PC_VECTOR_INPLACE (HIP_ARMSPACE_ICU_DIVERT_PC_VECTOR_MASK << HIP_ARMSPACE_ICU_DIVERT_PC_VECTOR_SHIFT)

/*
 * formerly ha_icu_wc
 */
/* armspace_icu_wc: rw32, space arm, reset unknown */
#define HIP_ARMSPACE_ICU_WC_OFFSET                   0x5cu /* established */
#define HIP_ARMSPACE_ICU_WC_DATAINV_SHIFT            8 /* inferred */
#define HIP_ARMSPACE_ICU_WC_DATAINV_MASK             0x1u
#define HIP_ARMSPACE_ICU_WC_DATAINV_INPLACE (HIP_ARMSPACE_ICU_WC_DATAINV_MASK << HIP_ARMSPACE_ICU_WC_DATAINV_SHIFT)
#define HIP_ARMSPACE_ICU_WC_COUNT_SHIFT              0 /* inferred */
#define HIP_ARMSPACE_ICU_WC_COUNT_MASK               0x3fu
#define HIP_ARMSPACE_ICU_WC_COUNT_INPLACE (HIP_ARMSPACE_ICU_WC_COUNT_MASK << HIP_ARMSPACE_ICU_WC_COUNT_SHIFT)

/*
 * ha_icu_status: token-map status; the host sees PRIV and FORCE from the kick,
 * the begin/end checker flags from TEST_icu
 */
/* armspace_icu_status: r32, space arm, reset unknown */
#define HIP_ARMSPACE_ICU_STATUS_OFFSET               0x60u /* established */
#define HIP_ARMSPACE_ICU_STATUS_FORCE_SHIFT          3 /* inferred */
#define HIP_ARMSPACE_ICU_STATUS_FORCE_MASK           0x1u
#define HIP_ARMSPACE_ICU_STATUS_FORCE_INPLACE (HIP_ARMSPACE_ICU_STATUS_FORCE_MASK << HIP_ARMSPACE_ICU_STATUS_FORCE_SHIFT)
#define HIP_ARMSPACE_ICU_STATUS_PRIV_SHIFT           2 /* established */
#define HIP_ARMSPACE_ICU_STATUS_PRIV_MASK            0x1u
#define HIP_ARMSPACE_ICU_STATUS_PRIV_INPLACE (HIP_ARMSPACE_ICU_STATUS_PRIV_MASK << HIP_ARMSPACE_ICU_STATUS_PRIV_SHIFT)
#define HIP_ARMSPACE_ICU_STATUS_BGNENDE_SHIFT        1 /* inferred */
#define HIP_ARMSPACE_ICU_STATUS_BGNENDE_MASK         0x1u
#define HIP_ARMSPACE_ICU_STATUS_BGNENDE_INPLACE (HIP_ARMSPACE_ICU_STATUS_BGNENDE_MASK << HIP_ARMSPACE_ICU_STATUS_BGNENDE_SHIFT)
#define HIP_ARMSPACE_ICU_STATUS_BGNENDS_SHIFT        0 /* inferred */
#define HIP_ARMSPACE_ICU_STATUS_BGNENDS_MASK         0x1u
#define HIP_ARMSPACE_ICU_STATUS_BGNENDS_INPLACE (HIP_ARMSPACE_ICU_STATUS_BGNENDS_MASK << HIP_ARMSPACE_ICU_STATUS_BGNENDS_SHIFT)

/*
 * formerly ha_icu_state
 */
/* armspace_icu_state: rw32, space arm, reset unknown */
#define HIP_ARMSPACE_ICU_STATE_OFFSET                0x68u /* established */
#define HIP_ARMSPACE_ICU_STATE_VALUE_SHIFT           0 /* established */
#define HIP_ARMSPACE_ICU_STATE_VALUE_MASK            0x3u
#define HIP_ARMSPACE_ICU_STATE_VALUE_INPLACE (HIP_ARMSPACE_ICU_STATE_VALUE_MASK << HIP_ARMSPACE_ICU_STATE_VALUE_SHIFT)

/*
 * formerly ha_icu_error_pc
 */
/* armspace_icu_error_pc: rw32, space arm, reset unknown */
#define HIP_ARMSPACE_ICU_ERROR_PC_OFFSET             0x6cu /* established */
#define HIP_ARMSPACE_ICU_ERROR_PC_VECTOR_SHIFT       2 /* established */
#define HIP_ARMSPACE_ICU_ERROR_PC_VECTOR_MASK        0x3ffffffu
#define HIP_ARMSPACE_ICU_ERROR_PC_VECTOR_INPLACE (HIP_ARMSPACE_ICU_ERROR_PC_VECTOR_MASK << HIP_ARMSPACE_ICU_ERROR_PC_VECTOR_SHIFT)

/*
 * formerly ha_icu_loop_addr
 */
/* armspace_icu_loop_addr: rw32, space arm, reset unknown */
#define HIP_ARMSPACE_ICU_LOOP_ADDR_OFFSET            0x70u /* established */
#define HIP_ARMSPACE_ICU_LOOP_ADDR_VALUE_SHIFT       0 /* established */
#define HIP_ARMSPACE_ICU_LOOP_ADDR_VALUE_MASK        0x1ffu
#define HIP_ARMSPACE_ICU_LOOP_ADDR_VALUE_INPLACE (HIP_ARMSPACE_ICU_LOOP_ADDR_VALUE_MASK << HIP_ARMSPACE_ICU_LOOP_ADDR_VALUE_SHIFT)

/*
 * formerly ha_icu_arrcnt
 */
/* armspace_icu_arrcnt: rw32, space arm, reset unknown */
#define HIP_ARMSPACE_ICU_ARRCNT_OFFSET               0x74u /* established */
#define HIP_ARMSPACE_ICU_ARRCNT_COUNT_SHIFT          0 /* established */
#define HIP_ARMSPACE_ICU_ARRCNT_COUNT_MASK           0xffffu
#define HIP_ARMSPACE_ICU_ARRCNT_COUNT_INPLACE (HIP_ARMSPACE_ICU_ARRCNT_COUNT_MASK << HIP_ARMSPACE_ICU_ARRCNT_COUNT_SHIFT)

/*
 * formerly ha_host_mbox
 */
/* armspace_host_mbox: rw32, space arm, reset unknown */
#define HIP_ARMSPACE_HOST_MBOX_OFFSET                0x90u /* established */

/*
 * ha_host_intr: the doorbell behind HH_INTR_STATUS bit 4; reads nonzero while a
 * mailbox word is pending
 */
/* armspace_host_intr: rw32, space arm, reset unknown */
#define HIP_ARMSPACE_HOST_INTR_OFFSET                0x94u /* established */
#define HIP_ARMSPACE_HOST_INTR_PEND_SHIFT            0 /* inferred */
#define HIP_ARMSPACE_HOST_INTR_PEND_MASK             0x1u
#define HIP_ARMSPACE_HOST_INTR_PEND_INPLACE (HIP_ARMSPACE_HOST_INTR_PEND_MASK << HIP_ARMSPACE_HOST_INTR_PEND_SHIFT)

/*
 * formerly hh_gintr_info; the kernel reaches it only through the
 * flow-controlled alias of the window (the kick)
 */
/* host_gintr_info: rw32, space hip_regs, reset unknown */
#define HIP_HOST_GINTR_INFO_OFFSET                   0x108u /* established */
#define HIP_HOST_GINTR_INFO_FORCE_SHIFT              17 /* established */
#define HIP_HOST_GINTR_INFO_FORCE_MASK               0x1u
#define HIP_HOST_GINTR_INFO_FORCE_INPLACE (HIP_HOST_GINTR_INFO_FORCE_MASK << HIP_HOST_GINTR_INFO_FORCE_SHIFT)
#define HIP_HOST_GINTR_INFO_PRIV_SHIFT               16 /* established */
#define HIP_HOST_GINTR_INFO_PRIV_MASK                0x1u
#define HIP_HOST_GINTR_INFO_PRIV_INPLACE (HIP_HOST_GINTR_INFO_PRIV_MASK << HIP_HOST_GINTR_INFO_PRIV_SHIFT)
#define HIP_HOST_GINTR_INFO_ZERO_SHIFT               0 /* inferred */
#define HIP_HOST_GINTR_INFO_ZERO_MASK                0xffffu
#define HIP_HOST_GINTR_INFO_ZERO_INPLACE (HIP_HOST_GINTR_INFO_ZERO_MASK << HIP_HOST_GINTR_INFO_ZERO_SHIFT)

/*
 * formerly hh_rtc
 */
/* host_rtc: r32, space hip_regs, reset unknown */
#define HIP_HOST_RTC_OFFSET                          0x200u /* established */
#define HIP_HOST_RTC_COUNT_SHIFT                     0 /* inferred */
#define HIP_HOST_RTC_COUNT_MASK                      0xffffffffu
#define HIP_HOST_RTC_COUNT_INPLACE (HIP_HOST_RTC_COUNT_MASK << HIP_HOST_RTC_COUNT_SHIFT)

/*
 * formerly hh_gfifo_level
 */
/* host_gfifo_level: r32, space hip_regs, reset unknown */
#define HIP_HOST_GFIFO_LEVEL_OFFSET                  0x208u /* established */
#define HIP_HOST_GFIFO_LEVEL_LEVEL_SHIFT             1 /* established */
#define HIP_HOST_GFIFO_LEVEL_LEVEL_MASK              0x3ffu
#define HIP_HOST_GFIFO_LEVEL_LEVEL_INPLACE (HIP_HOST_GFIFO_LEVEL_LEVEL_MASK << HIP_HOST_GFIFO_LEVEL_LEVEL_SHIFT)

/*
 * formerly hh_gfifo_hi
 */
/* host_gfifo_hi: rw32, space hip_regs, reset unknown */
#define HIP_HOST_GFIFO_HI_OFFSET                     0x210u /* established */
#define HIP_HOST_GFIFO_HI_THRESHOLD_SHIFT            1 /* established */
#define HIP_HOST_GFIFO_HI_THRESHOLD_MASK             0x3ffu
#define HIP_HOST_GFIFO_HI_THRESHOLD_INPLACE (HIP_HOST_GFIFO_HI_THRESHOLD_MASK << HIP_HOST_GFIFO_HI_THRESHOLD_SHIFT)

/*
 * formerly hh_gfifo_lo
 */
/* host_gfifo_lo: rw32, space hip_regs, reset unknown */
#define HIP_HOST_GFIFO_LO_OFFSET                     0x218u /* established */
#define HIP_HOST_GFIFO_LO_THRESHOLD_SHIFT            1 /* established */
#define HIP_HOST_GFIFO_LO_THRESHOLD_MASK             0x3ffu
#define HIP_HOST_GFIFO_LO_THRESHOLD_INPLACE (HIP_HOST_GFIFO_LO_THRESHOLD_MASK << HIP_HOST_GFIFO_LO_THRESHOLD_SHIFT)

/*
 * formerly hh_intr_info
 */
/* host_intr_info: rw32, space hip_regs, reset unknown */
#define HIP_HOST_INTR_INFO_OFFSET                    0x220u /* established */
#define HIP_HOST_INTR_INFO_GLOBAL_ENABLE_SHIFT       15 /* established */
#define HIP_HOST_INTR_INFO_GLOBAL_ENABLE_MASK        0x1u
#define HIP_HOST_INTR_INFO_GLOBAL_ENABLE_INPLACE (HIP_HOST_INTR_INFO_GLOBAL_ENABLE_MASK << HIP_HOST_INTR_INFO_GLOBAL_ENABLE_SHIFT)
#define HIP_HOST_INTR_INFO_ZERO_SHIFT                0 /* inferred */
#define HIP_HOST_INTR_INFO_ZERO_MASK                 0x7fffu
#define HIP_HOST_INTR_INFO_ZERO_INPLACE (HIP_HOST_INTR_INFO_ZERO_MASK << HIP_HOST_INTR_INFO_ZERO_SHIFT)

/*
 * formerly hh_intr_ack
 */
/* host_intr_ack: w32, space hip_regs, reset unknown */
#define HIP_HOST_INTR_ACK_OFFSET                     0x228u /* established */

/*
 * formerly hh_intr_enable
 */
/* host_intr_enable: rw32, space hip_regs, reset unknown */
#define HIP_HOST_INTR_ENABLE_OFFSET                  0x230u /* established */
#define HIP_HOST_INTR_ENABLE_MASK_SHIFT              0 /* established */
#define HIP_HOST_INTR_ENABLE_MASK_MASK               0xfffu
#define HIP_HOST_INTR_ENABLE_MASK_INPLACE (HIP_HOST_INTR_ENABLE_MASK_MASK << HIP_HOST_INTR_ENABLE_MASK_SHIFT)

/*
 * formerly hh_intr_status
 */
/* host_intr_status: rw32, space hip_regs, reset unknown */
#define HIP_HOST_INTR_STATUS_OFFSET                  0x238u /* established */
#define HIP_HOST_INTR_STATUS_IDMA_OV_SHIFT           11 /* established */
#define HIP_HOST_INTR_STATUS_IDMA_OV_MASK            0x1u
#define HIP_HOST_INTR_STATUS_IDMA_OV_INPLACE (HIP_HOST_INTR_STATUS_IDMA_OV_MASK << HIP_HOST_INTR_STATUS_IDMA_OV_SHIFT)
#define HIP_HOST_INTR_STATUS_PIO_OV_SHIFT            10 /* established */
#define HIP_HOST_INTR_STATUS_PIO_OV_MASK             0x1u
#define HIP_HOST_INTR_STATUS_PIO_OV_INPLACE (HIP_HOST_INTR_STATUS_PIO_OV_MASK << HIP_HOST_INTR_STATUS_PIO_OV_SHIFT)
#define HIP_HOST_INTR_STATUS_VOC_SHIFT               9 /* established */
#define HIP_HOST_INTR_STATUS_VOC_MASK                0x1u
#define HIP_HOST_INTR_STATUS_VOC_INPLACE (HIP_HOST_INTR_STATUS_VOC_MASK << HIP_HOST_INTR_STATUS_VOC_SHIFT)
#define HIP_HOST_INTR_STATUS_PARITY_SHIFT            8 /* established */
#define HIP_HOST_INTR_STATUS_PARITY_MASK             0x1u
#define HIP_HOST_INTR_STATUS_PARITY_INPLACE (HIP_HOST_INTR_STATUS_PARITY_MASK << HIP_HOST_INTR_STATUS_PARITY_SHIFT)
#define HIP_HOST_INTR_STATUS_UNUSED_SHIFT            7 /* established */
#define HIP_HOST_INTR_STATUS_UNUSED_MASK             0x1u
#define HIP_HOST_INTR_STATUS_UNUSED_INPLACE (HIP_HOST_INTR_STATUS_UNUSED_MASK << HIP_HOST_INTR_STATUS_UNUSED_SHIFT)
#define HIP_HOST_INTR_STATUS_ODMA_SHIFT              6 /* established */
#define HIP_HOST_INTR_STATUS_ODMA_MASK               0x1u
#define HIP_HOST_INTR_STATUS_ODMA_INPLACE (HIP_HOST_INTR_STATUS_ODMA_MASK << HIP_HOST_INTR_STATUS_ODMA_SHIFT)
#define HIP_HOST_INTR_STATUS_GE_SHIFT                5 /* established */
#define HIP_HOST_INTR_STATUS_GE_MASK                 0x1u
#define HIP_HOST_INTR_STATUS_GE_INPLACE (HIP_HOST_INTR_STATUS_GE_MASK << HIP_HOST_INTR_STATUS_GE_SHIFT)
#define HIP_HOST_INTR_STATUS_ARM_SHIFT               4 /* established */
#define HIP_HOST_INTR_STATUS_ARM_MASK                0x1u
#define HIP_HOST_INTR_STATUS_ARM_INPLACE (HIP_HOST_INTR_STATUS_ARM_MASK << HIP_HOST_INTR_STATUS_ARM_SHIFT)
#define HIP_HOST_INTR_STATUS_VIDEO_SHIFT             3 /* established */
#define HIP_HOST_INTR_STATUS_VIDEO_MASK              0x1u
#define HIP_HOST_INTR_STATUS_VIDEO_INPLACE (HIP_HOST_INTR_STATUS_VIDEO_MASK << HIP_HOST_INTR_STATUS_VIDEO_SHIFT)
#define HIP_HOST_INTR_STATUS_FIFO_OV_SHIFT           2 /* established */
#define HIP_HOST_INTR_STATUS_FIFO_OV_MASK            0x1u
#define HIP_HOST_INTR_STATUS_FIFO_OV_INPLACE (HIP_HOST_INTR_STATUS_FIFO_OV_MASK << HIP_HOST_INTR_STATUS_FIFO_OV_SHIFT)
#define HIP_HOST_INTR_STATUS_FIFO_LO_SHIFT           1 /* established */
#define HIP_HOST_INTR_STATUS_FIFO_LO_MASK            0x1u
#define HIP_HOST_INTR_STATUS_FIFO_LO_INPLACE (HIP_HOST_INTR_STATUS_FIFO_LO_MASK << HIP_HOST_INTR_STATUS_FIFO_LO_SHIFT)
#define HIP_HOST_INTR_STATUS_FIFO_HI_SHIFT           0 /* established */
#define HIP_HOST_INTR_STATUS_FIFO_HI_MASK            0x1u
#define HIP_HOST_INTR_STATUS_FIFO_HI_INPLACE (HIP_HOST_INTR_STATUS_FIFO_HI_MASK << HIP_HOST_INTR_STATUS_FIFO_HI_SHIFT)

/*
 * formerly hh_arm_mbox
 */
/* host_arm_mbox: rw32, space hip_regs, reset unknown */
#define HIP_HOST_ARM_MBOX_OFFSET                     0x240u /* established */

/*
 * formerly hh_seqid
 */
/* host_seqid: r32, space hip_regs, reset unknown */
#define HIP_HOST_SEQID_OFFSET                        0x248u /* established */

/*
 * formerly hh_odma_channel; only read by kpm, the firmware selects the channel
 * through raster-bus index 0x440
 */
/* host_odma_channel: r32, space hip_regs, reset unknown */
#define HIP_HOST_ODMA_CHANNEL_OFFSET                 0x250u /* inferred */
#define HIP_HOST_ODMA_CHANNEL_VALUE_SHIFT            0 /* inferred */
#define HIP_HOST_ODMA_CHANNEL_VALUE_MASK             0x1u
#define HIP_HOST_ODMA_CHANNEL_VALUE_INPLACE (HIP_HOST_ODMA_CHANNEL_VALUE_MASK << HIP_HOST_ODMA_CHANNEL_VALUE_SHIFT)

/*
 * formerly hh_pack_mode; only read by kpm, written through raster-bus index
 * 0x441
 */
/* host_pack_mode: r32, space hip_regs, reset unknown */
#define HIP_HOST_PACK_MODE_OFFSET                    0x258u /* inferred */
#define HIP_HOST_PACK_MODE_VALUE_SHIFT               0 /* inferred */
#define HIP_HOST_PACK_MODE_VALUE_MASK                0x7fu
#define HIP_HOST_PACK_MODE_VALUE_INPLACE (HIP_HOST_PACK_MODE_VALUE_MASK << HIP_HOST_PACK_MODE_VALUE_SHIFT)

/*
 * formerly hh_odma_pnum; primary output-DMA destination page, loaded through
 * raster-bus index 0x450
 */
/* host_odma_pnum: r32, space hip_regs, reset unknown */
#define HIP_HOST_ODMA_PNUM_OFFSET                    0x260u /* inferred */
#define HIP_HOST_ODMA_PNUM_PAGE_SHIFT                0 /* inferred */
#define HIP_HOST_ODMA_PNUM_PAGE_MASK                 0x1fffffffu
#define HIP_HOST_ODMA_PNUM_PAGE_INPLACE (HIP_HOST_ODMA_PNUM_PAGE_MASK << HIP_HOST_ODMA_PNUM_PAGE_SHIFT)

/*
 * formerly hh_odma_poff; primary output-DMA offset in the page with the
 * attribute bits above it (HIP2), loaded through raster-bus index 0x451
 */
/* host_odma_poff: r32, space hip_regs, reset unknown */
#define HIP_HOST_ODMA_POFF_OFFSET                    0x268u /* inferred */
#define HIP_HOST_ODMA_POFF_VALUE_SHIFT               0 /* inferred */
#define HIP_HOST_ODMA_POFF_VALUE_MASK                0x1ffffu
#define HIP_HOST_ODMA_POFF_VALUE_INPLACE (HIP_HOST_ODMA_POFF_VALUE_MASK << HIP_HOST_ODMA_POFF_VALUE_SHIFT)

/*
 * formerly hh_odma_len; primary output-DMA length counter, loaded through
 * raster-bus index 0x452 (irsaudit TEST_ge_hip reads a pattern back)
 */
/* host_odma_len: r32, space hip_regs, reset unknown */
#define HIP_HOST_ODMA_LEN_OFFSET                     0x270u /* established */
#define HIP_HOST_ODMA_LEN_VALUE_SHIFT                0 /* established */
#define HIP_HOST_ODMA_LEN_VALUE_MASK                 0xffffffffu
#define HIP_HOST_ODMA_LEN_VALUE_INPLACE (HIP_HOST_ODMA_LEN_VALUE_MASK << HIP_HOST_ODMA_LEN_VALUE_SHIFT)

/*
 * formerly hh_odma_total; bytes still to move on the primary channel, polled to
 * 0 by irsaudit TEST_odma
 */
/* host_odma_total: r32, space hip_regs, reset unknown */
#define HIP_HOST_ODMA_TOTAL_OFFSET                   0x278u /* established */
#define HIP_HOST_ODMA_TOTAL_VALUE_SHIFT              0 /* established */
#define HIP_HOST_ODMA_TOTAL_VALUE_MASK               0xffffffffu
#define HIP_HOST_ODMA_TOTAL_VALUE_INPLACE (HIP_HOST_ODMA_TOTAL_VALUE_MASK << HIP_HOST_ODMA_TOTAL_VALUE_SHIFT)

/*
 * formerly hh_odma_over; primary output-DMA overflow field, cleared through
 * raster-bus index 0x454
 */
/* host_odma_over: r32, space hip_regs, reset unknown */
#define HIP_HOST_ODMA_OVER_OFFSET                    0x280u /* inferred */
#define HIP_HOST_ODMA_OVER_VALUE_SHIFT               0 /* inferred */
#define HIP_HOST_ODMA_OVER_VALUE_MASK                0xfffu
#define HIP_HOST_ODMA_OVER_VALUE_INPLACE (HIP_HOST_ODMA_OVER_VALUE_MASK << HIP_HOST_ODMA_OVER_VALUE_SHIFT)

/*
 * formerly hh_odma_llen; primary output-DMA line length, loaded through
 * raster-bus index 0x455
 */
/* host_odma_llen: r32, space hip_regs, reset unknown */
#define HIP_HOST_ODMA_LLEN_OFFSET                    0x288u /* inferred */
#define HIP_HOST_ODMA_LLEN_VALUE_SHIFT               0 /* inferred */
#define HIP_HOST_ODMA_LLEN_VALUE_MASK                0xffffffffu
#define HIP_HOST_ODMA_LLEN_VALUE_INPLACE (HIP_HOST_ODMA_LLEN_VALUE_MASK << HIP_HOST_ODMA_LLEN_VALUE_SHIFT)

/*
 * formerly hh_odma_stride; primary output-DMA distance between line starts,
 * loaded through raster-bus index 0x456 (irsaudit TEST_ge_hip reads a pattern
 * back)
 */
/* host_odma_stride: r32, space hip_regs, reset unknown */
#define HIP_HOST_ODMA_STRIDE_OFFSET                  0x290u /* established */
#define HIP_HOST_ODMA_STRIDE_VALUE_SHIFT             0 /* established */
#define HIP_HOST_ODMA_STRIDE_VALUE_MASK              0xffffffffu
#define HIP_HOST_ODMA_STRIDE_VALUE_INPLACE (HIP_HOST_ODMA_STRIDE_VALUE_MASK << HIP_HOST_ODMA_STRIDE_VALUE_SHIFT)

/*
 * formerly hh_odma_flush
 */
/* host_odma_flush: w32, space hip_regs, reset unknown */
#define HIP_HOST_ODMA_FLUSH_OFFSET                   0x298u /* established */

/*
 * formerly hh_odma2_pnum; secondary output-DMA destination page, written by kpm
 * setup_dma
 */
/* host_odma2_pnum: rw32, space hip_regs, reset unknown */
#define HIP_HOST_ODMA2_PNUM_OFFSET                   0x2a0u /* established */
#define HIP_HOST_ODMA2_PNUM_PAGE_SHIFT               0 /* established */
#define HIP_HOST_ODMA2_PNUM_PAGE_MASK                0x1fffffffu
#define HIP_HOST_ODMA2_PNUM_PAGE_INPLACE (HIP_HOST_ODMA2_PNUM_PAGE_MASK << HIP_HOST_ODMA2_PNUM_PAGE_SHIFT)

/*
 * formerly hh_odma2_poff; secondary output-DMA offset in the page with the
 * attribute bits above it (HIP2), written by kpm setup_dma
 */
/* host_odma2_poff: rw32, space hip_regs, reset unknown */
#define HIP_HOST_ODMA2_POFF_OFFSET                   0x2a8u /* established */
#define HIP_HOST_ODMA2_POFF_VALUE_SHIFT              0 /* inferred */
#define HIP_HOST_ODMA2_POFF_VALUE_MASK               0x1ffffu
#define HIP_HOST_ODMA2_POFF_VALUE_INPLACE (HIP_HOST_ODMA2_POFF_VALUE_MASK << HIP_HOST_ODMA2_POFF_VALUE_SHIFT)

/*
 * formerly hh_odma2_len; secondary output-DMA length in bytes, written by kpm
 * setup_dma
 */
/* host_odma2_len: rw32, space hip_regs, reset unknown */
#define HIP_HOST_ODMA2_LEN_OFFSET                    0x2b0u /* established */
#define HIP_HOST_ODMA2_LEN_VALUE_SHIFT               0 /* established */
#define HIP_HOST_ODMA2_LEN_VALUE_MASK                0xffffffffu
#define HIP_HOST_ODMA2_LEN_VALUE_INPLACE (HIP_HOST_ODMA2_LEN_VALUE_MASK << HIP_HOST_ODMA2_LEN_VALUE_SHIFT)

/*
 * formerly hh_odma2_total; bytes still to move on the secondary channel,
 * written by kpm setup_dma and polled to 0
 */
/* host_odma2_total: rw32, space hip_regs, reset unknown */
#define HIP_HOST_ODMA2_TOTAL_OFFSET                  0x2b8u /* established */
#define HIP_HOST_ODMA2_TOTAL_VALUE_SHIFT             0 /* established */
#define HIP_HOST_ODMA2_TOTAL_VALUE_MASK              0xffffffffu
#define HIP_HOST_ODMA2_TOTAL_VALUE_INPLACE (HIP_HOST_ODMA2_TOTAL_VALUE_MASK << HIP_HOST_ODMA2_TOTAL_VALUE_SHIFT)

/*
 * formerly hh_odma2_over; secondary output-DMA overflow field, cleared by kpm
 * setup_dma
 */
/* host_odma2_over: rw32, space hip_regs, reset unknown */
#define HIP_HOST_ODMA2_OVER_OFFSET                   0x2c0u /* established */
#define HIP_HOST_ODMA2_OVER_VALUE_SHIFT              0 /* inferred */
#define HIP_HOST_ODMA2_OVER_VALUE_MASK               0xfffu
#define HIP_HOST_ODMA2_OVER_VALUE_INPLACE (HIP_HOST_ODMA2_OVER_VALUE_MASK << HIP_HOST_ODMA2_OVER_VALUE_SHIFT)

/*
 * formerly hh_reset
 */
/* host_reset: rw32, space hip_regs, reset unknown */
#define HIP_HOST_RESET_OFFSET                        0x300u /* established */
#define HIP_HOST_RESET_ARM_START_SHIFT               1 /* inferred */
#define HIP_HOST_RESET_ARM_START_MASK                0x1u
#define HIP_HOST_RESET_ARM_START_INPLACE (HIP_HOST_RESET_ARM_START_MASK << HIP_HOST_RESET_ARM_START_SHIFT)
#define HIP_HOST_RESET_HIP_RESET_SHIFT               0 /* established */
#define HIP_HOST_RESET_HIP_RESET_MASK                0x1u
#define HIP_HOST_RESET_HIP_RESET_INPLACE (HIP_HOST_RESET_HIP_RESET_MASK << HIP_HOST_RESET_HIP_RESET_SHIFT)

/*
 * formerly hh_arm_ctrl
 */
/* host_arm_ctrl: rw32, space hip_regs, reset unknown */
#define HIP_HOST_ARM_CTRL_OFFSET                     0x308u /* established */
#define HIP_HOST_ARM_CTRL_CACHE_DISABLE_SHIFT        1 /* inferred */
#define HIP_HOST_ARM_CTRL_CACHE_DISABLE_MASK         0x1u
#define HIP_HOST_ARM_CTRL_CACHE_DISABLE_INPLACE (HIP_HOST_ARM_CTRL_CACHE_DISABLE_MASK << HIP_HOST_ARM_CTRL_CACHE_DISABLE_SHIFT)
#define HIP_HOST_ARM_CTRL_HOST_ACCESS_SHIFT          0 /* established */
#define HIP_HOST_ARM_CTRL_HOST_ACCESS_MASK           0x1u
#define HIP_HOST_ARM_CTRL_HOST_ACCESS_INPLACE (HIP_HOST_ARM_CTRL_HOST_ACCESS_MASK << HIP_HOST_ARM_CTRL_HOST_ACCESS_SHIFT)

/*
 * formerly hh_arm_status
 */
/* host_arm_status: r32, space hip_regs, reset unknown */
#define HIP_HOST_ARM_STATUS_OFFSET                   0x310u /* established */
#define HIP_HOST_ARM_STATUS_MODE_SHIFT               11 /* inferred */
#define HIP_HOST_ARM_STATUS_MODE_MASK                0x1fu
#define HIP_HOST_ARM_STATUS_MODE_INPLACE (HIP_HOST_ARM_STATUS_MODE_MASK << HIP_HOST_ARM_STATUS_MODE_SHIFT)
#define HIP_HOST_ARM_STATUS_NOPC_SHIFT               10 /* inferred */
#define HIP_HOST_ARM_STATUS_NOPC_MASK                0x1u
#define HIP_HOST_ARM_STATUS_NOPC_INPLACE (HIP_HOST_ARM_STATUS_NOPC_MASK << HIP_HOST_ARM_STATUS_NOPC_SHIFT)
#define HIP_HOST_ARM_STATUS_ABORT_SHIFT              9 /* inferred */
#define HIP_HOST_ARM_STATUS_ABORT_MASK               0x1u
#define HIP_HOST_ARM_STATUS_ABORT_INPLACE (HIP_HOST_ARM_STATUS_ABORT_MASK << HIP_HOST_ARM_STATUS_ABORT_SHIFT)
#define HIP_HOST_ARM_STATUS_NBW_SHIFT                8 /* inferred */
#define HIP_HOST_ARM_STATUS_NBW_MASK                 0x1u
#define HIP_HOST_ARM_STATUS_NBW_INPLACE (HIP_HOST_ARM_STATUS_NBW_MASK << HIP_HOST_ARM_STATUS_NBW_SHIFT)
#define HIP_HOST_ARM_STATUS_NRW_SHIFT                7 /* inferred */
#define HIP_HOST_ARM_STATUS_NRW_MASK                 0x1u
#define HIP_HOST_ARM_STATUS_NRW_INPLACE (HIP_HOST_ARM_STATUS_NRW_MASK << HIP_HOST_ARM_STATUS_NRW_SHIFT)
#define HIP_HOST_ARM_STATUS_SEQ_SHIFT                6 /* inferred */
#define HIP_HOST_ARM_STATUS_SEQ_MASK                 0x1u
#define HIP_HOST_ARM_STATUS_SEQ_INPLACE (HIP_HOST_ARM_STATUS_SEQ_MASK << HIP_HOST_ARM_STATUS_SEQ_SHIFT)
#define HIP_HOST_ARM_STATUS_MREQ_SHIFT               5 /* inferred */
#define HIP_HOST_ARM_STATUS_MREQ_MASK                0x1u
#define HIP_HOST_ARM_STATUS_MREQ_INPLACE (HIP_HOST_ARM_STATUS_MREQ_MASK << HIP_HOST_ARM_STATUS_MREQ_SHIFT)
#define HIP_HOST_ARM_STATUS_GE_CNT_SHIFT             2 /* inferred */
#define HIP_HOST_ARM_STATUS_GE_CNT_MASK              0x7u
#define HIP_HOST_ARM_STATUS_GE_CNT_INPLACE (HIP_HOST_ARM_STATUS_GE_CNT_MASK << HIP_HOST_ARM_STATUS_GE_CNT_SHIFT)
#define HIP_HOST_ARM_STATUS_REMAP_SHIFT              1 /* inferred */
#define HIP_HOST_ARM_STATUS_REMAP_MASK               0x1u
#define HIP_HOST_ARM_STATUS_REMAP_INPLACE (HIP_HOST_ARM_STATUS_REMAP_MASK << HIP_HOST_ARM_STATUS_REMAP_SHIFT)
#define HIP_HOST_ARM_STATUS_STALL_SHIFT              0 /* inferred */
#define HIP_HOST_ARM_STATUS_STALL_MASK               0x1u
#define HIP_HOST_ARM_STATUS_STALL_INPLACE (HIP_HOST_ARM_STATUS_STALL_MASK << HIP_HOST_ARM_STATUS_STALL_SHIFT)

/*
 * formerly hh_arm_stall
 */
/* host_arm_stall: w32, space hip_regs, reset unknown */
#define HIP_HOST_ARM_STALL_OFFSET                    0x320u /* established */

/*
 * formerly hh_arm_unstall
 */
/* host_arm_unstall: w32, space hip_regs, reset unknown */
#define HIP_HOST_ARM_UNSTALL_OFFSET                  0x328u /* established */

/*
 * formerly hh_arm_curr_addr; the ARM address of the bus cycle a stalled
 * processor is on, read by kpm analyze_hip
 */
/* host_arm_curr_addr: r32, space hip_regs, reset unknown */
#define HIP_HOST_ARM_CURR_ADDR_OFFSET                0x338u /* established */
#define HIP_HOST_ARM_CURR_ADDR_VALUE_SHIFT           0 /* established */
#define HIP_HOST_ARM_CURR_ADDR_VALUE_MASK            0xffffffffu
#define HIP_HOST_ARM_CURR_ADDR_VALUE_INPLACE (HIP_HOST_ARM_CURR_ADDR_VALUE_MASK << HIP_HOST_ARM_CURR_ADDR_VALUE_SHIFT)

/*
 * formerly hh_curr_data_fm_arm; only printed raw by kpm; the word the ARM
 * drives in the current cycle (inferred from the name)
 */
/* host_curr_data_fm_arm: r32, space hip_regs, reset unknown */
#define HIP_HOST_CURR_DATA_FM_ARM_OFFSET             0x340u /* inferred */
#define HIP_HOST_CURR_DATA_FM_ARM_VALUE_SHIFT        0 /* inferred */
#define HIP_HOST_CURR_DATA_FM_ARM_VALUE_MASK         0xffffffffu
#define HIP_HOST_CURR_DATA_FM_ARM_VALUE_INPLACE (HIP_HOST_CURR_DATA_FM_ARM_VALUE_MASK << HIP_HOST_CURR_DATA_FM_ARM_VALUE_SHIFT)

/*
 * formerly hh_curr_data_to_arm; only printed raw by kpm; the word presented to
 * the ARM in the current cycle (inferred from the name)
 */
/* host_curr_data_to_arm: r32, space hip_regs, reset unknown */
#define HIP_HOST_CURR_DATA_TO_ARM_OFFSET             0x348u /* inferred */
#define HIP_HOST_CURR_DATA_TO_ARM_VALUE_SHIFT        0 /* inferred */
#define HIP_HOST_CURR_DATA_TO_ARM_VALUE_MASK         0xffffffffu
#define HIP_HOST_CURR_DATA_TO_ARM_VALUE_INPLACE (HIP_HOST_CURR_DATA_TO_ARM_VALUE_MASK << HIP_HOST_CURR_DATA_TO_ARM_VALUE_SHIFT)

/*
 * formerly hh_jtag_data; a write starts a boundary-scan shift, a read after the
 * busy flag clears returns the bits shifted out
 */
/* host_jtag_data: rw32, space hip_regs, reset unknown */
#define HIP_HOST_JTAG_DATA_OFFSET                    0x350u /* established */
#define HIP_HOST_JTAG_DATA_VALUE_SHIFT               0 /* established */
#define HIP_HOST_JTAG_DATA_VALUE_MASK                0xffffffffu
#define HIP_HOST_JTAG_DATA_VALUE_INPLACE (HIP_HOST_JTAG_DATA_VALUE_MASK << HIP_HOST_JTAG_DATA_VALUE_SHIFT)

/*
 * formerly hh_jtag_tms; kpm writes 31, 18 or 3 before the data word
 */
/* host_jtag_tms: rw32, space hip_regs, reset unknown */
#define HIP_HOST_JTAG_TMS_OFFSET                     0x358u /* established */
#define HIP_HOST_JTAG_TMS_VALUE_SHIFT                0 /* established */
#define HIP_HOST_JTAG_TMS_VALUE_MASK                 0x3fu
#define HIP_HOST_JTAG_TMS_VALUE_INPLACE (HIP_HOST_JTAG_TMS_VALUE_MASK << HIP_HOST_JTAG_TMS_VALUE_SHIFT)

/*
 * formerly hh_jtag_ctrl; the scan chain select and, inferred, the shift length
 * (the self-test writes 0x501, 0x505 and 0x500)
 */
/* host_jtag_ctrl: rw32, space hip_regs, reset unknown */
#define HIP_HOST_JTAG_CTRL_OFFSET                    0x360u /* established */
#define HIP_HOST_JTAG_CTRL_CHAIN_SHIFT               5 /* established */
#define HIP_HOST_JTAG_CTRL_CHAIN_MASK                0x3fu
#define HIP_HOST_JTAG_CTRL_CHAIN_INPLACE (HIP_HOST_JTAG_CTRL_CHAIN_MASK << HIP_HOST_JTAG_CTRL_CHAIN_SHIFT)
#define HIP_HOST_JTAG_CTRL_LENGTH_SHIFT              0 /* inferred */
#define HIP_HOST_JTAG_CTRL_LENGTH_MASK               0x1fu
#define HIP_HOST_JTAG_CTRL_LENGTH_INPLACE (HIP_HOST_JTAG_CTRL_LENGTH_MASK << HIP_HOST_JTAG_CTRL_LENGTH_SHIFT)

/*
 * formerly hh_jtag_status; kpm polls it up to 1000 times before it reports a
 * stall
 */
/* host_jtag_status: r32, space hip_regs, reset unknown */
#define HIP_HOST_JTAG_STATUS_OFFSET                  0x368u /* established */
#define HIP_HOST_JTAG_STATUS_BUSY_SHIFT              0 /* inferred */
#define HIP_HOST_JTAG_STATUS_BUSY_MASK               0x1u
#define HIP_HOST_JTAG_STATUS_BUSY_INPLACE (HIP_HOST_JTAG_STATUS_BUSY_MASK << HIP_HOST_JTAG_STATUS_BUSY_SHIFT)

/*
 * formerly hh_jtag_access; hands the scan controller to the host
 */
/* host_jtag_access: rw32, space hip_regs, reset unknown */
#define HIP_HOST_JTAG_ACCESS_OFFSET                  0x370u /* established */
#define HIP_HOST_JTAG_ACCESS_HOST_SHIFT              0 /* established */
#define HIP_HOST_JTAG_ACCESS_HOST_MASK               0x1u
#define HIP_HOST_JTAG_ACCESS_HOST_INPLACE (HIP_HOST_JTAG_ACCESS_HOST_MASK << HIP_HOST_JTAG_ACCESS_HOST_SHIFT)

/*
 * formerly hh_gv_err_stat1; the kernel writes 0 after every pipe reset,
 * irsaudit TEST_hippio writes 0xffffffff, kpm reads it. Inferred: it latches
 * the data word of the first failed command and a write re-arms the capture.
 */
/* host_gv_err_stat1: rw32, space hip_regs, reset unknown */
#define HIP_HOST_GV_ERR_STAT1_OFFSET                 0x390u /* established */
#define HIP_HOST_GV_ERR_STAT1_DATA_SHIFT             0 /* inferred */
#define HIP_HOST_GV_ERR_STAT1_DATA_MASK              0xffffffffu
#define HIP_HOST_GV_ERR_STAT1_DATA_INPLACE (HIP_HOST_GV_ERR_STAT1_DATA_MASK << HIP_HOST_GV_ERR_STAT1_DATA_SHIFT)

/*
 * formerly hh_gv_err_stat2; the kernel writes 0 after every pipe reset, kpm
 * reads it. Fields are kpm's HIP2 names; the first generation packs a different
 * 32-bit layout here.
 */
/* host_gv_err_stat2: rw32, space hip_regs, reset unknown */
#define HIP_HOST_GV_ERR_STAT2_OFFSET                 0x398u /* established */
#define HIP_HOST_GV_ERR_STAT2_IDMA_OV_SHIFT          8 /* inferred */
#define HIP_HOST_GV_ERR_STAT2_IDMA_OV_MASK           0x1u
#define HIP_HOST_GV_ERR_STAT2_IDMA_OV_INPLACE (HIP_HOST_GV_ERR_STAT2_IDMA_OV_MASK << HIP_HOST_GV_ERR_STAT2_IDMA_OV_SHIFT)
#define HIP_HOST_GV_ERR_STAT2_PIO_OV_SHIFT           7 /* inferred */
#define HIP_HOST_GV_ERR_STAT2_PIO_OV_MASK            0x1u
#define HIP_HOST_GV_ERR_STAT2_PIO_OV_INPLACE (HIP_HOST_GV_ERR_STAT2_PIO_OV_MASK << HIP_HOST_GV_ERR_STAT2_PIO_OV_SHIFT)
#define HIP_HOST_GV_ERR_STAT2_FIFO_OV_SHIFT          6 /* inferred */
#define HIP_HOST_GV_ERR_STAT2_FIFO_OV_MASK           0x1u
#define HIP_HOST_GV_ERR_STAT2_FIFO_OV_INPLACE (HIP_HOST_GV_ERR_STAT2_FIFO_OV_MASK << HIP_HOST_GV_ERR_STAT2_FIFO_OV_SHIFT)
#define HIP_HOST_GV_ERR_STAT2_WORD_SHIFT             5 /* inferred */
#define HIP_HOST_GV_ERR_STAT2_WORD_MASK              0x1u
#define HIP_HOST_GV_ERR_STAT2_WORD_INPLACE (HIP_HOST_GV_ERR_STAT2_WORD_MASK << HIP_HOST_GV_ERR_STAT2_WORD_SHIFT)
#define HIP_HOST_GV_ERR_STAT2_CMDP_SHIFT             4 /* inferred */
#define HIP_HOST_GV_ERR_STAT2_CMDP_MASK              0x1u
#define HIP_HOST_GV_ERR_STAT2_CMDP_INPLACE (HIP_HOST_GV_ERR_STAT2_CMDP_MASK << HIP_HOST_GV_ERR_STAT2_CMDP_SHIFT)
#define HIP_HOST_GV_ERR_STAT2_CMD_SHIFT              1 /* inferred */
#define HIP_HOST_GV_ERR_STAT2_CMD_MASK               0x7u
#define HIP_HOST_GV_ERR_STAT2_CMD_INPLACE (HIP_HOST_GV_ERR_STAT2_CMD_MASK << HIP_HOST_GV_ERR_STAT2_CMD_SHIFT)
#define HIP_HOST_GV_ERR_STAT2_DATAP_SHIFT            0 /* inferred */
#define HIP_HOST_GV_ERR_STAT2_DATAP_MASK             0x1u
#define HIP_HOST_GV_ERR_STAT2_DATAP_INPLACE (HIP_HOST_GV_ERR_STAT2_DATAP_MASK << HIP_HOST_GV_ERR_STAT2_DATAP_SHIFT)

/*
 * formerly hh_gv_overlap; kpm hipReset sets bit 0 as an alternative to a
 * boundary-scan reset; the first generation has the bit at 0x380
 */
/* host_gv_overlap: rw32, space hip_regs, reset unknown */
#define HIP_HOST_GV_OVERLAP_OFFSET                   0x3a0u /* established */
#define HIP_HOST_GV_OVERLAP_OVERLAP_DISABLE_SHIFT    0 /* inferred */
#define HIP_HOST_GV_OVERLAP_OVERLAP_DISABLE_MASK     0x1u
#define HIP_HOST_GV_OVERLAP_OVERLAP_DISABLE_INPLACE (HIP_HOST_GV_OVERLAP_OVERLAP_DISABLE_MASK << HIP_HOST_GV_OVERLAP_OVERLAP_DISABLE_SHIFT)

/*
 * formerly hh_tbus_status
 */
/* host_tbus_status: rw32, space hip_regs, reset unknown */
#define HIP_HOST_TBUS_STATUS_OFFSET                  0x3a8u /* established */
#define HIP_HOST_TBUS_STATUS_STALL_SHIFT             3 /* inferred */
#define HIP_HOST_TBUS_STATUS_STALL_MASK              0x1u
#define HIP_HOST_TBUS_STATUS_STALL_INPLACE (HIP_HOST_TBUS_STATUS_STALL_MASK << HIP_HOST_TBUS_STATUS_STALL_SHIFT)
#define HIP_HOST_TBUS_STATUS_ACTIVE_SHIFT            2 /* inferred */
#define HIP_HOST_TBUS_STATUS_ACTIVE_MASK             0x1u
#define HIP_HOST_TBUS_STATUS_ACTIVE_INPLACE (HIP_HOST_TBUS_STATUS_ACTIVE_MASK << HIP_HOST_TBUS_STATUS_ACTIVE_SHIFT)
#define HIP_HOST_TBUS_STATUS_LOAD_SHIFT              1 /* inferred */
#define HIP_HOST_TBUS_STATUS_LOAD_MASK               0x1u
#define HIP_HOST_TBUS_STATUS_LOAD_INPLACE (HIP_HOST_TBUS_STATUS_LOAD_MASK << HIP_HOST_TBUS_STATUS_LOAD_SHIFT)
#define HIP_HOST_TBUS_STATUS_DRAW_SHIFT              0 /* inferred */
#define HIP_HOST_TBUS_STATUS_DRAW_MASK               0x1u
#define HIP_HOST_TBUS_STATUS_DRAW_INPLACE (HIP_HOST_TBUS_STATUS_DRAW_MASK << HIP_HOST_TBUS_STATUS_DRAW_SHIFT)

/*
 * formerly hh_tfifo_hi
 */
/* host_tfifo_hi: rw32, space hip_regs, reset unknown */
#define HIP_HOST_TFIFO_HI_OFFSET                     0x3b0u /* established */
#define HIP_HOST_TFIFO_HI_THRESHOLD_SHIFT            0 /* established */
#define HIP_HOST_TFIFO_HI_THRESHOLD_MASK             0xfu
#define HIP_HOST_TFIFO_HI_THRESHOLD_INPLACE (HIP_HOST_TFIFO_HI_THRESHOLD_MASK << HIP_HOST_TFIFO_HI_THRESHOLD_SHIFT)

/*
 * formerly hh_vc_address
 */
/* host_vc_address: rw32, space hip_regs, reset unknown */
#define HIP_HOST_VC_ADDRESS_OFFSET                   0x3c0u /* established */
#define HIP_HOST_VC_ADDRESS_VALUE_SHIFT              0 /* established */
#define HIP_HOST_VC_ADDRESS_VALUE_MASK               0xffffu
#define HIP_HOST_VC_ADDRESS_VALUE_INPLACE (HIP_HOST_VC_ADDRESS_VALUE_MASK << HIP_HOST_VC_ADDRESS_VALUE_SHIFT)

/*
 * formerly hh_vc_ready
 */
/* host_vc_ready: r32, space hip_regs, reset unknown */
#define HIP_HOST_VC_READY_OFFSET                     0x3c8u /* inferred */
#define HIP_HOST_VC_READY_READY_SHIFT                0 /* inferred */
#define HIP_HOST_VC_READY_READY_MASK                 0x1u
#define HIP_HOST_VC_READY_READY_INPLACE (HIP_HOST_VC_READY_READY_MASK << HIP_HOST_VC_READY_READY_SHIFT)

/*
 * formerly hh_vc_data
 */
/* host_vc_data: rw32, space hip_regs, reset unknown */
#define HIP_HOST_VC_DATA_OFFSET                      0x3d0u /* established */

/*
 * formerly hh_vc_data_incr
 */
/* host_vc_data_incr: rw32, space hip_regs, reset unknown */
#define HIP_HOST_VC_DATA_INCR_OFFSET                 0x3d8u /* inferred */

/*
 * formerly hh_arm_address
 */
/* host_arm_address: rw32, space hip_regs, reset unknown */
#define HIP_HOST_ARM_ADDRESS_OFFSET                  0x3e8u /* established */
#define HIP_HOST_ARM_ADDRESS_WORD_ADDRESS_SHIFT      2 /* established */
#define HIP_HOST_ARM_ADDRESS_WORD_ADDRESS_MASK       0x3ffffffu
#define HIP_HOST_ARM_ADDRESS_WORD_ADDRESS_INPLACE (HIP_HOST_ARM_ADDRESS_WORD_ADDRESS_MASK << HIP_HOST_ARM_ADDRESS_WORD_ADDRESS_SHIFT)

/*
 * formerly hh_arm_data
 */
/* host_arm_data: rw32, space hip_regs, reset unknown */
#define HIP_HOST_ARM_DATA_OFFSET                     0x3f0u /* established */

/*
 * formerly hh_arm_data_incr
 */
/* host_arm_data_incr: rw32, space hip_regs, reset unknown */
#define HIP_HOST_ARM_DATA_INCR_OFFSET                0x3f8u /* inferred */

/* cmd_descriptor: w32, space hip_regs, reset unknown */
#define HIP_CMD_DESCRIPTOR_OFFSET                    0x400u /* established */

/* cmd_operand: w32, space hip_regs, reset unknown */
#define HIP_CMD_OPERAND_OFFSET                       0x840u /* established */

/* cmd_data: w32, space hip_regs, reset unknown */
#define HIP_CMD_DATA_OFFSET                          0x8c0u /* established */

/* rbus_odma2_data: w32, space rbus, reset unknown */
#define HIP_RBUS_ODMA2_DATA_OFFSET                   0x476u /* established */

/* rbus_odma2_flush: w32, space rbus, reset unknown */
#define HIP_RBUS_ODMA2_FLUSH_OFFSET                  0x477u /* inferred */

/*
 * Widget configuration word. The attach code reads the map RAM size code from
 * it; the entry count is that code shifted left by 15, and code 0 means 8;
 * formerly xg_config
 */
/* widget_config: r32, space xg, reset unknown */
#define HIP_WIDGET_CONFIG_OFFSET                     0x64u /* established */
#define HIP_WIDGET_CONFIG_MAPRAM_TYPE_SHIFT          6 /* established */
#define HIP_WIDGET_CONFIG_MAPRAM_TYPE_MASK           0x3u
#define HIP_WIDGET_CONFIG_MAPRAM_TYPE_INPLACE (HIP_WIDGET_CONFIG_MAPRAM_TYPE_MASK << HIP_WIDGET_CONFIG_MAPRAM_TYPE_SHIFT)
#define HIP_WIDGET_CONFIG_MAPRAM_SIZE_SHIFT          3 /* established */
#define HIP_WIDGET_CONFIG_MAPRAM_SIZE_MASK           0x7u
#define HIP_WIDGET_CONFIG_MAPRAM_SIZE_INPLACE (HIP_WIDGET_CONFIG_MAPRAM_SIZE_MASK << HIP_WIDGET_CONFIG_MAPRAM_SIZE_SHIFT)
#define HIP_WIDGET_CONFIG_SUBSYSTEM_SHIFT            0 /* established */
#define HIP_WIDGET_CONFIG_SUBSYSTEM_MASK             0x7u
#define HIP_WIDGET_CONFIG_SUBSYSTEM_INPLACE (HIP_WIDGET_CONFIG_SUBSYSTEM_MASK << HIP_WIDGET_CONFIG_SUBSYSTEM_SHIFT)

/*
 * formerly xg_err_status
 */
/* widget_err_status: rw32, space xg, reset unknown */
#define HIP_WIDGET_ERR_STATUS_OFFSET                 0x6cu /* established */
#define HIP_WIDGET_ERR_STATUS_IDMA_RESPONSE_BAD_TNUM_SHIFT 28 /* established */
#define HIP_WIDGET_ERR_STATUS_IDMA_RESPONSE_BAD_TNUM_MASK 0x1u
#define HIP_WIDGET_ERR_STATUS_IDMA_RESPONSE_BAD_TNUM_INPLACE (HIP_WIDGET_ERR_STATUS_IDMA_RESPONSE_BAD_TNUM_MASK << HIP_WIDGET_ERR_STATUS_IDMA_RESPONSE_BAD_TNUM_SHIFT)
#define HIP_WIDGET_ERR_STATUS_IDMA_RESPONSE_SIZE_SHIFT 27 /* established */
#define HIP_WIDGET_ERR_STATUS_IDMA_RESPONSE_SIZE_MASK 0x1u
#define HIP_WIDGET_ERR_STATUS_IDMA_RESPONSE_SIZE_INPLACE (HIP_WIDGET_ERR_STATUS_IDMA_RESPONSE_SIZE_MASK << HIP_WIDGET_ERR_STATUS_IDMA_RESPONSE_SIZE_SHIFT)
#define HIP_WIDGET_ERR_STATUS_ODMA_FIFO_OVERFLOW_SHIFT 26 /* established */
#define HIP_WIDGET_ERR_STATUS_ODMA_FIFO_OVERFLOW_MASK 0x1u
#define HIP_WIDGET_ERR_STATUS_ODMA_FIFO_OVERFLOW_INPLACE (HIP_WIDGET_ERR_STATUS_ODMA_FIFO_OVERFLOW_MASK << HIP_WIDGET_ERR_STATUS_ODMA_FIFO_OVERFLOW_SHIFT)
#define HIP_WIDGET_ERR_STATUS_MAPRAM_INVALID_SHIFT   13 /* established */
#define HIP_WIDGET_ERR_STATUS_MAPRAM_INVALID_MASK    0x1u
#define HIP_WIDGET_ERR_STATUS_MAPRAM_INVALID_INPLACE (HIP_WIDGET_ERR_STATUS_MAPRAM_INVALID_MASK << HIP_WIDGET_ERR_STATUS_MAPRAM_INVALID_SHIFT)
#define HIP_WIDGET_ERR_STATUS_MAPRAM_PARITY_SHIFT    12 /* established */
#define HIP_WIDGET_ERR_STATUS_MAPRAM_PARITY_MASK     0x1u
#define HIP_WIDGET_ERR_STATUS_MAPRAM_PARITY_INPLACE (HIP_WIDGET_ERR_STATUS_MAPRAM_PARITY_MASK << HIP_WIDGET_ERR_STATUS_MAPRAM_PARITY_SHIFT)
#define HIP_WIDGET_ERR_STATUS_RESPONSE_SHIFT         9 /* established */
#define HIP_WIDGET_ERR_STATUS_RESPONSE_MASK          0x1u
#define HIP_WIDGET_ERR_STATUS_RESPONSE_INPLACE (HIP_WIDGET_ERR_STATUS_RESPONSE_MASK << HIP_WIDGET_ERR_STATUS_RESPONSE_SHIFT)
#define HIP_WIDGET_ERR_STATUS_READ_REQ_TIMEOUT_SHIFT 8 /* established */
#define HIP_WIDGET_ERR_STATUS_READ_REQ_TIMEOUT_MASK  0x1u
#define HIP_WIDGET_ERR_STATUS_READ_REQ_TIMEOUT_INPLACE (HIP_WIDGET_ERR_STATUS_READ_REQ_TIMEOUT_MASK << HIP_WIDGET_ERR_STATUS_READ_REQ_TIMEOUT_SHIFT)

#endif /* HIP_GEN_H */
