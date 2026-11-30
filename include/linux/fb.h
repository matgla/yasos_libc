// Copyright (C) 2010-2020 Ali Gholami Rudi <ali at rudi dot ir> (neatlibc)
// Please check the LICENCE section of README for copying conditions.
// Modified by:
// Copyright (c) 2026 Mateusz Stadnik <matgla@live.com>

/* C header of yasc module linux.fb (fb.yc), written by tcc -fmodule-header.
   Do not edit: it is written again when the module's interface changes. */
#ifndef YASC_MODULE_LINUX_FB_H
#define YASC_MODULE_LINUX_FB_H
#include <linux/types.h>

#define FB_MAX 32
#define FBIOGET_VSCREENINFO 0x4600
#define FBIOPUT_VSCREENINFO 0x4601
#define FBIOGET_FSCREENINFO 0x4602
#define FBIOGETCMAP 0x4604
#define FBIOPUTCMAP 0x4605
#define FBIOPAN_DISPLAY 0x4606
#define FBIOGET_CON2FBMAP 0x460F
#define FBIOPUT_CON2FBMAP 0x4610
#define FBIOBLANK 0x4611
#define FBIO_ALLOC 0x4613
#define FBIO_FREE 0x4614
#define FBIOGET_GLYPH 0x4615
#define FBIOGET_HWCINFO 0x4616
#define FBIOPUT_MODEINFO 0x4617
#define FBIOGET_DISPINFO 0x4618
#define FB_TYPE_PACKED_PIXELS 0
#define FB_TYPE_PLANES 1
#define FB_TYPE_INTERLEAVED_PLANES 2
#define FB_TYPE_TEXT 3
#define FB_TYPE_VGA_PLANES 4
#define FB_AUX_TEXT_MDA 0
#define FB_AUX_TEXT_CGA 1
#define FB_AUX_TEXT_S3_MMIO 2
#define FB_AUX_TEXT_MGA_STEP16 3
#define FB_AUX_TEXT_MGA_STEP8 4
#define FB_AUX_TEXT_SVGA_GROUP 8
#define FB_AUX_TEXT_SVGA_MASK 7
#define FB_AUX_TEXT_SVGA_STEP2 8
#define FB_AUX_TEXT_SVGA_STEP4 9
#define FB_AUX_TEXT_SVGA_STEP8 10
#define FB_AUX_TEXT_SVGA_STEP16 11
#define FB_AUX_TEXT_SVGA_LAST 15
#define FB_AUX_VGA_PLANES_VGA4 0
#define FB_AUX_VGA_PLANES_CFB4 1
#define FB_AUX_VGA_PLANES_CFB8 2
#define FB_VISUAL_MONO01 0
#define FB_VISUAL_MONO10 1
#define FB_VISUAL_TRUECOLOR 2
#define FB_VISUAL_PSEUDOCOLOR 3
#define FB_VISUAL_DIRECTCOLOR 4
#define FB_VISUAL_STATIC_PSEUDOCOLOR 5
#define FB_NONSTD_HAM 1
#define FB_NONSTD_REV_PIX_IN_B 2
#define FB_ACTIVATE_NOW 0
#define FB_ACTIVATE_NXTOPEN 1
#define FB_ACTIVATE_TEST 2
#define FB_ACTIVATE_MASK 15
#define FB_ACTIVATE_VBL 16
#define FB_CHANGE_CMAP_VBL 32
#define FB_ACTIVATE_ALL 64
#define FB_ACTIVATE_FORCE 128
#define FB_ACTIVATE_INV_MODE 256
#define FB_ACCELF_TEXT 1
#define FB_SYNC_HOR_HIGH_ACT 1
#define FB_SYNC_VERT_HIGH_ACT 2
#define FB_SYNC_EXT 4
#define FB_SYNC_COMP_HIGH_ACT 8
#define FB_SYNC_BROADCAST 16
#define FB_SYNC_ON_GREEN 32
#define FB_VMODE_NONINTERLACED 0
#define FB_VMODE_INTERLACED 1
#define FB_VMODE_DOUBLE 2
#define FB_VMODE_ODD_FLD_FIRST 4
#define FB_VMODE_MASK 255
#define FB_VMODE_YWRAP 256
#define FB_VMODE_SMOOTH_XPAN 512
#define FB_VMODE_CONUPDATE 512
#define FB_ROTATE_UR 0
#define FB_ROTATE_CW 1
#define FB_ROTATE_UD 2
#define FB_ROTATE_CCW 3
#define VESA_NO_BLANKING 0
#define VESA_VSYNC_SUSPEND 1
#define VESA_HSYNC_SUSPEND 2
#define VESA_POWERDOWN 3
#define FB_VBLANK_VBLANKING 0x001
#define FB_VBLANK_HBLANKING 0x002
#define FB_VBLANK_HAVE_VBLANK 0x004
#define FB_VBLANK_HAVE_HBLANK 0x008
#define FB_VBLANK_HAVE_COUNT 0x010
#define FB_VBLANK_HAVE_VCOUNT 0x020
#define FB_VBLANK_HAVE_HCOUNT 0x040
#define FB_VBLANK_VSYNCING 0x080
#define FB_VBLANK_HAVE_VSYNC 0x100
#define ROP_COPY 0
#define ROP_XOR 1
#define FB_CUR_SETIMAGE 0x01
#define FB_CUR_SETPOS 0x02
#define FB_CUR_SETHOT 0x04
#define FB_CUR_SETCMAP 0x08
#define FB_CUR_SETSHAPE 0x10
#define FB_CUR_SETSIZE 0x20
#define FB_CUR_SETALL 0xFF
#define FB_BACKLIGHT_LEVELS 128
#define FB_BACKLIGHT_MAX 0xFF
#define VESA_NO_BLANKING 0
#define VESA_VSYNC_SUSPEND 1
#define VESA_HSYNC_SUSPEND 2
#define VESA_POWERDOWN 3
#define FB_BLANK_UNBLANK VESA_NO_BLANKING
#define FB_BLANK_NORMAL (VESA_NO_BLANKING + 1)
#define FB_BLANK_VSYNC_SUSPEND (VESA_VSYNC_SUSPEND + 1)
#define FB_BLANK_HSYNC_SUSPEND (VESA_HSYNC_SUSPEND + 1)
#define FB_BLANK_POWERDOWN (VESA_POWERDOWN + 1)
#ifdef __TINYC__ /* tcc: these are constexpr constants, never redefined */
#pragma tcc yasc_constexpr FB_MAX
#pragma tcc yasc_constexpr FBIOGET_VSCREENINFO
#pragma tcc yasc_constexpr FBIOPUT_VSCREENINFO
#pragma tcc yasc_constexpr FBIOGET_FSCREENINFO
#pragma tcc yasc_constexpr FBIOGETCMAP
#pragma tcc yasc_constexpr FBIOPUTCMAP
#pragma tcc yasc_constexpr FBIOPAN_DISPLAY
#pragma tcc yasc_constexpr FBIOGET_CON2FBMAP
#pragma tcc yasc_constexpr FBIOPUT_CON2FBMAP
#pragma tcc yasc_constexpr FBIOBLANK
#pragma tcc yasc_constexpr FBIO_ALLOC
#pragma tcc yasc_constexpr FBIO_FREE
#pragma tcc yasc_constexpr FBIOGET_GLYPH
#pragma tcc yasc_constexpr FBIOGET_HWCINFO
#pragma tcc yasc_constexpr FBIOPUT_MODEINFO
#pragma tcc yasc_constexpr FBIOGET_DISPINFO
#pragma tcc yasc_constexpr FB_TYPE_PACKED_PIXELS
#pragma tcc yasc_constexpr FB_TYPE_PLANES
#pragma tcc yasc_constexpr FB_TYPE_INTERLEAVED_PLANES
#pragma tcc yasc_constexpr FB_TYPE_TEXT
#pragma tcc yasc_constexpr FB_TYPE_VGA_PLANES
#pragma tcc yasc_constexpr FB_AUX_TEXT_MDA
#pragma tcc yasc_constexpr FB_AUX_TEXT_CGA
#pragma tcc yasc_constexpr FB_AUX_TEXT_S3_MMIO
#pragma tcc yasc_constexpr FB_AUX_TEXT_MGA_STEP16
#pragma tcc yasc_constexpr FB_AUX_TEXT_MGA_STEP8
#pragma tcc yasc_constexpr FB_AUX_TEXT_SVGA_GROUP
#pragma tcc yasc_constexpr FB_AUX_TEXT_SVGA_MASK
#pragma tcc yasc_constexpr FB_AUX_TEXT_SVGA_STEP2
#pragma tcc yasc_constexpr FB_AUX_TEXT_SVGA_STEP4
#pragma tcc yasc_constexpr FB_AUX_TEXT_SVGA_STEP8
#pragma tcc yasc_constexpr FB_AUX_TEXT_SVGA_STEP16
#pragma tcc yasc_constexpr FB_AUX_TEXT_SVGA_LAST
#pragma tcc yasc_constexpr FB_AUX_VGA_PLANES_VGA4
#pragma tcc yasc_constexpr FB_AUX_VGA_PLANES_CFB4
#pragma tcc yasc_constexpr FB_AUX_VGA_PLANES_CFB8
#pragma tcc yasc_constexpr FB_VISUAL_MONO01
#pragma tcc yasc_constexpr FB_VISUAL_MONO10
#pragma tcc yasc_constexpr FB_VISUAL_TRUECOLOR
#pragma tcc yasc_constexpr FB_VISUAL_PSEUDOCOLOR
#pragma tcc yasc_constexpr FB_VISUAL_DIRECTCOLOR
#pragma tcc yasc_constexpr FB_VISUAL_STATIC_PSEUDOCOLOR
#pragma tcc yasc_constexpr FB_NONSTD_HAM
#pragma tcc yasc_constexpr FB_NONSTD_REV_PIX_IN_B
#pragma tcc yasc_constexpr FB_ACTIVATE_NOW
#pragma tcc yasc_constexpr FB_ACTIVATE_NXTOPEN
#pragma tcc yasc_constexpr FB_ACTIVATE_TEST
#pragma tcc yasc_constexpr FB_ACTIVATE_MASK
#pragma tcc yasc_constexpr FB_ACTIVATE_VBL
#pragma tcc yasc_constexpr FB_CHANGE_CMAP_VBL
#pragma tcc yasc_constexpr FB_ACTIVATE_ALL
#pragma tcc yasc_constexpr FB_ACTIVATE_FORCE
#pragma tcc yasc_constexpr FB_ACTIVATE_INV_MODE
#pragma tcc yasc_constexpr FB_ACCELF_TEXT
#pragma tcc yasc_constexpr FB_SYNC_HOR_HIGH_ACT
#pragma tcc yasc_constexpr FB_SYNC_VERT_HIGH_ACT
#pragma tcc yasc_constexpr FB_SYNC_EXT
#pragma tcc yasc_constexpr FB_SYNC_COMP_HIGH_ACT
#pragma tcc yasc_constexpr FB_SYNC_BROADCAST
#pragma tcc yasc_constexpr FB_SYNC_ON_GREEN
#pragma tcc yasc_constexpr FB_VMODE_NONINTERLACED
#pragma tcc yasc_constexpr FB_VMODE_INTERLACED
#pragma tcc yasc_constexpr FB_VMODE_DOUBLE
#pragma tcc yasc_constexpr FB_VMODE_ODD_FLD_FIRST
#pragma tcc yasc_constexpr FB_VMODE_MASK
#pragma tcc yasc_constexpr FB_VMODE_YWRAP
#pragma tcc yasc_constexpr FB_VMODE_SMOOTH_XPAN
#pragma tcc yasc_constexpr FB_VMODE_CONUPDATE
#pragma tcc yasc_constexpr FB_ROTATE_UR
#pragma tcc yasc_constexpr FB_ROTATE_CW
#pragma tcc yasc_constexpr FB_ROTATE_UD
#pragma tcc yasc_constexpr FB_ROTATE_CCW
#pragma tcc yasc_constexpr VESA_NO_BLANKING
#pragma tcc yasc_constexpr VESA_VSYNC_SUSPEND
#pragma tcc yasc_constexpr VESA_HSYNC_SUSPEND
#pragma tcc yasc_constexpr VESA_POWERDOWN
#pragma tcc yasc_constexpr FB_VBLANK_VBLANKING
#pragma tcc yasc_constexpr FB_VBLANK_HBLANKING
#pragma tcc yasc_constexpr FB_VBLANK_HAVE_VBLANK
#pragma tcc yasc_constexpr FB_VBLANK_HAVE_HBLANK
#pragma tcc yasc_constexpr FB_VBLANK_HAVE_COUNT
#pragma tcc yasc_constexpr FB_VBLANK_HAVE_VCOUNT
#pragma tcc yasc_constexpr FB_VBLANK_HAVE_HCOUNT
#pragma tcc yasc_constexpr FB_VBLANK_VSYNCING
#pragma tcc yasc_constexpr FB_VBLANK_HAVE_VSYNC
#pragma tcc yasc_constexpr ROP_COPY
#pragma tcc yasc_constexpr ROP_XOR
#pragma tcc yasc_constexpr FB_CUR_SETIMAGE
#pragma tcc yasc_constexpr FB_CUR_SETPOS
#pragma tcc yasc_constexpr FB_CUR_SETHOT
#pragma tcc yasc_constexpr FB_CUR_SETCMAP
#pragma tcc yasc_constexpr FB_CUR_SETSHAPE
#pragma tcc yasc_constexpr FB_CUR_SETSIZE
#pragma tcc yasc_constexpr FB_CUR_SETALL
#pragma tcc yasc_constexpr FB_BACKLIGHT_LEVELS
#pragma tcc yasc_constexpr FB_BACKLIGHT_MAX
#pragma tcc yasc_constexpr FB_BLANK_UNBLANK
#pragma tcc yasc_constexpr FB_BLANK_NORMAL
#pragma tcc yasc_constexpr FB_BLANK_VSYNC_SUSPEND
#pragma tcc yasc_constexpr FB_BLANK_HSYNC_SUSPEND
#pragma tcc yasc_constexpr FB_BLANK_POWERDOWN
#endif

