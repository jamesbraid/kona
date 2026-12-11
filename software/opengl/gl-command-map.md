# GL entry point to command word map

[gl-command-map.tsv](gl-command-map.tsv) gives one row per public GL entry stub in the N32 `libGLcore.so` of IRIX 6.5.30m (`usr/gfx/arch/IP27KONA32/libGLcore.so`). Each row names the sender that the immediate-mode dispatch table holds for that entry, and the words the sender stores to the command port (absolute 0x4000), with the token where one is established. [retools/tools/kona/gl_command_map.py](../../retools/tools/kona/gl_command_map.py) produces the table from the binary. The o32 and 64-bit builds and the IP35 builds were not read.

## The chain

1. **Established.** An entry stub is `lw $t9,OFF($zero)`, `jr $t9` and a delay-slot nop; The stub at 0xda78494 is 12 bytes. It loads the absolute word at OFF. Some stubs are longer (the one at 0xda784a0 is 20 bytes) but load their slot the same way.
2. For the base: in `MakeCurrentRead` the copy loop writes each saved word to the global table at `$a1 + offset`, with `$a1` set to 4176. The offsets of the 505 stubs give table indexes 0 to 469 under that base (470 distinct slots, since aliases share one). The sender name contains the entry name in 451 rows, and the rest are aliases, unimplemented stubs and list-mode routines.
3. **Established.** `__glkonim_dispatchState` is 1888 bytes at 0xda81298 in `.data`, 472 words. Each word holds the address of a sender, and the names agree with the entry names in the rows above.
4. From `MakeCurrentRead`: the code copies `__glkonim_dispatchState` into the context at +8032, and on a second path copies the context's saved table (+8032) into the global table at 4176 and stores 4176 at context +6132. By inference, the global table holds the immediate table while a context is in immediate mode. The rest of the function, which chooses between the two paths, was not read whole.
5. **Established** for each row, from the sender's fact sheet: every store to 0x4000 in address order, with its value.

## Grades

- **established**: the sender body has no conditional branch, no register jump other than the return, and no call before its last command-port store. The first command-port store is a constant, or an expression that ends in a constant byte, which gives the token.
- **inferred**: as above, but a branch or call comes before a store, so the stored words depend on the path. The row lists every store, not one token.
- **located**: the sender stores no command word (unimplemented stubs and error-only senders, which call `__glSetError`), or it sends through a helper the table does not follow, or its first store is not a constant.

Counts at this revision: 505 entries, 199 established, 102 inferred, 204 located.

## Hand readings

The fact sheet did not evaluate the masked byte words of three senders, so each body was read from `objdump -d` and the rows were filled in by hand:

- `__glkonim_Color3b`: token 0x061 (`ori v0,v0,0x61` before the first store).
- `__glkonim_Color4b`: token 0x069.
- `__glkonim_Normal3b`: token 0x076.

`__glkonim_Begin` stores KONA_HP_BEGIN_POINTS (0x057) plus the mode in `a0`, the same as the GE.h macro `KONA_HP_BEGIN`, for modes 0 to 9 (`sltiu` against 10). Other modes branch to an error path that stores 0xe4 and 0x500, so the row is inferred.

## Limits

- The list-compile senders in the GL front end extended list compile assembly unit (`__glce_*`) write their own addresses into the global table, so the immediate map applies only while the immediate table is installed. Entries inside a display list do not follow it.
- Path-dependent rows list all their stores. For example, `__glkonim_TexEnvf` at 0xda663b0 sends 0xe4 (HP_SETERROR) with payload 0x500 when the target is not 0x2300 or the parameter name is not 0x2200, and 0x011 (HP_TEXENVF) otherwise.
- Located senders include the texture, pixel and transform senders that send through helpers. The helpers were not followed.
- Some located senders make an indirect call through a context pointer (the eval-coordinate and eval-point senders, for example). The row says indirect call; the target was not followed.
- The rectangle senders store KONA_HP_BEGIN_RECT (0x003), then a count word, then four vertex calls, then END. The count is the number of command words that follow it: the four vertices and the END send 22 words for double (4 x 5 + 2), 14 for float and int (4 x 3 + 2) and 10 for short (4 x 2 + 2), where `Vertex2d`, `Vertex2f` and `Vertex2s` send 5, 3 and 2. Those count values are also the numbers of KONA_HP_TEXBIND, KONA_HP_TEXPARAMETERI and KONA_HP_LIGHTMODELI, so read the words by position, not by name.
- Token names are the `KONA_HP_*` names in [GE.h](../../devices/ge/GE.h). A name is the first one listed for the value.

