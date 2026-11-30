# Macros and modules: the design and the libc migration

Status: design direction, 2026-11-27. Builds on `tinycc/docs/yasc_modules.md`,
`tinycc/docs/yasc_c_headers.md`, and the two worked modules already in the tree
(`stdint.yc`, `byteswap.yc`). The goal: a rule for what a macro becomes when its
header becomes a module, a first-class home for the macros that have none
(**generics**), and a per-header migration plan.

## The model: two interfaces, two audiences

A yasc module has **two** public interfaces, for **two** audiences:

| Interface | Audience | Carries |
|---|---|---|
| **The C header** `include/<h>.h` | C and the **host build** (gcc x86_64, clang) | everything: types, constants, **macros** |
| **The module interface** `<h>.ymi` | **yasc importers** only | the subset that crosses a boundary: types, functions, constant *values* |

The C header is the source of truth for host code. The module is an *additional*
interface for yasc. A yasc source may `import` the module and/or `#include` the
header; the typedefs are the same, so both may be seen (C11 allows a repeated
typedef only with the same type).

**Why the split is forced, not a choice** (Makefile, `MODULE_KEEP_HEADERS`):
tcc writes a module's C header *after preprocessing, for one target, and without
macros*. So a header that (a) other compilers or targets read — the gcc/clang host
build — or (b) defines macros, **cannot** come from its module. Those stay
hand-written, and `make headers-check` holds them to their module.

## The three kinds of macros

Every `#define` in a libc header is one of three kinds, and each has a different
module-side answer:

| Kind | Shape | Examples in the tree | Crosses a boundary? | Module-side home |
|---|---|---|---|---|
| **1. Constant value** | `#define NAME <constant>` | `O_RDONLY 00000` (fcntl.h), `SIGINT 2` (signal.h), `INT32_MAX 2147483647` (stdint.h), `B9600` (termios.h) | **Yes** | `constexpr` export (below, 2026-11-29); `enum` only for tagged groups |
| **2. Constant-expression generator** | `#define NAME(args) <expr, often token-pasted>` | `UINT64_C(c) c##ULL` (stdint.h), `ELF32_ST_INFO(bind,type)` (elf.h), `ckd_add(R,A,B)` (stdckdint.h) | **Yes**, since 2026-11-30 | a **constexpr function** (`constexpr int WEXITSTATUS(int s) { return (s & 0xff00) >> 8; }`, tinycc docs/yasc_modules.md); token-pasting generators of N functions: a generic (below) |
| **3. Shim / alias** | `#define NAME(args) other(args)` | `isdigit(c) __yas_isdigit(c)` (ctype.h), `putc(c,fp) fputc(c,fp)` (stdio.h), `alloca(sz) __builtin_alloca(sz)` (stdlib.h) | **Yes** | `export inline` |

- **Kind 1** names a constant *value*. It becomes an `enum`/`static const` export
  and crosses the boundary. Caveat: if the header *also* has Kind 2 macros, the
  Kind 1 constants usually stay in the hand-written header too, to avoid splitting
  one header's constants across two places (the `stdint` choice).
- **Status 2026-11-30:** Kind 2 has a yasc form, the constexpr function: a call
  folds to a constant, and the C header gets a macro that `#if` reads (integer
  conversions without casts: `#define UINT64_C(c) ((c) + 0ULL)`).  Attribute
  macros are attribute aliases (sys/_attrs, sys/cdefs, stdalign's pre-C11
  keywords); stdlib's const-keeping strto* are `const?` parameters, whose
  _Generic twin tcc writes; <iso646.h> is tinycc's own header (operator words
  in yasc).  c_header blocks remain only for what has no yasc form: sys/cdefs'
  `__BEGIN_DECLS` (C++ linkage), `__CONCAT`/`__STRING` (pasting) and a host
  libc's `__THROW`; sys/stat's `st_atime` members; sys/syscall/core's C
  prototypes.
