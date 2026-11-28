"""generated from devices/ge/registers.toml by defs-gen - do not edit, change the source
SPDX-License-Identifier: BSD-3-Clause
defs-gen 4
input sha256 c6032467166a6a4df8140345d3dcd59958667bb87a9995bcc887ddf2b9927429
GE11 geometry-engine diagnostic and special registers of the InfiniteReality pipe"""

UNIT = 'ge'
REGISTERS = {'execution_control': {'offset': 0, 'access': 'rw', 'width': 32, 'count': 1, 'stride': 4, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'breakpoint_address': {'offset': 4, 'access': 'rw', 'width': 32, 'count': 1, 'stride': 4, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'ramscan_control': {'offset': 8, 'access': 'rw', 'width': 32, 'count': 1, 'stride': 4, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'write_sync_fifo': {'offset': 12, 'access': 'rw', 'width': 32, 'count': 1, 'stride': 4, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'diag_sel': {'offset': 16, 'access': 'rw', 'width': 32, 'count': 1, 'stride': 4, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'enable_mask': {'offset': 20, 'access': 'rw', 'width': 32, 'count': 1, 'stride': 4, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'cm_ofifo_tag': {'offset': 24, 'access': 'rw', 'width': 32, 'count': 1, 'stride': 4, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'ucode_error': {'offset': 28, 'access': 'r', 'width': 32, 'count': 1, 'stride': 4, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'ofifo0_a_status': {'offset': 32, 'access': 'r', 'width': 32, 'count': 1, 'stride': 4, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'ofifo0_b_status': {'offset': 36, 'access': 'r', 'width': 32, 'count': 1, 'stride': 4, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'ofifo1_a_status': {'offset': 40, 'access': 'r', 'width': 32, 'count': 1, 'stride': 4, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'ofifo1_b_status': {'offset': 44, 'access': 'r', 'width': 32, 'count': 1, 'stride': 4, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'ofifo2_a_status': {'offset': 48, 'access': 'r', 'width': 32, 'count': 1, 'stride': 4, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'ofifo2_b_status': {'offset': 52, 'access': 'r', 'width': 32, 'count': 1, 'stride': 4, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'ofifo_control': {'offset': 56, 'access': 'rw', 'width': 32, 'count': 1, 'stride': 4, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'wram_wrptr': {'offset': 0, 'access': 'rw', 'width': 32, 'count': 1, 'stride': 1, 'space': 'ge_special', 'reset': 'unknown', 'grade': 'established'}, 'wram_fifo_hi': {'offset': 1, 'access': 'rw', 'width': 32, 'count': 1, 'stride': 1, 'space': 'ge_special', 'reset': 'unknown', 'grade': 'established'}, 'wram_fifo_lo': {'offset': 2, 'access': 'rw', 'width': 32, 'count': 1, 'stride': 1, 'space': 'ge_special', 'reset': 'unknown', 'grade': 'established'}, 'vertex_countt': {'offset': 3, 'access': 'rw', 'width': 32, 'count': 1, 'stride': 1, 'space': 'ge_special', 'reset': 'unknown', 'grade': 'established'}, 'chip_id': {'offset': 4, 'access': 'rw', 'width': 32, 'count': 1, 'stride': 1, 'space': 'ge_special', 'reset': 'unknown', 'grade': 'established'}, 'ust_access': {'offset': 5, 'access': 'rw', 'width': 32, 'count': 1, 'stride': 1, 'space': 'ge_special', 'reset': 'unknown', 'grade': 'established'}, 'chip_rev': {'offset': 6, 'access': 'rw', 'width': 32, 'count': 1, 'stride': 1, 'space': 'ge_special', 'reset': 'unknown', 'grade': 'established'}, 'diag_pin': {'offset': 7, 'access': 'rw', 'width': 32, 'count': 1, 'stride': 1, 'space': 'ge_special', 'reset': 'unknown', 'grade': 'established'}, 'comp_format': {'offset': 8, 'access': 'rw', 'width': 32, 'count': 1, 'stride': 1, 'space': 'ge_special', 'reset': 'unknown', 'grade': 'established'}, 'fpu_mode': {'offset': 9, 'access': 'rw', 'width': 32, 'count': 1, 'stride': 1, 'space': 'ge_special', 'reset': 'unknown', 'grade': 'established'}, 'lut_mode': {'offset': 10, 'access': 'rw', 'width': 32, 'count': 1, 'stride': 1, 'space': 'ge_special', 'reset': 'unknown', 'grade': 'established'}, 'flag_glob_lo': {'offset': 11, 'access': 'rw', 'width': 32, 'count': 1, 'stride': 1, 'space': 'ge_special', 'reset': 'unknown', 'grade': 'established'}, 'cull': {'offset': 12, 'access': 'rw', 'width': 32, 'count': 1, 'stride': 1, 'space': 'ge_special', 'reset': 'unknown', 'grade': 'established'}, 'clip_homo': {'offset': 13, 'access': 'rw', 'width': 32, 'count': 1, 'stride': 1, 'space': 'ge_special', 'reset': 'unknown', 'grade': 'established'}, 'clip_user': {'offset': 14, 'access': 'rw', 'width': 32, 'count': 1, 'stride': 1, 'space': 'ge_special', 'reset': 'unknown', 'grade': 'established'}, 'flag_glob_hi': {'offset': 15, 'access': 'rw', 'width': 32, 'count': 1, 'stride': 1, 'space': 'ge_special', 'reset': 'unknown', 'grade': 'established'}, 'cull_accum': {'offset': 28, 'access': 'rw', 'width': 32, 'count': 1, 'stride': 1, 'space': 'ge_special', 'reset': 'unknown', 'grade': 'established'}, 'core_id': {'offset': 64, 'access': 'rw', 'width': 32, 'count': 1, 'stride': 1, 'space': 'ge_special', 'reset': 'unknown', 'grade': 'established'}, 'fpu_cond_a': {'offset': 65, 'access': 'rw', 'width': 32, 'count': 1, 'stride': 1, 'space': 'ge_special', 'reset': 'unknown', 'grade': 'established'}, 'flag_thrd_a': {'offset': 66, 'access': 'rw', 'width': 32, 'count': 1, 'stride': 1, 'space': 'ge_special', 'reset': 'unknown', 'grade': 'established'}, 'flag_thrd_b': {'offset': 67, 'access': 'rw', 'width': 32, 'count': 1, 'stride': 1, 'space': 'ge_special', 'reset': 'unknown', 'grade': 'established'}, 'sort_thrd_a': {'offset': 68, 'access': 'rw', 'width': 32, 'count': 1, 'stride': 1, 'space': 'ge_special', 'reset': 'unknown', 'grade': 'established'}, 'sort_thrd_b': {'offset': 69, 'access': 'rw', 'width': 32, 'count': 1, 'stride': 1, 'space': 'ge_special', 'reset': 'unknown', 'grade': 'established'}, 'fpu_cond_b': {'offset': 76, 'access': 'rw', 'width': 32, 'count': 1, 'stride': 1, 'space': 'ge_special', 'reset': 'unknown', 'grade': 'established'}}
WORDS = {}
FIELDS = {'execution_control': {'inval': (5, 5), 'uclat': (4, 4), 'bpstall': (3, 3), 'bpset': (2, 2), 'sstep': (1, 1), 'go': (0, 0)}, 'breakpoint_address': {'address': (17, 0)}, 'ramscan_control': {'scan_path': (18, 17), 'step': (0, 0)}, 'write_sync_fifo': {'wm': (5, 1), 'disable': (0, 0)}, 'diag_sel': {'output': (8, 8)}, 'enable_mask': {'enabmsk_b': (6, 4), 'enabmsk_a': (2, 0)}, 'cm_ofifo_tag': {'pulse_en': (16, 16), 'ctrim_dly': (15, 13), 'ctrim_wd': (12, 10), 'wtrim_dly': (9, 7), 'wtrim_wd': (6, 4), 'cfg': (0, 0)}, 'ucode_error': {'aalu_wr': (19, 19), 'cmd_uc_tag': (18, 18), 'pcc_cnfl': (17, 17), 'msk_ovfl': (16, 16), 'rd_spreg': (15, 15), 'wr_spreg': (14, 14), 'inval_adr': (13, 13), 'eram_switch': (12, 12), 'eram_wr': (11, 11), 'eram_rd': (10, 10), 'eram_hist': (9, 9), 'eram_lut': (8, 8), 'elut_adr': (7, 7), 'rd_ofifo': (6, 6), 'fpu_opr': (5, 5), 'cmd_tag': (4, 4), 'crd_cnfl': (3, 3), 'fpu_op': (2, 2), 'wsc_cnfl': (1, 1), 'ecdata_cnfl': (0, 0)}, 'ofifo0_a_status': {'rd_ptr': (13, 7), 'wr_ptr': (6, 0)}, 'ofifo0_b_status': {'rd_ptr': (13, 7), 'wr_ptr': (6, 0)}, 'ofifo1_a_status': {'rd_ptr': (13, 7), 'wr_ptr': (6, 0)}, 'ofifo1_b_status': {'rd_ptr': (13, 7), 'wr_ptr': (6, 0)}, 'ofifo2_a_status': {'rd_ptr': (13, 7), 'wr_ptr': (6, 0)}, 'ofifo2_b_status': {'rd_ptr': (13, 7), 'wr_ptr': (6, 0)}, 'ofifo_control': {'board_config': (11, 10), 'bypass': (0, 0)}, 'wram_wrptr': {}, 'wram_fifo_hi': {}, 'wram_fifo_lo': {}, 'vertex_countt': {}, 'chip_id': {}, 'ust_access': {}, 'chip_rev': {}, 'diag_pin': {}, 'comp_format': {}, 'fpu_mode': {}, 'lut_mode': {}, 'flag_glob_lo': {}, 'cull': {}, 'clip_homo': {}, 'clip_user': {}, 'flag_glob_hi': {}, 'cull_accum': {}, 'core_id': {}, 'fpu_cond_a': {}, 'flag_thrd_a': {}, 'flag_thrd_b': {}, 'sort_thrd_a': {}, 'sort_thrd_b': {}, 'fpu_cond_b': {}}
ENUMS = {}
FIELD_ENUM = {}
CONSTANTS = {'DIAG_BASE': {'value': 262144, 'count': 1, 'stride': 1}, 'OFIFO_ENTRIES': {'value': 128, 'count': 1, 'stride': 1}, 'SPECIAL_WINDOW_BASE': {'value': 4294836224, 'count': 1, 'stride': 1}}
TESTS = []


def decode(name, value):
    """Field name -> value for a register or word."""
    return {f: (value >> lo) & ((1 << (hi - lo + 1)) - 1) for f, (hi, lo) in FIELDS[name].items()}


def encode(name, **fields):
    v = 0
    for f, x in fields.items():
        hi, lo = FIELDS[name][f]
        if x >> (hi - lo + 1):
            raise ValueError('%s.%s: %d does not fit' % (name, f, x))
        v |= x << lo
    return v


def describe(name, value):
    """decode, with enum labels where the field has an enum."""
    out = {}
    for f, x in decode(name, value).items():
        e = ENUMS.get(FIELD_ENUM.get('%s.%s' % (name, f)))
        out[f] = e.get(x, x) if e else x
    return out


def selftest():
    for name, value, expect in TESTS:
        got = decode(name, value)
        for f, want in expect.items():
            assert got[f] == want, (name, hex(value), f, got[f], want)
    return len(TESTS)


if __name__ == '__main__':
    print('%s: %d vectors ok' % (UNIT, selftest()))
