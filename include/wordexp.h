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

/* C header of yasc module wordexp (wordexp.yc), written by yasc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_WORDEXP_H
#define YASC_MODULE_WORDEXP_H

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

#ifndef YASC_MODULE_WORDEXP_BLOCKS


#define WRDE_DOOFFS 0x01
#define WRDE_APPEND 0x02
#define WRDE_NOCMD 0x04
#define WRDE_REUSE 0x08
#define WRDE_SHOWERR 0x10
#define WRDE_UNDEF 0x20
#define WRDE_NOSPACE 1
#define WRDE_BADCHAR 2
#define WRDE_BADVAL 3
#define WRDE_CMDSUB 4
#define WRDE_SYNTAX 5
#ifdef __TINYC__ /* tcc: these are constexpr constants, never redefined */
#pragma tcc yasc_constexpr WRDE_DOOFFS
#pragma tcc yasc_constexpr WRDE_APPEND
#pragma tcc yasc_constexpr WRDE_NOCMD
#pragma tcc yasc_constexpr WRDE_REUSE
#pragma tcc yasc_constexpr WRDE_SHOWERR
#pragma tcc yasc_constexpr WRDE_UNDEF
#pragma tcc yasc_constexpr WRDE_NOSPACE
#pragma tcc yasc_constexpr WRDE_BADCHAR
#pragma tcc yasc_constexpr WRDE_BADVAL
#pragma tcc yasc_constexpr WRDE_CMDSUB
#pragma tcc yasc_constexpr WRDE_SYNTAX
#endif
#endif

#ifdef __YASC__
#pragma yasc import wordexp
#else
typedef __SIZE_TYPE__ size_t;
#ifndef __yasc_def_wordexp_wordexp_t
#define __yasc_def_wordexp_wordexp_t
typedef struct {
  size_t we_wordc;
  char * * we_wordv;
  size_t we_offs;
} wordexp_t;
#endif
__yasc_unimplemented("wordexp is not written yet") int wordexp(char const * words, wordexp_t * pwordexp, int flags) __attribute__((__nonnull__(1, 2)));
__yasc_unimplemented("wordexp is not written yet") void wordfree(wordexp_t * pwordexp) __attribute__((__nonnull__(1)));
#endif

#endif