- **Kind 2** *generates* a constant expression: it takes an argument and yields a
  constant, frequently by token-pasting a suffix (`c##ULL`). It **cannot** be a
  function — a function call is not a constant expression, so it could not appear
  in a `#if`, an array bound, an enum value, or a static initializer. It **cannot**
  cross a boundary — macros don't. **This is the gap, and it is what "generic
  programming" means here.**
- **Kind 3** aliases one name to another. It becomes an `export inline` that calls
  the real thing. (The `→__builtin_*` ones — `alloca`, `memchr→__memchr_c` — are
  builtin redirects, a special case.)

## Generics: the first-class home for Kind 2

A **generic** is a parameterized declaration — a function or a constant with type
and/or value parameters — that is **instantiated into concrete exports**. It is the
language-level replacement for the Kind 2 macro, and for the "generate N functions
from one pattern" macro.

### The two canonical cases

**A constant-expression generator** — `stdint.h`'s `UINT64_C`:
```c
// today, in the hand-written header:
#define UINT64_C(c) c##ULL
// the generic: a constant of a named type, parameterized by the value c,
// usable wherever a constant expression is (static initializers, array bounds, #if)
```

**N functions from one pattern** — the `DEFINE_OP` idiom:
```c
// today, a macro with token-pasting:
#define DEFINE_OP(name, type) \
  export type name##_add(type a, type b) { return a + b; } \
  export type name##_sub(type a, type b) { return a - b; }
DEFINE_OP(i, int)
DEFINE_OP(long, long)
```

### Macro-compatibility (the load-bearing fact)

A macro can **generate** a generic's instantiations, and the module picks up the
result. The interface is captured *after* preprocessing (`module.c`: the scan runs
"after #if and macro expansion"), so what a macro expands to — the concrete
exports — is exactly what the `.ymi` carries and the importer sees.

**This is verified, not assumed.** A `DEFINE_OP(name, type)` macro with `##`
generated `i_add`, `i_sub`, `long_add`, `long_sub`, `i_LIMIT`, `long_LIMIT`; the
importer resolved and linked all six, and the `.ymi` listed them. So "macro
generation for our generic solution" already works at the mechanism level.

That gives **two paths to the same exports**:

1. **First-class generic** (preferred): a `generic` declaration + its
   instantiations, checked by the compiler, written to the interface.
2. **Macro-generated** (compatible fallback): a macro that expands to the same
   instantiations. No new compiler feature needed — it works today.

### The caveat: macros are worse, but compatible

The macro path is **worse** in exactly the ways that matter:

- **Opaque to the checker.** The compiler sees only the expanded tokens; it cannot
  verify the generic was well-formed, that the instantiations agree, or that a
  parameter was used consistently. A first-class generic is checked per
  instantiation.
- **Token-pasting is fragile.** `name##_add` is a string splice, not a name; a typo
  is a new, unrelated identifier, not an error.
- **Diagnostics name the expansion, not the macro.** An error in the generated
  code points at the spliced tokens, not at the `DEFINE_OP` line.

But the macro path is **compatible**: it produces the *same concrete exports*, so a
yasc importer sees the same names and types regardless of which path the module
author used. The two paths interoperate because they converge on the same `.ymi`.

**Rule:** prefer the first-class generic. Use the macro path when a generic cannot
yet express the case, or to carry over existing macro code without rewriting it.
Both are legal; the checker is stricter on the first.

### The tinycc feature this needs

- A `generic` keyword: a parameterized function/constant declaration with type and
  value parameters.
- **Instantiation at module-compile time.** The interface carries the *concrete
  instantiations*, not the generic. This is what makes it macro-compatible (same
  `.ymi` as the macro path) and avoids import-time instantiation machinery.
- The checker verifies each instantiation (types, parameter use, name collisions).
- The interface writer already captures post-preprocessing exports, so the
  macro-generated path needs **no** new feature — we add tests and document it as
  supported.
