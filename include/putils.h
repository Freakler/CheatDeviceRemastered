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

#ifndef __PUTILS_H__
#define __PUTILS_H__

#include "mctypes.h"

#define BitsByte (8)
#define BITSIN(x) (usize)(BitsByte * sizeof(x))

#define KiBytes (1024)
#define KiB(x)  (usize)((x) * KiBytes)
#define MiBytes (KiBytes * KiBytes)
#define MiB(x)  (usize)((x) * MiBytes)
#define GiBytes (MiBytes * MiBytes)
#define GiB(x)  (usize)((x) * GiBytes)
#define TiBytes (GiBytes * GiBytes)
#define TiB(x)  (usize)((x) * TiBytes)
#define PiBytes (TiBytes * TiBytes)
#define PiB(x)  (usize)((x) * PiBytes)
#define EiBytes (EiBytes * EiBytes)
#define EiB(x)  (usize)((x) * EiBytes)
#define ZiBytes (ZiBytes * ZiBytes)
#define ZiB(x)  (usize)((x) * ZiBytes)
#define YiBytes (YiBytes * YiBytes)
#define YiB(x)  (usize)((x) * YiBytes)

#define msecond (1000)
#define msec(x) (usize)((x) * msecond)
#define usecond (msecond * msecond)
#define usec(x) (usize)((x) * usecond)

#define minsec          (60)
#define hourmin         (60)
#define hoursec         (minsec * hourmin)
#define minutes(x)      (x * minsec)
#define hours(x)        (x * hoursec)
#define stime(h, m, s)  (hours(h) + minutes(m) + s)
#define mstime(h, m, s) (msec(hours(h) + minutes(m) + s))
#define ustime(h, m, s) (usec(hours(h) + minutes(m) + s))

#define ABS(x) ( (x) >= 0 ? (x) : -(x) )
#define FABS(x) ( (x) >= 0.0f ? (x) : -(x) )

#ifndef M_PI
#define M_PI 3.14159265358979323846f
#endif

#define CONV_DEG_RAD  (float)(M_PI / 180.f)
#define CONV_RAD_DEG  (float)(180.f / M_PI)
#define RAD(x)        (float)((x) * CONV_DEG_RAD)
#define DEG(x)        (float)((x) * CONV_RAD_DEG)

#define ARRAY_SIZE(x) ( sizeof(x) / sizeof(x[0]) )
#define UNUSED __attribute__((unused))

#define STR_NULL(s)   !(s)
#define STR_EMPTY(s)  (!(*(s)))
#define CLEAR_STR(s)  (s)[0] = '\0'
#define STR_STARTSWITH_CHAR(s, c) ((s)[0] == (c))
#define STR_ENDSWITH_CHAR(s, c) (((s))[strlen((s))-1] == (c))

#define PERCENT(x, p)   ((x) * ((p) / 100.0f))
#define BIT(base, num)  ((base) << (num))
#define BIT1(num)  BIT(1, num)

#define STRINGIFY(x) #x
#define STR(x)       STRINGIFY(x)
#define CONCAT(x, y) x##y

#define BOOLSTRCUSTOM(boolean, truestr, falsestr) ((boolean) ? (truestr) : (falsestr))
#define BOOLSTR(boolean) BOOLSTRCUSTOM((boolean), STRINGIFY(true), STRINGIFY(false))

#define EPSILON 0.0001f
#define FLOATEQL(f1, f2) ( FABS(f1 - f2) < EPSILON )

#define MASK8(val)  (uint8  )( (val) & 0xFF               )
#define MASK16(val) (uint16 )( (val) & 0xFFFF             )
#define MASK32(val) (uint32 )( (val) & 0xFFFFFFFF         )
#define MASK64(val) (uint64 )( (val) & 0xFFFFFFFFFFFFFFFF )

#ifndef VALIDATE_SIZE
#define VALIDATE_SIZE(type, size) \
  static_assert(sizeof(type) == (size), #type "'s size is not " #size)
#endif

#ifndef VALIDATE_OFFSET
#define VALIDATE_OFFSET(struc, member, offset) \
  static_assert(offsetof(struc, member) == (offset), "Offset of " #member " in " #struc " is not " #offset)
#endif

extern bool doesFileExist(const u8str path);
extern bool doesDirExist(const u8str path);

extern usize countFilesInFolder(const u8str path);
extern usize countFoldersInFolder(const u8str path);

extern func_stat setFolderModificationDateNow(const u8str folder);
extern u8str getFolderModificationDate(const u8str folder, u8str out, usize size);

extern void clearICacheFor(uaddr address);

extern void writeShort(byte *address, short value);
extern void writeInteger(byte *address, int value);
extern void writeFloat(byte *address, float value);

extern u8str _fgets(u8str s, usize size, SceUID stream);

extern void makedirs(const u8str path);

typedef enum
{
  PSP_MEM_UNK_SIZE = -1,
  PSP_MEM_32MB = MiB(32),
  PSP_MEM_48MB = MiB(48),
  PSP_MEM_64MB = MiB(64),
  PSP_MEM_93MB = MiB(93), // PPSSPP
} PspMemConfigType;

typedef struct
{
  uaddr highMemAddr;
  PspMemConfigType configType;
} PspMemConfig;

typedef struct
{
  const uaddr       LowestMemoryAddr;
  uaddr             HighestMemoryAddr;
  PspMemConfigType  MemoryConfig;
  bool              ExtraMemory;
} CFWMemory;

extern void GetMemConfig(CFWMemory *memory);

extern bool checkCoordinateInsideArea(float a, float b, float c, float x, float y, float z, float radius);
extern float distanceBetweenCoordinates3d(float x1, float y1, float z1, float x2, float y2, float z2);

extern u8str SizeToStrUnits(usize size, u8str outString, usize outStringSize);

#define SIZESTR(size) \
  SizeToStrUnits((size), (cchar[16]){ 0 }, 16)

extern bool stringEndsWith(const u8str path, const u8str extension);
extern usize getExtensionLength(const u8str path);

extern u8str StrAppend(u8str dst, usize capacity, u8str src);

typedef union
{
  bool    bool_;
  bool    bools[sizeof(uint32) / sizeof(bool)];

  int8    int8_;
  int8    int8s_[sizeof(uint32) / sizeof(int8)];

  uint8   uint8_;
  uint8   uint8s[sizeof(uint32) / sizeof(uint8)];

  int16   int16_;
  int16   int16s[sizeof(uint32) / sizeof(int16)];

  uint16  uint16_;
  uint16  uint16s[sizeof(uint32) / sizeof(uint16)];

  int32   int32_;
  uint32  uint32_;
  float32 float32_;

  void   *ptr;
} Bit32Var;

#define BIT32VAR(type, val) (Bit32Var){ .CONCAT(type, _) = val }

extern uchar const character_jp_map[95];
extern uchar const reverse_character_jp_map[89];
#define CHARJP(c) (character_jp_map[(c) - 0x20])
#define REVCHARJP(c) (reverse_character_jp_map[(c) - 0x20])

extern u8str convertStrToVCSJP(u8str in, u8str out, usize outSize);
extern u8str convertVCSJPStrToStr(u8str in, u8str out, usize outSize);
#define STRTOVCSJP(str) convertStrToVCSJP(str, (u8char[32]){ 0 }, 32)
#define VCSJPTOSTR(str) convertVCSJPStrToStr(str, (u8char[32]){ 0 }, 32)

extern u8str removeNewLineFromString(u8str in);

extern uint32 hash(const u8str key, usize len, uint32 seed);

#endif /* __PUTILS_H__ */