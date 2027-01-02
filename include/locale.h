// Copyright (c) 2025 Mateusz Stadnik <matgla@live.com>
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

/* C header of yasc module locale (locale.yc), written by yasc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_LOCALE_H
#define YASC_MODULE_LOCALE_H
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

#ifndef YASC_MODULE_LOCALE_BLOCKS

#define LC_NUMERIC 0
#define LC_CTYPE 1
#define LC_TIME 2
#define LC_COLLATE 3
#define LC_MONETARY 4
#define LC_MESSAGES 5
#define LC_ALL 6
#define LC_NUMERIC_MASK (1 << LC_NUMERIC)
#define LC_CTYPE_MASK (1 << LC_CTYPE)
#define LC_TIME_MASK (1 << LC_TIME)
#define LC_COLLATE_MASK (1 << LC_COLLATE)
#define LC_MONETARY_MASK (1 << LC_MONETARY)
#define LC_MESSAGES_MASK (1 << LC_MESSAGES)
#define LC_ALL_MASK ((1 << LC_ALL) - 1)
#define LC_GLOBAL_LOCALE 255
#ifdef __TINYC__ /* tcc: these are constexpr constants, never redefined */
#pragma tcc yasc_constexpr LC_NUMERIC
#pragma tcc yasc_constexpr LC_CTYPE
#pragma tcc yasc_constexpr LC_TIME
#pragma tcc yasc_constexpr LC_COLLATE
#pragma tcc yasc_constexpr LC_MONETARY
#pragma tcc yasc_constexpr LC_MESSAGES
#pragma tcc yasc_constexpr LC_ALL
#pragma tcc yasc_constexpr LC_NUMERIC_MASK
#pragma tcc yasc_constexpr LC_CTYPE_MASK
#pragma tcc yasc_constexpr LC_TIME_MASK
#pragma tcc yasc_constexpr LC_COLLATE_MASK
#pragma tcc yasc_constexpr LC_MONETARY_MASK
#pragma tcc yasc_constexpr LC_MESSAGES_MASK
#pragma tcc yasc_constexpr LC_ALL_MASK
#pragma tcc yasc_constexpr LC_GLOBAL_LOCALE
#endif
#endif

#ifdef __YASC__
#pragma yasc import locale
#else
typedef unsigned char locale_t;
#ifndef __yasc_def_locale_lconv
#define __yasc_def_locale_lconv
struct lconv {
  char * currency_symbol;
  char * decimal_point;
  char frac_digits;
  char * grouping;
  char * int_curr_symbol;
  char int_frac_digits;
  char int_n_cs_precedes;
  char int_n_sep_by_space;
  char int_n_sign_posn;
  char int_p_cs_precedes;
  char int_p_sep_by_space;
  char int_p_sign_posn;
  char * mon_decimal_point;
  char * mon_grouping;
  char * mon_thousands_sep;
  char * negative_sign;
  char n_cs_precedes;
  char n_sep_by_space;
  char n_sign_posn;
  char * positive_sign;
  char p_cs_precedes;
  char p_sep_by_space;
  char p_sign_posn;
  char * thousands_sep;
};
#endif
char * setlocale(int category, char const * locale);
struct lconv * localeconv(void);
__yasc_unimplemented("only the C locale: no locale objects") locale_t newlocale(int category_mask, char const * locale, locale_t base) __attribute__((__nonnull__(2)));
__yasc_unimplemented("only the C locale: no locale objects") locale_t duplocale(locale_t locale);
__yasc_unimplemented("only the C locale: no locale objects") void freelocale(locale_t locobj);
__yasc_unimplemented("only the C locale: no locale objects") locale_t uselocale(locale_t locale);
const char * getlocalename_l(int category, locale_t locale);
#endif

#endif