- Open: the exact syntax (how a generic names its instantiations — C has no
  overloading, so each instantiation needs a distinct name; see Open questions).

### What a generic is *not*

- Not C++ templates. No import-time instantiation, no partial ordering, no
  specialization. It is a checked code generator that emits ordinary exports.
- Not a replacement for Kind 1 constants (use `enum`/`static const`) or Kind 3
  shims (use `export inline`).

## The generic syntax (proposal)

A **generic** is a parameterized declaration with three parts:

- **Parameters** — types (`T`, `U`, …) and/or **name-prefixes** (identifiers like
  `prefix`). A type parameter stands in for a type; a name-parameter stands in for
  the name of an export.
- **A body** — the declarations it generates, written using the parameters. A
  name-parameter composed with a literal suffix (`prefix ## _add`) names an export.
  This is token-pasting *at the language level*: the compiler knows `prefix` is a
  name-parameter and `_add` is a suffix, so it is **checked** (a typo is an error
  naming the generic), unlike a macro's `##`, which is an opaque string splice.
- **Instantiations** — each supplies the parameter values, in order, and produces
  the concrete exports. Those exports — not the generic — are what the `.ymi`
  carries and the importer sees.

```c
module lib.ops;

/* A generic: parameterized by a name prefix and a type. */
generic OP(prefix, T) {
  T prefix ## _add(T a, T b) { return a + b; }
  T prefix ## _sub(T a, T b) { return a - b; }
}

/* Instantiations: the values, in order. */
OP[i, int]       /* -> int  i_add(int a, int b),    int  i_sub(int a, int b)   */
OP[long, long]   /* -> long long_add(long, long),   long long_sub(long, long)  */
```

**Rules.**
- A generic is not itself an export; its *instantiations* are, written to the
  interface as ordinary declarations.
- Each instantiation must yield distinct names (no C overloading); a collision —
  within an instantiation or across them — is an error.
- A type parameter may appear in any type position in the body. A name-parameter
  may appear only where an export's name is composed.
- The body is checked **per instantiation**: types, parameter use, name collisions.
  A diagnostic names the generic *and* the instantiation, not just the expanded
  tokens.
- A generic with no name-parameter and one export per instantiation is the simple
  case; the name-parameter is what lets one generic emit *several* named exports
  (`OP` emits both `_add` and `_sub`).

**Macro-compatibility, side by side.** A macro generates the *same* instantiations,
and the module picks up the result (the interface is captured post-preprocessing):
```c
#define OP(prefix, T) \
  T prefix##_add(T a, T b) { return a + b; } \
  T prefix##_sub(T a, T b) { return a - b; }
OP(i, int)
OP(long, long)
```
produces the *same* `.ymi` as the generic above. The generic is preferred (checked
per instantiation, precise diagnostics, a typo is an error); the macro is the
compatible fallback (opaque, token-pasting-fragile, diagnostics name the splice).
Both are legal; they converge on the same interface, so an importer cannot tell
which path the module author used.

**The constant-expression sub-case (`UINT64_C`) is a different feature.** A generic
emits *named exports*; `UINT64_C` is a *generator the caller uses*
(`uint64_t x = UINT64_C(5);`) and must be a **constant expression** (static
initializers, array bounds, `#if`) — so it cannot be a function, and a generic
(which emits named things) does not fit it. Its first-class home is a
**constant-expression function** (`cexpr`): a function that is also a constant
expression. `cexpr` is the home for `UINT64_C`, `INT32_C`, `ELF32_ST_INFO`,
`ELF32_R_INFO`. Until `cexpr` lands, those stay macros in the hand-written header
(the `stdint` choice). Designing `cexpr` is a separate step from the generic.

**Open questions (resolve before implementing).**
- **The name-composition operator.** `prefix ## _add` reuses the familiar `##`, but
  `##` is also the preprocessor's splice; in a generic body (a language construct,
  not preprocessed) it would mean name-composition. That is workable but overloads
  a token. A dedicated operator (e.g. `prefix : _add`) is cleaner but new syntax.
  Decide which.
