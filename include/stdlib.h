// Copyright (C) 2010-2020 Ali Gholami Rudi <ali at rudi dot ir> (neatlibc)
// Please check the LICENCE section of README for copying conditions.
// Modified by:
// Copyright (c) 2025-2026 Mateusz Stadnik <matgla@live.com>

/* stdlib.conv: */
// Copyright (C) 2010-2020 Ali Gholami Rudi <ali at rudi dot ir> (neatlibc)
// strtol, strtoul: Copyright (C) 2020 Marcel Rodrigues (neatlibc)
// Please check the LICENCE section of README for copying conditions.
// Modified by:
// Copyright (c) 2025-2026 Mateusz Stadnik <matgla@live.com>

/* stdlib.mb: */
// Copyright (c) 2026 Mateusz Stadnik <matgla@live.com>
//
// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files (the "Software"), to deal
// in the Software without restriction, including without limitation the rights
// to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
// copies of the Software, and to permit persons to whom the Software is
// furnished to do so, subject to the following conditions:
//
// The above copyright notice and this permission notice shall be included in
// all copies or substantial portions of the Software.
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
// SOFTWARE.

/* stdlib.sort: */
// Copyright (C) 2010-2020 Ali Gholami Rudi <ali at rudi dot ir> (neatlibc)
// qsort is based on musl libc's qsort.c, Copyright (C) 2005-2011 Rich Felker
// (MIT licence)
// Please check the LICENCE section of README for copying conditions.
// Modified by:
// Copyright (c) 2025-2026 Mateusz Stadnik <matgla@live.com>

/* fcntl: */
// Copyright (c) 2026 Mateusz Stadnik <matgla@live.com>
//
// Permission is hereby granted, free of charge, to any person obtaining a copy
// of this software and associated documentation files (the "Software"), to deal
// in the Software without restriction, including without limitation the rights
// to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
// copies of the Software, and to permit persons to whom the Software is
// furnished to do so, subject to the following conditions:
//
// THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
// IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
// FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
// AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
// LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
// OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
// SOFTWARE.

/* C header of yasc module stdlib (stdlib.yc), written by yasc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_STDLIB_H
#define YASC_MODULE_STDLIB_H
#include <stddef.h>

/* attributes C compilers other than tcc may not know */
#ifndef __yasc_unimplemented
#if defined(__TINYC__) && defined(__has_attribute)
#if __has_attribute(__yasc_unimplemented__)
#define __yasc_unimplemented(why) __attribute__((__yasc_unimplemented__(why)))
#endif
#endif
#ifndef __yasc_unimplemented
#if defined(__GNUC__) || defined(__clang__) || defined(__TINYC__)
#define __yasc_unimplemented(why) __attribute__((__deprecated__("unimplemented: " why)))
#else
#define __yasc_unimplemented(why)
#endif
#endif
#endif

#ifndef YASC_MODULE_STDLIB_BLOCKS


#define MB_CUR_MAX 1

#define EXIT_SUCCESS 0
#define EXIT_FAILURE 1

#define RAND_MAX 0x7fffffff

#define O_RDWR 00002
#define O_NOCTTY 00400
#define O_APPEND 02000
#define O_SYNC 0010000
#define O_DSYNC 0010000
#define O_RSYNC 0010000
#define O_CLOFORK 040000000
#define O_CLOEXEC 02000000
#ifdef __TINYC__ /* tcc: these are constexpr constants, never redefined */
#pragma tcc yasc_constexpr MB_CUR_MAX
#pragma tcc yasc_constexpr EXIT_SUCCESS
#pragma tcc yasc_constexpr EXIT_FAILURE
#pragma tcc yasc_constexpr RAND_MAX
#pragma tcc yasc_constexpr O_RDWR
#pragma tcc yasc_constexpr O_NOCTTY
#pragma tcc yasc_constexpr O_APPEND
#pragma tcc yasc_constexpr O_SYNC
#pragma tcc yasc_constexpr O_DSYNC
#pragma tcc yasc_constexpr O_RSYNC
#pragma tcc yasc_constexpr O_CLOFORK
#pragma tcc yasc_constexpr O_CLOEXEC
#endif
#endif

