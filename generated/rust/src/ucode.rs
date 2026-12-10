// @generated from formats/ucode/format.toml by defs-gen - do not edit, change the source
// SPDX-License-Identifier: BSD-3-Clause
// defs-gen 5
// input sha256 67f00b40dbf7adf8fddb2c308a732b9052cd36aef0a0846621fa5d7f36a77a6f
// microcode file headers and the host load of the pipe's ARM memory
#![allow(dead_code)]
#![allow(clippy::doc_markdown)]
#![cfg_attr(rustfmt, rustfmt_skip)]

/// Word 0 of ged1b.u, ge11.u and ge.u. (established)
pub mod container_word0 {
    pub const WIDTH: u32 = 32;
    pub mod tag { // bits 31:16, established
        pub const SHIFT: u32 = 16;
        pub const MASK: u32 = 0xffff;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod version { // bits 15:0, established
        pub const SHIFT: u32 = 0;
        pub const MASK: u32 = 0xffff;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
}
/// Directory header word +12. The ARM tests bit 5 to set or clear a byte of its own state; no other bit has a reader. (established)
pub mod directory_flags {
    pub const WIDTH: u32 = 32;
    pub mod leather { // bits 5:5, established
        pub const SHIFT: u32 = 5;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
}
pub const AIF_HEADER_BYTES: u32 = 0x80; // established
pub const AIF_RO_LOAD_BIAS: u32 = 0xf8000000; // established
pub const AIF_WORD_DEBUG_SIZE: u32 = 0x7; // established
pub const AIF_WORD_ENTRY_OFFSET: u32 = 0x3; // established
pub const AIF_WORD_IMAGE_BASE: u32 = 0xa; // established
pub const AIF_WORD_RO_SIZE: u32 = 0x5; // established
pub const AIF_WORD_RW_BASE: u32 = 0xd; // established
pub const AIF_WORD_RW_SIZE: u32 = 0x6; // established
pub const AIF_WORD_ZERO_SIZE: u32 = 0x8; // established
pub const CHUNK_HEADER_BYTES: u32 = 0x8; // established
pub const CONTAINER_CODE_OFFSET_WORD: u32 = 0x3; // established
pub const CONTAINER_HEADER_BYTES: u32 = 0x2c; // established
pub const DIRECTORY_BYTES: u32 = 0xe0; // established
pub const DIRECTORY_FLAGS_DEFAULT: u32 = 0x82; // established
pub const DIRECTORY_OCCMASK_DEFAULT: u32 = 0xf; // established
pub const DIRECTORY_RECORDS_MAX: u32 = 0xa; // established
pub const LOAD_ARM_ICU_CTRL: u32 = 0x200050; // established
pub const LOAD_DIRECTORY_ARM_ADDR: u32 = 0x40953d8; // established
pub const LOAD_END_ARM_ADDR: u32 = 0x414e630; // established
pub const LOAD_GEIF_ARM_ADDR: u32 = 0x40954b8; // established
pub const LOAD_ORDER_ARM1: u32 = 0x1; // established
pub const LOAD_ORDER_GE11: u32 = 0x4; // established
pub const LOAD_ORDER_GED1B: u32 = 0x3; // established
pub const LOAD_ORDER_GEIF: u32 = 0x2; // established
pub const LOAD_RO_ARM_ADDR: u32 = 0x4000000; // established
pub const LOAD_RW_ARM_ADDR: u32 = 0x4040260; // established
pub const LOAD_TFIFO_HI: u32 = 0x5; // established
pub const LOAD_VERIFY_RETRIES: u32 = 0x4; // established
pub const LOAD_ZERO_ARM_ADDR: u32 = 0x4067edc; // established
pub const TAG_DIAG_ENGINE: u32 = 0x4590; // established
pub const TAG_DISTRIBUTOR: u32 = 0x4591; // established
pub const TAG_ENGINE: u32 = 0x4593; // established
pub const TAG_SLOT_TABLE: u32 = 0x4592; // established
