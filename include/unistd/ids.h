// Copyright (C) 2010-2020 Ali Gholami Rudi <ali at rudi dot ir> (neatlibc)
// Please check the LICENCE section of README for copying conditions.
// Modified by:
// Copyright (c) 2025-2026 Mateusz Stadnik <matgla@live.com>

/* C header of yasc module unistd.ids (ids.yc), written by yasc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_UNISTD_IDS_H
#define YASC_MODULE_UNISTD_IDS_H
#include <stdint.h>
#include <stddef.h>
#include <endian.h>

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

#ifndef YASC_MODULE_UNISTD_IDS_BLOCKS

#endif

#ifdef __YASC__
#pragma yasc import unistd.ids
#else
typedef __SIZE_TYPE__ size_t;
typedef uint16_t gid_t;
typedef uint16_t uid_t;
uid_t getuid(void);
uid_t geteuid(void);
gid_t getgid(void);
gid_t getegid(void);
int getresuid(uid_t * ruid, uid_t * euid, uid_t * suid) __attribute__((__nonnull__(1, 2, 3)));
int getresgid(gid_t * rgid, gid_t * egid, gid_t * sgid) __attribute__((__nonnull__(1, 2, 3)));
int setuid(uid_t uid);
int seteuid(uid_t uid);
int setgid(gid_t gid);
int setegid(gid_t gid);
__yasc_unimplemented("the kernel keeps no saved ids") int setreuid(uid_t ruid, uid_t euid);
__yasc_unimplemented("the kernel keeps no saved ids") int setregid(gid_t rgid, gid_t egid);
__yasc_unimplemented("the kernel keeps no saved ids") int setresuid(uid_t ruid, uid_t euid, uid_t suid);
__yasc_unimplemented("the kernel keeps no saved ids") int setresgid(gid_t rgid, gid_t egid, gid_t sgid);
int getgroups(int size, gid_t * list);
char * getlogin(void);
int getlogin_r(char name[], size_t size) __attribute__((__nonnull__(1)));
#endif

#endif
