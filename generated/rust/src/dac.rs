// @generated from devices/dac/registers.toml by defs-gen - do not edit, change the source
// SPDX-License-Identifier: BSD-3-Clause
// defs-gen 5
// input sha256 71456d5e57208f1b58ed1abd893d1da5291a85550393c658bb39441fb0d5aa48
// video DAC and encoder ports on the display bus
#![allow(dead_code)]
#![allow(clippy::doc_markdown)]
#![cfg_attr(rustfmt, rustfmt_skip)]

/// (established)
pub mod index {
    pub const WIDTH: u32 = 8;
    pub const OFFSET: u64 = 0xb00;
}
/// Colour-map data port: one component per write, 10 significant bits (D9-D0) in the 10-bit bus mode the firmware sets. The offset stride is one byte, so (inferred)
pub mod cmap_data {
    pub const WIDTH: u32 = 8;
    pub const OFFSET: u64 = 0xb01;
}
/// Indexed-register data port: 10 significant bits for the cursor colours, a byte for the other registers. Declared 8 wide for the same reason as the col (established)
pub mod reg_data {
    pub const WIDTH: u32 = 8;
    pub const OFFSET: u64 = 0xb02;
}
/// (inferred)
pub mod mode {
    pub const WIDTH: u32 = 8;
    pub const OFFSET: u64 = 0xb03;
    pub mod bus_10bit { // bits 2:2, established
        pub const SHIFT: u32 = 2;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod palette_10bit { // bits 1:1, established
        pub const SHIFT: u32 = 1;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod strobe { // bits 0:0, inferred
        pub const SHIFT: u32 = 0;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
}
/// (established)
pub mod enc_gain {
    pub const WIDTH: u32 = 8;
    pub const OFFSET: u64 = 0x1708;
}
/// (established)
pub mod enc_ctrl_addr {
    pub const WIDTH: u32 = 8;
    pub const OFFSET: u64 = 0x1800;
}
/// (inferred)
pub mod enc_cmap_addr {
    pub const WIDTH: u32 = 8;
    pub const OFFSET: u64 = 0x1801;
}
/// Encoder control data port: the firmware writes values up to 0x303 to registers 0x14-0x17, but the encoder netlist pin is 8 bits wide, so only the low  (established)
pub mod enc_ctrl_data {
    pub const WIDTH: u32 = 8;
    pub const OFFSET: u64 = 0x1802;
}
/// (inferred)
pub mod enc_cmap_data {
    pub const WIDTH: u32 = 8;
    pub const OFFSET: u64 = 0x1803;
}
