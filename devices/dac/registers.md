<!-- generated from devices/dac/registers.toml by defs-gen - do not edit, change the source -->
<!-- SPDX-License-Identifier: BSD-3-Clause -->
<!-- defs-gen 5 -->
<!-- input sha256 a05bd605c33c2b1afff2014891de6446053d8fdf3d116c9cb46d2343b8f04417 -->

# video DAC and encoder ports on the display bus

Video DAC and encoder ports of the display bus.

Unit `dac`, macro prefix `DAC`.

Every item has a grade: established, inferred or unknown. A grade says how the item was derived from its source; it does not claim the item was measured on silicon.

## Registers

| Register | Offset | Access | Width | Count | Space | Reset | Grade | Source |
|---|---|---|---|---|---|---|---|---|
| `index` | 0xb00 | w | 8 |  |  | unknown | established |  |
| `cmap_data` | 0xb01 | w | 8 |  |  | unknown | inferred |  |
| `reg_data` | 0xb02 | rw | 8 |  |  | unknown | established |  |
| `mode` | 0xb03 | w | 8 |  |  | unknown | inferred |  |
| `enc_gain` | 0x1708 | w | 8 |  |  | unknown | established |  |
| `enc_ctrl_addr` | 0x1800 | w | 8 |  |  | unknown | established |  |
| `enc_cmap_addr` | 0x1801 | w | 8 |  |  | unknown | inferred |  |
| `enc_ctrl_data` | 0x1802 | rw | 8 |  |  | unknown | established |  |
| `enc_cmap_data` | 0x1803 | rw | 8 |  |  | unknown | inferred |  |

### Register `index`

### Register `cmap_data`

Colour-map data port: one component per write, 10 significant bits (D9-D0) in the 10-bit bus mode the firmware sets. The offset stride is one byte, so the declared width stays 8.

### Register `reg_data`

Indexed-register data port: 10 significant bits for the cursor colours, a byte for the other registers. Declared 8 wide for the same reason as the colour-map port.

### Register `mode`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 0 | `strobe` | inferred |  |  |  |

### Register `enc_gain`

### Register `enc_ctrl_addr`

### Register `enc_cmap_addr`

### Register `enc_ctrl_data`

Encoder control data port: the firmware writes values up to 0x303 to registers 0x14-0x17, but the encoder netlist pin is 8 bits wide, so how bits 9-8 arrive is unknown.

### Register `enc_cmap_data`
