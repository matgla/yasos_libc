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

/* C header of yasc module pwd (pwd.yc), written by yasc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_PWD_H
#define YASC_MODULE_PWD_H
#include <sys/types.h>

#ifdef __YASC__
#pragma yasc import pwd
#else
#ifndef __yasc_def_pwd_passwd
#define __yasc_def_pwd_passwd
struct passwd {
  char * pw_name;
  char * pw_passwd;
  uid_t pw_uid;
  gid_t pw_gid;
  char * pw_gecos;
  char * pw_dir;
  char * pw_shell;
};
#endif
struct passwd * getpwnam(char const * name) __attribute__((__nonnull__(1)));
struct passwd * getpwuid(uid_t uid);
int getpwnam_r(char const * name, struct passwd * pwd, char * buf, size_t size, struct passwd * * result) __attribute__((__nonnull__(1, 2, 3, 5)));
int getpwuid_r(uid_t uid, struct passwd * pwd, char * buf, size_t size, struct passwd * * result) __attribute__((__nonnull__(2, 3, 5)));
struct passwd * getpwent(void);
void setpwent(void);
void endpwent(void);
#endif

#endif