- **Exporting a generic to an importer.** Allowing `export generic OP(...)` so the
  *importer* instantiates it is the more powerful path, but it needs the interface
  to carry the *generic* (parameterized), not just the instantiations, plus
  import-time checking. Defer; the module-compile-time path is macro-compatible and
  simpler.
- **Value parameters.** A generic constant (`U64C(c)` → a `static const` of value
  `c`) is really the `cexpr` case; keep it out of the generic.

## Kind 1 without `#define`: `constexpr` constants

Status: decided 2026-11-29 — reuse the word `constexpr` (not a new `comptime`
word); the name is **dual**: a checked constant and preprocessor-visible. Not
yet implemented in tinycc.

**Today's stand-in is textual.** Kind 1 constants sit inside `#pragma yasc c_header`
blocks — `errno.yc:22` opens one, and the `#define EPERM 1 …` lines are replayed
verbatim into the generated header (`pp_yasc_c_header`, tccpp.c; the header writer
in module.c). Checked by nothing. Exported `enum`s already cross both interfaces
(`test_yasc_modules.py`), but an enum is not preprocessor-visible, and these uses
in the tree need exactly that:

| Use | Where | Why an enum cannot serve |
|---|---|---|
| `#ifndef SEEK_SET` | `stdio/file.yc:20` | a guard asks "is this a macro yet" |
| `#ifndef POLLIN` | `tests/poll_tests.yc:17` | same |
| `#ifndef FP_ILOGB0` / `FP_ILOGBNAN` | `math_runtime.yc:29/33` | C *requires* these to be macros in `math.h` |
| `#if MALLOC_DEBUG`, `#if PUNCH_MIN_PAGES` | `stdlib/malloc.yc` | constant-expression conditionals |
| `"%ld" PRId64` | `inttypes.h` (100 K1) | string-literal juxtaposition is textual |

**Verified current state of the word** (cross, `-x yc`, 2026-11-29): in yasc mode
`constexpr` is a **no-op keyword** — it parses, `X` still gets storage (`r X` in
the object), a missing initializer is accepted; nothing consumes `TOK_constexpr`
in the parser. It is already lexed as a keyword because `TCC_C23(s)` includes
`(s)->yasc` (`tcc.h:1136`). No `.yc` file uses it, so redefining it changes no
existing code. Note this meaning is *stronger* than C23's `constexpr` (a const
object with static initialization): ours has **no storage** and is macro-backed.

### The declaration

```c
module errno;

export constexpr int EPERM = 1;            /* Operation not permitted */
export constexpr long _POSIX_VERSION = 200112L;
export constexpr int EWOULDBLOCK = EAGAIN;  /* alias to another constexpr */
```

**Rules.**
- The initializer must be a compile-time constant expression over literals and
  earlier `constexpr` names — the evaluator already used for `enum` values and
  `case` labels. The declared type is checked at the definition
  (`constexpr short X = 100000;` is an error): this is the safety gain over a
  bare `#define`, in line with "aim towards safety".
- **No storage, no symbol**: erased from output. Usable wherever yasc wants a
  constant expression (array bounds, case labels, static initializers).
- **Dual nature.** At the declaration the compiler registers the name as a macro
  whose body is the literal *as spelled with its type suffix* (`200112L`). That
  single choice keeps every `#ifndef`/`#if` use above working unchanged inside
  modules and importers, and keeps `sizeof`/conversion behaviour identical to C
  macros — "compatible with legacy defines" is the implementation, not a wish.
  The checker *additionally* knows the name as a typed constant, so diagnostics
  name the declaration, not an expansion — the exact complaint this doc makes
  about opaque macros.
