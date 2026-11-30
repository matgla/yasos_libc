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

/* C header of yasc module sys.socket (socket.yc), written by tcc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_SYS_SOCKET_H
#define YASC_MODULE_SYS_SOCKET_H
#include <sys/_attrs.h>
#include <netinet/in.h>
#include <sys/types.h>

#define SOL_SOCKET 1
#define SO_REUSEADDR 2
#define SHUT_RD 0
#define SHUT_WR 1
#define SHUT_RDWR 2
#define AF_INET 2
#define AF_INET6 10
#ifdef __TINYC__ /* tcc: these are constexpr constants, never redefined */
#pragma tcc yasc_constexpr SOL_SOCKET
#pragma tcc yasc_constexpr SO_REUSEADDR
#pragma tcc yasc_constexpr SHUT_RD
#pragma tcc yasc_constexpr SHUT_WR
#pragma tcc yasc_constexpr SHUT_RDWR
#pragma tcc yasc_constexpr AF_INET
#pragma tcc yasc_constexpr AF_INET6
#endif

#ifdef __YASC__
#pragma yasc import sys.socket
#else
struct sockaddr {
  sa_family_t sa_family;
  char sa_data[];
};
struct sockaddr_storage {
  sa_family_t ss_family;
};
typedef unsigned int socklen_t;
int socket(int domain, int type, int protocol);
int listen(int sockfd, int backlog);
int accept(int sockfd, struct sockaddr * addr, socklen_t * addrlen);
int setsockopt(int socket, int level, int option_name, void const * option_value, socklen_t option_len) __attribute__((__nonnull__(4)));
int bind(int sockfd, struct sockaddr const * addr, socklen_t addrlen) __attribute__((__nonnull__(2)));
int connect(int sockfd, struct sockaddr const * addr, socklen_t addrlen) __attribute__((__nonnull__(2)));
int shutdown(int sockfd, int how);
ssize_t sendto(int socket, void const * message, size_t length, int flags, struct sockaddr const * dest_addr, socklen_t dest_len) __attribute__((__nonnull__(2)));
ssize_t recvfrom(int socket, void * buffer, size_t length, int flags, struct sockaddr * address, socklen_t * address_len) __attribute__((__nonnull__(2)));
#endif

#endif
