# yasc ports: POSIX compliance and test coverage

Analysis date: **2026-11-28**. Line numbers refer to the tree as it is on that
date, including the uncommitted `.c → .yc` batch (see *Port inventory*). This is
a snapshot: re-check the files before acting on a line number.

Scope: every libc source written in yasc (`.yc`), what it exports, whether a
unit test exercises it, and where its behaviour departs from ISO C23 / POSIX.1-2024.
Companion documents: `docs/static_analysis_todo.md` (header annotations — a
different axis), `docs/macros_and_modules.md` (the module system),
`docs/porting_headers_to_modules.md` (module header policy).

## Method and how to read the numbers

Two mechanical measures were taken over the whole `.yc` set, plus per-module
reading of each implementation against the standard:

- **Public symbols** come from `arm-none-eabi-nm -g --defined-only build/<module>.o`
  (authoritative for the compiled library) and, for the module units that have no
  object in the current `build/`, from their `export` declarations.
- **Test reference** = the name appears as a call in any `tests/*_tests.yc` or
  `tests/*_tests.c`. A name absent from that search is *not referenced by name*;
  it may still be reached indirectly (`getpwent` through `__db_*`, `fgetc` inside
  `scanf`). Treat the list as "needs a direct test", not "definitely never run".

Result: **166 exported names checked, 69 of them are never referenced by name in
any unit test** — listed per module below.

## Port inventory (31 yasc sources)

| kind | files |
|---|---|
| committed (21) | `assert atoi byteswap complex ctype dbfile dirent dl fcntl fnmatch grp langinfo libgen localtime malloc math_runtime mkstemp mntent netdb pwd stdint` |
| in flight, uncommitted (10) | `poll qsort rand reallocarray semaphore signal stdio stdio/file stdio/scanf stdlib` (their `.c` predecessors are deleted: `poll.c qsort.c rand.c reallocarray.c scanf.c semaphore.c signal.c stdlib.c`, `stdio.c → stdio/stream.c`) |
| committed module units (6) | `MODULE_SRCS := stdint.yc byteswap.yc stdio/file.yc stdio/scanf.yc stdio.yc stdlib.yc` (`Makefile:68`) |
| plain yasc TUs (15) | `assert atoi complex ctype dbfile dirent dl fcntl fnmatch grp langinfo libgen localtime malloc pwd` — no `module` declaration, hand-written headers |

> **Correction (2026-11-30):** the classification above is out of date. `Makefile:135`
> now builds `MODULE_SRCS` by looking for `^module ` in every yasc source, so each
> module unit — `complex` among them — *is* processed by `make headers` and
> `make headers-check`, and its public header is generated from the module's exports.
> Re-derive the table before using it; the structural finding below no longer applies
> as written, since every module unit is now checked against its own exports.

**Structural finding — module wiring is inconsistent.** 16 sources declare
`module NAME;`, but only the 6 above are in `MODULE_SRCS`. The other ten —
`math_runtime mkstemp mntent netdb poll qsort rand reallocarray semaphore signal` —
are compiled as module units (they get `.ymi` interfaces from
`YASC_CFLAGS = … -fmodule-dir=$(MODULES)`), yet `make headers` / `make headers-check`
never process them, so their hand-written public headers are **not** checked against
the module's own exports. Concrete drift found by this pass:

- `signal.yc` exports 7 functions; `include/signal.h` declares 10 (incl. `sigpending`,
  which has no definition anywhere) and omits nothing that the module exports — but
  nothing would catch it if it changed.
- `semaphore.yc` exports `sem_trywait`; `include/semaphore.h:26-29` does not declare
  it, so a C caller gets an implicit declaration.
- `mkstemp.yc`, `mntent.yc` duplicate their interface in hand-written headers
  (`include/yasc/stdlib.h:78,80`, `include/yasc/mntent.h`); the header adds
  `__yl_nonnull(1)` that the definition does not carry.
- `qsort.yc:50` defines `int (*cmp)(void *, void *)` while
  `include/stdlib.h:61` / `include/yasc/stdlib.h:72` declare
  `int (*cmp)(const void *, const void *)` — different function-pointer types,
  a constraint violation for any caller that passes the header's comparator.
