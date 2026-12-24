/* generated from devices/dg/registers.toml by defs-gen - do not edit, change
 * the source */
/* SPDX-License-Identifier: BSD-3-Clause */
/* defs-gen 5 */
/* input sha256 3ffd423a102f8374bf10fa5e524034946d582321754d567ea7484f2f43a04e30 */
/* display generator display-bus map of the InfiniteReality pipe */
#ifndef DG_GEN_H
#define DG_GEN_H

#include <stdint.h>


/*
 * Display-id mode table, one bus address per display id from 0 to 0x7f. The
 * mode request writes its mode byte (third payload word) to the address its
 * second word names, the display id, after updating the frame manager's swap
 * table when the first word is nonzero; the default-state request
 * DoDGRqstFetal, run at every start, writes 0x20 to the first 0x40 entries and
 * 0 to the next 0x20. Inferred: each entry steers pixels carrying that display
 * id.
 */
/* dispmode: w32, space dg_bus, reset unknown */
#define DG_DISPMODE_OFFSET                           0x0u /* established */
#define DG_DISPMODE_COUNT                            128
#define DG_DISPMODE_STRIDE                           1

/*
 * XMAP clock select. Established: `DoDGRqstXMapClockSelect` writes the request
 * word, 0 or 1, here when the board-type word is zero (to 0x8000 otherwise),
 * and any other request value prints an error. Inferred, from the handler's
 * name: the value picks one of two XMAP clock sources, and the board type
 * decides which bus address holds the control.
 */
/* xmap_clock: w32, space dg_bus, reset unknown */
#define DG_XMAP_CLOCK_OFFSET                         0x1900u /* established */

/*
 * Board-set probe word, read once at attach. The kernel reads it and then the
 * first video DAC block; if bit 10 of the DAC word is set it records board set
 * 2 and inventory type 19, otherwise the low two bits of this word decide: 1
 * records board set 5 and type 22, 2 records board set 6 and type 23, other
 * values leave both alone. Why the low bits read 1 or 2, and bits 31:2, are
 * unknown: no shipped software depends on them beyond this test.
 */
/* word ATTACH_PROBE: 32 bits */
#define DG_ATTACH_PROBE_WIDTH                        32 /* established */
#define DG_ATTACH_PROBE_BOARD_CODE_SHIFT             0 /* inferred */
#define DG_ATTACH_PROBE_BOARD_CODE_MASK              0x3u
#define DG_ATTACH_PROBE_BOARD_CODE_INPLACE (DG_ATTACH_PROBE_BOARD_CODE_MASK << DG_ATTACH_PROBE_BOARD_CODE_SHIFT)

#define DG_ARM_WINDOW                                0x600000u /* established */
#define DG_ATTACH_PROBE_ADDR                         0x8800u /* established */
#define DG_ENC_BASE                                  0x1800u /* established */
#define DG_GDAC_BASE                                 0x1300u /* established */
#define DG_GDAC_EVEN_C0                              0xfu /* established */
#define DG_GDAC_EVEN_C1                              0x4u /* established */
#define DG_GDAC_EVEN_C2                              0x5u /* established */
#define DG_GDAC_ODD_C0                               0x17u /* established */
#define DG_GDAC_ODD_C1                               0x2u /* established */
#define DG_GDAC_ODD_C2                               0x3u /* established */
#define DG_GDAC_STRIDE                               0x100u /* established */
#define DG_VDAC_BASE                                 0xb00u /* established */
#define DG_VDAC_STRIDE                               0x100u /* established */
#define DG_VOC_BASE                                  0x200u /* established */
#define DG_VOC_STRIDE                                0x100u /* established */
#define DG_XMAP_BASE                                 0x100u /* established */
#define DG_XMAP_CLOCK_ALT_ADDR                       0x8000u /* established */

#endif /* DG_GEN_H */
