/* C header of yasc module byteswap (byteswap.yc), written by tcc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_BYTESWAP_H
#define YASC_MODULE_BYTESWAP_H
#include <stdint.h>

#ifdef __YASC__
#pragma yasc import byteswap
#else
uint16_t bswap_16(uint16_t x);
uint32_t bswap_32(uint32_t x);
uint64_t bswap_64(uint64_t x);
#endif

#endif
