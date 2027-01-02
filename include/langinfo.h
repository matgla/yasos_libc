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

/* C header of yasc module langinfo (langinfo.yc), written by yasc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_LANGINFO_H
#define YASC_MODULE_LANGINFO_H

#ifndef YASC_MODULE_LANGINFO_BLOCKS

#define LC_NUMERIC 0
#define LC_CTYPE 1
#define LC_TIME 2
#define LC_MONETARY 4
#define LC_MESSAGES 5


#define CODESET 1
#define D_T_FMT 2
#define D_FMT 3
#define T_FMT 4
#define T_FMT_AMPM 5
#define AM_STR 6
#define PM_STR 7
#define DAY_1 8
#define DAY_2 9
#define DAY_3 10
#define DAY_4 11
#define DAY_5 12
#define DAY_6 13
#define DAY_7 14
#define ABDAY_1 15
#define ABDAY_2 16
#define ABDAY_3 17
#define ABDAY_4 18
#define ABDAY_5 19
#define ABDAY_6 20
#define ABDAY_7 21
#define MON_1 22
#define MON_2 23
#define MON_3 24
#define MON_4 25
#define MON_5 26
#define MON_6 27
#define MON_7 28
#define MON_8 29
#define MON_9 30
#define MON_10 31
#define MON_11 32
#define MON_12 33
#define ABMON_1 34
#define ABMON_2 35
#define ABMON_3 36
#define ABMON_4 37
#define ABMON_5 38
#define ABMON_6 39
#define ABMON_7 40
#define ABMON_8 41
#define ABMON_9 42
#define ABMON_10 43
#define ABMON_11 44
#define ABMON_12 45
#define RADIXCHAR 46
#define THOUSEP 47
#define YESEXPR 48
#define NOEXPR 49
#define CRNCYSTR 50
#define ERA 51
#define ERA_D_FMT 52
#define ALT_DIGITS 53
#define ERA_D_T_FMT 54
#define ERA_T_FMT 55
#define ALTMON_1 56
#define ALTMON_2 57
#define ALTMON_3 58
#define ALTMON_4 59
#define ALTMON_5 60
#define ALTMON_6 61
#define ALTMON_7 62
#define ALTMON_8 63
#define ALTMON_9 64
#define ALTMON_10 65
#define ALTMON_11 66
#define ALTMON_12 67
#define ABALTMON_1 68
#define ABALTMON_2 69
#define ABALTMON_3 70
#define ABALTMON_4 71
#define ABALTMON_5 72
#define ABALTMON_6 73
#define ABALTMON_7 74
#define ABALTMON_8 75
#define ABALTMON_9 76
#define ABALTMON_10 77
#define ABALTMON_11 78
#define ABALTMON_12 79
#ifdef __TINYC__ /* tcc: these are constexpr constants, never redefined */
#pragma tcc yasc_constexpr LC_NUMERIC
#pragma tcc yasc_constexpr LC_CTYPE
#pragma tcc yasc_constexpr LC_TIME
#pragma tcc yasc_constexpr LC_MONETARY
#pragma tcc yasc_constexpr LC_MESSAGES
#pragma tcc yasc_constexpr CODESET
#pragma tcc yasc_constexpr D_T_FMT
#pragma tcc yasc_constexpr D_FMT
#pragma tcc yasc_constexpr T_FMT
#pragma tcc yasc_constexpr T_FMT_AMPM
#pragma tcc yasc_constexpr AM_STR
#pragma tcc yasc_constexpr PM_STR
#pragma tcc yasc_constexpr DAY_1
#pragma tcc yasc_constexpr DAY_2
#pragma tcc yasc_constexpr DAY_3
#pragma tcc yasc_constexpr DAY_4
#pragma tcc yasc_constexpr DAY_5
#pragma tcc yasc_constexpr DAY_6
#pragma tcc yasc_constexpr DAY_7
#pragma tcc yasc_constexpr ABDAY_1
#pragma tcc yasc_constexpr ABDAY_2
#pragma tcc yasc_constexpr ABDAY_3
#pragma tcc yasc_constexpr ABDAY_4
#pragma tcc yasc_constexpr ABDAY_5
#pragma tcc yasc_constexpr ABDAY_6
#pragma tcc yasc_constexpr ABDAY_7
#pragma tcc yasc_constexpr MON_1
#pragma tcc yasc_constexpr MON_2
#pragma tcc yasc_constexpr MON_3
#pragma tcc yasc_constexpr MON_4
#pragma tcc yasc_constexpr MON_5
#pragma tcc yasc_constexpr MON_6
#pragma tcc yasc_constexpr MON_7
#pragma tcc yasc_constexpr MON_8
#pragma tcc yasc_constexpr MON_9
#pragma tcc yasc_constexpr MON_10
#pragma tcc yasc_constexpr MON_11
#pragma tcc yasc_constexpr MON_12
#pragma tcc yasc_constexpr ABMON_1
#pragma tcc yasc_constexpr ABMON_2
#pragma tcc yasc_constexpr ABMON_3
#pragma tcc yasc_constexpr ABMON_4
#pragma tcc yasc_constexpr ABMON_5
#pragma tcc yasc_constexpr ABMON_6
#pragma tcc yasc_constexpr ABMON_7
#pragma tcc yasc_constexpr ABMON_8
#pragma tcc yasc_constexpr ABMON_9
#pragma tcc yasc_constexpr ABMON_10
#pragma tcc yasc_constexpr ABMON_11
#pragma tcc yasc_constexpr ABMON_12
#pragma tcc yasc_constexpr RADIXCHAR
#pragma tcc yasc_constexpr THOUSEP
#pragma tcc yasc_constexpr YESEXPR
#pragma tcc yasc_constexpr NOEXPR
#pragma tcc yasc_constexpr CRNCYSTR
#pragma tcc yasc_constexpr ERA
#pragma tcc yasc_constexpr ERA_D_FMT
#pragma tcc yasc_constexpr ALT_DIGITS
#pragma tcc yasc_constexpr ERA_D_T_FMT
#pragma tcc yasc_constexpr ERA_T_FMT
#pragma tcc yasc_constexpr ALTMON_1
#pragma tcc yasc_constexpr ALTMON_2
#pragma tcc yasc_constexpr ALTMON_3
#pragma tcc yasc_constexpr ALTMON_4
#pragma tcc yasc_constexpr ALTMON_5
#pragma tcc yasc_constexpr ALTMON_6
#pragma tcc yasc_constexpr ALTMON_7
#pragma tcc yasc_constexpr ALTMON_8
#pragma tcc yasc_constexpr ALTMON_9
#pragma tcc yasc_constexpr ALTMON_10
#pragma tcc yasc_constexpr ALTMON_11
#pragma tcc yasc_constexpr ALTMON_12
#pragma tcc yasc_constexpr ABALTMON_1
#pragma tcc yasc_constexpr ABALTMON_2
#pragma tcc yasc_constexpr ABALTMON_3
#pragma tcc yasc_constexpr ABALTMON_4
#pragma tcc yasc_constexpr ABALTMON_5
#pragma tcc yasc_constexpr ABALTMON_6
#pragma tcc yasc_constexpr ABALTMON_7
#pragma tcc yasc_constexpr ABALTMON_8
#pragma tcc yasc_constexpr ABALTMON_9
#pragma tcc yasc_constexpr ABALTMON_10
#pragma tcc yasc_constexpr ABALTMON_11
#pragma tcc yasc_constexpr ABALTMON_12
#endif
#endif

#ifdef __YASC__
#pragma yasc import langinfo
#else
typedef unsigned char locale_t;
typedef int nl_item;
char * nl_langinfo(nl_item item);
char * nl_langinfo_l(nl_item item, locale_t locale);
#endif

#endif
