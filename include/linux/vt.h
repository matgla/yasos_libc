// Copyright (C) 2010-2020 Ali Gholami Rudi <ali at rudi dot ir> (neatlibc)
// Please check the LICENCE section of README for copying conditions.
// Modified by:
// Copyright (c) 2026 Mateusz Stadnik <matgla@live.com>

/* C header of yasc module linux.vt (vt.yc), written by tcc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_LINUX_VT_H
#define YASC_MODULE_LINUX_VT_H

#define VT_OPENQRY 0x5600
#define VT_GETMODE 0x5601
#define VT_SETMODE 0x5602
#define VT_GETSTATE 0x5603
#define VT_SENDSIG 0x5604
#define VT_RELDISP 0x5605
#define VT_ACTIVATE 0x5606
#define VT_WAITACTIVE 0x5607
#define VT_DISALLOCATE 0x5608
#define VT_RESIZE 0x5609
#define VT_RESIZEX 0x560A
#define VT_LOCKSWITCH 0x560B
#define VT_UNLOCKSWITCH 0x560C
#define VT_AUTO 0x00
#define VT_PROCESS 0x01
#define VT_ACKACQ 0x02
#ifdef __TINYC__ /* tcc: these are constexpr constants, never redefined */
#pragma tcc yasc_constexpr VT_OPENQRY
#pragma tcc yasc_constexpr VT_GETMODE
#pragma tcc yasc_constexpr VT_SETMODE
#pragma tcc yasc_constexpr VT_GETSTATE
#pragma tcc yasc_constexpr VT_SENDSIG
#pragma tcc yasc_constexpr VT_RELDISP
#pragma tcc yasc_constexpr VT_ACTIVATE
#pragma tcc yasc_constexpr VT_WAITACTIVE
#pragma tcc yasc_constexpr VT_DISALLOCATE
#pragma tcc yasc_constexpr VT_RESIZE
#pragma tcc yasc_constexpr VT_RESIZEX
#pragma tcc yasc_constexpr VT_LOCKSWITCH
#pragma tcc yasc_constexpr VT_UNLOCKSWITCH
#pragma tcc yasc_constexpr VT_AUTO
#pragma tcc yasc_constexpr VT_PROCESS
#pragma tcc yasc_constexpr VT_ACKACQ
#endif

#ifdef __YASC__
#pragma yasc import linux.vt
#else
struct vt_mode {
  char mode;
  char waitv;
  short relsig;
  short acqsig;
  short frsig;
};
struct vt_stat {
  unsigned short v_active;
  unsigned short v_signal;
  unsigned short v_state;
};
struct vt_sizes {
  unsigned short v_rows;
  unsigned short v_cols;
  unsigned short v_scrollsize;
};
struct vt_consize {
  unsigned short v_rows;
  unsigned short v_cols;
  unsigned short v_vlin;
  unsigned short v_clin;
  unsigned short v_vcol;
  unsigned short v_ccol;
};
#endif

#endif
