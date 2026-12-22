# kona

Notes on SGI InfiniteReality (KONA), the graphics pipe in the Onyx2 and Onyx 3000, and the IRIX code that
drives it.

InfiniteReality is SGI's high-end 3D graphics system, introduced in 1996 for the Onyx and built through 2005. This
repository covers the generations that run on the Onyx2 and Onyx 3000: InfiniteReality2 (Onyx2), InfiniteReality2E and
InfiniteReality3 (rack Onyx2 and Onyx 3000) and InfiniteReality4 (Onyx 350). A pipe is one geometry board
(GE), one, two or four raster manager boards (RM, with texture memory on the RM or a separate TM board) and one display
generator board (DG). IRIX calls the pipe KONA in file and module names.

| Block | Public name | What it does | Name source and rating |
|---|---|---|---|
| XG | Xtalk widget | The pipe's connection to the host crossbar, over the Crosstown/Ktown cable | kernel driver; established |
| HIP | Host Interface Processor | Receives the command stream by programmed I/O or DMA, routes tokens, runs display-list DMA and returns readback. An ARM-architecture core (established, disassembled firmware) runs the firmware | Kilgard paper uses the shipped name; established (published) |
| ged | Transform Engine Distributor (TED) | Maps command tokens to engine microcode and hands work to the least busy engine | Kilgard paper; the shipped name differs, so the pairing is inferred |
| ge | Transform Engine (TE) in the paper, Geometry Engine in the board names (GE12, GE14, GE16) | Microcoded floating-point engines: transform, lighting, clipping, pixel-path stages. One to four per GE board | Kilgard paper; pairing inferred |
| bef | Back End FIFO (BEF) | Reorders the engines' output into one stream for the raster boards; the shipped chip also keeps the register shadow used for context switches (inferred) | Kilgard paper uses the shipped name; established (published) |
| pg | Pixel Generator (PG) | Scan conversion, colour and depth interpolation, antialiasing coverage | Kilgard paper; established (published) |
| tg | Texture Generator (TG) | Per-fragment texture coordinates, broadcast to the texture memory chips | Kilgard paper; established (published) |
| tm | Texture Memory (TM) ASIC | Texel lookup in its SDRAMs; eight per RM | Kilgard paper; established (published) |
| tf | Texture Fragment (TF) ASIC | Texture filtering, texture environment, fog and the alpha test; four per RM | Kilgard paper; established (published) |
| imp | Image Memory Processor (IMP) | Owns the frame buffer; blending, stencil, depth and accumulation | Kilgard paper; established (published) |
| voc | Video Output Channel (VOC) ASIC | Requests pixels from the IMPs for each video output | Kilgard paper; established (published) |
| xmap, dac | XMAP and DAC are the shipped names | Four chips de-interleave the pixel streams and add the cursor; the DACs then drive the video outputs | shipped software; the paper describes the same stage without names |

Sources: Kilgard, "Realizing OpenGL: Two Implementations of One Architecture" (Graphics Hardware 1997) uses the same
chip names as the IRIX netlists and firmware for the raster side, and Montrym et al., "InfiniteReality: A Real-Time
Graphics System" (SIGGRAPH 97) describes the first-generation boards under other chip names (scan converter, texel
address calculator and so on). Both are copied under [references/documents/](references/documents/README.md). The
second paper's names are matched to ours by role only; [devices/rm](devices/rm/README.md) rates each pairing.

It's all read from IRIX 6.5.30 on an Onyx2 with one InfiniteReality2 pipe, plus SGI's manuals and published
papers. No IR3 or IR4 binaries are held yet. Every fact notes the binary and offset it came from and whether
it's established, inferred or unknown.

## What's covered

- **Host commands:** the tokens the host sends to the pipe, and which GL calls send them.
- **Host interface and Xtalk widget:** registers and DMA. Some of the port internals are still unknown.
- **Geometry engines and ARM firmware:** the ARM image is fully disassembled and the engine word decoded. Most
  engine labels are only located so far.
- **Raster and texture boards:** the register set and bus words. The chip arithmetic and memory maps aren't
  known.
- **Display:** VOC, XMAP, DAC and cursor.
- **IRIX:** every ioctl, and about a quarter of the driver and library functions.

Chip pages are under [devices/](devices/README.md), the IRIX side under [software/](software/README.md).
Open questions are in [questions/](questions/README.md).

## How a command reaches the screen

