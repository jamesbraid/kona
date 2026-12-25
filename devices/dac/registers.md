<!-- generated from devices/dac/registers.toml by defs-gen - do not edit, change the source -->
<!-- SPDX-License-Identifier: BSD-3-Clause -->
<!-- defs-gen 5 -->
<!-- input sha256 ff56e89d97c7dcb0d41dfe4f85e6c28ddfb9078c5fbaab507b0ec10f5e5ea161 -->

# video DAC and encoder ports on the display bus

Video DAC and encoder ports of the display bus.

Unit `dac`, macro prefix `DAC`.
Default source: back-end definitions table, formats/token/command-table.md sections 6.2 and 6.6.

Every item has a grade: established, inferred or unknown. A grade says how the item was derived from its source; it does not claim the item was measured on silicon.

## Registers

| Register | Offset | Access | Width | Count | Space | Reset | Grade | Source |
|---|---|---|---|---|---|---|---|---|
| `index` | 0xb00 | w | 8 |  |  | unknown | established | back-end definitions table, formats/token/command-table.md sections 6.2 and 6.6 |
| `cmap_data` | 0xb01 | w | 8 |  |  | unknown | inferred | back-end definitions table, formats/token/command-table.md sections 6.2 and 6.6 |
| `reg_data` | 0xb02 | rw | 8 |  |  | unknown | established | back-end definitions table, formats/token/command-table.md sections 6.2 and 6.6 |
| `mode` | 0xb03 | w | 8 |  |  | unknown | inferred | back-end definitions table, formats/token/command-table.md sections 6.2 and 6.6 |
| `enc_gain` | 0x1708 | w | 8 |  |  | unknown | established | back-end definitions table, formats/token/command-table.md sections 6.2 and 6.6 |
| `enc_ctrl_addr` | 0x1800 | w | 8 |  |  | unknown | established | back-end definitions table, formats/token/command-table.md sections 6.2 and 6.6 |
| `enc_cmap_addr` | 0x1801 | w | 8 |  |  | unknown | inferred | back-end definitions table, formats/token/command-table.md sections 6.2 and 6.6 |
| `enc_ctrl_data` | 0x1802 | rw | 8 |  |  | unknown | established | back-end definitions table, formats/token/command-table.md sections 6.2 and 6.6 |
| `enc_cmap_data` | 0x1803 | rw | 8 |  |  | unknown | inferred | back-end definitions table, formats/token/command-table.md sections 6.2 and 6.6 |

### Register `index`

### Register `cmap_data`

Colour-map data port: one component per write, 10 significant bits (D9-D0) in the 10-bit bus mode the firmware sets. The offset stride is one byte, so the declared width stays 8.

### Register `reg_data`

Indexed-register data port: 10 significant bits for the cursor colours, a byte for the other registers. Declared 8 wide for the same reason as the colour-map port. The grade covers the port and its writes; that it reads back is established (irsaudit reads it), as the README says.

### Register `mode`

| Bits | Field | Grade | Values | Source | Description |
|---|---|---|---|---|---|
| 2 | `bus_10bit` | established |  | back-end definitions table, formats/token/command-table.md sections 6.2 and 6.6 | 10-bit processor bus instead of 8-bit (published MR12); set by the firmware value 6. |
| 1 | `palette_10bit` | established |  | back-end definitions table, formats/token/command-table.md sections 6.2 and 6.6 | 10-bit palette and DACs (published MR11); set by the firmware value 6. |
| 0 | `strobe` | inferred |  | back-end definitions table, formats/token/command-table.md sections 6.2 and 6.6 | Pixel-port sampling restart (published MR10); the firmware writes 6 then 7, the 0-to-1 step. |

### Register `enc_gain`

### Register `enc_ctrl_addr`

### Register `enc_cmap_addr`

### Register `enc_ctrl_data`

Encoder control data port: the firmware writes values up to 0x303 to registers 0x14-0x17, but the encoder netlist pin is 8 bits wide, so only the low byte arrives; the top two bits come from register 0x18 (inferred, from the published sibling part; see dacidx). The grade covers the port and its writes; reading it back is established.

### Register `enc_cmap_data`
