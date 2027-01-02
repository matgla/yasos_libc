// Copyright (c) 2025-2026 Mateusz Stadnik <matgla@live.com>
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

/* locale: */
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

/* C header of yasc module wctype (wctype.yc), written by yasc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_WCTYPE_H
#define YASC_MODULE_WCTYPE_H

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

#ifndef YASC_MODULE_WCTYPE_BLOCKS



#define WEOF 0xffffffffU
#ifdef __TINYC__ /* tcc: these are constexpr constants, never redefined */
#pragma tcc yasc_constexpr WEOF
#endif
#endif

#ifdef __YASC__
#pragma yasc import wctype
#else
typedef __WINT_TYPE__ wint_t;
typedef unsigned char locale_t;
typedef unsigned long wctype_t;
typedef unsigned long wctrans_t;
int iswalnum(wint_t wc);
__yasc_unimplemented("no locale-aware classes") int iswalnum_l(wint_t wc, locale_t locale);
int iswalpha(wint_t wc);
__yasc_unimplemented("no locale-aware classes") int iswalpha_l(wint_t wc, locale_t locale);
int iswblank(wint_t wc);
__yasc_unimplemented("no locale-aware classes") int iswblank_l(wint_t wc, locale_t locale);
int iswcntrl(wint_t wc);
__yasc_unimplemented("no locale-aware classes") int iswcntrl_l(wint_t wc, locale_t locale);
int iswdigit(wint_t wc);
__yasc_unimplemented("no locale-aware classes") int iswdigit_l(wint_t wc, locale_t locale);
int iswgraph(wint_t wc);
__yasc_unimplemented("no locale-aware classes") int iswgraph_l(wint_t wc, locale_t locale);
int iswlower(wint_t wc);
__yasc_unimplemented("no locale-aware classes") int iswlower_l(wint_t wc, locale_t locale);
int iswprint(wint_t wc);
__yasc_unimplemented("no locale-aware classes") int iswprint_l(wint_t wc, locale_t locale);
int iswpunct(wint_t wc);
__yasc_unimplemented("no locale-aware classes") int iswpunct_l(wint_t wc, locale_t locale);
int iswspace(wint_t wc);
__yasc_unimplemented("no locale-aware classes") int iswspace_l(wint_t wc, locale_t locale);
int iswupper(wint_t wc);
__yasc_unimplemented("no locale-aware classes") int iswupper_l(wint_t wc, locale_t locale);
int iswxdigit(wint_t wc);
__yasc_unimplemented("no locale-aware classes") int iswxdigit_l(wint_t wc, locale_t locale);
wctype_t wctype(char const * name) __attribute__((__nonnull__(1)));
__yasc_unimplemented("no locale-aware classes") wctype_t wctype_l(char const * name, locale_t locale) __attribute__((__nonnull__(1)));
int iswctype(wint_t wc, wctype_t desc);
__yasc_unimplemented("no locale-aware classes") int iswctype_l(wint_t wc, wctype_t desc, locale_t locale);
wint_t towlower(wint_t wc);
wint_t towlower_l(wint_t wc, locale_t locale);
wint_t towupper(wint_t wc);
wint_t towupper_l(wint_t wc, locale_t locale);
wctrans_t wctrans(char const * name) __attribute__((__nonnull__(1)));
__yasc_unimplemented("no locale-aware mappings") wctrans_t wctrans_l(char const * name, locale_t locale) __attribute__((__nonnull__(1)));
wint_t towctrans(wint_t wc, wctrans_t desc);
__yasc_unimplemented("no locale-aware mappings") wint_t towctrans_l(wint_t wc, wctrans_t desc, locale_t locale);
#endif

#endif