The detail is in [platforms/ir/architecture.md](platforms/ir/architecture.md).

<!-- Question: where does a host command go on its way to the screen, and which
boundaries are documented? Evidence: platforms/ir/architecture.md section 1 and
the chip lists it cites (devices/rm/README.md, devices/hip/README.md,
devices/dg/README.md). -->
```mermaid
flowchart LR
  host["host crossbar"] -- "Crosstown/Ktown cable, 800 MB/s each way" --> XG
  subgraph GE["geometry board"]
    XG["XG: Xtalk widget"] --- HIP["HIP: host interface"]
    HIP --> ARM["ARM CPU"]
    HIP -- "routed tokens" --> GED["distributor"]
    ARM -- "operands + handler to port 0x8c0" --> GEs["geometry engines"]
    GED --> GEs
    GEs --> BEF["BEF: back-end chip"]
  end
  subgraph RM["raster and texture boards"]
    pg["pg: pixel generator"] -- "80-bit" --> tf["tf: filter"]
    pg --> tg["tg: texture generator"] --> tf
    tg -- "2 x 73-bit" --> tm["tm: texture memory"] -- "16-bit" --> tf
    tf -- "5 x 16-bit" --> imp["imp: image processor"] -- "20-bit return" --> tf
  end
  BEF -- "raster bus: 64-bit word + 2-bit mode" --> RM
  imp -- "160-wire video bus to 4 XMAP chips" --> DG["display board"]
  HIP -- "video-controller bus, 8-bit" --> DG
```

The names pg, tg, tf, tm and imp come from the shipped netlists and match Kilgard's paper, which expands them as in
the table. No binary writes the expansions out, and the register-prefix to chip pairings are inferred
([devices/rm/](devices/rm/README.md)).

## Using it

The headers and the crate live in [generated/](generated/). Don't edit them; they're built from the
TOML under `devices/` and `formats/`.

To run the checks yourself:

```sh
git clone https://github.com/jamesbraid/kona && cd kona
tools/setup-clone.sh --root /path/to/your/irix/files
retools/tools/re-run retools/tools/defs/ci-check
```

You'll need Podman, git, python3 and your own IRIX files. [references/irix-files.md](references/irix-files.md) lists
which ones.

## How far along

The tokens and ioctls are done. Most of the functions aren't. The open questions are in [questions/](questions/README.md).
If you spot a mistake or have a manual we don't, [open an issue](https://github.com/jamesbraid/kona/issues).

<!-- re-status:begin -->
<!-- Generated by `retools/tools/inventory.py status`. Do not edit. -->
## Reverse-engineering status

Done is a role written, graded and cited; Partial is located but not yet explained; To do is named or not yet mentioned. Rows the binaries have, matched against this repository's pages ([definitions](generated/inventory/README.md)). Functions count distinct routines: copies with the same name and identical code count once and are Done when any copy is; Copies counts every function row, with the Done ones in brackets.

| Table | Rows | To do | Partial | Done | % Done | Copies |
|---|---:|---:|---:|---:|---:|---:|
| binaries | 655 | 59 | 127 | 469 | 71.6 | - |
| functions | 34795 | 2218 | 22823 | 9754 | 28.0 | 54669 (18663) |
| mmio | 53 | 0 | 0 | 53 | 100.0 | - |
| tokens | 617 | 0 | 0 | 617 | 100.0 | - |
| ioctls | 55 | 0 | 1 | 54 | 98.2 | - |
| ucode | 4411 | 0 | 1444 | 2967 | 67.3 | - |
| spec-registers | 242 | 0 | 0 | 242 | 100.0 | - |

Checklist key `8bd96fd2c8ff` (655 files in scope); cross-workspace check: crime c7dde701b41d, odsy ce5b83267575.
<!-- re-status:end -->

## License

[BSD 3-Clause](LICENSE). The `retools/` scripts started life as gr4's and keep its notice. No SGI binaries in
here; bring your own.

## Credits

James Braid, plus a lot of Claude and Codex reading MIPS and ARM disassembly so I didn't have to.

Thanks to -

* Dominik Behr ([@techomancer](https://github.com/techomancer)) for [gr2](https://github.com/techomancer/gr2)
  and [gr4](https://github.com/techomancer/gr4), where the layout and working style come from
* John Montrym and the rest of the InfiniteReality team, whose SIGGRAPH 97 paper lays out the
  whole pipe
* Everyone keeping SGI manuals, `hinv` dumps and IRIX media online
