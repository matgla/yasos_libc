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

/* C header of yasc module stdint (stdint.yc), written by yasc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_STDINT_H
#define YASC_MODULE_STDINT_H
#include <limits.h>

#ifndef YASC_MODULE_STDINT_BLOCKS

#define __STDC_VERSION_STDINT_H__ 202311L
#define INT8_MIN (-127 - 1)
#define INT16_MIN (-32767 - 1)
#define INT32_MIN (-2147483647 - 1)
#define INT8_MAX 127
#define INT16_MAX 32767
#define INT32_MAX 2147483647
#define UINT8_MAX 0xff
#define UINT16_MAX 0xffff
#define UINT32_MAX 0xffffffffu
#define INT_LEAST8_MIN INT8_MIN
#define INT_LEAST16_MIN INT16_MIN
#define INT_LEAST32_MIN INT32_MIN
#define INT_LEAST8_MAX INT8_MAX
#define INT_LEAST16_MAX INT16_MAX
#define INT_LEAST32_MAX INT32_MAX
#define UINT_LEAST8_MAX UINT8_MAX
#define UINT_LEAST16_MAX UINT16_MAX
#define UINT_LEAST32_MAX UINT32_MAX
#define INT_FAST8_MIN INT8_MIN
#define INT_FAST16_MIN INT16_MIN
#define INT_FAST32_MIN INT32_MIN
#define INT_FAST8_MAX INT8_MAX
#define INT_FAST16_MAX INT16_MAX
#define INT_FAST32_MAX INT32_MAX
#define UINT_FAST8_MAX UINT8_MAX
#define UINT_FAST16_MAX UINT16_MAX
#define UINT_FAST32_MAX UINT32_MAX
#if __x86_64__
#define INT64_MIN (-9223372036854775807L - 1)
#define INT64_MAX 9223372036854775807L
#define UINT64_MAX 0xffffffffffffffffUL
#define INT_LEAST64_MIN INT64_MIN
#define INT_LEAST64_MAX INT64_MAX
#define UINT_LEAST64_MAX UINT64_MAX
#define INT_FAST64_MIN INT64_MIN
#define INT_FAST64_MAX INT64_MAX
#define UINT_FAST64_MAX UINT64_MAX
#define INTMAX_MIN INT64_MIN
#define INTMAX_MAX INT64_MAX
#define UINTMAX_MAX UINT64_MAX
#else
#define INT64_MIN (-9223372036854775807LL - 1)
#define INT64_MAX 9223372036854775807LL
#define UINT64_MAX 0xffffffffffffffffULL
#define INT_LEAST64_MIN INT64_MIN
#define INT_LEAST64_MAX INT64_MAX
#define UINT_LEAST64_MAX UINT64_MAX
#define INT_FAST64_MIN INT64_MIN
#define INT_FAST64_MAX INT64_MAX
#define UINT_FAST64_MAX UINT64_MAX
#define INTMAX_MIN INT64_MIN
#define INTMAX_MAX INT64_MAX
#define UINTMAX_MAX UINT64_MAX
#endif
#if defined ( __x86_64__ ) || defined ( __aarch64__ )
#define SIZE_MAX 18446744073709551615lu
#define UINTPTR_MAX SIZE_MAX
#define PTRDIFF_MAX 9223372036854775807L
#define PTRDIFF_MIN (-PTRDIFF_MAX - 1)
#define INTPTR_MAX PTRDIFF_MAX
#define INTPTR_MIN PTRDIFF_MIN
#else
#define SIZE_MAX 0xffffffffu
#define UINTPTR_MAX SIZE_MAX
#define PTRDIFF_MAX 2147483647
#define PTRDIFF_MIN (-PTRDIFF_MAX - 1)
#define INTPTR_MAX PTRDIFF_MAX
#define INTPTR_MIN PTRDIFF_MIN
#endif
#define SIG_ATOMIC_MIN CHAR_MIN
#define SIG_ATOMIC_MAX CHAR_MAX
#if defined ( __WCHAR_MAX__ )
#define WCHAR_MAX __WCHAR_MAX__
#define WCHAR_MIN __WCHAR_MIN__
#else
#define WCHAR_MAX INT32_MAX
#define WCHAR_MIN INT32_MIN
#endif
#define WINT_MAX 0xffffffffU
#define WINT_MIN 0U
#define INT8_WIDTH 8
#define INT16_WIDTH 16
#define INT32_WIDTH 32
#define INT64_WIDTH 64
#define INT_LEAST8_WIDTH 8
#define INT_LEAST16_WIDTH 16
#define INT_LEAST32_WIDTH 32
#define INT_LEAST64_WIDTH 64
#define INT_FAST8_WIDTH 8
#define INT_FAST16_WIDTH 16
#define INT_FAST32_WIDTH 32
#define INT_FAST64_WIDTH 64
#define UINT8_WIDTH 8
#define UINT16_WIDTH 16
#define UINT32_WIDTH 32
#define UINT64_WIDTH 64
#define UINT_LEAST8_WIDTH 8
#define UINT_LEAST16_WIDTH 16
#define UINT_LEAST32_WIDTH 32
#define UINT_LEAST64_WIDTH 64
#define UINT_FAST8_WIDTH 8
#define UINT_FAST16_WIDTH 16
#define UINT_FAST32_WIDTH 32
#define UINT_FAST64_WIDTH 64
#define INTMAX_WIDTH 64
#define UINTMAX_WIDTH 64
#if defined ( __x86_64__ ) || defined ( __aarch64__ )
#define INTPTR_WIDTH 64
#define UINTPTR_WIDTH 64
#define PTRDIFF_WIDTH 64
#define SIZE_WIDTH 64
#else
#define INTPTR_WIDTH 32
#define UINTPTR_WIDTH 32
#define PTRDIFF_WIDTH 32
#define SIZE_WIDTH 32
#endif
#define SIG_ATOMIC_WIDTH 8
#define WCHAR_WIDTH 32
#define WINT_WIDTH 32
#if __x86_64__
#ifndef __YASC__
#define INT64_C(c) c ## L
#endif
#ifndef __YASC__
#define UINT64_C(c) c ## UL
#endif
#ifndef __YASC__
#define INTMAX_C(c) c ## L
#endif
#ifndef __YASC__
#define UINTMAX_C(c) c ## UL
#endif
#else
#ifndef __YASC__
#define INT64_C(c) c ## LL
#endif
#ifndef __YASC__
#define UINT64_C(c) c ## ULL
#endif
#ifndef __YASC__
#define INTMAX_C(c) c ## LL
#endif
#ifndef __YASC__
#define UINTMAX_C(c) c ## ULL
#endif
#endif
#ifdef __TINYC__ /* tcc: these are constexpr constants, never redefined */
#pragma tcc yasc_constexpr __STDC_VERSION_STDINT_H__
#pragma tcc yasc_constexpr INT8_MIN
#pragma tcc yasc_constexpr INT16_MIN
#pragma tcc yasc_constexpr INT32_MIN
#pragma tcc yasc_constexpr INT8_MAX
#pragma tcc yasc_constexpr INT16_MAX
#pragma tcc yasc_constexpr INT32_MAX
#pragma tcc yasc_constexpr UINT8_MAX
#pragma tcc yasc_constexpr UINT16_MAX
#pragma tcc yasc_constexpr UINT32_MAX
#pragma tcc yasc_constexpr INT_LEAST8_MIN
#pragma tcc yasc_constexpr INT_LEAST16_MIN
#pragma tcc yasc_constexpr INT_LEAST32_MIN
#pragma tcc yasc_constexpr INT_LEAST8_MAX
#pragma tcc yasc_constexpr INT_LEAST16_MAX
#pragma tcc yasc_constexpr INT_LEAST32_MAX
#pragma tcc yasc_constexpr UINT_LEAST8_MAX
#pragma tcc yasc_constexpr UINT_LEAST16_MAX
#pragma tcc yasc_constexpr UINT_LEAST32_MAX
#pragma tcc yasc_constexpr INT_FAST8_MIN
#pragma tcc yasc_constexpr INT_FAST16_MIN
#pragma tcc yasc_constexpr INT_FAST32_MIN
#pragma tcc yasc_constexpr INT_FAST8_MAX
#pragma tcc yasc_constexpr INT_FAST16_MAX
#pragma tcc yasc_constexpr INT_FAST32_MAX
#pragma tcc yasc_constexpr UINT_FAST8_MAX
#pragma tcc yasc_constexpr UINT_FAST16_MAX
#pragma tcc yasc_constexpr UINT_FAST32_MAX
#pragma tcc yasc_constexpr INT64_MIN
#pragma tcc yasc_constexpr INT64_MAX
#pragma tcc yasc_constexpr UINT64_MAX
#pragma tcc yasc_constexpr INT_LEAST64_MIN
#pragma tcc yasc_constexpr INT_LEAST64_MAX
#pragma tcc yasc_constexpr UINT_LEAST64_MAX
#pragma tcc yasc_constexpr INT_FAST64_MIN
#pragma tcc yasc_constexpr INT_FAST64_MAX
#pragma tcc yasc_constexpr UINT_FAST64_MAX
#pragma tcc yasc_constexpr INTMAX_MIN
#pragma tcc yasc_constexpr INTMAX_MAX
#pragma tcc yasc_constexpr UINTMAX_MAX
#pragma tcc yasc_constexpr SIZE_MAX
#pragma tcc yasc_constexpr UINTPTR_MAX
#pragma tcc yasc_constexpr PTRDIFF_MAX
#pragma tcc yasc_constexpr PTRDIFF_MIN
#pragma tcc yasc_constexpr INTPTR_MAX
#pragma tcc yasc_constexpr INTPTR_MIN
#pragma tcc yasc_constexpr SIG_ATOMIC_MIN
#pragma tcc yasc_constexpr SIG_ATOMIC_MAX
#pragma tcc yasc_constexpr WCHAR_MAX
#pragma tcc yasc_constexpr WCHAR_MIN
#pragma tcc yasc_constexpr WINT_MAX
#pragma tcc yasc_constexpr WINT_MIN
#pragma tcc yasc_constexpr INT8_WIDTH
#pragma tcc yasc_constexpr INT16_WIDTH
#pragma tcc yasc_constexpr INT32_WIDTH
#pragma tcc yasc_constexpr INT64_WIDTH
#pragma tcc yasc_constexpr INT_LEAST8_WIDTH
#pragma tcc yasc_constexpr INT_LEAST16_WIDTH
#pragma tcc yasc_constexpr INT_LEAST32_WIDTH
#pragma tcc yasc_constexpr INT_LEAST64_WIDTH
#pragma tcc yasc_constexpr INT_FAST8_WIDTH
#pragma tcc yasc_constexpr INT_FAST16_WIDTH
#pragma tcc yasc_constexpr INT_FAST32_WIDTH
#pragma tcc yasc_constexpr INT_FAST64_WIDTH
#pragma tcc yasc_constexpr UINT8_WIDTH
#pragma tcc yasc_constexpr UINT16_WIDTH
#pragma tcc yasc_constexpr UINT32_WIDTH
#pragma tcc yasc_constexpr UINT64_WIDTH
#pragma tcc yasc_constexpr UINT_LEAST8_WIDTH
#pragma tcc yasc_constexpr UINT_LEAST16_WIDTH
#pragma tcc yasc_constexpr UINT_LEAST32_WIDTH
#pragma tcc yasc_constexpr UINT_LEAST64_WIDTH
#pragma tcc yasc_constexpr UINT_FAST8_WIDTH
#pragma tcc yasc_constexpr UINT_FAST16_WIDTH
#pragma tcc yasc_constexpr UINT_FAST32_WIDTH
#pragma tcc yasc_constexpr UINT_FAST64_WIDTH
#pragma tcc yasc_constexpr INTMAX_WIDTH
#pragma tcc yasc_constexpr UINTMAX_WIDTH
#pragma tcc yasc_constexpr INTPTR_WIDTH
#pragma tcc yasc_constexpr UINTPTR_WIDTH
#pragma tcc yasc_constexpr PTRDIFF_WIDTH
#pragma tcc yasc_constexpr SIZE_WIDTH
#pragma tcc yasc_constexpr SIG_ATOMIC_WIDTH
#pragma tcc yasc_constexpr WCHAR_WIDTH
#pragma tcc yasc_constexpr WINT_WIDTH
#endif
#endif

