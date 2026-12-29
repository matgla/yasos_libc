# Module dependency graph: what depends on what (2026-11-30)

> **Update 2026-11-30 (tinycc feat/yasc-module-autobuild):** imports below a
> module's export block are the bodies' own, so `stdlib` → `unistd` →
> `syscalls` → `stdlib` builds once each edge that only bodies need sits below
> its block (done here for stdlib, unistd, syscalls' `<stdlib.h>`, stdio,
> signal, poll, dl, mkstemp, sys.mman; byteswap, mntent and stdio.scanf keep
> the import their exports need above it). `scripts/module_order.sh` and the
> rounds are gone: a compile builds the interfaces it imports. What still fails
> is the stdlib port itself: `include/stdlib.h` is deleted and the `stdlib`
> module exports neither the allocators (defined in malloc.yc, not a module)
> nor RAND_MAX/EXIT_*/alloca -- option 1 below (a private allocator module) is
> the way to give them a home. The tables below describe the state before.
>
> **Update 2026-11-30, later:** the allocator has its home: `stdlib/malloc.yc`
> is the `stdlib.malloc` part (malloc, free, calloc, realloc, reallocarray,
> posix_memalign, aligned_alloc public; memalign, malloc_usable_size, the vfork
> hooks, `__malloc_stats` and `__malloc_map_flags` private), re-exported by name
> by `stdlib.yc`; RAND_MAX, EXIT_* and alloca come from the parts' C header
> blocks. A test that needs the allocator's internals still #includes the file,
> with `MALLOC_INCLUDED_AS_SOURCE` defined: then it is no module.

Generated from the tree, not from memory. Regenerate it with:

```sh
cd libs/libc
TCC=$(ls -t ../../apps/yascc/bin/armv8m-yasc ../../apps/yascc/armv8m-yasc | head -1)
python3 scripts/module_graph.py "$TCC" --flags "-nostdinc -Iinclude -I../../source/sys/include -I../../apps/yascc/include" \
        $(grep -l '^module ' *.yc */*.yc | sed 's/:.*//')
```

`--dot` and `--mermaid` print the same graph as a diagram. The flags are the
Makefile's include paths: `scripts/module_graph.py` asks tcc for `-fmodule-deps`
per source, and tcc stops at an `#include` it cannot find, so without them the
edges behind that include are missing (this is the same caveat `scripts/module_order.sh`
documents). The script adds what tcc does not print: an `#include <h.h>` whose
header a module named `h` owns is an edge too — that header carries
`#pragma yasc import h`, so the include *is* an import once the header exists.
Commented-out `import`s and `#include`s are listed separately, as what was
worked around.

## The graph (2026-11-30, this checkout)

`imports` is what the source writes; `headers` is what it gets through an
`#include` of another module's C header. Both are ordering edges: a module's
generated header `#include`s its imports' headers, so a consumer of a header
needs those modules built first.

| module | imports | through headers |
| --- | --- | --- |
| byteswap | stdint | |
| dl | stdio | errno |
| errno | | |
| fcntl | | |
| math_runtime | | |
| mkstemp | unistd | errno, fcntl, **stdlib** |
| mntent | errno, stdio | **stdlib** |
| netdb | | |
| poll | syscalls | |
| qsort | | **stdlib** |
| rand | | **stdlib** |
| reallocarray | | errno, stdint, **stdlib** |
| semaphore | | errno |
| signal | errno, syscalls | |
| stdint | | |
| stdio | stdio.file, stdio.scanf, errno, unistd | |
| stdio.file | | |
| stdio.scanf | stdio.file, unistd | **stdlib** |
| stdlib | stdio | errno (unistd: commented out) |
| strftime | | fcntl, stdio, **stdlib** |
| string_safe | | |
| sys.mman | syscalls | |
| syscalls (private) | | errno, fcntl, stdint, **stdlib** |
| unistd | errno, syscalls | (signal, stdlib: commented out) |

Everything else has no module edges. The leaf edges into `stdlib` (qsort, rand,
reallocarray, mkstemp, mntent, strftime, stdio.scanf) are fine: nothing in
`stdlib`'s own cone points back at them.

## The cycle

Three elementary cycles, all through `stdlib`:

```
stdio  -> stdio.scanf -> stdlib -> stdio
stdio  -> unistd      -> syscalls -> stdlib -> stdio
stdio  -> stdio.scanf -> unistd -> syscalls -> stdlib -> stdio
```

Each edge and why it exists:

