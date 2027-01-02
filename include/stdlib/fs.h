// Copyright (C) 2010-2020 Ali Gholami Rudi <ali at rudi dot ir> (neatlibc)
// Please check the LICENCE section of README for copying conditions.
// Modified by:
// Copyright (c) 2025-2026 Mateusz Stadnik <matgla@live.com>

/* C header of yasc module stdlib.fs (fs.yc), written by yasc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_STDLIB_FS_H
#define YASC_MODULE_STDLIB_FS_H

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

#ifndef YASC_MODULE_STDLIB_FS_BLOCKS

#endif

#ifdef __YASC__
#pragma yasc import stdlib.fs
#else
typedef __SIZE_TYPE__ size_t;
int mkstemp(char * t) __attribute__((__nonnull__(1)));
char * mkdtemp(char * t) __attribute__((__nonnull__(1)));
__yasc_unimplemented("mkostemp is not written yet") int mkostemp(char * t, int flags) __attribute__((__nonnull__(1)));
char * realpath(char const * path, char * resolved_path);
#endif

#endif
