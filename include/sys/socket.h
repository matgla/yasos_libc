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

/* sys.types: */
// Copyright (C) 2010-2020 Ali Gholami Rudi <ali at rudi dot ir> (neatlibc)
// Please check the LICENCE section of README for copying conditions.
// Modified by:
// Copyright (c) 2025-2026 Mateusz Stadnik <matgla@live.com>

/* netinet.in: */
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

/* C header of yasc module sys.socket (socket.yc), written by tcc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_SYS_SOCKET_H
#define YASC_MODULE_SYS_SOCKET_H
#include <stdint.h>
#include <stddef.h>
#include <endian.h>
#include <stdint.h>
#include <stddef.h>
#include <sys/types.h>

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



#define SOCK_STREAM 1
#define SOCK_DGRAM 2
#define SOCK_RAW 3
#define SOCK_SEQPACKET 5
#define SOCK_NONBLOCK 04000
#define SOCK_CLOEXEC 02000000
#define SOCK_CLOFORK 040000000
#define AF_UNSPEC 0
#define AF_UNIX 1
#define AF_INET 2
#define AF_INET6 10
#define SOL_SOCKET 1
#define SO_DEBUG 1
#define SO_REUSEADDR 2
#define SO_TYPE 3
#define SO_ERROR 4
#define SO_DONTROUTE 5
#define SO_BROADCAST 6
#define SO_SNDBUF 7
#define SO_RCVBUF 8
#define SO_KEEPALIVE 9
#define SO_OOBINLINE 10
#define SO_LINGER 13
#define SO_RCVLOWAT 18
#define SO_SNDLOWAT 19
#define SO_RCVTIMEO 20
#define SO_SNDTIMEO 21
#define SO_ACCEPTCONN 30
#define SO_PROTOCOL 38
#define SO_DOMAIN 39
#define SOMAXCONN 4096
#define MSG_OOB 0x1
#define MSG_PEEK 0x2
#define MSG_DONTROUTE 0x4
#define MSG_CTRUNC 0x8
#define MSG_TRUNC 0x20
#define MSG_EOR 0x80
#define MSG_WAITALL 0x100
#define MSG_NOSIGNAL 0x4000
#define MSG_CMSG_CLOFORK 0x08000000
#define MSG_CMSG_CLOEXEC 0x40000000
#define SCM_RIGHTS 1
#define SHUT_RD 0
#define SHUT_WR 1
#define SHUT_RDWR 2
#ifdef __TINYC__ /* tcc: these are constexpr constants, never redefined */
#pragma tcc yasc_constexpr SOCK_STREAM
#pragma tcc yasc_constexpr SOCK_DGRAM
#pragma tcc yasc_constexpr SOCK_RAW
#pragma tcc yasc_constexpr SOCK_SEQPACKET
#pragma tcc yasc_constexpr SOCK_NONBLOCK
#pragma tcc yasc_constexpr SOCK_CLOEXEC
#pragma tcc yasc_constexpr SOCK_CLOFORK
#pragma tcc yasc_constexpr AF_UNSPEC
#pragma tcc yasc_constexpr AF_UNIX
#pragma tcc yasc_constexpr AF_INET
#pragma tcc yasc_constexpr AF_INET6
#pragma tcc yasc_constexpr SOL_SOCKET
#pragma tcc yasc_constexpr SO_DEBUG
#pragma tcc yasc_constexpr SO_REUSEADDR
#pragma tcc yasc_constexpr SO_TYPE
#pragma tcc yasc_constexpr SO_ERROR
#pragma tcc yasc_constexpr SO_DONTROUTE
#pragma tcc yasc_constexpr SO_BROADCAST
#pragma tcc yasc_constexpr SO_SNDBUF
#pragma tcc yasc_constexpr SO_RCVBUF
#pragma tcc yasc_constexpr SO_KEEPALIVE
#pragma tcc yasc_constexpr SO_OOBINLINE
#pragma tcc yasc_constexpr SO_LINGER
#pragma tcc yasc_constexpr SO_RCVLOWAT
#pragma tcc yasc_constexpr SO_SNDLOWAT
#pragma tcc yasc_constexpr SO_RCVTIMEO
#pragma tcc yasc_constexpr SO_SNDTIMEO
#pragma tcc yasc_constexpr SO_ACCEPTCONN
#pragma tcc yasc_constexpr SO_PROTOCOL
#pragma tcc yasc_constexpr SO_DOMAIN
#pragma tcc yasc_constexpr SOMAXCONN
#pragma tcc yasc_constexpr MSG_OOB
#pragma tcc yasc_constexpr MSG_PEEK
#pragma tcc yasc_constexpr MSG_DONTROUTE
#pragma tcc yasc_constexpr MSG_CTRUNC
#pragma tcc yasc_constexpr MSG_TRUNC
#pragma tcc yasc_constexpr MSG_EOR
#pragma tcc yasc_constexpr MSG_WAITALL
#pragma tcc yasc_constexpr MSG_NOSIGNAL
#pragma tcc yasc_constexpr MSG_CMSG_CLOFORK
#pragma tcc yasc_constexpr MSG_CMSG_CLOEXEC
#pragma tcc yasc_constexpr SCM_RIGHTS
#pragma tcc yasc_constexpr SHUT_RD
#pragma tcc yasc_constexpr SHUT_WR
#pragma tcc yasc_constexpr SHUT_RDWR
#endif

