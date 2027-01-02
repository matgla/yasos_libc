// Copyright (C) 2010-2020 Ali Gholami Rudi <ali at rudi dot ir> (neatlibc)
// Please check the LICENCE section of README for copying conditions.
// Modified by:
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

/* sys.types: */
// Copyright (C) 2010-2020 Ali Gholami Rudi <ali at rudi dot ir> (neatlibc)
// Please check the LICENCE section of README for copying conditions.
// Modified by:
// Copyright (c) 2025-2026 Mateusz Stadnik <matgla@live.com>

/* C header of yasc module termios (termios.yc), written by yasc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_TERMIOS_H
#define YASC_MODULE_TERMIOS_H
#include <stdint.h>
#include <stddef.h>
#include <endian.h>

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

#ifndef YASC_MODULE_TERMIOS_BLOCKS

#define NCCS 19
#define VINTR 0
#define VQUIT 1
#define VERASE 2
#define VKILL 3
#define VEOF 4
#define VTIME 5
#define VMIN 6
#define VSWTC 7
#define VSTART 8
#define VSTOP 9
#define VSUSP 10
#define VEOL 11
#define VREPRINT 12
#define VDISCARD 13
#define VWERASE 14
#define VLNEXT 15
#define VEOL2 16
#define IGNBRK 1u
#define BRKINT 2u
#define IGNPAR 4u
#define PARMRK 8u
#define INPCK 16u
#define ISTRIP 32u
#define INLCR 64u
#define IGNCR 128u
#define ICRNL 256u
#define IUCLC 512u
#define IXON 1024u
#define IXANY 2048u
#define IXOFF 4096u
#define IMAXBEL 8192u
#define IUTF8 16384u
#define OPOST 1u
#define OLCUC 2u
#define ONLCR 4u
#define OCRNL 8u
#define ONOCR 16u
#define ONLRET 32u
#define OFILL 64u
#define OFDEL 128u
#define NLDLY 256u
#define NL0 0u
#define NL1 256u
#define CRDLY 1536u
#define CR0 0u
#define CR1 512u
#define CR2 1024u
#define CR3 1536u
#define TABDLY 6144u
#define TAB0 0u
#define TAB1 2048u
#define TAB2 4096u
#define TAB3 6144u
#define XTABS 6144u
#define BSDLY 8192u
#define BS0 0u
#define BS1 8192u
#define VTDLY 16384u
#define VT0 0u
#define VT1 16384u
#define FFDLY 32768u
#define FF0 0u
#define FF1 32768u
#define CBAUD 4111u
#define B0 0u
#define B50 1u
#define B75 2u
#define B110 3u
#define B134 4u
#define B150 5u
#define B200 6u
#define B300 7u
#define B600 8u
#define B1200 9u
#define B1800 10u
#define B2400 11u
#define B4800 12u
#define B9600 13u
#define B19200 14u
#define B38400 15u
#define EXTA 14u
#define EXTB 15u
#define CBAUDEX 4096u
#define B57600 4097u
#define B115200 4098u
#define B230400 4099u
#define B460800 4100u
#define B500000 4101u
#define B576000 4102u
#define B921600 4103u
#define B1000000 4104u
#define B1152000 4105u
#define B1500000 4106u
#define B2000000 4107u
#define B2500000 4108u
#define B3000000 4109u
#define B3500000 4110u
#define B4000000 4111u
#define CIBAUD 269418496u
#define CSIZE 48u
#define CS5 0u
#define CS6 16u
#define CS7 32u
#define CS8 48u
#define CSTOPB 64u
#define CREAD 128u
#define PARENB 256u
#define PARODD 512u
#define HUPCL 1024u
#define CLOCAL 2048u
#define CMSPAR 1073741824u
#define CRTSCTS 020000000000
#define ISIG 1u
#define ICANON 2u
#define XCASE 4u
#define ECHO 8u
#define ECHOE 16u
#define ECHOK 32u
#define ECHONL 64u
#define NOFLSH 128u
#define ECHOCTL 512u
#define ECHOPRT 1024u
#define ECHOKE 2048u
#define TOSTOP 256u
#define FLUSHO 4096u
#define IEXTEN 32768u
#define TCSANOW 0
#define TCSADRAIN 1
#define TCSAFLUSH 2
#define TCIFLUSH 0
#define TCOFLUSH 1
#define TCIOFLUSH 2
#define TCOOFF 0
#define TCOON 1
#define TCIOFF 2
#define TCION 3
#ifdef __TINYC__ /* tcc: these are constexpr constants, never redefined */
#pragma tcc yasc_constexpr NCCS
#pragma tcc yasc_constexpr VINTR
#pragma tcc yasc_constexpr VQUIT
#pragma tcc yasc_constexpr VERASE
#pragma tcc yasc_constexpr VKILL
#pragma tcc yasc_constexpr VEOF
#pragma tcc yasc_constexpr VTIME
#pragma tcc yasc_constexpr VMIN
#pragma tcc yasc_constexpr VSWTC
#pragma tcc yasc_constexpr VSTART
#pragma tcc yasc_constexpr VSTOP
#pragma tcc yasc_constexpr VSUSP
#pragma tcc yasc_constexpr VEOL
#pragma tcc yasc_constexpr VREPRINT
#pragma tcc yasc_constexpr VDISCARD
#pragma tcc yasc_constexpr VWERASE
#pragma tcc yasc_constexpr VLNEXT
#pragma tcc yasc_constexpr VEOL2
#pragma tcc yasc_constexpr IGNBRK
#pragma tcc yasc_constexpr BRKINT
#pragma tcc yasc_constexpr IGNPAR
#pragma tcc yasc_constexpr PARMRK
#pragma tcc yasc_constexpr INPCK
#pragma tcc yasc_constexpr ISTRIP
#pragma tcc yasc_constexpr INLCR
#pragma tcc yasc_constexpr IGNCR
#pragma tcc yasc_constexpr ICRNL
#pragma tcc yasc_constexpr IUCLC
#pragma tcc yasc_constexpr IXON
#pragma tcc yasc_constexpr IXANY
#pragma tcc yasc_constexpr IXOFF
#pragma tcc yasc_constexpr IMAXBEL
#pragma tcc yasc_constexpr IUTF8
#pragma tcc yasc_constexpr OPOST
#pragma tcc yasc_constexpr OLCUC
#pragma tcc yasc_constexpr ONLCR
#pragma tcc yasc_constexpr OCRNL
#pragma tcc yasc_constexpr ONOCR
#pragma tcc yasc_constexpr ONLRET
#pragma tcc yasc_constexpr OFILL
#pragma tcc yasc_constexpr OFDEL
#pragma tcc yasc_constexpr NLDLY
#pragma tcc yasc_constexpr NL0
#pragma tcc yasc_constexpr NL1
#pragma tcc yasc_constexpr CRDLY
#pragma tcc yasc_constexpr CR0
#pragma tcc yasc_constexpr CR1
#pragma tcc yasc_constexpr CR2
#pragma tcc yasc_constexpr CR3
#pragma tcc yasc_constexpr TABDLY
#pragma tcc yasc_constexpr TAB0
#pragma tcc yasc_constexpr TAB1
#pragma tcc yasc_constexpr TAB2
#pragma tcc yasc_constexpr TAB3
#pragma tcc yasc_constexpr XTABS
#pragma tcc yasc_constexpr BSDLY
#pragma tcc yasc_constexpr BS0
#pragma tcc yasc_constexpr BS1
#pragma tcc yasc_constexpr VTDLY
#pragma tcc yasc_constexpr VT0
#pragma tcc yasc_constexpr VT1
#pragma tcc yasc_constexpr FFDLY
#pragma tcc yasc_constexpr FF0
#pragma tcc yasc_constexpr FF1
#pragma tcc yasc_constexpr CBAUD
#pragma tcc yasc_constexpr B0
#pragma tcc yasc_constexpr B50
#pragma tcc yasc_constexpr B75
#pragma tcc yasc_constexpr B110
#pragma tcc yasc_constexpr B134
#pragma tcc yasc_constexpr B150
#pragma tcc yasc_constexpr B200
#pragma tcc yasc_constexpr B300
#pragma tcc yasc_constexpr B600
#pragma tcc yasc_constexpr B1200
#pragma tcc yasc_constexpr B1800
#pragma tcc yasc_constexpr B2400
#pragma tcc yasc_constexpr B4800
#pragma tcc yasc_constexpr B9600
#pragma tcc yasc_constexpr B19200
#pragma tcc yasc_constexpr B38400
#pragma tcc yasc_constexpr EXTA
#pragma tcc yasc_constexpr EXTB
#pragma tcc yasc_constexpr CBAUDEX
#pragma tcc yasc_constexpr B57600
#pragma tcc yasc_constexpr B115200
#pragma tcc yasc_constexpr B230400
#pragma tcc yasc_constexpr B460800
#pragma tcc yasc_constexpr B500000
#pragma tcc yasc_constexpr B576000
#pragma tcc yasc_constexpr B921600
#pragma tcc yasc_constexpr B1000000
#pragma tcc yasc_constexpr B1152000
#pragma tcc yasc_constexpr B1500000
#pragma tcc yasc_constexpr B2000000
#pragma tcc yasc_constexpr B2500000
#pragma tcc yasc_constexpr B3000000
#pragma tcc yasc_constexpr B3500000
#pragma tcc yasc_constexpr B4000000
#pragma tcc yasc_constexpr CIBAUD
#pragma tcc yasc_constexpr CSIZE
#pragma tcc yasc_constexpr CS5
#pragma tcc yasc_constexpr CS6
#pragma tcc yasc_constexpr CS7
#pragma tcc yasc_constexpr CS8
#pragma tcc yasc_constexpr CSTOPB
#pragma tcc yasc_constexpr CREAD
#pragma tcc yasc_constexpr PARENB
#pragma tcc yasc_constexpr PARODD
#pragma tcc yasc_constexpr HUPCL
#pragma tcc yasc_constexpr CLOCAL
#pragma tcc yasc_constexpr CMSPAR
#pragma tcc yasc_constexpr CRTSCTS
#pragma tcc yasc_constexpr ISIG
#pragma tcc yasc_constexpr ICANON
#pragma tcc yasc_constexpr XCASE
#pragma tcc yasc_constexpr ECHO
#pragma tcc yasc_constexpr ECHOE
#pragma tcc yasc_constexpr ECHOK
#pragma tcc yasc_constexpr ECHONL
#pragma tcc yasc_constexpr NOFLSH
#pragma tcc yasc_constexpr ECHOCTL
#pragma tcc yasc_constexpr ECHOPRT
#pragma tcc yasc_constexpr ECHOKE
#pragma tcc yasc_constexpr TOSTOP
#pragma tcc yasc_constexpr FLUSHO
#pragma tcc yasc_constexpr IEXTEN
#pragma tcc yasc_constexpr TCSANOW
#pragma tcc yasc_constexpr TCSADRAIN
#pragma tcc yasc_constexpr TCSAFLUSH
#pragma tcc yasc_constexpr TCIFLUSH
#pragma tcc yasc_constexpr TCOFLUSH
#pragma tcc yasc_constexpr TCIOFLUSH
#pragma tcc yasc_constexpr TCOOFF
#pragma tcc yasc_constexpr TCOON
#pragma tcc yasc_constexpr TCIOFF
#pragma tcc yasc_constexpr TCION
#endif
#endif