- `mntent.yc:160` declares `hasmntopt` with `extern` while its four siblings use
  `export` — only `export` puts a name in the module interface.

Fixing the wiring (add the ten to `MODULE_SRCS`, generate their headers, delete the
hand-written duplicates per the module-header policy) removes this class of drift
and is the cheapest structural win in the whole tree.

## Test infrastructure and what actually runs

Three suites (`libs/libc/tests/Makefile`):

1. **host** — gcc against glibc's answers; the `.yc` sources are excluded from the
   host libc build, so nothing a yasc source defines is present there.
2. **annotations** — `tests/annotations/check.sh`, compile-only: every `HIT` line in
   `c_use.c`, `yasc_clean.c`, `yasc_hits.c`, `yasc_refused.c` must warn and nothing else may.
3. **qemu** — the whole libc built by the cross at `-O0 -O1 -O2 -Os`, bare metal on
   mps2-an505, every `*_tests.yc` and `*_tests.c` linked in. This is the only run
   of the yasc tests. CI runs it: `.github/workflows/yasos_smoke.yml:125-128`
   (`make -C libs/libc/tests qemu`).

Current state at the analysis date: **green — 262 tests pass at all four levels**
(the ten new suites added on the same day are counted in *What landed*, below).
(`tests/build/qemu/{O0,O1,O2,Os}/run.log`, 2026-11-28). Green here means
"nothing regressed", not "the yasc modules are covered": the suites that ran
contain no case for `dirent`, `mntent`, `poll`, `semaphore`, `signal`,
`qsort`/`bsearch`, `netdb`, `fnmatch`, `langinfo`, `rand`.

Two exclusions decide what is *never* verified where:

- `QEMU_SKIP = tz_tests.c strptime_tests.c` (`tests/Makefile:110`) —
  the whole timezone/`strptime` behaviour runs **only** against host glibc.
  (regex left the list on 2026-11-30: `regex.yc` replaced musl's TRE and
  `regex_tests.c` says its expectations, checked against glibc, so it runs on QEMU.)
  The on-target calendar/TZ code (`time/zone.yc`, was `localtime.yc`, 26 KB) has no target coverage at all.
- `HOST_SKIP = strto_tests reallocarray_tests sscanf_tests env_tests`
  (`tests/Makefile:26`) — correct by design (yasc-backed), but it means those
  expectations are self-contained golden values, never cross-checked with glibc.

## Coverage gaps — exported and tested nowhere

Never referenced by name in any test file (69 of 166). Grouped by module:

| module | names with no direct test |
|---|---|
| `signal.yc` | `sigaction sigaddset sigemptyset sigfillset sigprocmask sigsuspend sys_siglist sys_signame` — **no `signal_tests.*` file exists** |
| `semaphore.yc` | all five `sem_*` — no test file |
| `mntent.yc` | all five (`setmntent getmntent addmntent endmntent hasmntopt`) — no test file |
| `netdb.yc` | `getaddrinfo freeaddrinfo gai_strerror` — no test file |
| `dirent.yc` | `opendir closedir readdir fdopendir` (indirect only) — no test file |
| `poll.yc` | `poll` — no test file |
| `qsort.yc` | `qsort bsearch` — annotation fixtures only, never executed |
| `rand.yc` | `rand srand` — none |
| `fnmatch.yc` | `fnmatch` — none (used by `apps/make`, untested) |
| `langinfo.yc` | `nl_langinfo nl_langinfo_l` — none |
| `semaphore`, plus `stdlib/malloc.yc` | `aligned_alloc posix_memalign` (`memalign`, `malloc_usable_size` declared in `malloc_tests.yc:103-104` but never called) |
| `stdio/scanf.yc` | `fgets fscanf scanf getchar getline getdelim setbuf vfscanf vsscanf` — the whole read side is exercised only through `sscanf` and `fread`; `fgetc`/`ungetc` are covered |
| `stdio.yc` | `fopen fputc fwrite putchar perror popen pclose dprintf vdprintf setvbuf fmemopen tmpfile fdopen renameat remove` and none of the five position functions (`fseek ftell rewind fgetpos fsetpos`) — the printf side is tested only through `sprintf`, `snprintf`/`vsnprintf` never |
| `stdlib.yc` | `abs labs llabs atof strtod strtof strtold atoll itoa atexit on_exit srandom` (`getenv/setenv/unsetenv/putenv`, `environ` and `system` are reached from `env_tests.c`) |
| `time/zone.yc` | `asctime ctime ctime_r` never called; the rest of the calendar/TZ code runs only against host glibc (`QEMU_SKIP`) |

