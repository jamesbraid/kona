// @generated from devices/ge/registers.toml by defs-gen - do not edit, change the source
// SPDX-License-Identifier: BSD-3-Clause
// defs-gen 4
// input sha256 c6032467166a6a4df8140345d3dcd59958667bb87a9995bcc887ddf2b9927429
// GE11 geometry-engine diagnostic and special registers of the InfiniteReality pipe
#![allow(dead_code)]
#![allow(clippy::doc_markdown)]
#![cfg_attr(rustfmt, rustfmt_skip)]

/// Execution control. The firmware's engine start-up writes 1 after loading microcode; the diagnostic writes 0 before a reload and 1 after, so go starts  (established)
pub mod execution_control {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x0;
    pub mod inval { // bits 5:5, established
        pub const SHIFT: u32 = 5;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod uclat { // bits 4:4, established
        pub const SHIFT: u32 = 4;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod bpstall { // bits 3:3, established
        pub const SHIFT: u32 = 3;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod bpset { // bits 2:2, established
        pub const SHIFT: u32 = 2;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod sstep { // bits 1:1, established
        pub const SHIFT: u32 = 1;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod go { // bits 0:0, established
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
/// Breakpoint address. The diagnostic reads it for the register dump and as the first word of every RAM-scan transfer; no program writes it, so no shippe (established)
pub mod breakpoint_address {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x4;
    pub mod address { // bits 17:0, inferred
        pub const SHIFT: u32 = 0;
        pub const MASK: u32 = 0x3ffff;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
}
/// RAM scan control, 'trashed' by a scan in the diagnostic's name. The diagnostic writes 0x60000 before it dumps an engine and 0 afterwards, and pulses 0 (established)
pub mod ramscan_control {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x8;
    pub mod scan_path { // bits 18:17, inferred
        pub const SHIFT: u32 = 17;
        pub const MASK: u32 = 0x3;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod step { // bits 0:0, inferred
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
/// Write/sync FIFO control. The diagnostic writes 13 (disable set, water mark 6) just before reading the diagnostic registers of a stopped engine and rea (established)
pub mod write_sync_fifo {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0xc;
    pub mod wm { // bits 5:1, established
        pub const SHIFT: u32 = 1;
        pub const MASK: u32 = 0x1f;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod disable { // bits 0:0, established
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
/// Diagnostic select. The firmware's engine start-up and the diagnostic's microcode load both set its output bit just before setting go; output is its on (established)
pub mod diag_sel {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x10;
    pub mod output { // bits 8:8, established
        pub const SHIFT: u32 = 8;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
}
/// Enable mask, two three-bit fields. The diagnostic only reads it and nothing writes it, so the engines run with the reset mask. Which units the bits en (established)
pub mod enable_mask {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x14;
    pub mod enabmsk_b { // bits 6:4, established
        pub const SHIFT: u32 = 4;
        pub const MASK: u32 = 0x7;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod enabmsk_a { // bits 2:0, established
        pub const SHIFT: u32 = 0;
        pub const MASK: u32 = 0x7;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
}
/// Command-memory and output-FIFO tag control. The firmware writes 0x4930 for a Gray-decoded board id of 8 or more and 0x9b60 below that, and the diagnos (established)
pub mod cm_ofifo_tag {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x18;
    pub mod pulse_en { // bits 16:16, established
        pub const SHIFT: u32 = 16;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod ctrim_dly { // bits 15:13, established
        pub const SHIFT: u32 = 13;
        pub const MASK: u32 = 0x7;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod ctrim_wd { // bits 12:10, established
        pub const SHIFT: u32 = 10;
        pub const MASK: u32 = 0x7;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod wtrim_dly { // bits 9:7, established
        pub const SHIFT: u32 = 7;
        pub const MASK: u32 = 0x7;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod wtrim_wd { // bits 6:4, established
        pub const SHIFT: u32 = 4;
        pub const MASK: u32 = 0x7;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod cfg { // bits 0:0, established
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
/// Microcode error flags, twenty one-bit flags each named for a microcode fault. The diagnostic reads it in its register dump and no program writes it. I (established)
pub mod ucode_error {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x1c;
    pub mod aalu_wr { // bits 19:19, established
        pub const SHIFT: u32 = 19;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod cmd_uc_tag { // bits 18:18, established
        pub const SHIFT: u32 = 18;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod pcc_cnfl { // bits 17:17, established
        pub const SHIFT: u32 = 17;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod msk_ovfl { // bits 16:16, established
        pub const SHIFT: u32 = 16;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod rd_spreg { // bits 15:15, established
        pub const SHIFT: u32 = 15;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod wr_spreg { // bits 14:14, established
        pub const SHIFT: u32 = 14;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod inval_adr { // bits 13:13, established
        pub const SHIFT: u32 = 13;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod eram_switch { // bits 12:12, established
        pub const SHIFT: u32 = 12;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod eram_wr { // bits 11:11, established
        pub const SHIFT: u32 = 11;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod eram_rd { // bits 10:10, established
        pub const SHIFT: u32 = 10;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod eram_hist { // bits 9:9, established
        pub const SHIFT: u32 = 9;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod eram_lut { // bits 8:8, established
        pub const SHIFT: u32 = 8;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod elut_adr { // bits 7:7, established
        pub const SHIFT: u32 = 7;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod rd_ofifo { // bits 6:6, established
        pub const SHIFT: u32 = 6;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod fpu_opr { // bits 5:5, established
        pub const SHIFT: u32 = 5;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod cmd_tag { // bits 4:4, established
        pub const SHIFT: u32 = 4;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod crd_cnfl { // bits 3:3, established
        pub const SHIFT: u32 = 3;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod fpu_op { // bits 2:2, established
        pub const SHIFT: u32 = 2;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod wsc_cnfl { // bits 1:1, established
        pub const SHIFT: u32 = 1;
        pub const MASK: u32 = 0x1;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod ecdata_cnfl { // bits 0:0, established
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
/// Status of the first output FIFO, half A: a seven-bit write pointer and a seven-bit read pointer. The diagnostic reads it in its register dump of sixte (established)
pub mod ofifo0_a_status {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x20;
    pub mod rd_ptr { // bits 13:7, established
        pub const SHIFT: u32 = 7;
        pub const MASK: u32 = 0x7f;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod wr_ptr { // bits 6:0, established
        pub const SHIFT: u32 = 0;
        pub const MASK: u32 = 0x7f;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
}
/// Status of the first output FIFO, half B: a seven-bit write pointer and a seven-bit read pointer. The diagnostic reads it in its register dump of sixte (established)
pub mod ofifo0_b_status {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x24;
    pub mod rd_ptr { // bits 13:7, established
        pub const SHIFT: u32 = 7;
        pub const MASK: u32 = 0x7f;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod wr_ptr { // bits 6:0, established
        pub const SHIFT: u32 = 0;
        pub const MASK: u32 = 0x7f;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
}
/// Status of the second output FIFO, half A: a seven-bit write pointer and a seven-bit read pointer. The diagnostic reads it in its register dump of sixt (established)
pub mod ofifo1_a_status {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x28;
    pub mod rd_ptr { // bits 13:7, established
        pub const SHIFT: u32 = 7;
        pub const MASK: u32 = 0x7f;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod wr_ptr { // bits 6:0, established
        pub const SHIFT: u32 = 0;
        pub const MASK: u32 = 0x7f;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
}
/// Status of the second output FIFO, half B: a seven-bit write pointer and a seven-bit read pointer. The diagnostic reads it in its register dump of sixt (established)
pub mod ofifo1_b_status {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x2c;
    pub mod rd_ptr { // bits 13:7, established
        pub const SHIFT: u32 = 7;
        pub const MASK: u32 = 0x7f;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod wr_ptr { // bits 6:0, established
        pub const SHIFT: u32 = 0;
        pub const MASK: u32 = 0x7f;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
}
/// Status of the third output FIFO, half A: a seven-bit write pointer and a seven-bit read pointer. The diagnostic reads it in its register dump of sixte (established)
pub mod ofifo2_a_status {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x30;
    pub mod rd_ptr { // bits 13:7, established
        pub const SHIFT: u32 = 7;
        pub const MASK: u32 = 0x7f;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod wr_ptr { // bits 6:0, established
        pub const SHIFT: u32 = 0;
        pub const MASK: u32 = 0x7f;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
}
/// Status of the third output FIFO, half B: a seven-bit write pointer and a seven-bit read pointer. The diagnostic reads it in its register dump of sixte (established)
pub mod ofifo2_b_status {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x34;
    pub mod rd_ptr { // bits 13:7, established
        pub const SHIFT: u32 = 7;
        pub const MASK: u32 = 0x7f;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod wr_ptr { // bits 6:0, established
        pub const SHIFT: u32 = 0;
        pub const MASK: u32 = 0x7f;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
}
/// Output FIFO control, 'trashed' by a RAM scan in the diagnostic's name. The firmware writes 0xce0 when a configuration flag allows it and 0x8e0 otherwi (established)
pub mod ofifo_control {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x38;
    pub mod board_config { // bits 11:10, inferred
        pub const SHIFT: u32 = 10;
        pub const MASK: u32 = 0x3;
        pub const fn get(v: u32) -> u32 {
            (v >> SHIFT) & MASK
        }
        pub const fn set(v: u32, x: u32) -> u32 {
            (v & !(MASK << SHIFT)) | ((x & MASK) << SHIFT)
        }
    }
    pub mod bypass { // bits 0:0, inferred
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
/// Working-RAM write pointer. The production microcode writes 0x380 to it at start-up and so does the diagnostic microcode; no other engine word touches  (established)
pub mod wram_wrptr {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x0;
}
/// One bound of the input FIFO in working RAM: written 0x43 at start-up and whenever the FIFO is rebuilt, reloaded and saved with the context. Inferred.  (established)
pub mod wram_fifo_hi {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x1;
}
/// The other bound of the input FIFO, written 0x435 by every routine that writes wram_fifo_hi, always with it. Inferred. Number and name are from the dia (established)
pub mod wram_fifo_lo {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x2;
}
/// Named vertex count in the diagnostic's table (the double T is its spelling). No engine word addresses it and no shipped software depends on it. Number (established)
pub mod vertex_countt {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x3;
}
/// Chip identity. No engine instruction reaches it. The diagnostic's version routine reads a RAM word, not this register. No shipped software or publishe (established)
pub mod chip_id {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x4;
}
/// Named UST access in the diagnostic's table; the engine programs never select it, so no handler stamps anything with the engine's time. No shipped soft (established)
pub mod ust_access {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x5;
}
/// Chip revision. Neither engine program touches it; no shipped software or published source depends on it. Number and name are from the diagnostic's spe (established)
pub mod chip_rev {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x6;
}
/// Diagnostic pin register, unreached by engine code; the firmware picks the diagnostic output through diag_sel instead. Number and name are from the dia (established)
pub mod diag_pin {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x7;
}
/// Pixel-path format word: pixel set-up handlers copy their first command operand into it, and the context save and restore carry it. Inferred: a format  (established)
pub mod comp_format {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x8;
}
/// Mode word set by the pixel set-up handlers from their second operand and by the dispatcher, saved with the context. Inferred: per-command state set to (established)
pub mod fpu_mode {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x9;
}
/// Lookup-table mode on the pixel path. Its resting value is 0x14, written at start-up and at the end of an RGB stream; the colour-table and histogram mo (established)
pub mod lut_mode {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0xa;
}
/// Shared mode flags, initialised beside flag_glob_hi and the per-thread flag words, loaded and read back by the dispatcher, read by lighting and feedbac (established)
pub mod flag_glob_lo {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0xb;
}
/// Face-cull state of the current primitive: every primitive entry handler writes it as the primitive starts, the triangle modules read it and the cull l (established)
pub mod cull {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0xc;
}
/// View-volume clip codes of the primitive in progress, written by the primitive entry handlers and read by the frustum clipping code. Inferred. Number a (established)
pub mod clip_homo {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0xd;
}
/// User clip-plane codes, kept beside clip_homo and tested before user-plane clipping. Inferred. Number and name are from the diagnostic's special-regist (established)
pub mod clip_user {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0xe;
}
/// Second word of shared mode flags, paired with flag_glob_lo in every initialiser; clipping rewrites it in place and feedback, evaluator and context-sav (established)
pub mod flag_glob_hi {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0xf;
}
/// Result of the cull loop's per-pass flag-setting XOR, stored on every pass; no engine word reads it by number. Inferred: it gathers the loop's result f (established)
pub mod cull_accum {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x1c;
}
/// Number of the core within the engine, the first private register; printed by the diagnostic from a saved core record (inferred role). Number and name  (established)
pub mod core_id {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x40;
}
/// Floating-point condition bits of thread A that branches test. Inferred from the name; established as one of the private words the diagnostic lists fro (established)
pub mod fpu_cond_a {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x41;
}
/// Per-thread flag word of thread A, beside the shared flag words (inferred from the name); shown among the private registers in a dump of a stopped core (established)
pub mod flag_thrd_a {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x42;
}
/// Thread B's flag word, inferred to hold that thread's condition results. Number and name are from the diagnostic's special-register table. Numbers 0x40 (established)
pub mod flag_thrd_b {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x43;
}
/// Primitive-sorting state of thread A (inferred from the name), such as the vertex order a triangle setup keeps. Number and name are from the diagnostic (established)
pub mod sort_thrd_a {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x44;
}
/// Thread B's sorting state, by its name (inferred). Number and name are from the diagnostic's special-register table. Numbers 0x40 and up are inferred t (established)
pub mod sort_thrd_b {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x45;
}
/// Thread-B partner of fpu_cond_a, inferred from the name; the highest private register number in the diagnostic's table. Number and name are from the di (established)
pub mod fpu_cond_b {
    pub const WIDTH: u32 = 32;
    pub const OFFSET: u64 = 0x4c;
}
pub const DIAG_BASE: u32 = 0x40000; // established
pub const OFIFO_ENTRIES: u32 = 0x80; // inferred
pub const SPECIAL_WINDOW_BASE: u32 = 0xfffe0000; // inferred
