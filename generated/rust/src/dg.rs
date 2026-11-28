// @generated from devices/dg/registers.toml by defs-gen - do not edit, change the source
// SPDX-License-Identifier: BSD-3-Clause
// defs-gen 4
// input sha256 781fda70c11d5a1d21ae0199e6358d3224b813d889cc66853234b69ec7000617
// display generator display-bus map of the InfiniteReality pipe
#![allow(dead_code)]
#![allow(clippy::doc_markdown)]
#![cfg_attr(rustfmt, rustfmt_skip)]

/// Display-id mode table, one bus address per display id from 0 to 0x7f. The mode request writes its mode byte to the address its first word names and th (established)
pub mod dispmode {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x0;
    pub const COUNT: u32 = 128;
    pub const STRIDE: u64 = 1;
}
/// XMAP clock select: the request word, 0 or 1, is written here when the board-type word is zero; any other value of the request prints an error. Inferre (established)
pub mod xmap_clock {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x1900;
}
/// Board-set probe word, read once at attach. The kernel reads it and then the first video DAC block; if bit 10 of the DAC word is set it records board s (established)
pub mod attach_probe {
    pub const WIDTH: u32 = 32;
    pub mod board_code { // bits 1:0, inferred
        pub const SHIFT: u32 = 0;
        pub const MASK: u32 = 0x3;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
}
pub const ARM_WINDOW: u32 = 0x600000; // established
pub const ATTACH_PROBE_ADDR: u32 = 0x8800; // established
pub const ENC_BASE: u32 = 0x1800; // established
pub const GDAC_BASE: u32 = 0x1300; // established
pub const GDAC_EVEN_C0: u32 = 0xf; // established
pub const GDAC_EVEN_C1: u32 = 0x4; // established
pub const GDAC_EVEN_C2: u32 = 0x5; // established
pub const GDAC_ODD_C0: u32 = 0x17; // established
pub const GDAC_ODD_C1: u32 = 0x2; // established
pub const GDAC_ODD_C2: u32 = 0x3; // established
pub const GDAC_STRIDE: u32 = 0x100; // established
pub const VDAC_BASE: u32 = 0xb00; // established
pub const VDAC_STRIDE: u32 = 0x100; // established
pub const VOC_BASE: u32 = 0x200; // established
pub const VOC_STRIDE: u32 = 0x100; // established
pub const XMAP_BASE: u32 = 0x100; // established
pub const XMAP_CLOCK_ALT_ADDR: u32 = 0x8000; // established
