# XG: how the node PROM classifies the widget and reads its one-wire part

How the 6.5.30 IP27 node PROM turns the XG widget into a board record, what it does with the link credits, and how it reads the one-wire part at widget offset `+0x98`. The facts are **established** software expectations from shipped firmware: they say what the PROM does, not what a pipe does. The image is `ip27prom.payload.bin` (SHA-256 `c2c69bf3`, 908,752 bytes), the payload at image offset `0x1000` of `ip27prom.img` (SHA-256 `0dbd5d5f`). The load base `0x1fc00000` comes from that image layout. All addresses are PROM load addresses. The summary of the widget and its board type is in [README.md](README.md#widget-identity-and-board-type); this page holds the details.

## The part number picks the board type

**Established.** The classifier at `0x1fc4291c` gets the part number (widget ID bits 12 to 27) as its second argument. It stores the board-type byte at the board record's `+0x5`; the store is the delay slot of the call at `0x1fc42a08`, at `0x1fc42a0c`.

| Part | Type byte | Name copied into the record | Sites (part compare `beq`, type load `li`, name pointer `daddiu`) |
|---|---|---|---|
| `0xc102` (XG) | `0x51` | `kona` | `0x1fc4297c`, `0x1fc42b08`, `0x1fc42b30` |
| `0xc003` | `0x53` | `mgras` | `0x1fc42988`, `0x1fc4298c`, `0x1fc42a70` |
| `0xc013` | `0x54` | `odsy` | `0x1fc42994`, `0x1fc42998`, `0x1fc42ab4` |
| anything else | `0x50` | `unknown_gfx` | `0x1fc4299c` |

The `li` instructions that load the type are at `0x1fc4298c` (`0x53`), `0x1fc42998` (`0x54`), `0x1fc4299c` (`0x50`) and `0x1fc42b08` (`0x51`). `0x1fc429b4` is a name-pointer add, not a type store.

`0xc102` alone does not make a record. The branch first reads the aperture's `+0x64` word and needs its low three bits to be zero (`0x1fc42a30` to `0x1fc42a38`). A nonzero low field returns with no record.

**Established.** The walker that calls the classifier builds the part number at `0x1fc431d0` and `0x1fc431f0`, after a binary search over known parts. An unknown part prints `Unexpected widget part number` (`0x1fc729a8`). A graphics widget whose `+0x64` field is neither 0 nor 1 prints `Note: Found gfx widget with unknown subsystem` (`0x1fc72f20`).

**Established (negative result).** The manufacturer field (bits 1 to 11, `0x2aa` on this widget) is extracted for display only. No instruction immediate in the image is `0x2aa`, and the classifier never compares it. This is a scan of the image, not a single read.

**Inferred.** The IO6 PROM carries a name table for the board types, with `KONA`, `???` and `MARDIGRAS` at type `0x51`, `0x52` and `0x53`. The index is `((type >> 4) * 8) + (type & 0xf)`, which fits all sixteen populated slots against the published KLCONFIG values. The slot for `0x54` is empty, so an Odyssey board gets no name there. The fit is by reproduction, not by finding the indexing code.

**Published names.** The type values match the Linux KLCONFIG header: `KLTYPE_GFX` `0x50`, `KLTYPE_GFX_KONA` `0x51`, `KLTYPE_GFX_MGRA` `0x53`. Type `0x52` is unused there and `0x54` has no published name.

## The one-wire part is read after the type is fixed

**Established.** The NIC record is parsed, but it does not choose the type. The type byte is set from the part number before the read. The parsed text is copied into KLCONFIG memory afterwards, and it is inventory text.

Each family reads its one-wire register through the same reader `0x1fc41990`, at a different offset inside its aperture:

| Family | Offset | Site |
|---|---|---|
| KONA (subsystem 0) | `+0x98` | `0x1fc42b24` (`daddiu a0, a0, 0x98`) |
| KONA (subsystem 1) | `+0x98` | `0x1fc42bf0` |
| ODSY | `+0x10d8` | `0x1fc42aa8` |
| MGRAS | `+0x11098` | `0x1fc42a68` (the offset is built in a register) |

The record's field names (`;Name:`, `;Serial:`, `;Revision:`, `;Group:`, `;Capability:`, `;Variety:`, `;Laser:`) sit together at `0x1fc72620` to `0x1fc72678`. The failure texts `NIC:Not present on interface`, `NIC:CRC failure reading interface` and `NIC:Can't access part` follow them.

**Inferred.** The reader `0x1fc41990` is a one-wire access through an operations structure at `0xc00000001fc05bc8`, which this page does not trace further.

## The link-credit table

**Established.** The table has 14 records of 16 bytes at `0x1fcd9768` to `0x1fcd9848`. The fields are part, credits, mask and shift. The lookup is `0x1fc434d8`, which walks the records comparing the part.

| Part | Credits | Mask | Shift |
|---|---|---|---|
| `0xc101` | 4 | `0xe000` | 13 |
| `0xc002`, `0xd102`, `0xd112`, `0xd002` | 3 | `0xf000` | 12 |
| `0xc102` (XG), `0xc003`, `0xc013` | 4 | `0xf000` | 12 |
| `0x0000` (default), `0xd100`, `0xd000` | 4 | `0x7c0000` | 18 |
| `0xc104`, `0xc105` | 4 | `0xff000000` | 24 |
| `0xc202` | 2 | `0xff000000` | 24 |

Two consumers use it:

- `0x1fc43530` writes the credits into a register at `+0x10c` of the far side's per-port block (stride `0x40`), under the mask `0x7c0000` shifted by 18. On a miss it prints `WARNING: Using default link credit counts for UNKNOWN widget type` and uses 2.
- `0x1fc435bc` places the credit value into the widget's own `WIDGET_CONTROL` at `+0x24`, using the record's mask and shift.

The classifier first rewrites `+0x24` as `(old & ~0xf00f) | ((aperture >> 24) & 0xf) | 0x3000` (`0x1fc42944` to `0x1fc42980`). That plants 3 in bits 12 to 15, the field the table gives the XG. The store at `0x1fc42980` is in the delay slot of the `beq` at `0x1fc4297c`, so it runs on both branch paths.

A sibling function at `0x1fc42b64` also writes 3 into the field (`ori` at `0x1fc42b9c`, `sw` at `0x1fc42ba0`). Its two callers are `0x1fc4301c`, inside the routine at `0x1fc42d2c` that also calls the classifier (`0x1fc43048`), and `0x1fc50d4c` (**established**, a scan of the image for `jal` to both).

**Established.** For `0xc102` the table gives 4 and the classifier writes 3, both into bits 15-12 of the widget's own control word. The table's writer is the routine at `0x1fc435bc` (lookup called at `0x1fc4363c`, store at `0x1fc43694`): it rewrites those bits of the widget's `+0x24` with 4, or with 3 when the crossbar's own part is 0 and its revision below 3, the rule the kernel uses for its count N (`0x1fc43634`-`0x1fc436fc`). It is reached only through `0x1fc43fbc`, which acts for the crossbar's master Hub (`0x1fc43fe8`-`0x1fc43ffc`), from the crossbar credit set-up routine at `0x1fc56b9c`. That routine has two callers. `0x1fc4c4e8` is followed at once by `0x1fc4c4f4`, which calls the discovery routine `0x1fc50ad4` and so the classifier. `0x1fc591b8` is in `0x1fc58c3c`, called only from `0x1fc019cc` in the reset entry code; the local node's discovery call is at `0x1fc51788` in the main routine `0x1fc514c4`.

**Inferred.** The set-up therefore runs before discovery on both paths, and the classifier's 3 is what the PROM leaves in the widget's field. The 4 still reaches the crossbar's port register through `0x1fc43530`. The second path's order rests on the reset entry code running before the main routine, which is reached through a pointer (`0x1fcdd758`) and not a direct call. The IRIX 6.5.7 PROM source sets up a headless node's crossbar credits before its I/O discovery too; there the set-up writes only the crossbar's port registers.

## The one-wire reader at `+0x98`

**Established.** The accessor is `0x1fc05bc8`. It is reached through a function pointer at `0x1fc5df90`, which is why no disassembler names it. In full:

```
accessor(a0 = register, a1 = pulse width, a2 = sample offset, a3 = delay)
  sw(a0, (a1 << 10) | (a2 << 2))           ; 0x1fc05bd0 to 0x1fc05bdc
  do { s = lw(a0); } while ((s & 2) == 0)  ; 0x1fc05be4 to 0x1fc05bf0
  delay_us(a3)                             ; 0x1fc05bf4
  return s & 1                             ; 0x1fc05c00
```

The completion poll has no iteration cap, no deadline and no error exit. A widget whose bit 1 never sets spins there. The context initialiser issues the bus reset before anything else, so this is the first thing the reader does.

**Established.** A write starts one slot and rewrites the whole 32-bit register:

| Bits | Direction | Meaning |
|---|---|---|
| 19:10 | write | pulse width: how long the master holds the wire low |
| 9:2 | write | sample offset: how long after the pulse the master samples |
| 1 | read | completion |
| 0 | read | the level sampled in the slot just finished |

The slots the firmware issues:

| Slot | Pulse | Sample | Delay after | Word | Site |
|---|---|---|---|---|---|
| reset and presence | 520 | 65 | 500 | `0x82104` | `0x1fc1ad20` to `0x1fc1ad30` |
| write 1 | 6 | 110 | 0 | `0x19b8` | `0x1fc18ae8` to `0x1fc18af8` |
| write 0 | 80 | 30 | 0 | `0x14078` | `0x1fc18ae8` to `0x1fc18af8` |
| read | 6 | 13 | 100 | `0x1834` | `0x1fc1acec` to `0x1fc1ad08` |

**Inferred.** The pulse and sample fields are microseconds. The values fit a standard-speed reset and presence window and standard write slots, but nothing in the image names the unit.

**Established.** The command sequence, layered on the accessor:

1. `0x1fc41990` binds the accessor and calls `0x1fc3a980`.
2. `0x1fc3a980` clears the output buffer. The context built at `0x1fc3e054` gets a bus reset at `0x1fc1ad18`. A negative return ends the call.
3. `0x1fc1b180` is called in a loop, adding one device's description per pass, until it returns nonzero.
4. `0x1fc18b08` is the search. It resets the bus (code 4 when nobody answers) and, on a presence pulse, sends `SEARCH ROM` (`0xf0`, loaded at `0x1fc18b48` in the delay slot of the presence test and sent at `0x1fc18b60` through the byte writer `0x1fc3de5c`). For each identity bit it reads two bits (`0x1fc1acec`) and writes the direction bit (`0x1fc18ac8`), up to 64 (bound at `0x1fc18ba4`). The other `0xf0`, loaded at `0x1fc3e1b8` and sent at `0x1fc3e1bc`, is not a search: it is in the routine at `0x1fc3e07c`, which dispatches on the family byte of a found identity and, for families 0x08, 0x09, 0x0a, 0x89 and 0x91 (compares at `0x1fc3e160`-`0x1fc3e1b0`), sends `0xf0` and two zero bytes and then reads bytes with `0x1fc3ddf0`. **Inferred:** a memory read with a two-byte address, from the command shape.
5. `0x1fc3ded8` calls the search, then repacks the 64 bits it collected (one byte per bit, in the context from +32) into eight bytes, least significant bit first (64 iterations, `0x40` loaded at `0x1fc3df18`), and runs the CRC-8 over them (table at `0x1fcd9620`), returning 3 on a nonzero remainder.
6. To address one part, `MATCH ROM` (`0x55`) is sent, then the eight identity bytes from the stored record.
7. The search result picks one of seven handlers through a jump table (`sltiu` at `0x1fc1b1e4`). Family bytes `0x9` and `0xb` take the memory-read path at `0x1fc1b80c`. Identity bytes are printed as hex text six at a time by `0x1fc1b008`.

**Established.** Failures return numbered codes, and each layer above the accessor is bounded:

| Code | Meaning | Sites |
|---|---|---|
| 6 | null buffer | `0x1fc1b1a0`, `0x1fc3e12c` |
| 4 | no presence pulse | `0x1fc1ad80`, `0x1fc18b50`, `0x1fc3e0f4` |
| negative | search or byte-write failure, passed up | `0x1fc3df00`, `0x1fc3dea0` |

The reset treats a sampled 0 as presence and 1 as nobody home (`0x1fc1ad70`). An undriven wire reads 1, so a widget with no part attached takes the no-presence return. The messages `nic_eaddr: Called with NULL eaddr!`, `nic_eaddr: No presence pulse from NIC` and `nic_eaddr: (check for an empty NIC socket)` sit at `0x1fc724f0`, `0x1fc72518` and `0x1fc72540`.

**Established.** The completion poll on bit 1 is the only unbounded wait in the stack.

**Established.** The same reader serves the BaseIO Bridge's one-wire part one layer down, so everything from `0x1fc3a980` down is shared. This PROM has three accessors with the same register layout, and they differ in access width and the pointer that binds them:

| Accessor | Access | Pointer at |
|---|---|---|
| `0x1fc05bc8` | 32-bit `sw`/`lw` (used for the graphics widget) | `0x1fc5df90` |
| `0x1fc05b54` | 64-bit `sd`/`ld`, keeps other bits through `0x1fc5a908` | `0x1fcdd688` |
| `0x1fc0671c` | 64-bit `sd`/`ld`, same shape as the one above | `0x1fcdd718` |

**Unknown.** Which family byte an XG presents. The firmware dispatches on it, and an XG's value is not in any shipped software held here. *What would settle it:* the family code a published `gfxinfo -vv` print gives for a pipe's records ([README](README.md#serial-number-records-on-the-one-wire-port)), or a read of the part's ROM on a pipe.

## What the PROM needs to make a pipe's record

Aliases: KLCONFIG record for a pipe, IP35 PROM 6.210, no I/O brick, pipe on a crossbar port, NIC and machine id.

**Established** for the IRIX 6.5.7 node PROM's graphics discovery (the IP27 source; a stand-alone read of the driver): for a widget with part 0xc102 it rewrites the widget control word (widget id plus crossbar credit field 3), requires the subsystem field at 0x64 to be 0, reads the board's one-wire record at widget offset 0x98 as inventory text, and records a graphics node of type 0x51. Nothing else about the widget is checked: no router, no I/O brick above it (the source has a comment for a widget with no crossbar bridge), and the one-wire text is never compared with the machine id. **Inferred** for the IP35 PROM 6.210, which we hold only as a binary: it applies the same two tests (part, subsystem) at the classifier addresses above, so a pipe on a crossbar port with no I/O brick gets a record as long as the widget answers those reads. Not settled: whether 6.210 refuses a graphics widget on a port that has no bridge between it and the router, which the IP35 source we do not hold would decide.
