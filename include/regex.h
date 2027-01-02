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

/* C header of yasc module regex (regex.yc), written by yasc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_REGEX_H
#define YASC_MODULE_REGEX_H

#ifndef YASC_MODULE_REGEX_BLOCKS


#define REG_EXTENDED 1
#define REG_ICASE 2
#define REG_NEWLINE 4
#define REG_NOSUB 8
#define REG_MINIMAL 16
#define REG_NOTBOL 1
#define REG_NOTEOL 2
#define REG_OK 0
#define REG_NOMATCH 1
#define REG_BADPAT 2
#define REG_ECOLLATE 3
#define REG_ECTYPE 4
#define REG_EESCAPE 5
#define REG_ESUBREG 6
#define REG_EBRACK 7
#define REG_EPAREN 8
#define REG_EBRACE 9
#define REG_BADBR 10
#define REG_ERANGE 11
#define REG_ESPACE 12
#define REG_BADRPT 13
#ifdef __TINYC__ /* tcc: these are constexpr constants, never redefined */
#pragma tcc yasc_constexpr REG_EXTENDED
#pragma tcc yasc_constexpr REG_ICASE
#pragma tcc yasc_constexpr REG_NEWLINE
#pragma tcc yasc_constexpr REG_NOSUB
#pragma tcc yasc_constexpr REG_MINIMAL
#pragma tcc yasc_constexpr REG_NOTBOL
#pragma tcc yasc_constexpr REG_NOTEOL
#pragma tcc yasc_constexpr REG_OK
#pragma tcc yasc_constexpr REG_NOMATCH
#pragma tcc yasc_constexpr REG_BADPAT
#pragma tcc yasc_constexpr REG_ECOLLATE
#pragma tcc yasc_constexpr REG_ECTYPE
#pragma tcc yasc_constexpr REG_EESCAPE
#pragma tcc yasc_constexpr REG_ESUBREG
#pragma tcc yasc_constexpr REG_EBRACK
#pragma tcc yasc_constexpr REG_EPAREN
#pragma tcc yasc_constexpr REG_EBRACE
#pragma tcc yasc_constexpr REG_BADBR
#pragma tcc yasc_constexpr REG_ERANGE
#pragma tcc yasc_constexpr REG_ESPACE
#pragma tcc yasc_constexpr REG_BADRPT
#endif
#endif

#ifdef __YASC__
#pragma yasc import regex
#else
typedef __SIZE_TYPE__ size_t;
typedef long regoff_t;
struct regex_program;
#ifndef __yasc_def_regex_re_pattern_buffer
#define __yasc_def_regex_re_pattern_buffer
typedef struct re_pattern_buffer {
  size_t re_nsub;
  struct regex_program * __program;
} regex_t;
#endif
#ifndef __yasc_def_regex_regmatch_t
#define __yasc_def_regex_regmatch_t
typedef struct {
  regoff_t rm_so;
  regoff_t rm_eo;
} regmatch_t;
#endif
int regcomp(regex_t * preg, char const * regex, int cflags) __attribute__((__nonnull__(1, 2)));
int regexec(regex_t const * preg, char const * string, size_t nmatch, regmatch_t pmatch[], int eflags) __attribute__((__nonnull__(1, 2)));
void regfree(regex_t * preg) __attribute__((__nonnull__(1)));
size_t regerror(int errcode, regex_t const * preg, char errbuf[], size_t errbuf_size);
#endif

#endif
