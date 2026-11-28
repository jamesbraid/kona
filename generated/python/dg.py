"""generated from devices/dg/registers.toml by defs-gen - do not edit, change the source
SPDX-License-Identifier: BSD-3-Clause
defs-gen 4
input sha256 781fda70c11d5a1d21ae0199e6358d3224b813d889cc66853234b69ec7000617
display generator display-bus map of the InfiniteReality pipe"""

UNIT = 'dg'
REGISTERS = {'dispmode': {'offset': 0, 'access': 'w', 'width': 32, 'count': 128, 'stride': 1, 'space': 'dg_bus', 'reset': 'unknown', 'grade': 'established'}, 'xmap_clock': {'offset': 6400, 'access': 'w', 'width': 32, 'count': 1, 'stride': 1, 'space': 'dg_bus', 'reset': 'unknown', 'grade': 'established'}}
WORDS = {'ATTACH_PROBE': {'width': 32, 'grade': 'established'}}
FIELDS = {'dispmode': {}, 'xmap_clock': {}, 'ATTACH_PROBE': {'board_code': (1, 0)}}
ENUMS = {}
FIELD_ENUM = {}
CONSTANTS = {'ARM_WINDOW': {'value': 6291456, 'count': 1, 'stride': 1}, 'ATTACH_PROBE_ADDR': {'value': 34816, 'count': 1, 'stride': 1}, 'ENC_BASE': {'value': 6144, 'count': 1, 'stride': 1}, 'GDAC_BASE': {'value': 4864, 'count': 1, 'stride': 1}, 'GDAC_EVEN_C0': {'value': 15, 'count': 1, 'stride': 1}, 'GDAC_EVEN_C1': {'value': 4, 'count': 1, 'stride': 1}, 'GDAC_EVEN_C2': {'value': 5, 'count': 1, 'stride': 1}, 'GDAC_ODD_C0': {'value': 23, 'count': 1, 'stride': 1}, 'GDAC_ODD_C1': {'value': 2, 'count': 1, 'stride': 1}, 'GDAC_ODD_C2': {'value': 3, 'count': 1, 'stride': 1}, 'GDAC_STRIDE': {'value': 256, 'count': 1, 'stride': 1}, 'VDAC_BASE': {'value': 2816, 'count': 1, 'stride': 1}, 'VDAC_STRIDE': {'value': 256, 'count': 1, 'stride': 1}, 'VOC_BASE': {'value': 512, 'count': 1, 'stride': 1}, 'VOC_STRIDE': {'value': 256, 'count': 1, 'stride': 1}, 'XMAP_BASE': {'value': 256, 'count': 1, 'stride': 1}, 'XMAP_CLOCK_ALT_ADDR': {'value': 32768, 'count': 1, 'stride': 1}}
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
