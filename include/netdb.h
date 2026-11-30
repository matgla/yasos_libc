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

/* C header of yasc module netdb (netdb.yc), written by tcc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_NETDB_H
#define YASC_MODULE_NETDB_H
#include <sys/socket.h>

#define AI_PASSIVE 0x01
#define AI_CANONNAME 0x02
#define AI_NUMERICHOST 0x04
#define AI_V4MAPPED 0x08
#define AI_ALL 0x10
#define AI_ADDRCONFIG 0x20
#define AI_NUMERICSERV 0x400
#define NI_NOFQDN 0x01
#define NI_NUMERICHOST 0x02
#define NI_NAMEREQD 0x04
#define NI_NUMERICSERV 0x08
#define NI_DGRAM 0x10
#define NI_NUMERICSCOPE 0x100
#define EAI_BADFLAGS (-1)
#define EAI_NONAME (-2)
#define EAI_AGAIN (-3)
#define EAI_FAIL (-4)
#define EAI_FAMILY (-6)
#define EAI_SOCKTYPE (-7)
#define EAI_SERVICE (-8)
#define EAI_MEMORY (-10)
#define EAI_SYSTEM (-11)
#define EAI_OVERFLOW (-12)
#ifdef __TINYC__ /* tcc: these are constexpr constants, never redefined */
#pragma tcc yasc_constexpr AI_PASSIVE
#pragma tcc yasc_constexpr AI_CANONNAME
#pragma tcc yasc_constexpr AI_NUMERICHOST
#pragma tcc yasc_constexpr AI_V4MAPPED
#pragma tcc yasc_constexpr AI_ALL
#pragma tcc yasc_constexpr AI_ADDRCONFIG
#pragma tcc yasc_constexpr AI_NUMERICSERV
#pragma tcc yasc_constexpr NI_NOFQDN
#pragma tcc yasc_constexpr NI_NUMERICHOST
#pragma tcc yasc_constexpr NI_NAMEREQD
#pragma tcc yasc_constexpr NI_NUMERICSERV
#pragma tcc yasc_constexpr NI_DGRAM
#pragma tcc yasc_constexpr NI_NUMERICSCOPE
#pragma tcc yasc_constexpr EAI_BADFLAGS
#pragma tcc yasc_constexpr EAI_NONAME
#pragma tcc yasc_constexpr EAI_AGAIN
#pragma tcc yasc_constexpr EAI_FAIL
#pragma tcc yasc_constexpr EAI_FAMILY
#pragma tcc yasc_constexpr EAI_SOCKTYPE
#pragma tcc yasc_constexpr EAI_SERVICE
#pragma tcc yasc_constexpr EAI_MEMORY
#pragma tcc yasc_constexpr EAI_SYSTEM
#pragma tcc yasc_constexpr EAI_OVERFLOW
#endif

#ifdef __YASC__
#pragma yasc import netdb
#else
struct addrinfo {
  int ai_flags;
  int ai_family;
  int ai_socktype;
  int ai_protocol;
  socklen_t ai_addrlen;
  struct sockaddr * ai_addr;
  char * ai_canonname;
  struct addrinfo * ai_next;
};
int getaddrinfo(char const * node, char const * service, struct addrinfo const * hints, struct addrinfo * * res) __attribute__((__nonnull__(4)));
void freeaddrinfo(struct addrinfo * res);
int getnameinfo(struct sockaddr const * sa, socklen_t salen, char const * node, socklen_t nodelen, char const * service, socklen_t servicelen, int flags);
const char * gai_strerror(int errcode);
#endif

#endif