| edge | written at | what it is for |
| --- | --- | --- |
| `stdlib` → `stdio` | `stdlib.yc:10` `import stdio *;` | `system()` needs `system`'s own stdout, `__libc_finalize_and_exit` closes streams |
| `stdio` → `stdio.scanf` | `stdio.yc` `export { import stdio.scanf *; ... }` | the umbrella re-exports its parts (same for `stdio.file`) |
| `stdio.scanf` → `stdlib` | `stdio/scanf.yc:22` `#include <stdlib.h>` | its input buffer: `fp->ibuf = unsafe(malloc(BUFSIZ))`, `stdio/scanf.yc:49` |
| `stdio` → `unistd` | `stdio.yc:21` `import unistd: rmdir;` | `remove()` falls back to `rmdir` after `unlinkat`, `stdio.yc:114` |
| `unistd` → `syscalls` | `unistd.yc:23` `import syscalls: kill;` | `alarm`/`vfork` glue asks the kernel |
| `syscalls` → `stdlib` | `syscalls.yc:44` `#include <stdlib.h>` | `realpath`'s allocating branch: `malloc`/`free`, `syscalls.yc:231`/`237` |

So the back edges into `stdlib` are all one thing — **the allocator** — and the
forward edges go down into the syscall layer. C put `malloc` in `<stdlib.h>`,
and `<stdlib.h>` is also the home of `abort`, `atof`, `atexit`, `environ`
glue: the umbrella mixes the layer everything below needs with the layer above
it. That is what makes the graph circular, not any one file.

The same reason appears as commented-out edges, which are the work-arounds this
checkout carries instead of a fix:

- `stdlib.yc:8` `// import unistd *;` — wanted for `environ` (`setenv`,
  `stdlib.yc:133`..`225`); `environ` is declared in `<unistd.h>`.
- `unistd.yc:12` `// #include <stdlib.h>` — `abort()` is defined here
  (`unistd.yc:175`) but declared in `<stdlib.h>`.
- `syscalls.yc:46`/`47` `// #include <unistd.h>`, `// #include <sys/mman.h>` and
  `sys.mman` ↔ `syscalls` — the same shape one layer down.

Restoring any of them adds another cycle (`stdlib → unistd → syscalls → stdlib`,
`sys.mman → syscalls → sys.mman`).

## What is broken right now

`include/stdlib.h` and `include/yasc/stdlib.h` are deleted in this checkout, so
the eight sources that `#include <stdlib.h>` cannot compile at all — `make -s
module-headers` reports them as `skip-module: … unresolved imports`:

```
mkstemp, mntent, qsort, rand, reallocarray, stdio.scanf, strftime, syscalls
(and through them: poll, signal, sys.mman, unistd, stdio, dl, stdlib)
```

`make -s module-sources` still prints an order: `module_order.sh` orders on the
`import` edges only, and those alone are acyclic. The header edges are what the
build then trips on, so ordering is not enough here — the cycle is real.

## Breaking it

The cycles share one cut: nothing below `stdlib` may need `stdlib`. Options,
best first:

1. **Split the allocator into a lower layer.** A private module for the
   allocators (`malloc`, `free`, `calloc`, `realloc`, `aligned_alloc`,
   `posix_memalign`, `malloc_usable_size`), its C header in `include/private/`.
   `syscalls.yc`, `stdio/scanf.yc`, `mkstemp.yc` and the rest include that
   header instead of `<stdlib.h>`; `stdlib.yc` imports it and re-exports the
   same declarations into its own generated `<stdlib.h>`, so C users see the
   standard shape. Every back edge then points at the allocator module, which
   has no dependencies: all three cycles are gone, and the commented-out edges
   (`environ`, `abort`) can stay commented or be fixed the same way —
   `environ` and `exit`/`abort` are process startup/teardown plumbing, so a
   private base module for it (which `stdlib`, `unistd` and `syscalls` all
   import) is the matching move. This is the layering fix: shared plumbing in a
   private base module both sides import.
2. **Move the callers instead.** `realpath`'s allocating branch is already being
   re-shaped as `getcwd_into` + `getcwd_alloc` (see `docs/` and the getcwd
   ownership note); with the allocating variant in `stdlib`/`unistd`,
   `syscalls` no longer needs `malloc`. `stdio.scanf`'s buffer would have to
   come from elsewhere. This breaks two cycles but leaves `qsort`/`rand`/…
   edges and does not make the design stable under the next allocator use.
3. **Keep one umbrella, order by rounds.** The build already retries unsettled
   modules in rounds (`module-headers`, and `tests/qemu_suite.sh`); that fixes
   chains and stale interfaces, never a true cycle: someone in the cycle must be
   compiled first, and its header needs the others'. Not a fix.

After (1), regenerate this file and check `make -s module-sources` covers every
module; `module_order.sh` exits 1 with the cycle spelled out when it does not.
