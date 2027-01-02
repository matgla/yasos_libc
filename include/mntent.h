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

/* C header of yasc module mntent (mntent.yc), written by yasc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_MNTENT_H
#define YASC_MODULE_MNTENT_H
#include <stdio.h>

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

#ifndef YASC_MODULE_MNTENT_BLOCKS

#define MNTTAB "/etc/fstab"
#define MOUNTED "/proc/mounts"
#define _PATH_MNTTAB "/etc/fstab"
#define _PATH_MOUNTED "/proc/mounts"
#define MNTTYPE_IGNORE "ignore"
#define MNTTYPE_NFS "nfs"
#define MNTTYPE_SWAP "swap"
#define MNTOPT_DEFAULTS "defaults"
#define MNTOPT_RO "ro"
#define MNTOPT_RW "rw"
#define MNTOPT_SUID "suid"
#define MNTOPT_NOSUID "nosuid"
#define MNTOPT_NOAUTO "noauto"
#ifdef __TINYC__ /* tcc: these are constexpr constants, never redefined */
#pragma tcc yasc_constexpr MNTTAB
#pragma tcc yasc_constexpr MOUNTED
#pragma tcc yasc_constexpr _PATH_MNTTAB
#pragma tcc yasc_constexpr _PATH_MOUNTED
#pragma tcc yasc_constexpr MNTTYPE_IGNORE
#pragma tcc yasc_constexpr MNTTYPE_NFS
#pragma tcc yasc_constexpr MNTTYPE_SWAP
#pragma tcc yasc_constexpr MNTOPT_DEFAULTS
#pragma tcc yasc_constexpr MNTOPT_RO
#pragma tcc yasc_constexpr MNTOPT_RW
#pragma tcc yasc_constexpr MNTOPT_SUID
#pragma tcc yasc_constexpr MNTOPT_NOSUID
#pragma tcc yasc_constexpr MNTOPT_NOAUTO
#endif
#endif

#ifdef __YASC__
#pragma yasc import mntent
#else
#ifndef __yasc_def_mntent_mntent
#define __yasc_def_mntent_mntent
struct mntent {
  char * mnt_fsname;
  char * mnt_dir;
  char * mnt_type;
  char * mnt_opts;
  int mnt_freq;
  int mnt_passno;
};
#endif
int endmntent(FILE * streamp);
FILE * setmntent(char const * filename, char const * type) __attribute__((__nonnull__(1, 2)));
struct mntent * getmntent(FILE * stream) __attribute__((__nonnull__(1)));
__yasc_unimplemented("no reentrant reader: use getmntent") struct mntent * getmntent_r(FILE * stream, struct mntent * result, char buffer[], int bufsize) __attribute__((__nonnull__(1, 2)));
int addmntent(FILE * stream, struct mntent const * mnt) __attribute__((__nonnull__(1, 2)));
char * hasmntopt(struct mntent const * mnt, char const * opt) __attribute__((__nonnull__(1, 2)));
#endif

#endif
