# Curve quantiser (`getS2p7`): the clamp and the halving

Scope: the routine in the N32 build of the client library `libGLcore` (IP27KONA32) that turns one detail or sharpen curve sample into a 10-bit code for token 0x17e. Settled by disassembling the shipped binary. No vendor source was read. Addresses are virtual addresses in that build.

Not re-checked here: the IP27KONA and IP27KONA64 builds that [rm page](README.md) also cites, and the sign and sample grid of the curve (both stay as the command-table row has them).

## Answer

The clamp is asymmetric, -1024 to 1023, and the routine halves the value while it lies outside -128 to 127, counting the halvings. [The command-table row](../../formats/token/command-table.md) and [verify-corrections.md](../../formats/token/verify-corrections.md) carry the same reading.

## Evidence

Each address below is an instruction in the N32 build. "Established" means read directly from the listing and the literal bytes.

Constants (established):

- 0x0d9650d0 `lwc1` loads a single-precision constant at gp-0x3f84. With gp = 0x0da90fd8 (the ELF `MIPS_GP_VALUE`) the literal is at 0x0da8d054; its bytes are 0x44000000, which is 512.0.
- 0x0d9650d8 `ldc1` loads a double-precision constant at gp-0x3d90, which is 0x0da8d248. Its bytes are 0x4000000000000000, which is 2.0.

Sample to integer (established):

- 0x0d9650d4 `mul.s`: v x 512.0 in single precision, before the add.
- 0x0d9650dc `cvt.d.s` and 0x0d9650e0 `add.d`: widen the product and add 2.0 in double precision.
- 0x0d9650e4 `trunc.w.d` and 0x0d9650e8 `mfc1`: truncate toward zero to a 32-bit integer.
- 0x0d9650ec `sra`: arithmetic shift right by two, giving n.

Clamp to -1024..1023 (established):

- 0x0d9650f0 tests n < 1024. 0x0d9650f4 preloads -1024. 0x0d9650f8 branches to 0x0d965138 when n < 1024; the fall-through at 0x0d965100 sets 1023 for n >= 1024.
- The lower bound is applied at 0x0d965138 with `movz`, using the flag from the delay slot at 0x0d9650fc (n < -1024). n is kept when it is at least -1024, and -1024 stands otherwise.

Halving loop (established, and it exists):

- 0x0d965104 zeroes the halving count. The loop body is 0x0d965110 (`sra` by one), with the count increment at 0x0d96511c in the delay slot of the branch at 0x0d965118. The count therefore rises once per halving.
- The loop repeats while the value is at least 128 (0x0d965114 to 0x0d965118) and while it is below -128 (0x0d965120 to 0x0d965124). It stops once the value is in -128..127.
- A value already in -128..127 at entry skips the loop with count 0 (0x0d96513c to 0x0d965148).

Output encoding (established):

- 0x0d96512c and 0x0d965130 shift the low mantissa byte left two. 0x0d965134 ORs in the count. The in-range path at 0x0d965150 to 0x0d965154 returns the same encoding with count 0.
- Result: code = count | ((n & 0xff) << 2), with count in 0..3 and n in -128..127, so the represented value is n x 2^count / 128.

Worked values, by hand from the listing (not run):

| input v | n after clamp | halvings | code | value |
|---|---|---|---|---|
| 8.0 | 1023 | 3 | 0x1ff | 7.9375 |
| 2.0 | 256 | 2 | 0x102 | 2.0 |
| -2.0 | -256 | 1 | 0x201 | -2.0 |
| -8.0 | -1024 | 3 | 0x203 | -8.0 |