#ifdef __YASC__
#pragma yasc import stdlib
#else
#define alloca(size) __builtin_alloca(size)
void free(void * ptr);
void * malloc(size_t size);
void * calloc(size_t n, size_t sz);
void * realloc(void * ptr, size_t size);
void * reallocarray(void * p, size_t n, size_t m);
int posix_memalign(void * * memptr, size_t alignment, size_t size);
void * aligned_alloc(size_t alignment, size_t size);
int atoi(char const * s) __attribute__((__nonnull__(1)));
long atol(char const * s) __attribute__((__nonnull__(1)));
long long atoll(char const * s) __attribute__((__nonnull__(1)));
double atof(char const * s) __attribute__((__nonnull__(1)));
long strtol(char const * s, char * * endptr, int base) __attribute__((__nonnull__(1)));
#if __STDC_VERSION__ > 201710L && !defined(__cplusplus)
long __yasc_cg_strtol(char const * s, const char * * endptr, int base) __asm__("strtol");
#define strtol(s, endptr, base) _Generic((endptr), const char * *: __yasc_cg_strtol, default: strtol)(s, endptr, base)
#endif
long long strtoll(char const * s, char * * endptr, int base) __attribute__((__nonnull__(1)));
#if __STDC_VERSION__ > 201710L && !defined(__cplusplus)
long long __yasc_cg_strtoll(char const * s, const char * * endptr, int base) __asm__("strtoll");
#define strtoll(s, endptr, base) _Generic((endptr), const char * *: __yasc_cg_strtoll, default: strtoll)(s, endptr, base)
#endif
unsigned long strtoul(char const * s, char * * endptr, int base) __attribute__((__nonnull__(1)));
#if __STDC_VERSION__ > 201710L && !defined(__cplusplus)
unsigned long __yasc_cg_strtoul(char const * s, const char * * endptr, int base) __asm__("strtoul");
#define strtoul(s, endptr, base) _Generic((endptr), const char * *: __yasc_cg_strtoul, default: strtoul)(s, endptr, base)
#endif
unsigned long long strtoull(char const * s, char * * endptr, int base) __attribute__((__nonnull__(1)));
#if __STDC_VERSION__ > 201710L && !defined(__cplusplus)
unsigned long long __yasc_cg_strtoull(char const * s, const char * * endptr, int base) __asm__("strtoull");
#define strtoull(s, endptr, base) _Generic((endptr), const char * *: __yasc_cg_strtoull, default: strtoull)(s, endptr, base)
#endif
double strtod(char const * s, char * * endptr) __attribute__((__nonnull__(1)));
#if __STDC_VERSION__ > 201710L && !defined(__cplusplus)
double __yasc_cg_strtod(char const * s, const char * * endptr) __asm__("strtod");
#define strtod(s, endptr) _Generic((endptr), const char * *: __yasc_cg_strtod, default: strtod)(s, endptr)
#endif
float strtof(char const * s, char * * endptr) __attribute__((__nonnull__(1)));
#if __STDC_VERSION__ > 201710L && !defined(__cplusplus)
float __yasc_cg_strtof(char const * s, const char * * endptr) __asm__("strtof");
#define strtof(s, endptr) _Generic((endptr), const char * *: __yasc_cg_strtof, default: strtof)(s, endptr)
#endif
long double strtold(char const * s, char * * endptr) __attribute__((__nonnull__(1)));
#if __STDC_VERSION__ > 201710L && !defined(__cplusplus)
long double __yasc_cg_strtold(char const * s, const char * * endptr) __asm__("strtold");
#define strtold(s, endptr) _Generic((endptr), const char * *: __yasc_cg_strtold, default: strtold)(s, endptr)
#endif
__yasc_unimplemented("radix-64 conversions are not written yet") long a64l(char const * s) __attribute__((__nonnull__(1)));
__yasc_unimplemented("radix-64 conversions are not written yet") char * l64a(long value);
#ifndef __yasc_def_stdlib_arith_div_t
#define __yasc_def_stdlib_arith_div_t
typedef struct {
  int quot;
  int rem;
} div_t;
#endif
#ifndef __yasc_def_stdlib_arith_ldiv_t
#define __yasc_def_stdlib_arith_ldiv_t
typedef struct {
  long int quot;
  long int rem;
} ldiv_t;
#endif
#ifndef __yasc_def_stdlib_arith_lldiv_t
#define __yasc_def_stdlib_arith_lldiv_t
typedef struct {
  long long int quot;
  long long int rem;
} lldiv_t;
#endif
int abs(int n);
long int labs(long int n);
long long int llabs(long long int n);
div_t div(int number, int denom);
ldiv_t ldiv(long int number, long int denom);
lldiv_t lldiv(long long int number, long long int denom);
typedef __SIZE_TYPE__ size_t;
typedef __WCHAR_TYPE__ wchar_t;
int mbtowc(wchar_t * pwc, char const * s, size_t n);
__yasc_unimplemented("only mbtowc of the multibyte functions is written") int mblen(char const * s, size_t n);
__yasc_unimplemented("only mbtowc of the multibyte functions is written") int wctomb(char * s, wchar_t wc);
__yasc_unimplemented("only mbtowc of the multibyte functions is written") size_t mbstowcs(wchar_t * pwcs, char const * s, size_t n) __attribute__((__nonnull__(2)));
__yasc_unimplemented("only mbtowc of the multibyte functions is written") size_t wcstombs(char * s, wchar_t const * pwcs, size_t n) __attribute__((__nonnull__(2)));
char * getenv(char const * name) __attribute__((__nonnull__(1)));
int setenv(char const * name, char const * value, int overwrite) __attribute__((__nonnull__(1)));
int unsetenv(char const * name) __attribute__((__nonnull__(1)));
int putenv(char const * string) __attribute__((__nonnull__(1)));
char * secure_getenv(char const * name) __attribute__((__nonnull__(1)));
__yasc_unimplemented("suboption parsing is not written yet") int getsubopt(char * * optionp, char * const tokens[], char * * valuep) __attribute__((__nonnull__(1, 2, 3)));
__attribute__((__noreturn__)) void exit(int status);
__attribute__((__noreturn__)) void _Exit(int status);
__attribute__((__noreturn__)) void abort(void);
int atexit(void(* func) (void)) __attribute__((__nonnull__(1)));
__attribute__((__noreturn__)) void quick_exit(int status);
int at_quick_exit(void(* func) (void)) __attribute__((__nonnull__(1)));
int system(char const * cmd);
void srand(unsigned int seed);
int rand(void);
void srandom(unsigned int seed);
long random(void);
__yasc_unimplemented("random() keeps a single state of its own") char * initstate(unsigned int seed, char * state, size_t size) __attribute__((__nonnull__(2)));
__yasc_unimplemented("random() keeps a single state of its own") char * setstate(char * state) __attribute__((__nonnull__(1)));
__yasc_unimplemented("the 48-bit generators are not written yet") double drand48(void);
__yasc_unimplemented("the 48-bit generators are not written yet") double erand48(unsigned short xsubi[3]) __attribute__((__nonnull__(1)));
__yasc_unimplemented("the 48-bit generators are not written yet") long lrand48(void);
__yasc_unimplemented("the 48-bit generators are not written yet") long nrand48(unsigned short xsubi[3]) __attribute__((__nonnull__(1)));
__yasc_unimplemented("the 48-bit generators are not written yet") long mrand48(void);
__yasc_unimplemented("the 48-bit generators are not written yet") long jrand48(unsigned short xsubi[3]) __attribute__((__nonnull__(1)));
__yasc_unimplemented("the 48-bit generators are not written yet") void srand48(long seedval);
__yasc_unimplemented("the 48-bit generators are not written yet") unsigned short * seed48(unsigned short const seed16v[3]) __attribute__((__nonnull__(1)));
__yasc_unimplemented("the 48-bit generators are not written yet") void lcong48(unsigned short const param[7]) __attribute__((__nonnull__(1)));
void qsort(void * base, size_t nel, size_t width, int(* compar) (void const *, void const *)) __attribute__((__nonnull__(4)));
__yasc_unimplemented("qsort_r is not written yet") void qsort_r(void * base, size_t nel, size_t width, int(* compar) (void const *, void const *, void const *), void const * arg) __attribute__((__nonnull__(4)));
void * bsearch(void const * key, void const * base, size_t nmemb, size_t size, int(* compar) (void const *, void const *)) __attribute__((__nonnull__(1, 5)));
int mkstemp(char * t) __attribute__((__nonnull__(1)));
char * mkdtemp(char * t) __attribute__((__nonnull__(1)));
__yasc_unimplemented("mkostemp is not written yet") int mkostemp(char * t, int flags) __attribute__((__nonnull__(1)));
char * realpath(char const * path, char * resolved_path);
__yasc_unimplemented("the kernel has no pseudo-terminals") int posix_openpt(int oflag);
__yasc_unimplemented("the kernel has no pseudo-terminals") int grantpt(int fildes);
__yasc_unimplemented("the kernel has no pseudo-terminals") int unlockpt(int fildes);
__yasc_unimplemented("the kernel has no pseudo-terminals") char * ptsname(int fildes);
__yasc_unimplemented("the kernel has no pseudo-terminals") int ptsname_r(int fildes, char buf[], size_t buflen) __attribute__((__nonnull__(2)));
__yasc_unimplemented("there is no DES encryption") void setkey(char const * key) __attribute__((__nonnull__(1)));
#endif

#endif
