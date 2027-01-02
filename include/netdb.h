// Copyright (c) 2026 Mateusz Stadnik <matgla@live.com>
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

/* C header of yasc module netdb (netdb.yc), written by yasc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_NETDB_H
#define YASC_MODULE_NETDB_H
#include <sys/socket.h>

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

#ifndef YASC_MODULE_NETDB_BLOCKS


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
#define NI_NUMERICSCOPE 0x100
#define NI_DGRAM 0x10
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
#define IPPORT_RESERVED 1024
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
#pragma tcc yasc_constexpr NI_NUMERICSCOPE
#pragma tcc yasc_constexpr NI_DGRAM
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
#pragma tcc yasc_constexpr IPPORT_RESERVED
#endif
#endif

#ifdef __YASC__
#pragma yasc import netdb
#else
typedef unsigned int uint32_t;
#ifndef __yasc_def_netdb_hostent
#define __yasc_def_netdb_hostent
struct hostent {
  char * h_name;
  char * * h_aliases;
  int h_addrtype;
  int h_length;
  char * * h_addr_list;
};
#endif
#ifndef __yasc_def_netdb_netent
#define __yasc_def_netdb_netent
struct netent {
  char * n_name;
  char * * n_aliases;
  int n_addrtype;
  uint32_t n_net;
};
#endif
#ifndef __yasc_def_netdb_protoent
#define __yasc_def_netdb_protoent
struct protoent {
  char * p_name;
  char * * p_aliases;
  int p_proto;
};
#endif
#ifndef __yasc_def_netdb_servent
#define __yasc_def_netdb_servent
struct servent {
  char * s_name;
  char * * s_aliases;
  int s_port;
  char * s_proto;
};
#endif
#ifndef __yasc_def_netdb_addrinfo
#define __yasc_def_netdb_addrinfo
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
#endif
int getaddrinfo(char const * node, char const * service, struct addrinfo const * hints, struct addrinfo * * res) __attribute__((__nonnull__(4)));
void freeaddrinfo(struct addrinfo * res);
int getnameinfo(struct sockaddr const * sa, socklen_t salen, char const * node, socklen_t nodelen, char const * service, socklen_t servicelen, int flags);
const char * gai_strerror(int errcode);
__yasc_unimplemented("there is no name service on the card: use getaddrinfo()") struct hostent * gethostent(void);
__yasc_unimplemented("there is no name service on the card: use getaddrinfo()") void endhostent(void);
__yasc_unimplemented("there is no name service on the card: use getaddrinfo()") struct netent * getnetbyaddr(uint32_t net, int type);
__yasc_unimplemented("there is no name service on the card: use getaddrinfo()") struct netent * getnetbyname(char const * name) __attribute__((__nonnull__(1)));
__yasc_unimplemented("there is no name service on the card: use getaddrinfo()") struct netent * getnetent(void);
__yasc_unimplemented("there is no name service on the card: use getaddrinfo()") void endnetent(void);
__yasc_unimplemented("there is no name service on the card: use getaddrinfo()") struct protoent * getprotobyname(char const * name) __attribute__((__nonnull__(1)));
__yasc_unimplemented("there is no name service on the card: use getaddrinfo()") struct protoent * getprotobynumber(int proto);
__yasc_unimplemented("there is no name service on the card: use getaddrinfo()") struct protoent * getprotoent(void);
__yasc_unimplemented("there is no name service on the card: use getaddrinfo()") void endprotoent(void);
__yasc_unimplemented("there is no name service on the card: use getaddrinfo()") struct servent * getservbyname(char const * name, char const * serv) __attribute__((__nonnull__(1, 2)));
__yasc_unimplemented("there is no name service on the card: use getaddrinfo()") struct servent * getservbyport(int port, char const * serv) __attribute__((__nonnull__(2)));
__yasc_unimplemented("there is no name service on the card: use getaddrinfo()") struct servent * getservent(void);
__yasc_unimplemented("there is no name service on the card: use getaddrinfo()") void endservent(void);
__yasc_unimplemented("there is no name service on the card: use getaddrinfo()") void sethostent(int which);
__yasc_unimplemented("there is no name service on the card: use getaddrinfo()") void setnetent(int which);
__yasc_unimplemented("there is no name service on the card: use getaddrinfo()") void setprotoent(int which);
__yasc_unimplemented("there is no name service on the card: use getaddrinfo()") void setservent(int which);
#endif

#endif
