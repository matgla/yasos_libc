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

/* C header of yasc module libintl (libintl.yc), written by tcc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_LIBINTL_H
#define YASC_MODULE_LIBINTL_H
#include <locale.h>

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

#ifdef __YASC__
#pragma yasc import libintl
#else
__yasc_unimplemented("message catalogs are not written yet") char * textdomain(char const * domainname);
__yasc_unimplemented("message catalogs are not written yet") char * bindtextdomain(char const * domainname, char const * dirname) __attribute__((__nonnull__(1)));
__yasc_unimplemented("message catalogs are not written yet") char * bind_textdomain_codeset(char const * domainname, char const * codeset) __attribute__((__nonnull__(1)));
__yasc_unimplemented("message catalogs are not written yet") char * gettext(char const * msgid) __attribute__((__nonnull__(1)));
__yasc_unimplemented("message catalogs are not written yet") char * gettext_l(char const * msgid, locale_t locale) __attribute__((__nonnull__(1)));
__yasc_unimplemented("message catalogs are not written yet") char * dgettext(char const * domainname, char const * msgid) __attribute__((__nonnull__(2)));
__yasc_unimplemented("message catalogs are not written yet") char * dgettext_l(char const * domainname, char const * msgid, locale_t locale) __attribute__((__nonnull__(2)));
__yasc_unimplemented("message catalogs are not written yet") char * dcgettext(char const * domainname, char const * msgid, int category) __attribute__((__nonnull__(2)));
__yasc_unimplemented("message catalogs are not written yet") char * dcgettext_l(char const * domainname, char const * msgid, int category, locale_t locale) __attribute__((__nonnull__(2)));
__yasc_unimplemented("message catalogs are not written yet") char * ngettext(char const * msgid1, char const * msgid2, unsigned long n) __attribute__((__nonnull__(1, 2)));
__yasc_unimplemented("message catalogs are not written yet") char * ngettext_l(char const * msgid1, char const * msgid2, unsigned long n, locale_t locale) __attribute__((__nonnull__(1, 2)));
__yasc_unimplemented("message catalogs are not written yet") char * dngettext(char const * domainname, char const * msgid1, char const * msgid2, unsigned long n) __attribute__((__nonnull__(2, 3)));
__yasc_unimplemented("message catalogs are not written yet") char * dngettext_l(char const * domainname, char const * msgid1, char const * msgid2, unsigned long n, locale_t locale) __attribute__((__nonnull__(2, 3)));
__yasc_unimplemented("message catalogs are not written yet") char * dcngettext(char const * domainname, char const * msgid1, char const * msgid2, unsigned long n, int category) __attribute__((__nonnull__(2, 3)));
__yasc_unimplemented("message catalogs are not written yet") char * dcngettext_l(char const * domainname, char const * msgid1, char const * msgid2, unsigned long n, int category, locale_t locale) __attribute__((__nonnull__(2, 3)));
#endif

#endif