#ifdef __YASC__
#pragma yasc import linux.fb
#else
struct dentry;
struct fb_fix_screeninfo {
  char id[16];
  unsigned long smem_start;
  __u32 smem_len;
  __u32 type;
  __u32 type_aux;
  __u32 visual;
  __u16 xpanstep;
  __u16 ypanstep;
  __u16 ywrapstep;
  __u32 line_length;
  unsigned long mmio_start;
  __u32 mmio_len;
  __u32 accel;
  __u16 reserved[3];
};
struct fb_bitfield {
  __u32 offset;
  __u32 length;
  __u32 msb_right;
};
struct fb_var_screeninfo {
  __u32 xres;
  __u32 yres;
  __u32 xres_virtual;
  __u32 yres_virtual;
  __u32 xoffset;
  __u32 yoffset;
  __u32 bits_per_pixel;
  __u32 grayscale;
  struct fb_bitfield red;
  struct fb_bitfield green;
  struct fb_bitfield blue;
  struct fb_bitfield transp;
  __u32 nonstd;
  __u32 activate;
  __u32 height;
  __u32 width;
  __u32 accel_flags;
  __u32 pixclock;
  __u32 left_margin;
  __u32 right_margin;
  __u32 upper_margin;
  __u32 lower_margin;
  __u32 hsync_len;
  __u32 vsync_len;
  __u32 sync;
  __u32 vmode;
  __u32 rotate;
  __u32 reserved[5];
};
struct fb_cmap {
  __u32 start;
  __u32 len;
  __u16 * red;
  __u16 * green;
  __u16 * blue;
  __u16 * transp;
};
struct fb_con2fbmap {
  __u32 console;
  __u32 framebuffer;
};
struct fb_vblank {
  __u32 flags;
  __u32 count;
  __u32 vcount;
  __u32 hcount;
  __u32 reserved[4];
};
struct fb_copyarea {
  __u32 dx;
  __u32 dy;
  __u32 width;
  __u32 height;
  __u32 sx;
  __u32 sy;
};
struct fb_fillrect {
  __u32 dx;
  __u32 dy;
  __u32 width;
  __u32 height;
  __u32 color;
  __u32 rop;
};
struct fb_image {
  __u32 dx;
  __u32 dy;
  __u32 width;
  __u32 height;
  __u32 fg_color;
  __u32 bg_color;
  __u8 depth;
  char * data;
  struct fb_cmap cmap;
};
struct fbcurpos {
  __u16 x, y;
};
struct fb_cursor {
  __u16 set;
  __u16 enable;
  __u16 rop;
  char * mask;
  struct fbcurpos hot;
  struct fb_image image;
};
#define PICOS2KHZ(a) ((1000000000ul / ((a) + 0UL)) + 0UL)
#define KHZ2PICOS(a) ((1000000000ul / ((a) + 0UL)) + 0UL)
#endif

#endif
