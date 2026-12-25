/*
 *  CheatDevice Remastered
 *  Copyright (C) 2017-, Freakler
 *
 *  Permission is hereby granted, free of charge, to any person obtaining a copy
 *  of this software and associated documentation files (the "Software"), to deal
 *  in the Software without restriction, including without limitation the rights
 *  to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 *  copies of the Software, and to permit persons to whom the Software is
 *  furnished to do so, subject to the following conditions:
 *
 *  The above copyright notice and this permission notice shall be included in
 *  all copies or substantial portions of the Software.
 *
 *  THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 *  IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 *  FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 *  AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 *  LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 *  OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 *  SOFTWARE.
 */

#ifndef __BLITN_H__
#define __BLITN_H__

#include "mctypes.h"
#include "memory.h"
#include "storiesrwsdk.h"

/// my ugly text storeing thingy
#define MAX_TEXTS 528           // number of texts that can be displayed at once (512 + 16 for some leeway)
#define TEXT_POOL_SIZE KiB(2.5)   // text pool size (2 + 0.5 KiB for some leeway)
#define MSGLENGTH 128           // length messages can have

/// and boxes too
#define MAX_BOXES 128

#define SIZE_LCS_SMALL  0.6f
#define SIZE_LCS_NORMAL 0.8f
#define SIZE_LCS_BIG    1.0f
#define SIZE_LCS_HUGE   1.2f

#define SIZE_VCS_SMALL  0.46f // 0.5f
#define SIZE_VCS_NORMAL 0.6f
#define SIZE_VCS_BIG    0.8f
#define SIZE_VCS_HUGE   1.0f

typedef struct
{
  wstr      text;
  CRGBA     color;
  uint8     style;
  bool8     shadow;
  uint8     origin;
  Vector2D  pos;
  float     size;
} menu_blit_text;

typedef struct
{
  int16     id;
  CRGBA     color;
  Vector2D  pos;
  Vector2D  size;
} menu_blit_box;

/// colors
#define RED           COLOR32(0xFF0000FF)
#define GREEN         COLOR32(0xFF00FF00)
#define BLUE          COLOR32(0xFFFF0000)
#define CYAN          COLOR32(0xFFffff00)
#define MAGENTA       COLOR32(0xFFff00ff)
#define YELLOW        COLOR32(0xFF00ffff)
#define AZURE         COLOR32(0xFFFF7F00)
#define VIOLET        COLOR32(0xFFFF007F)
#define ORANGE        COLOR32(0xFF007FFF)
#define GREY          COLOR32(0xFF808080)
#define LGREY         COLOR32(0xFFA0A0A0)
#define WHITE         COLOR32(0xFFFFFFFF)
#define BLACK         COLOR32(0xFF000000)
#define CLEAR         COLOR32(0x00000000)
#define ALPHABLACK    COLOR32(0x88000000) // used for help-box, map legend by game
#define ALPHAWHITE    COLOR32(0x99FFFFFF) //
#define LIGHTBLUE     COLOR32(0xFFFF9900)
#define ORANGERED     COLOR32(0xFF0055FF)
#define DARKGREEN     COLOR32(0xFF1BA000)

/// original colors used in the ogs
#define CHDVC_YELLOW  COLOR32(0xFF66ffff)
#define CHDVC_ORANGE  COLOR32(0xFF05AFFF)
#define CHDVC_MAGENTA COLOR32(0xFF5C00A2)
#define CHDVC_AZURE   COLOR32(0xFFAEE223)
#define CHDVC_GREEN   COLOR32(0xFF00FF00)

#define LCS_HEALTH    COLOR32(0xFF00008E)
#define VCS_HEALTH    COLOR32(0xFF8056BB) // not 100% original
#define LCS_ARMOR     COLOR32(0xFFBE782A)
#define VCS_ARMOR     COLOR32(0xFFCFD714) // not 100% original

#define MAX_TEXT_SIZE 256

extern void drawBox(float x, float y, float width, float height, CRGBA color);
extern void drawUiBox(float x, float y, float width, float height, float bordersize, CRGBA bordercolor, CRGBA bgcolor);

extern void drawStringNoTVarg(uint8 origin, uint8 style, float size, bool8 shadow, float x, float y, CRGBA color, u8str string);
extern void drawStringNoT(uint8 origin, uint8 style, float size, bool8 shadow, float x, float y, CRGBA color, const u8str string, ...);
extern void drawStringNoVarg(uint8 origin, uint8 style, float size, bool8 shadow, float x, float y, CRGBA color, const u8str string);
extern void drawString(uint8 origin, uint8 style, float size, bool8 shadow, float x, float y, CRGBA color, u8str string, ...);
extern void drawStringLCS(uint8 origin, uint8 style, float size, float x, float y, CRGBA color, u8str string, ...);
extern void drawStringVCS(uint8 origin, uint8 style, float size, float x, float y, CRGBA color, u8str string, ...);

extern void Utf8ToGameEncoding(const u8str in, wstr out);

// extern void cWorldStream_Render_LCS_Patched(void *this, int mode);
// extern void cWorldStream_Render_VCS_Patched(void *this, int mode);

extern uchar const character_jp_map[];
extern uchar const reverse_character_jp_map[];
#define CHARJP(c) (character_jp_map[(c) - 0x20])
#define REVCHARJP(c) (reverse_character_jp_map[(c) - 0x20])

extern u8str convertStrToVCSJP(u8str in, u8str out, usize outSize);
extern u8str convertVCSJPStrToStr(u8str in, u8str out, usize outSize);
#define STRTOVCSJP(str) convertStrToVCSJP(str, (u8char[32]){ 0 }, 32)
#define VCSJPTOSTR(str) convertVCSJPStrToStr(str, (u8char[32]){ 0 }, 32)

// Take a look around 0x00077510 (US v3.00)
// to see from where I took these values
// FUN_00077510 is (only) used by CMessages::InsertPlayerControlKeysInString
#define LCS_INTERNAL_TRIANGLE  0xE0
#define LCS_INTERNAL_SQUARE    0xE1
#define LCS_INTERNAL_CROSS     0xE2
#define LCS_INTERNAL_CIRCLE    0xE3

// they are different in JP LCS, interesting
// same thing, take a look around 0x000796BC (JP v1.01)
#define LCS_JP_INTERNAL_TRIANGLE  0x8B
#define LCS_JP_INTERNAL_SQUARE    0x8A
#define LCS_JP_INTERNAL_CROSS     0x81
#define LCS_JP_INTERNAL_CIRCLE    0x8C

// Buttons we'll be using vvv

// For unicodes array
#define LCS_U16_TRIANGLE 0xE000 // U+E000
#define LCS_U16_SQUARE   0xE001 // U+E001
#define LCS_U16_CROSS    0xE002 // U+E002
#define LCS_U16_CIRCLE   0xE003 // U+E003

#define LCS_TRIANGLE "\uE000"  // U+E000
#define LCS_SQUARE   "\uE001"  // U+E001
#define LCS_CROSS    "\uE002"  // U+E002
#define LCS_CIRCLE   "\uE003"  // U+E003

// VCS actually implements this well and just uses the
// GXT buttons directly (as it should)
// so no more unique code for each button garbage
#define VCS_TRIANGLE "~T~"
#define VCS_SQUARE   "~S~"
#define VCS_CROSS    "~X~"
#define VCS_CIRCLE   "~O~"

extern func_stat initTextBlit();

#endif