## Which entry points the host refuses between Begin and End

The shipped library has no mask of entry points. The dispatch state is the 472 sender pointers above and nothing else. `__glBeginDispatchOverride` (0x0d9cc330, `so_context.s`) copies that whole table from the global slots at 4176 into the context at +8032 and, when the context word at +4988 is zero, points the context's active-table word (+6132) at the copy; `__glEndDispatchOverride` points it back at 4176. It removes no entry. **Established** (both routines read in full). What the library does instead is per sender: a sender that is not valid between `glBegin` and `glEnd` loads the in-Begin flag at absolute address 0x1018 (4120), which `__glkonim_Begin` sets to 1 and `__glkonim_End` clears, and raises error 0x502 (or returns 0) when it is 1 (`__glkonim_GetError` 0x0d959560, `__glim_GetString` 0x0d9df610, `__glkonim_ClearAccum` 0x0d95d770 and the shared prologue of the `glGet` family at 0x0d9586c0, all read in full). A sender with no such test sends its words and leaves the decision to the pipe, which keeps a begin and end state of its own (saved with the context at a switch, [x-tokens-and-gl-contexts.md](../../platforms/ir/x-tokens-and-gl-contexts.md#two-gl-contexts-back-to-back)); `__glkonim_Clear` (0x0d94f880) is two stores and a return.

[tools/gl_entry_classes.py](../../tools/gl_entry_classes.py) walks the code each sender reaches (branches, fall-through and direct calls three deep) and writes [gl-entry-classes.tsv](gl-entry-classes.tsv), one row per entry stub: whether the code loads the flag, whether it stores to the command port, whether it reaches the pipe read-back routines (`__glkon_get_special`, `__glkona_wait_rdata`), and whether an indirect call was left unfollowed. Counts for the 505 entry stubs: 177 load the flag (74 of them send tokens, 25 read the pipe, 78 are host-only); 236 do not load it and send tokens; 92 load nothing in the code that was followed but make an indirect call (72 host-only, 20 sending tokens), so their grade is **inferred** and the table marks them `no-test-seen-indirect-call`. The first two groups are **established** for the senders read, the third is **inferred**.

The entry points a Windows driver asked about do not fall in one class:

| Entry point | Between Begin and End | Sends tokens | Basis |
|---|---|---|---|
| `glGetError` | refused: error 0x502, returns 0 | outside Begin, token 62 (0x3e) with the filler word 0xdbdbdbdb through `__glkon_get_special`, then waits for the word the pipe returns | `__glkonim_GetError` 0x0d959560, established |
| `glGetString` | refused: error 0x502, returns 0 | none: the four names 0x1f00-0x1f03 return strings the context holds (+3572, +3576, +3580, +3584), any other name raises 0x500 | `__glim_GetString` 0x0d9df610, established |
| `glGetIntegerv` | refused through the shared prologue | for some names: a descriptor table (0x0da82b10, one eight-byte row per name from 0xb00) marks each name as invalid (error 0x500), a constant, a context field or a pipe read, and a pipe read sends token 0x4c with the name and waits | `__glkonim_GetIntegerv` 0x0d959330, established for the structure; which names are reads is not tabulated here |
| packed colour forms (`glColor3b`, `glColor3ub`, `glColor4ub` and their vector forms) | allowed: no flag test | yes: one token word whose bits 31:16 carry the first two bytes (token 0x61, 0x66, 0x69, 0x6e), and one more word with the remaining bytes in bits 31:24 | `__glkonim_Color3ub` 0x0da65290 and the rows of the TSV, established |

So of the four, only the packed colour forms are accepted between Begin and End; the three `Get` calls are refused there, and `glGetError` and some `glGetIntegerv` names are encoded as pipe reads rather than answered by the host. The 236 senders that test nothing and send tokens are the vertex and attribute calls (`glVertex*`, `glColor*`, `glNormal*`, `glTexCoord*`, `glIndex*`, `glEdgeFlag*`, `glRasterPos*`, `glBegin`, `glEnd`) and 117 state setters (fog, light, material, matrix, viewport, blend, depth, stencil, `glClear`, `glFlush` and the like), which leave a call between Begin and End to the pipe.
