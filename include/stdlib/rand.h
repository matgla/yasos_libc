// Copyright (C) 2010-2020 Ali Gholami Rudi <ali at rudi dot ir> (neatlibc)
// Please check the LICENCE section of README for copying conditions.
// Modified by:
// Copyright (c) 2025-2026 Mateusz Stadnik <matgla@live.com>

/* C header of yasc module stdlib.rand (rand.yc), written by yasc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_STDLIB_RAND_H
#define YASC_MODULE_STDLIB_RAND_H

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

#ifndef YASC_MODULE_STDLIB_RAND_BLOCKS


#define RAND_MAX 0x7fffffff
#ifdef __TINYC__ /* tcc: these are constexpr constants, never redefined */
#pragma tcc yasc_constexpr RAND_MAX
#endif
#endif

#ifdef __YASC__
#pragma yasc import stdlib.rand
#else
typedef __SIZE_TYPE__ size_t;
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
#endif

#endif