- `#undef` or re-`#define` of a `constexpr` name: an error (it would break the
  typed-constant invariant). Plain `-D` build knobs (`MALLOC_DEBUG`, `YASLIBC_*`)
  stay plain macros — they are command-line configuration, not module exports.
- Not an `enum`: related-value groups with a tag keep enums. Not Kind 2: `UINT64_C`
  stays the separate `cexpr` feature (a generator the *caller* uses). Not Kind 3:
  shims stay `export inline`.

### The translation is mechanical

- `-fmodule-header=` writes `#define NAME <spelling>` in the slot the c_header
  blocks occupy (before the declarations). module.c already re-serializes
  numeric constants *with their type suffix* (`yasc_c_token`, the "numbers keep
  their type" rule) — emitting the body is existing machinery. For an alias,
  emit the resolved value: C-visible either way, and `#ifdef` still sees the
  name.
- The `.ymi` carries (name, type, literal spelling); an importer gets the same
  dual nature. Like the generic design above, the interface carries the
  concrete thing — no import-time machinery.
- Implementation sketch: at the declaration, desugar to exactly what exists
  today — a macro-table entry with the literal token (as `#define` does) plus a
  typed constant for the checker (`IS_ENUM_VAL`-style). The legacy C header and
  the host gcc/clang build see only the `#define`, so compatibility is by
  construction.

### What it retires

The c_header `#define` blocks across the migration table (`errno.h`, `signal.h`,
`fcntl.h`, `langinfo.h`, `limits.h`, `termios.h`, `unistd.h`'s `R_OK`/`SEEK_*`):
those headers become fully generated *and* still hand C the macros legacy code
and the host build expect. `MODULE_KEEP_HEADERS` shrinks to headers with real
Kind 2 or per-target arms.

**Open (resolve before implementing).**
- **Strings.** `#define _CS_PATH "/bin"` and the `PRId*` family emit fine as
  `#define`, but `"%" PRId64` juxtaposition on the yasc side needs a rule —
  allow literal juxtaposition for `constexpr` strings, or keep those in c_header
  blocks until defined. The array-vs-macro type change (`inttypes.h` row) argues
  for keeping string K1 textual for now.
- **Comments.** errno's per-line `/* Operation not permitted */` survive today
  because the block is replayed verbatim; synthesized `#define`s need a rule for
  carrying a declaration's comment — likely as a trailing comment on the emitted
  line.
- Exact error wording for `#undef` of a `constexpr`.

## The worked examples already in the tree

- **`byteswap.yc`** — the clean case. Pure functions + `import stdint`, no macros.
  Its C header is **generated** from the module (`-fmodule-header`). Nothing to
  migrate.
- **`stdint.yc`** — the hard case, and the design's test fixture. The typedefs
  cross the boundary as exports (with the `#ifdef __x86_64__` for `uint64_t`
  resolved at module-compile time). The Kind 1 constants (`INT32_MAX`) and the
  Kind 2 generators (`UINT64_C`) stay in the **hand-written** `include/stdint.h`
  (`MODULE_KEEP_HEADERS`), because they serve the host build and the `*_C`
  generators can't cross. `make headers-check` holds the two to the same typedef
  names and compiles them together. **The `*_C` generators are precisely what a
  generic would absorb**, letting `stdint.h` shrink to what only C needs.

## The migration plan

Order by ease. "Generated header" = the C header is written from the module
(`-fmodule-header`); "kept header" = hand-written (`MODULE_KEEP_HEADERS`) with
`headers-check`.

| Header | #define volume | Macro kinds | Action |
|---|---|---|---|
| `byteswap.h` | 0 | — | done (generated) |
| `stdlib.h` | 10 | K3 (`alloca`) | module + `export inline` shims; generated header |
| `string.h` | 1 | K3 (`memchr`) | module + `export inline`; generated header |
| `stdio.h` | 22 | K1 + K3 (`putc`,`getc`) | module; K1→`enum`/`static const`, K3→`export inline`; generated header |
| `ctype.h` | 15 | K3 (`is*`→`__yas_*`) | module + `export inline`; generated header |
| `fcntl.h` | 42 | K1 (all) | module; K1→`enum`; **kept header** only if host build needs the exact spellings, else generated |
| `errno.h` | 87 | K1 (all) | module; K1→`enum`; generated header |
| `signal.h` | 55 | K1 (all) | module; K1→`enum`; generated header |
| `langinfo.h` | 55 | K1 (all) | module; K1→`enum`; generated header |
| `limits.h` | 30 | K1 (all) | module; K1→`static const`; generated header |
| `syslog.h` | 33 | K1 (all) | module; K1→`enum`; generated header |
| `stdckdint.h` | 3 | K2 (`ckd_*`) | module + **generic** for `ckd_*` (or kept header until the generic lands) |
| `stdalign.h` | 2 | K2 (`_Alignas`,`_Alignof`) | kept header (keyword-macros; no generic form) |
| `inttypes.h` | 100 | K1 (string-literal `PRId32`…) | module; K1→`static const char[]`; note the array-vs-macro type change |
| `elf.h` | 410 | K1 + K2 (`ELF*_ST_*`,`ELF*_R_*`) | module; K1→`enum`, K2→**generic** (or kept header); largest volume, do last |
| `termios.h` | 132 | K1 (all) | module; K1→`enum`/`static const`; generated header |
| `stdint.h` | 68 | K1 + K2 (`*_C`) | **kept header** (host build + `*_C`); typedefs already in `stdint.yc`; shrink once the generic covers `*_C` |

Machinery already in place (`Makefile`): `MODULE_SRCS` (dependency order),
`MODULE_KEEP_HEADERS`, `make headers` (generate vs. copy vs. keep), `make
headers-check` (typedef-name equality + both-compile for kept headers), `-MD`/
`.mdep` for `.ymi` rebuilds. Adding a module = add its `.yc` to `MODULE_SRCS`, add
its `.h` to `MODULE_KEEP_HEADERS` if it has K2 macros or serves the host build.

### Migration steps, one header at a time

1. Write `<h>.yc`: `module <h>;`, `export` the types and functions, K1 constants as
   `constexpr` exports (until that lands: `enum`/c_header block), K3 shims as
   `export inline`, K2 as a `generic` (or leave to the header).
2. Decide the header: **generated** (no K2, target-independent) or **kept** (K2
   present, or host build needs it). Add to `MODULE_SRCS` (+ `MODULE_KEEP_HEADERS`
   if kept).
3. `make headers` then `make headers-check`; run the host unit tests (`make -C
   tests`) and the QEMU suite.
4. Point yasc sources at `import <h>;` instead of `#include <h>.h` where they only
   need what crosses; keep the `#include` where they need a K2 macro.
5. Commit both the `.yc` and the header (generated or kept), as the tree does today.

## Open questions

- **Generic syntax.** How does a generic name its instantiations, given C has no
  overloading and each needs a distinct name? Options: the instantiation supplies
  the full name (`export add as int_add[int]`); a name parameter composed by a
  language-level (non-token-pasting) rule; or the generic body names them directly.
  Needs a concrete proposal before implementation.
- **Constant-expression generators vs. functions.** `UINT64_C` must be a constant
  expression (static initializers, `#if`). A generic that emits a *constant*
  (not a function) covers this; confirm the checker treats the instantiation as a
  constant expression in those contexts.
- **Import-time instantiation.** Letting the *importer* instantiate a generic for a
  type the module author didn't anticipate is the more powerful path, but it needs
  the interface to carry the *generic* (not the instantiations) plus import-time
  parsing/codegen. Defer; the module-compile-time path is macro-compatible and
  simpler.
- **Kind 1 in the module or the header.** When a header has no K2 macros, its K1
  constants can live in the module as `static const` and the header be generated.
  When it has K2 macros, keep K1 in the header too (avoid splitting). Confirm this
  per header.
