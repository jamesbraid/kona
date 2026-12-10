"""generated from formats/ucode/format.toml by defs-gen - do not edit, change the source
SPDX-License-Identifier: BSD-3-Clause
defs-gen 5
input sha256 67f00b40dbf7adf8fddb2c308a732b9052cd36aef0a0846621fa5d7f36a77a6f
microcode file headers and the host load of the pipe's ARM memory"""

UNIT = 'ucode'
REGISTERS = {}
WORDS = {'CONTAINER_WORD0': {'width': 32, 'grade': 'established'}, 'DIRECTORY_FLAGS': {'width': 32, 'grade': 'established'}}
FIELDS = {'CONTAINER_WORD0': {'tag': (31, 16), 'version': (15, 0)}, 'DIRECTORY_FLAGS': {'leather': (5, 5)}}
ENUMS = {}
FIELD_ENUM = {}
CONSTANTS = {'AIF_HEADER_BYTES': {'value': 128, 'count': 1, 'stride': 1}, 'AIF_RO_LOAD_BIAS': {'value': 4160749568, 'count': 1, 'stride': 1}, 'AIF_WORD_DEBUG_SIZE': {'value': 7, 'count': 1, 'stride': 1}, 'AIF_WORD_ENTRY_OFFSET': {'value': 3, 'count': 1, 'stride': 1}, 'AIF_WORD_IMAGE_BASE': {'value': 10, 'count': 1, 'stride': 1}, 'AIF_WORD_RO_SIZE': {'value': 5, 'count': 1, 'stride': 1}, 'AIF_WORD_RW_BASE': {'value': 13, 'count': 1, 'stride': 1}, 'AIF_WORD_RW_SIZE': {'value': 6, 'count': 1, 'stride': 1}, 'AIF_WORD_ZERO_SIZE': {'value': 8, 'count': 1, 'stride': 1}, 'CHUNK_HEADER_BYTES': {'value': 8, 'count': 1, 'stride': 1}, 'CONTAINER_CODE_OFFSET_WORD': {'value': 3, 'count': 1, 'stride': 1}, 'CONTAINER_HEADER_BYTES': {'value': 44, 'count': 1, 'stride': 1}, 'DIRECTORY_BYTES': {'value': 224, 'count': 1, 'stride': 1}, 'DIRECTORY_FLAGS_DEFAULT': {'value': 130, 'count': 1, 'stride': 1}, 'DIRECTORY_OCCMASK_DEFAULT': {'value': 15, 'count': 1, 'stride': 1}, 'DIRECTORY_RECORDS_MAX': {'value': 10, 'count': 1, 'stride': 1}, 'LOAD_ARM_ICU_CTRL': {'value': 2097232, 'count': 1, 'stride': 1}, 'LOAD_DIRECTORY_ARM_ADDR': {'value': 67720152, 'count': 1, 'stride': 1}, 'LOAD_END_ARM_ADDR': {'value': 68478512, 'count': 1, 'stride': 1}, 'LOAD_GEIF_ARM_ADDR': {'value': 67720376, 'count': 1, 'stride': 1}, 'LOAD_ORDER_ARM1': {'value': 1, 'count': 1, 'stride': 1}, 'LOAD_ORDER_GE11': {'value': 4, 'count': 1, 'stride': 1}, 'LOAD_ORDER_GED1B': {'value': 3, 'count': 1, 'stride': 1}, 'LOAD_ORDER_GEIF': {'value': 2, 'count': 1, 'stride': 1}, 'LOAD_RO_ARM_ADDR': {'value': 67108864, 'count': 1, 'stride': 1}, 'LOAD_RW_ARM_ADDR': {'value': 67371616, 'count': 1, 'stride': 1}, 'LOAD_TFIFO_HI': {'value': 5, 'count': 1, 'stride': 1}, 'LOAD_VERIFY_RETRIES': {'value': 4, 'count': 1, 'stride': 1}, 'LOAD_ZERO_ARM_ADDR': {'value': 67534556, 'count': 1, 'stride': 1}, 'TAG_DIAG_ENGINE': {'value': 17808, 'count': 1, 'stride': 1}, 'TAG_DISTRIBUTOR': {'value': 17809, 'count': 1, 'stride': 1}, 'TAG_ENGINE': {'value': 17811, 'count': 1, 'stride': 1}, 'TAG_SLOT_TABLE': {'value': 17810, 'count': 1, 'stride': 1}}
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
