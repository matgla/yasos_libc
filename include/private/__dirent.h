// Copyright (C) 2010-2020 Ali Gholami Rudi <ali at rudi dot ir> (neatlibc)
// Please check the LICENCE section of README for copying conditions.
// Modified by:
// Copyright (c) 2025-2026 Mateusz Stadnik <matgla@live.com>

/* Internal C header of yasc module dirent (dirent.yc), written by yasc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_DIRENT_PRIVATE_H
#define YASC_MODULE_DIRENT_PRIVATE_H
#include <dirent.h>
#include <stdint.h>
#include <stddef.h>
#include <endian.h>

#ifdef __YASC__
#pragma yasc import dirent
#else
typedef __SIZE_TYPE__ size_t;
typedef intptr_t ssize_t;
struct dirent;
ssize_t getdents(int fd, struct dirent * de, size_t len) __attribute__((__nonnull__(2)));
#endif

#endif
