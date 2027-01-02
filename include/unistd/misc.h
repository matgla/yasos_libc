// Copyright (C) 2010-2020 Ali Gholami Rudi <ali at rudi dot ir> (neatlibc)
// Please check the LICENCE section of README for copying conditions.
// Modified by:
// Copyright (c) 2025-2026 Mateusz Stadnik <matgla@live.com>

/* C header of yasc module unistd.misc (misc.yc), written by yasc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_UNISTD_MISC_H
#define YASC_MODULE_UNISTD_MISC_H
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

#ifndef YASC_MODULE_UNISTD_MISC_BLOCKS

#endif

#ifdef __YASC__
#pragma yasc import unistd.misc
#else
typedef __SIZE_TYPE__ size_t;
typedef intptr_t ssize_t;
int isatty(int fd);
__yasc_unimplemented("the kernel keeps no terminal names") char * ttyname(int fd);
__yasc_unimplemented("the kernel keeps no terminal names") int ttyname_r(int fd, char buf[], size_t size);
int gethostname(char name[], size_t size) __attribute__((__nonnull__(1)));
__yasc_unimplemented("the host name is fixed") int sethostname(char const * name, size_t size) __attribute__((__nonnull__(1)));
__yasc_unimplemented("there is no host id") long gethostid(void);
__yasc_unimplemented("the kernel has no entropy source yet") int getentropy(void * buffer, size_t length);
void swab(void const * src, void * dest, ssize_t nbytes) __attribute__((__nonnull__(1, 2)));
__yasc_unimplemented("there is no DES encryption") char * crypt(char const * key, char const * salt) __attribute__((__nonnull__(1, 2)));
__yasc_unimplemented("there is no DES encryption") void encrypt(char block[64], int edflag) __attribute__((__nonnull__(1)));
#endif

#endif
