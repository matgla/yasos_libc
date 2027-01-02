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

/* C header of yasc module netinet.in (in.yc), written by yasc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_NETINET_IN_H
#define YASC_MODULE_NETINET_IN_H
#include <stdint.h>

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

#ifndef YASC_MODULE_NETINET_IN_BLOCKS

#define INADDR_ANY 0u
#define INADDR_BROADCAST 0xffffffff
#define INET_ADDRSTRLEN 16
#define IN6ADDR_ANY_INIT {{0}}
#define IN6ADDR_LOOPBACK_INIT {       {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1}}
#define INET6_ADDRSTRLEN 46
#define IPPROTO_IP 0
#define IPPROTO_ICMP 1
#define IPPROTO_TCP 6
#define IPPROTO_UDP 17
#define IPPROTO_IPV6 41
#define IPPROTO_RAW 255
#define IPV6_UNICAST_HOPS 16
#define IPV6_MULTICAST_IF 17
#define IPV6_MULTICAST_HOPS 18
#define IPV6_MULTICAST_LOOP 19
#define IPV6_JOIN_GROUP 20
#define IPV6_LEAVE_GROUP 21
#define IPV6_V6ONLY 26
#ifdef __TINYC__ /* tcc: these are constexpr constants, never redefined */
#pragma tcc yasc_constexpr INADDR_ANY
#pragma tcc yasc_constexpr INADDR_BROADCAST
#pragma tcc yasc_constexpr INET_ADDRSTRLEN
#pragma tcc yasc_constexpr IN6ADDR_ANY_INIT
#pragma tcc yasc_constexpr IN6ADDR_LOOPBACK_INIT
#pragma tcc yasc_constexpr INET6_ADDRSTRLEN
#pragma tcc yasc_constexpr IPPROTO_IP
#pragma tcc yasc_constexpr IPPROTO_ICMP
#pragma tcc yasc_constexpr IPPROTO_TCP
#pragma tcc yasc_constexpr IPPROTO_UDP
#pragma tcc yasc_constexpr IPPROTO_IPV6
#pragma tcc yasc_constexpr IPPROTO_RAW
#pragma tcc yasc_constexpr IPV6_UNICAST_HOPS
#pragma tcc yasc_constexpr IPV6_MULTICAST_IF
#pragma tcc yasc_constexpr IPV6_MULTICAST_HOPS
#pragma tcc yasc_constexpr IPV6_MULTICAST_LOOP
#pragma tcc yasc_constexpr IPV6_JOIN_GROUP
#pragma tcc yasc_constexpr IPV6_LEAVE_GROUP
#pragma tcc yasc_constexpr IPV6_V6ONLY
#endif
#endif

#ifdef __YASC__
#pragma yasc import netinet.in
#else
typedef uint32_t in_addr_t;
typedef uint16_t in_port_t;
typedef uint16_t sa_family_t;
#ifndef __yasc_def_netinet_in_in_addr
#define __yasc_def_netinet_in_in_addr
struct in_addr {
  in_addr_t s_addr;
};
#endif
#ifndef __yasc_def_netinet_in_sockaddr_in
#define __yasc_def_netinet_in_sockaddr_in
struct sockaddr_in {
  sa_family_t sin_family;
  in_port_t sin_port;
  struct in_addr sin_addr;
};
#endif
__yasc_unimplemented("not written yet, use bswap_32") uint32_t htonl(uint32_t hostlong);
__yasc_unimplemented("not written yet, use bswap_16") uint16_t htons(uint16_t hostshort);
__yasc_unimplemented("not written yet, use bswap_32") uint32_t ntohl(uint32_t netlong);
__yasc_unimplemented("not written yet, use bswap_16") uint16_t ntohs(uint16_t netshort);
#ifndef __yasc_def_netinet_in_in6_addr
#define __yasc_def_netinet_in_in6_addr
struct in6_addr {
  uint8_t s6_addr[16];
};
#endif
#ifndef __yasc_def_netinet_in_sockaddr_in6
#define __yasc_def_netinet_in_sockaddr_in6
struct sockaddr_in6 {
  sa_family_t sin6_family;
  in_port_t sin6_port;
  uint32_t sin6_flowinfo;
  struct in6_addr sin6_addr;
  uint32_t sin6_scope_id;
};
#endif
#ifndef __yasc_def_netinet_in_ipv6_mreq
#define __yasc_def_netinet_in_ipv6_mreq
struct ipv6_mreq {
  struct in6_addr ipv6mr_multiaddr;
  unsigned ipv6mr_interface;
};
#endif
extern const struct in6_addr in6addr_any;
extern const struct in6_addr in6addr_loopback;
int IN6_IS_ADDR_UNSPECIFIED(struct in6_addr const * a) __attribute__((__nonnull__(1)));
int IN6_IS_ADDR_LOOPBACK(struct in6_addr const * a) __attribute__((__nonnull__(1)));
int IN6_IS_ADDR_MULTICAST(struct in6_addr const * a) __attribute__((__nonnull__(1)));
int IN6_IS_ADDR_LINKLOCAL(struct in6_addr const * a) __attribute__((__nonnull__(1)));
int IN6_IS_ADDR_SITELOCAL(struct in6_addr const * a) __attribute__((__nonnull__(1)));
int IN6_IS_ADDR_V4MAPPED(struct in6_addr const * a) __attribute__((__nonnull__(1)));
int IN6_IS_ADDR_V4COMPAT(struct in6_addr const * a) __attribute__((__nonnull__(1)));
int IN6_IS_ADDR_MC_NODELOCAL(struct in6_addr const * a) __attribute__((__nonnull__(1)));
int IN6_IS_ADDR_MC_LINKLOCAL(struct in6_addr const * a) __attribute__((__nonnull__(1)));
int IN6_IS_ADDR_MC_SITELOCAL(struct in6_addr const * a) __attribute__((__nonnull__(1)));
int IN6_IS_ADDR_MC_ORGLOCAL(struct in6_addr const * a) __attribute__((__nonnull__(1)));
int IN6_IS_ADDR_MC_GLOBAL(struct in6_addr const * a) __attribute__((__nonnull__(1)));
#endif

#endif
