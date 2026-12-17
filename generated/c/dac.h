/* generated from devices/dac/registers.toml by defs-gen - do not edit, change
 * the source */
/* SPDX-License-Identifier: BSD-3-Clause */
/* defs-gen 5 */
/* input sha256 ef1b2c6c687b6ee472e93de7625a03fc0cdab82acd1d24a321824d900253c631 */
/* video DAC and encoder ports on the display bus */
#ifndef DAC_GEN_H
#define DAC_GEN_H

#include <stdint.h>


/* index: w8, reset unknown */
#define DAC_INDEX_OFFSET                             0xb00u /* established */

/*
 * Colour-map data port: one component per write, 10 significant bits (D9-D0) in
 * the 10-bit bus mode the firmware sets. The offset stride is one byte, so the
 * declared width stays 8.
 */
/* cmap_data: w8, reset unknown */
#define DAC_CMAP_DATA_OFFSET                         0xb01u /* inferred */

/*
 * Indexed-register data port: 10 significant bits for the cursor colours, a
 * byte for the other registers. Declared 8 wide for the same reason as the
 * colour-map port. The grade covers the port and its writes; that it reads back
 * is a software expectation (irsaudit reads it), as the README says.
 */
/* reg_data: rw8, reset unknown */
#define DAC_REG_DATA_OFFSET                          0xb02u /* established */

/* mode: w8, reset unknown */
#define DAC_MODE_OFFSET                              0xb03u /* inferred */
#define DAC_MODE_BUS_10BIT_SHIFT                     2 /* established */
#define DAC_MODE_BUS_10BIT_MASK                      0x1u
#define DAC_MODE_BUS_10BIT_INPLACE (DAC_MODE_BUS_10BIT_MASK << DAC_MODE_BUS_10BIT_SHIFT)
#define DAC_MODE_PALETTE_10BIT_SHIFT                 1 /* established */
#define DAC_MODE_PALETTE_10BIT_MASK                  0x1u
#define DAC_MODE_PALETTE_10BIT_INPLACE (DAC_MODE_PALETTE_10BIT_MASK << DAC_MODE_PALETTE_10BIT_SHIFT)
#define DAC_MODE_STROBE_SHIFT                        0 /* inferred */
#define DAC_MODE_STROBE_MASK                         0x1u
#define DAC_MODE_STROBE_INPLACE (DAC_MODE_STROBE_MASK << DAC_MODE_STROBE_SHIFT)

/* enc_gain: w8, reset unknown */
#define DAC_ENC_GAIN_OFFSET                          0x1708u /* established */

/* enc_ctrl_addr: w8, reset unknown */
#define DAC_ENC_CTRL_ADDR_OFFSET                     0x1800u /* established */

/* enc_cmap_addr: w8, reset unknown */
#define DAC_ENC_CMAP_ADDR_OFFSET                     0x1801u /* inferred */

/*
 * Encoder control data port: the firmware writes values up to 0x303 to
 * registers 0x14-0x17, but the encoder netlist pin is 8 bits wide, so how bits
 * 9-8 arrive is unknown. Would be settled by the encoder part's data sheet (not
 * held) or the display-generator board schematic. The grade covers the port and
 * its writes; reading it back is a software expectation.
 */
/* enc_ctrl_data: rw8, reset unknown */
#define DAC_ENC_CTRL_DATA_OFFSET                     0x1802u /* established */

/* enc_cmap_data: rw8, reset unknown */
#define DAC_ENC_CMAP_DATA_OFFSET                     0x1803u /* inferred */

#endif /* DAC_GEN_H */
