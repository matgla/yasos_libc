/*
 Copyright (c) 2026 Mateusz Stadnik <matgla@live.com>

 Permission is hereby granted, free of charge, to any person obtaining a copy
 of this software and associated documentation files (the "Software"), to deal
 in the Software without restriction, including without limitation the rights
 to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 copies of the Software, and to permit persons to whom the Software is
 furnished to do so, subject to the following conditions:

 The above copyright notice and this permission notice shall be included in
 all copies or substantial portions of the Software.

 THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 SOFTWARE.
 */

/* C header of yasc module sys.reboot (reboot.yc), written by yasc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_SYS_REBOOT_H
#define YASC_MODULE_SYS_REBOOT_H

#ifndef YASC_MODULE_SYS_REBOOT_BLOCKS

#define RB_AUTOBOOT 0x01234567
#define RB_POWER_OFF 0x4321fedc
#define RB_DISABLE_CAD 0
#define RB_KEXEC 0x45584543
#define RB_HALT_SYSTEM 0xcdef0123
#define RB_ENABLE_CAD 0x89abcdef
#define RB_SW_SUSPEND 0xd000fce2
#ifdef __TINYC__ /* tcc: these are constexpr constants, never redefined */
#pragma tcc yasc_constexpr RB_AUTOBOOT
#pragma tcc yasc_constexpr RB_POWER_OFF
#pragma tcc yasc_constexpr RB_DISABLE_CAD
#pragma tcc yasc_constexpr RB_KEXEC
#pragma tcc yasc_constexpr RB_HALT_SYSTEM
#pragma tcc yasc_constexpr RB_ENABLE_CAD
#pragma tcc yasc_constexpr RB_SW_SUSPEND
#endif
#endif

#ifdef __YASC__
#pragma yasc import sys.reboot
#else
int reboot(int cmd);
#endif

#endif
