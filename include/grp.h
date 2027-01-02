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

/* sys.types: */
// Copyright (C) 2010-2020 Ali Gholami Rudi <ali at rudi dot ir> (neatlibc)
// Please check the LICENCE section of README for copying conditions.
// Modified by:
// Copyright (c) 2025-2026 Mateusz Stadnik <matgla@live.com>

/* C header of yasc module grp (grp.yc), written by yasc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_GRP_H
#define YASC_MODULE_GRP_H
#include <stdint.h>
#include <stddef.h>
#include <endian.h>

#ifndef YASC_MODULE_GRP_BLOCKS

#endif

#ifdef __YASC__
#pragma yasc import grp
#else
typedef __SIZE_TYPE__ size_t;
typedef uint16_t gid_t;
#ifndef __yasc_def_grp_group
#define __yasc_def_grp_group
struct group {
  char * gr_name;
  char * gr_passwd;
  gid_t gr_gid;
  char * * gr_mem;
};
#endif
struct group * getgrgid(gid_t gid);
struct group * getgrnam(char const * name) __attribute__((__nonnull__(1)));
int getgrgid_r(gid_t gid, struct group * grp, char buf[], size_t size, struct group * * result) __attribute__((__nonnull__(2, 3, 5)));
int getgrnam_r(char const * name, struct group * grp, char buf[], size_t size, struct group * * result) __attribute__((__nonnull__(1, 2, 3, 5)));
struct group * getgrent(void);
void setgrent(void);
void endgrent(void);
int getgrouplist(char const * user, gid_t group, gid_t * groups, int * ngroups) __attribute__((__nonnull__(1, 4)));
int setgroups(size_t size, gid_t const list[]);
int initgroups(char const * user, gid_t group) __attribute__((__nonnull__(1)));
#endif

#endif
