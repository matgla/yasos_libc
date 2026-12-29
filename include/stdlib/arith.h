// Copyright (C) 2010-2020 Ali Gholami Rudi <ali at rudi dot ir> (neatlibc)
// Please check the LICENCE section of README for copying conditions.
// Modified by:
// Copyright (c) 2025-2026 Mateusz Stadnik <matgla@live.com>

/* C header of yasc module stdlib.arith (arith.yc), written by yasc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_STDLIB_ARITH_H
#define YASC_MODULE_STDLIB_ARITH_H

#ifdef __YASC__
#pragma yasc import stdlib.arith
#else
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
#endif

#endif