## POSIX / C deviations found

### P0 — a standard function is missing or does nothing

| item | evidence | why it matters |
|---|---|---|
| `sem_init/sem_wait/sem_trywait/sem_post/sem_destroy` are silent no-ops; `sem_wait` never decrements or blocks | `semaphore.yc:22-45` (`unused(sem, pshared, value); return 0;`) | every "mutex" in userspace runs unprotected; `sem_trywait` must return −1/`EAGAIN` when it would block |
| `sigdelset`, `sigismember`, `pthread_sigmask` absent; `sigpending` declared at `include/signal.h:85` with no definition anywhere | grep over `.yc/.c/.h`; absent from `tests/build/qemu/Os/redefine.txt` | a POSIX program that uses them does not link |
| `vscanf` — C-mandated, not declared or defined | `stdio/scanf.yc`, generated `include/stdio.h` | the only outright `<stdio.h>` hole in the port |
| `getnameinfo` and the `EAI_*`/`NI_*` macros absent; `getaddrinfo`/`freeaddrinfo` are stubs that print `TODO:` to stdout and return −1 | `netdb.yc:29-46`; `include/netdb.h:41` defines only `AI_PASSIVE` | `<netdb.h>` is unusable by a conforming program; an error path that writes text into program output |
| `div`, `ldiv`, `lldiv` and `div_t/ldiv_t/lldiv_t` — C-standard, nowhere in the libc | no match in `include/stdlib.h`, `include/yasc/stdlib.h`, `stdlib.yc` | any C program using them fails to link |
| `fdatasync` has no declaration and no implementation for the target | only `x64/syscall.s:312`, `x86/syscall.s:325` host stubs | link error on the device |
| `fsync` is a stub that returns 0 without doing anything | `syscalls.c:607-610` (`// TODO: implement me`) | every caller believes data reached stable storage |
| Most of `<complex.h>` is unimplemented — only `creal/cimag/conj` (+f/l) exist | `complex.yc`: the rest are `@unimplemented` stubs answering NaN | `cabs`, `csqrt`, `cexp`, … warn at the call (`-Wunimplemented-call`) and return NaN |
| `sys_siglist[]`, `sys_signame[]` are defined with **one element** while the header invites indexing by signal number | `signal.yc:31-37` vs `include/signal.h:88-89` | any index ≥ 1 is out of bounds |
| `fmaxl` is exported but no header declares it; `fmax`/`fmaxf` (C99) do not exist | `math_runtime.yc:53`; no `fmax*` in `libm/include/math.h` | unreachable from user code |

### P1 — wrong contract, wrong errno, wrong place