#ifdef __YASC__
#pragma yasc import sys.socket
#else
typedef __SIZE_TYPE__ size_t;
typedef intptr_t ssize_t;
typedef uint16_t sa_family_t;
#ifndef __yasc_def_sys_uio_iovec
#define __yasc_def_sys_uio_iovec
struct iovec {
  void * iov_base;
  size_t iov_len;
};
#endif
typedef unsigned int socklen_t;
#ifndef __yasc_def_sys_socket_sockaddr
#define __yasc_def_sys_socket_sockaddr
struct sockaddr {
  sa_family_t sa_family;
  char sa_data[];
};
#endif
#ifndef __yasc_def_sys_socket_sockaddr_storage
#define __yasc_def_sys_socket_sockaddr_storage
struct sockaddr_storage {
  sa_family_t ss_family;
  char __ss_padding[128 - sizeof(sa_family_t) - sizeof(long long)];
  long long __ss_align;
};
#endif
#ifndef __yasc_def_sys_socket_msghdr
#define __yasc_def_sys_socket_msghdr
struct msghdr {
  void * msg_name;
  socklen_t msg_namelen;
  struct iovec * msg_iov;
  int msg_iovlen;
  void * msg_control;
  socklen_t msg_controllen;
  int msg_flags;
};
#endif
#ifndef __yasc_def_sys_socket_cmsghdr
#define __yasc_def_sys_socket_cmsghdr
struct cmsghdr {
  socklen_t cmsg_len;
  int cmsg_level;
  int cmsg_type;
};
#endif
#ifndef __yasc_def_sys_socket_linger
#define __yasc_def_sys_socket_linger
struct linger {
  int l_onoff;
  int l_linger;
};
#endif
#define CMSG_LEN(length) ((sizeof(struct cmsghdr) + ((length) + 0U)) + 0U)
#define CMSG_SPACE(length) ((sizeof(struct cmsghdr) + ((((length) + 0U) + sizeof(size_t) - 1) & ~(sizeof(size_t) - 1))) + 0U)
unsigned char * CMSG_DATA(struct cmsghdr * cmsg) __attribute__((__nonnull__(1)));
struct cmsghdr * CMSG_FIRSTHDR(struct msghdr * mhdr) __attribute__((__nonnull__(1)));
struct cmsghdr * CMSG_NXTHDR(struct msghdr * mhdr, struct cmsghdr * cmsg) __attribute__((__nonnull__(1)));
__yasc_unimplemented("there is no network stack yet") int socket(int domain, int type, int protocol);
__yasc_unimplemented("there is no network stack yet") int socketpair(int domain, int type, int protocol, int sv[2]) __attribute__((__nonnull__(4)));
__yasc_unimplemented("there is no network stack yet") int bind(int sockfd, struct sockaddr const * addr, socklen_t addrlen) __attribute__((__nonnull__(2)));
__yasc_unimplemented("there is no network stack yet") int connect(int sockfd, struct sockaddr const * addr, socklen_t addrlen) __attribute__((__nonnull__(2)));
__yasc_unimplemented("there is no network stack yet") int listen(int sockfd, int backlog);
__yasc_unimplemented("there is no network stack yet") int accept(int sockfd, struct sockaddr * addr, socklen_t * addrlen);
__yasc_unimplemented("there is no network stack yet") int accept4(int sockfd, struct sockaddr * addr, socklen_t * addrlen, int flags);
__yasc_unimplemented("there is no network stack yet") int shutdown(int sockfd, int how);
__yasc_unimplemented("there is no network stack yet") int sockatmark(int sockfd);
__yasc_unimplemented("there is no network stack yet") int getsockname(int sockfd, struct sockaddr * addr, socklen_t * addrlen) __attribute__((__nonnull__(2, 3)));
__yasc_unimplemented("there is no network stack yet") int getpeername(int sockfd, struct sockaddr * addr, socklen_t * addrlen) __attribute__((__nonnull__(2, 3)));
__yasc_unimplemented("there is no network stack yet") int getsockopt(int socket, int level, int option_name, void * option_value, socklen_t * option_len) __attribute__((__nonnull__(4, 5)));
__yasc_unimplemented("there is no network stack yet") int setsockopt(int socket, int level, int option_name, void const * option_value, socklen_t option_len) __attribute__((__nonnull__(4)));
__yasc_unimplemented("there is no network stack yet") ssize_t send(int socket, void const * message, size_t length, int flags) __attribute__((__nonnull__(2)));
__yasc_unimplemented("there is no network stack yet") ssize_t sendto(int socket, void const * message, size_t length, int flags, struct sockaddr const * dest_addr, socklen_t dest_len) __attribute__((__nonnull__(2)));
__yasc_unimplemented("there is no network stack yet") ssize_t sendmsg(int socket, struct msghdr const * message, int flags) __attribute__((__nonnull__(2)));
__yasc_unimplemented("there is no network stack yet") ssize_t recv(int socket, void * buffer, size_t length, int flags) __attribute__((__nonnull__(2)));
__yasc_unimplemented("there is no network stack yet") ssize_t recvfrom(int socket, void * buffer, size_t length, int flags, struct sockaddr * address, socklen_t * address_len) __attribute__((__nonnull__(2)));
__yasc_unimplemented("there is no network stack yet") ssize_t recvmsg(int socket, struct msghdr * message, int flags) __attribute__((__nonnull__(2)));
#endif

#endif
