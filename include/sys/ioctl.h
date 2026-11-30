// Copyright (C) 2010-2020 Ali Gholami Rudi <ali at rudi dot ir> (neatlibc)
// Please check the LICENCE section of README for copying conditions.
// Modified by:
// Copyright (c) 2025-2026 Mateusz Stadnik <matgla@live.com>

/* C header of yasc module sys.ioctl (ioctl.yc), written by tcc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_SYS_IOCTL_H
#define YASC_MODULE_SYS_IOCTL_H
#include <sys/types.h>

#define TCGETS 0x5401
#define TCSETS 0x5402
#define TCSETSW 0x5403
#define TCSETSF 0x5404
#define TCGETA 0x5405
#define TCSETA 0x5406
#define TCSETAW 0x5407
#define TCSETAF 0x5408
#define TCSBRK 0x5409
#define TCXONC 0x540A
#define TCFLSH 0x540B
#define TIOCEXCL 0x540C
#define TIOCNXCL 0x540D
#define TIOCSCTTY 0x540E
#define TIOCGPGRP 0x540F
#define TIOCSPGRP 0x5410
#define TIOCOUTQ 0x5411
#define TIOCSTI 0x5412
#define TIOCGWINSZ 0x5413
#define TIOCSWINSZ 0x5414
#define TIOCMGET 0x5415
#define TIOCMBIS 0x5416
#define TIOCMBIC 0x5417
#define TIOCMSET 0x5418
#define TIOCGSOFTCAR 0x5419
#define TIOCSSOFTCAR 0x541A
#define FIONREAD 0x541B
#define TIOCLINUX 0x541C
#define TIOCCONS 0x541D
#define TIOCGSERIAL 0x541E
#define TIOCSSERIAL 0x541F
#define TIOCPKT 0x5420
#define FIONBIO 0x5421
#define TIOCNOTTY 0x5422
#define TIOCSETD 0x5423
#define TIOCGETD 0x5424
#define TCSBRKP 0x5425
#define TIOCTTYGSTRUCT 0x5426
#define TIOCSBRK 0x5427
#define TIOCCBRK 0x5428
#define TIOCGSID 0x5429
#define TIOCSPTLCK 0x40045431
#define FIOSETOWN 0x8901
#define SIOCSPGRP 0x8902
#define FIOGETOWN 0x8903
#define SIOCGPGRP 0x8904
#define SIOCATMARK 0x8905
#define SIOCGSTAMP 0x8906
#define _POSIX_VDISABLE 0x00
#define TIOCGPTN 0x80045430
#define TIOCINQ FIONREAD
#ifdef __TINYC__ /* tcc: these are constexpr constants, never redefined */
#pragma tcc yasc_constexpr TCGETS
#pragma tcc yasc_constexpr TCSETS
#pragma tcc yasc_constexpr TCSETSW
#pragma tcc yasc_constexpr TCSETSF
#pragma tcc yasc_constexpr TCGETA
#pragma tcc yasc_constexpr TCSETA
#pragma tcc yasc_constexpr TCSETAW
#pragma tcc yasc_constexpr TCSETAF
#pragma tcc yasc_constexpr TCSBRK
#pragma tcc yasc_constexpr TCXONC
#pragma tcc yasc_constexpr TCFLSH
#pragma tcc yasc_constexpr TIOCEXCL
#pragma tcc yasc_constexpr TIOCNXCL
#pragma tcc yasc_constexpr TIOCSCTTY
#pragma tcc yasc_constexpr TIOCGPGRP
#pragma tcc yasc_constexpr TIOCSPGRP
#pragma tcc yasc_constexpr TIOCOUTQ
#pragma tcc yasc_constexpr TIOCSTI
#pragma tcc yasc_constexpr TIOCGWINSZ
#pragma tcc yasc_constexpr TIOCSWINSZ
#pragma tcc yasc_constexpr TIOCMGET
#pragma tcc yasc_constexpr TIOCMBIS
#pragma tcc yasc_constexpr TIOCMBIC
#pragma tcc yasc_constexpr TIOCMSET
#pragma tcc yasc_constexpr TIOCGSOFTCAR
#pragma tcc yasc_constexpr TIOCSSOFTCAR
#pragma tcc yasc_constexpr FIONREAD
#pragma tcc yasc_constexpr TIOCLINUX
#pragma tcc yasc_constexpr TIOCCONS
#pragma tcc yasc_constexpr TIOCGSERIAL
#pragma tcc yasc_constexpr TIOCSSERIAL
#pragma tcc yasc_constexpr TIOCPKT
#pragma tcc yasc_constexpr FIONBIO
#pragma tcc yasc_constexpr TIOCNOTTY
#pragma tcc yasc_constexpr TIOCSETD
#pragma tcc yasc_constexpr TIOCGETD
#pragma tcc yasc_constexpr TCSBRKP
#pragma tcc yasc_constexpr TIOCTTYGSTRUCT
#pragma tcc yasc_constexpr TIOCSBRK
#pragma tcc yasc_constexpr TIOCCBRK
#pragma tcc yasc_constexpr TIOCGSID
#pragma tcc yasc_constexpr TIOCSPTLCK
#pragma tcc yasc_constexpr FIOSETOWN
#pragma tcc yasc_constexpr SIOCSPGRP
#pragma tcc yasc_constexpr FIOGETOWN
#pragma tcc yasc_constexpr SIOCGPGRP
#pragma tcc yasc_constexpr SIOCATMARK
#pragma tcc yasc_constexpr SIOCGSTAMP
#pragma tcc yasc_constexpr _POSIX_VDISABLE
#pragma tcc yasc_constexpr TIOCGPTN
#pragma tcc yasc_constexpr TIOCINQ
#endif

#ifdef __YASC__
#pragma yasc import sys.ioctl
#else
int ioctl(int fd, int op, ...);
#endif

#endif