#ifdef __YASC__
#pragma yasc import termios
#else
typedef int32_t pid_t;
typedef unsigned char cc_t;
typedef unsigned int speed_t;
typedef unsigned int tcflag_t;
#ifndef __yasc_def_termios_termios
#define __yasc_def_termios_termios
struct termios {
  tcflag_t c_iflag;
  tcflag_t c_oflag;
  tcflag_t c_cflag;
  tcflag_t c_lflag;
  cc_t c_line;
  cc_t c_cc[19];
};
#endif
#ifndef __yasc_def_termios_winsize
#define __yasc_def_termios_winsize
struct winsize {
  unsigned short ws_row;
  unsigned short ws_col;
  unsigned short ws_xpixel;
  unsigned short ws_ypixel;
};
#endif
int tcgetattr(int fd, struct termios * term) __attribute__((__nonnull__(2)));
int tcsetattr(int fd, int actions, struct termios const * term) __attribute__((__nonnull__(3)));
void cfmakeraw(struct termios * termios_p) __attribute__((__nonnull__(1)));
__yasc_unimplemented("the console drivers send no break") int tcsendbreak(int fd, int duration);
__yasc_unimplemented("the console drivers have no queues to wait on") int tcdrain(int fd);
__yasc_unimplemented("the console drivers have no queues to flush") int tcflush(int fildes, int queue_selector);
__yasc_unimplemented("the console drivers have no flow control") int tcflow(int fd, int action);
speed_t cfgetispeed(struct termios const * termios_p) __attribute__((__nonnull__(1)));
speed_t cfgetospeed(struct termios const * termios_p) __attribute__((__nonnull__(1)));
int cfsetispeed(struct termios * termios_p, speed_t speed) __attribute__((__nonnull__(1)));
int cfsetospeed(struct termios * termios_p, speed_t speed) __attribute__((__nonnull__(1)));
int cfsetspeed(struct termios * termios_p, speed_t speed) __attribute__((__nonnull__(1)));
int tcgetwinsize(int fd, struct winsize * winsize_p) __attribute__((__nonnull__(2)));
__yasc_unimplemented("the console drivers cannot set the window size") int tcsetwinsize(int fd, struct winsize const * winsize_p) __attribute__((__nonnull__(2)));
__yasc_unimplemented("no sessions") pid_t tcgetsid(int fd);
#endif

#endif
