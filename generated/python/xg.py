"""generated from devices/xg/registers.toml by defs-gen - do not edit, change the source
SPDX-License-Identifier: BSD-3-Clause
defs-gen 5
input sha256 3276bc4dd4b50a2305dfe82dd08a359b74073a5555c62ce9a794938e702f9304
XG crosstalk widget registers of the InfiniteReality pipe"""

UNIT = 'xg'
REGISTERS = {'widget_id': {'offset': 4, 'access': 'r', 'width': 32, 'count': 1, 'stride': 4, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'xt_stat': {'offset': 12, 'access': 'r', 'width': 32, 'count': 1, 'stride': 4, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'xt_ctrl': {'offset': 36, 'access': 'rw', 'width': 32, 'count': 1, 'stride': 4, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'req_timeout': {'offset': 44, 'access': 'rw', 'width': 32, 'count': 1, 'stride': 4, 'space': None, 'reset': 'unknown', 'grade': 'inferred'}, 'intdest_upper': {'offset': 52, 'access': 'rw', 'width': 32, 'count': 1, 'stride': 4, 'space': None, 'reset': 'unknown', 'grade': 'inferred'}, 'intdest_lower': {'offset': 60, 'access': 'rw', 'width': 32, 'count': 1, 'stride': 4, 'space': None, 'reset': 'unknown', 'grade': 'inferred'}, 'xt_intrvec': {'offset': 92, 'access': 'rw', 'width': 32, 'count': 1, 'stride': 4, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'config': {'offset': 100, 'access': 'r', 'width': 32, 'count': 1, 'stride': 4, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'err_stat': {'offset': 108, 'access': 'rw', 'width': 32, 'count': 1, 'stride': 4, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'hi_lo_water': {'offset': 116, 'access': 'rw', 'width': 32, 'count': 1, 'stride': 4, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'gfx_det': {'offset': 124, 'access': 'rw', 'width': 32, 'count': 1, 'stride': 4, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'gfx_avcc': {'offset': 132, 'access': 'r', 'width': 32, 'count': 1, 'stride': 4, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'gfx_avdwc': {'offset': 140, 'access': 'r', 'width': 32, 'count': 1, 'stride': 4, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'map_addr': {'offset': 148, 'access': 'rw', 'width': 32, 'count': 1, 'stride': 4, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'nic': {'offset': 156, 'access': 'rw', 'width': 32, 'count': 1, 'stride': 4, 'space': None, 'reset': 'unknown', 'grade': 'established'}, 'xt_llp_log': {'offset': 164, 'access': 'r', 'width': 32, 'count': 1, 'stride': 4, 'space': None, 'reset': 'unknown', 'grade': 'established'}}
WORDS = {'MAP_RAM_ENTRY': {'width': 32, 'grade': 'established'}}
FIELDS = {'widget_id': {'revision': (31, 28), 'part': (27, 12), 'manufacturer': (11, 1)}, 'xt_stat': {'rec_cnt': (31, 24), 'tx_cnt': (23, 16), 'llp_maxretry': (8, 8), 'llp_seqnum_retry': (7, 7), 'llp_chkbit_retry': (6, 6), 'llp_size': (5, 5), 'pending': (4, 0)}, 'xt_ctrl': {'force_perr_guava_out': (28, 28), 'force_perr_guava_in': (27, 27), 'xtalk_classic_mode': (26, 26), 'dma_dest_id': (25, 22), 'guava_ena_par': (21, 21), 'clr_llp_stats': (20, 20), 'mapram_bad_par': (19, 19), 'mapram_ena_par': (18, 18), 'interrupt_ena': (17, 17), 'f_bad_pkt': (16, 16), 'llp_xbar_crd': (15, 12), 'clr_rllp_cnt': (11, 11), 'clr_tllp_cnt': (10, 10), 'sys_end': (9, 9), 'max_trans': (8, 4), 'widget_id': (3, 0)}, 'req_timeout': {}, 'intdest_upper': {'target_id': (19, 16), 'address_hi': (15, 0)}, 'intdest_lower': {}, 'xt_intrvec': {'xg_intr_vec': (25, 18), 'barrier_vec1': (17, 17), 'intr_vec1': (16, 9), 'barrier_vec0': (8, 8), 'intr_vec0': (7, 0)}, 'config': {'mapram_type': (7, 6), 'mapram_size': (5, 3), 'subsystem': (2, 0)}, 'err_stat': {'xtalk_write_full_input': (30, 30), 'guava_write_too_few': (29, 29), 'idma_response_bad_tnum': (28, 28), 'idma_response_size': (27, 27), 'odma_fifo_overflow': (26, 26), 'cmd_fifo_overflow': (25, 25), 'gfx_dword_credit_udf': (24, 24), 'gfx_dword_credit_ovf': (23, 23), 'gfx_cacheline_credit_udf': (22, 22), 'gfx_cacheline_credit_ovf': (21, 21), 'xtalk_rsp_credit_udf': (20, 20), 'xtalk_rsp_credit_ovf': (19, 19), 'xtalk_req_credit_udf': (18, 18), 'xtalk_req_credit_ovf': (17, 17), 'guava_bus_parity': (16, 16), 'guava_bus_data_parity': (15, 15), 'guava_bus_cmd_parity': (14, 14), 'mapram_invalid': (13, 13), 'mapram_parity': (12, 12), 'gfifo_overflow': (11, 11), 'xtalk_request': (10, 10), 'xtalk_response': (9, 9), 'xtalk_read_req_timeout': (8, 8), 'xtalk_bad_command': (7, 7), 'xtalk_address': (6, 6), 'guava_bad_interrupt': (5, 5), 'guava_bad_command': (4, 4), 'guava_valid_when_idle': (3, 3), 'guava_pio_cmd_ovf': (2, 2), 'guava_pio_data_ovf': (1, 1), 'guava_overlap': (0, 0)}, 'hi_lo_water': {'cmd_hiwater': (27, 22), 'cmd_lowater': (21, 16), 'odma_hiwater': (15, 8), 'odma_lowater': (7, 0)}, 'gfx_det': {'res_tnum': (5, 1), 'detach': (0, 0)}, 'gfx_avcc': {'cache_blocks': (11, 0)}, 'gfx_avdwc': {'dw_credits': (11, 0)}, 'map_addr': {'addr': (17, 0)}, 'nic': {'pulse': (19, 10), 'sample': (9, 2), 'done': (1, 1), 'rd_data': (0, 0)}, 'xt_llp_log': {'chkbit_err_cnt': (19, 10), 'seqnum_err_cnt': (9, 0)}, 'MAP_RAM_ENTRY': {'odd_parity': (31, 31), 'pagesize': (30, 29), 'invalid': (28, 28), 'ppn': (27, 0)}}
ENUMS = {'mapram_pagesize': {0: 'kb4', 1: 'kb16', 2: 'kb64', 3: 'mb1'}}
FIELD_ENUM = {'MAP_RAM_ENTRY.pagesize': 'mapram_pagesize'}
CONSTANTS = {'CLIENT_REGS': {'value': 8388608, 'count': 1, 'stride': 1}, 'CTRL_RESET_VALUE': {'value': 2359808, 'count': 1, 'stride': 1}, 'FC_CLIENT_REGS': {'value': 12582912, 'count': 1, 'stride': 1}, 'FC_GFX': {'value': 12648448, 'count': 1, 'stride': 1}, 'GFX_DET_TNUM': {'value': 17, 'count': 1, 'stride': 1}, 'MAP_RAM_BASE': {'value': 1048576, 'count': 1, 'stride': 1}, 'MAP_RAM_END': {'value': 2097152, 'count': 1, 'stride': 1}, 'MAP_RAM_INVALID_INIT': {'value': 268435456, 'count': 1, 'stride': 1}, 'ODMA_WATERMARKS_VALUE': {'value': 16192, 'count': 1, 'stride': 1}, 'TPORT_CTRL_BASE_TARGET_10': {'value': 44302848, 'count': 1, 'stride': 1}, 'TPORT_CTRL_BASE_TARGET_11': {'value': 48497152, 'count': 1, 'stride': 1}, 'TPORT_CTRL_BASE_TARGET_9': {'value': 40108544, 'count': 1, 'stride': 1}, 'TPORT_ERR_STAT_WRITE': {'value': 8388608, 'count': 1, 'stride': 1}, 'WIDGET_MFR': {'value': 682, 'count': 1, 'stride': 1}, 'WIDGET_PART': {'value': 49410, 'count': 1, 'stride': 1}}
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
