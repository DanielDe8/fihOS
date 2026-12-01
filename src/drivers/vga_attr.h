#pragma once

#define VGA_BLACK	      0x0
#define VGA_BLUE	      0x1
#define VGA_GREEN	      0x2
#define VGA_CYAN	      0x3
#define VGA_RED           0x4
#define VGA_MAGENTA	      0x5
#define VGA_BROWN	      0x6
#define VGA_LIGHT_GRAY	  0x7
#define VGA_DARK_GRAY	  0x8
#define VGA_LIGHT_BLUE	  0x9
#define VGA_LIGHT_GREEN   0xa
#define VGA_LIGHT_CYAN	  0xb
#define VGA_LIGHT_RED	  0xc
#define VGA_LIGHT_MAGENTA 0xd
#define VGA_YELLOW	      0xe
#define VGA_WHITE         0xf

#define VGA_BG_BLACK	  0x00
#define VGA_BG_BLUE	      0x10
#define VGA_BG_GREEN	  0x20
#define VGA_BG_CYAN	      0x30
#define VGA_BG_RED        0x40
#define VGA_BG_MAGENTA	  0x50
#define VGA_BG_BROWN	  0x60
#define VGA_BG_LIGHT_GRAY 0x70

#define VGA_BLINK_ON      0x80
#define VGA_BLINK_OFF     0x00

#define ATTR_GREENTEXT VGA_LIGHT_GREEN | VGA_BG_BLACK | VGA_BLINK_OFF
#define ATTR_ERROR VGA_RED | VGA_BG_BLACK | VGA_BLINK_OFF