| item | evidence |
|---|---|
| `system()` returns the raw wait status (`code<<8`) instead of the command's exit status | `stdlib.yc:290-293` returns `waitpid`'s status unshifted |
| `random()`/`srandom()` return `[0, 0x7fffffff]`, POSIX requires `[0, 32767]`; `srandom(0)` silently becomes 1 | `stdlib.yc:485-495`, `RAND_MAX` in `include/yasc/stdlib.h:9` |
| `strtod` skips only `' ' \t \n \r` — misses `\v`/`\f`; never sets `errno` (`ERANGE` is required); `strtof`/`strtold` delegate to `strtod` (double rounding) | `stdlib.yc:365-475` |
| `qsort`'s count and element-size parameters are `int`, not `size_t`; a negative `n` iterates ~4 billion times | `qsort.yc:50`, `include/yasc/stdlib.h:72`, `heap_sort` at `:42-47` |
| `atoi.yc` accepts out-of-range bases: C requires "as if no conversion" for `base ∉ [2,36]`, but `digit()` parses base 1 and base ≥ 37 | `atoi.yc:48-59` |
| `sigaddset` returns −1 for an invalid signal number without setting `errno=EINVAL`; `sigprocmask` ignores `how`/`set` and always succeeds; `sigsuspend` always fails with `ENOSYS`; `sigemptyset` dereferences a `?out` set unguarded | `signal.yc:90-129` |
| `signal()` passes `&sa` as both `act` and `oact`, so the disposition table stores the *previous* handler | `signal.yc:85` vs `__sigaction` at `:69-75` |
| `fdopendir` does not reject an invalid fd (POSIX `EBADF`) and leaks the fd on OOM; `readdir` conflates error and end-of-list without setting `errno`; `d_ino` is declared `unsigned long` while this libc's `ino_t` is `signed long`, and the kernel returns constant `d_ino = 0xdead`, `d_off = 0xbeef`, never sets `d_type` | `dirent.yc:19-72`; `include/yasc/dirent.h:38-44`; kernel `fill_dirent` |
| `mkstemp`/`mkdtemp` are declared in `<stdlib.h>`, POSIX puts them in `<unistd.h>`; `include/unistd.h` has neither | `include/stdlib.h:66,68` |
| `openat` is variadic (mirrors this libc's `open`), not the POSIX `openat(int, const char *, int)`; `fcntl()` always consumes one vararg, so `fcntl(fd, F_GETFD)` reads garbage; `dirent.yc:23`/`:68` rely on the three-argument form | `fcntl.yc:27`, `syscalls.c:513-517` |
| `getmntent` reports an allocation failure as end-of-table, truncates lines at 256 bytes, and invents `type="auto"` / `opts="defaults"`; `addmntent` returns 1 without setting `errno` and writes to a stream opened `"r"` | `mntent.yc:34-149` |
| `setbuf` is a no-op with both parameters annotated `unused`; `setvbuf` ignores `mode`; `fseek`/`fsetpos` on a memory stream (`fd < 0`) report success without seeking, `ftell` returns −1 | `stdio/scanf.yc:71-74`, `stdio.yc:79`, `stdio/stream.c:1033-1035,1047,1209-1225` |
| `scanf`'s `%%` skips whitespace before matching the literal `%` (C/glibc do not); implicit width `1<<30`; `%p` accepted as hex | `stdio/scanf.yc:214-217`, `:284,319,346` |
| `fnmatch` does not implement POSIX character classes `[[:alpha:]]`, collating `[.x.]` or equivalence `[=x=]`; accepts `^` as negation (POSIX defines only `!`) | `fnmatch.yc:29`, `bracket()` at `:39-64` |
| `getgrouplist` swallows open/read errors and returns 1 instead of the BSD −1; `initgroups` truncation path untested | `grp.yc:285`, `:329` |
| `aligned_alloc` returns NULL for size 0 (legal but differs from glibc); `malloc_usable_size` returns the request, not the block capacity — a decision recorded only in a comment | `stdlib/malloc.yc:1387-1394`, `:1460-1463` |
| `mktime`'s DST-gap result differs from glibc by one hour while the source comment claims glibc/musl parity — unresolved, still open from the earlier pass | `time/zone.yc` (`mktime`) and its comment |
| `libgen`'s `basename`/`dirname` return `"."` for a NULL argument (undefined in POSIX) — an extension, undocumented at the header | `libgen.yc:70`, `:84` |

### P2 — documentation / annotation hygiene

- `langinfo.yc`, `netdb.yc`, `poll.yc`, `semaphore.yc` have no `include/yasc/<header>`:
  every yasc caller sees the plain C prototype, so the dialect's mutability/ownership
  checks (`inout struct pollfd[]`, `inout sem_t *`) never apply at call sites.
- Annotations that contradict the standard's contract: `unused` on `setbuf`'s
  parameters, `unused(mask)` on `sigsuspend`, `inout` on stubs that never mutate
  (`semaphore.yc`). The `@unimplemented` declaration word and `-Wunimplemented-call`
  now in the dialect (in flight in tinycc, uncommitted) are exactly what these stubs
  should carry instead of returning 0 silently.
- `include/semaphore.h:20` re-includes `<semaphore.h>` after `#pragma once` — dead line.
- Still-C neighbours that the port plan leaves untouched: `stdio/stream.c
  …` (termios, time, wchar, wctype, sys/xattr and tmpnam are modules now).
  `stdio/stream.c` now backs the `stdio` module, so its
  definitions and the module's declarations are the pair nothing checks.

## What to do, in order

1. **Test the untested standard surface first.** Create `signal_tests.yc`,
   `semaphore_tests.yc`, `mntent_tests.yc`, `dirent_tests.yc`, `poll_tests.yc`,
   `netdb_tests.yc`, `fnmatch_tests.yc`, `qsort_tests.yc` (qsort/bsearch ordering
   with a comparator, `nmemb=0/1`, duplicate keys, NULL base),
   `langinfo_tests.yc`, `rand_tests.yc` (seeded repeatability + range). These are
   pure additions: they run on QEMU at four `-O` levels with no new infrastructure.
2. **Extend the suites that exist** where a standard function is reached only
   indirectly: `stdio_tests.c` → `fopen/fgets/fwrite/popen+pclose/snprintf/setvbuf`;
   `malloc_tests.yc` → `posix_memalign`, `aligned_alloc`, `malloc_usable_size`;
   `env_tests.c` → `system()`'s exit status; a `strto`-style golden table for
   `strtod/strtof/strtold` (whitespace forms, `ERANGE`, exact rounding).
3. **Restore on-target coverage for the time code**: drop
   `tz_tests.c strptime_tests.c` from `QEMU_SKIP` by giving them self-contained
   golden expectations instead of glibc diffs (as `regex_tests.c` did). This is the largest single
   behaviour risk in the tree and currently has zero target verification.
4. **Fix the P0 standards holes** that are small and local: add `vscanf`,
   `sigdelset`/`sigismember`, `fdatasync`, `div`/`ldiv`/`lldiv`, declare
   `sem_trywait` in `<semaphore.h>`, define `EAI_*`/`NI_*`.
5. **Decide the stub policy deliberately** — `fsync`, `poll`'s `ERANGE`, the
   semaphore family, `getaddrinfo`: either implement, or mark with
   `@unimplemented` so a caller is diagnosed at compile time rather than getting a
   silent 0.
6. **Fix the P1 contract bugs** that are cheap and observable: `system()`'s exit
   status, `random()`'s range, `sigaddset`/`sigprocmask` errno handling,
   `qsort`'s `size_t` parameters and the comparator type match with the header,
   `atoi.yc`'s base range, `strtod`'s whitespace set and `ERANGE`,
   `fdopendir`'s `EBADF`, `addmntent`'s errno.
7. **Reconcile the module wiring** (add the ten module sources to `MODULE_SRCS`,
   generate their headers, delete the hand-written duplicates) so header/definition
   drift becomes a build error instead of a link-time surprise.

## Open questions to settle before fixing

- Is the libc target standard C17 or C23? It decides `gets`, `vscanf`, `atof`'s
  deprecation, `aligned_alloc`'s size-0 branch, and whether `0b` base-0 prefixes
  (`atoi.yc:135-159`) are required or an extension.
- Are the deliberate dialect choices — variadic `open`/`openat`, the 4-argument
  `fread`/`fwrite`, `qsort`'s `(a, n, sz)` shape, `malloc_usable_size` returning the
  request — intended to be standards-visible API or internal-only? If the former,
  each needs a documented header note; if the latter, standards code cannot compile
  against this libc today.
- `mktime`'s DST gap: glibc-claimed parity in the comment is contradicted by a
  measured 1-hour divergence. Confirm against musl (the second reference the comment
  names) before changing either the code or the comment.

## What landed on 2026-11-28, after this analysis

**New test suites** (all `tests/*_tests.yc`, run by `make qemu` at `-O0/-O1/-O2/-Os`;
the harness needed nothing new — each declares its own `sut_*` prototypes and fakes
the syscalls it drives):

| suite | what it covers |
|---|---|
| `qsort_tests.yc` | `qsort`/`bsearch` through a comparator: order, already-sorted, reversed, all-equal, `n = 0/1`, whole-struct moves, duplicate keys, empty table |
| `rand_tests.yc` | `rand`/`srand`: seed repeatability, different seeds differ, the first draw of `srand(0)`, the range, state continuity, the low bit's period |
| `langinfo_tests.yc` | `nl_langinfo`/`nl_langinfo_l`: every C-locale item value, unknown/out-of-range items answer `""`, `_l` ignores its locale |
| `semaphore_tests.yc` | the whole family now that it keeps a count (see below) |
| `signal_tests.yc` | `sigaction`/`signal` dispositions and what comes back as `old`, the set operations including the new `sigdelset`/`sigismember`/`sigpending`/`pthread_sigmask`, both name tables indexed by signal number |
| `poll_tests.yc` | `poll` through a faked `sys_poll`: the context it builds, `revents` written back, timeouts, an invalid `nfds` |
| `dirent_tests.yc` | `opendir`/`readdir`/`closedir`/`fdopendir` over faked `getdents`: record layout and alignment, end-of-directory, one batch per syscall, the fd is adopted not opened |
| `mntent_tests.yc` | `setmntent`/`getmntent`/`addmntent`/`endmntent`/`hasmntopt` over an in-memory card: escapes, missing fields, option word matching |
| `netdb_tests.yc` | the resolver stub now that it answers with `EAI_*` codes and a message per code |
| `fnmatch_tests.yc` | the pattern language: `*`, `?`, brackets, ranges, negation, unterminated `[`, every `FNM_*` flag, and the new POSIX character classes |

**Standards fixes that went in with them** (each is one of the P0/P1 rows above):

| item | what changed |
|---|---|
| `semaphore.yc` | `sem_init` keeps a count (refuses `> INT_MAX` with `EINVAL`), `sem_wait`/`sem_trywait` take one and report `EAGAIN` when it is empty, `sem_post` increments, `sem_destroy` zeroes; `sem_trywait` was missing from `<semaphore.h>` and its dead self-include removed — this libc cannot block, which the header now says |
| `signal.yc` | added `sigdelset`, `sigismember`, `sigpending` (declared as `int sigpending(void)`, the argument in the old header was wrong), `pthread_sigmask`; `sys_siglist`/`sys_signame` now have 32 entries matching `include/signal.h`'s numbering; `sigaddset`/`sigemptyset` set `errno = EINVAL` for a bad signal number or a null set |
| `netdb.yc` | `getaddrinfo`/`getnameinfo` answer `EAI_NONAME` instead of `-1` and write nothing to stdout; `freeaddrinfo` prints nothing; `gai_strerror` names every `EAI_*` code; `<netdb.h>` gained the POSIX `AI_*`/`NI_*`/`EAI_*` sets (musl's numbers) and the `getnameinfo` declaration |
| `stdlib.yc` | `div`/`ldiv`/`lldiv` with `div_t`/`ldiv_t`/`lldiv_t` in both headers; `system()` returns the command's exit status (`status >> 8`, `128 + signal` for a killed child) rather than the raw wait status; `random()`/`srandom()` answer POSIX's `[0, 32767]` from the high bits of the state and no longer turn a zero seed into one; `strtod` skips the same whitespace `<ctype.h>`'s `isspace` knows |
| `stdio/scanf.yc` | `vscanf`, the C-mandated member of the family, was absent |
| `math_runtime.yc` | `fmax`/`fmaxf` next to the existing `fmaxl`; `libm/include/math.h` now declares all three (it declared none) |
| `syscalls.c` | `fsync` keeps its answer with a comment saying why it is already true, and `fdatasync` exists and is declared in `<unistd.h>` (both headers), where before it was neither |
| `dirent.yc` | `fdopendir` checks the descriptor with `fcntl(fd, F_GETFD)` and answers `EBADF` for one that is not open; on allocation failure it sets `errno = ENOMEM` and leaves the descriptor the caller's (`takes(fd)` already says it is only adopted on success) |
| `atoi.yc` | `strtol`/`strtoull` (and so `strtol`/`strtoul`) answer "as if no conversion" for a base outside 2..36 |
| `fnmatch.yc` | bracket expressions understand POSIX character classes (`[[:alpha:]]`, …), which `apps/make`'s rules and any shell-style pattern written against another libc rely on |

Still open from the list above, deliberately: the `<complex.h>` body (only the
accessors exist), `qsort`'s `(a, n, sz)` shape and other dialect-shaped APIs,
`mktime`'s DST gap, `gets`/`vscanf`'s place in the C standard this libc targets,
`getmntent`'s invented defaults, `setbuf`/`setvbuf` ignoring their arguments,
`scanf`'s `%%`, collating/equivalence bracket forms, and the module wiring of the
ten module units that are not in `MODULE_SRCS`.