#ifdef __YASC__
#pragma yasc import stdint
#else
typedef signed char int8_t;
typedef short int16_t;
typedef int int32_t;
typedef unsigned char uint8_t;
typedef unsigned short uint16_t;
typedef unsigned int uint32_t;
#if __x86_64__
typedef long int64_t;
typedef unsigned long uint64_t;
typedef long intptr_t;
typedef unsigned long uintptr_t;
#else
typedef long long int64_t;
typedef unsigned long long uint64_t;
typedef int intptr_t;
typedef unsigned int uintptr_t;
#endif
typedef int8_t int_least8_t;
typedef int16_t int_least16_t;
typedef int32_t int_least32_t;
typedef int64_t int_least64_t;
typedef uint8_t uint_least8_t;
typedef uint16_t uint_least16_t;
typedef uint32_t uint_least32_t;
typedef uint64_t uint_least64_t;
typedef int8_t int_fast8_t;
typedef int16_t int_fast16_t;
typedef int32_t int_fast32_t;
typedef int64_t int_fast64_t;
typedef uint8_t uint_fast8_t;
typedef uint16_t uint_fast16_t;
typedef uint32_t uint_fast32_t;
typedef uint64_t uint_fast64_t;
typedef int64_t intmax_t;
typedef uint64_t uintmax_t;
#define INT8_C(c) c
#define INT16_C(c) c
#define INT32_C(c) c
#define UINT8_C(c) c
#define UINT16_C(c) c
#define UINT32_C(c) c ## U
#endif

#endif
