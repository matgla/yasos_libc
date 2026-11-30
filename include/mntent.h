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

/* C header of yasc module mntent (mntent.yc), written by tcc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_MNTENT_H
#define YASC_MODULE_MNTENT_H
#include <stdio.h>

#define MNTTAB "/etc/fstab"
#define MOUNTED "/proc/mounts"
#define _PATH_MNTTAB "/etc/fstab"
#define _PATH_MOUNTED "/proc/mounts"
#define MNTTYPE_IGNORE "ignore"
#define MNTOPT_DEFAULTS "defaults"
#define MNTOPT_RO "ro"
#define MNTOPT_RW "rw"
#ifdef __TINYC__ /* tcc: these are constexpr constants, never redefined */
#pragma tcc yasc_constexpr MNTTAB
#pragma tcc yasc_constexpr MOUNTED
#pragma tcc yasc_constexpr _PATH_MNTTAB
#pragma tcc yasc_constexpr _PATH_MOUNTED
#pragma tcc yasc_constexpr MNTTYPE_IGNORE
#pragma tcc yasc_constexpr MNTOPT_DEFAULTS
#pragma tcc yasc_constexpr MNTOPT_RO
#pragma tcc yasc_constexpr MNTOPT_RW
#endif

#ifdef __YASC__
#pragma yasc import mntent
#else
struct mntent {
  char * mnt_fsname;
  char * mnt_dir;
  char * mnt_type;
  char * mnt_opts;
  int mnt_freq;
  int mnt_passno;
};
int endmntent(FILE * streamp);
FILE * setmntent(char const * filename, char const * type) __attribute__((__nonnull__(1, 2)));
struct mntent * getmntent(FILE * stream) __attribute__((__nonnull__(1)));
int addmntent(FILE * stream, struct mntent const * mnt) __attribute__((__nonnull__(1, 2)));
char * hasmntopt(struct mntent const * mnt, char const * opt) __attribute__((__nonnull__(1, 2)));
#endif

#endif
