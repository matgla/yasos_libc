// Copyright (C) 2010-2020 Ali Gholami Rudi <ali at rudi dot ir> (neatlibc)
// Please check the LICENCE section of README for copying conditions.
// Modified by:
// Copyright (c) 2025-2026 Mateusz Stadnik <matgla@live.com>

/* C header of yasc module stdlib.env (env.yc), written by yasc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_STDLIB_ENV_H
#define YASC_MODULE_STDLIB_ENV_H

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
#pragma yasc import stdlib.env
#else
char * getenv(char const * name) __attribute__((__nonnull__(1)));
int setenv(char const * name, char const * value, int overwrite) __attribute__((__nonnull__(1)));
int unsetenv(char const * name) __attribute__((__nonnull__(1)));
int putenv(char const * string) __attribute__((__nonnull__(1)));
char * secure_getenv(char const * name) __attribute__((__nonnull__(1)));
__yasc_unimplemented("suboption parsing is not written yet") int getsubopt(char * * optionp, char * const tokens[], char * * valuep) __attribute__((__nonnull__(1, 2, 3)));
#endif

#endif
