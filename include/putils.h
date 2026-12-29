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

#define msecond (1000)
#define tomsec(x) (usize)((x) * msecond)
#define usecond (msecond * msecond)
#define tousec(x) (usize)((x) * usecond)

#define minsec          (60)
#define hourmin         (60)
#define hoursec         (minsec * hourmin)
#define minutes(x)      (x * minsec)
#define hours(x)        (x * hoursec)
#define stime(h, m, s)  (hours(h) + minutes(m) + s)
#define mstime(h, m, s) (tomsec(hours(h) + minutes(m) + s))
#define ustime(h, m, s) (tousec(hours(h) + minutes(m) + s))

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
#define BIT(num)        (1 << (num))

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

#define SWAP16(val) (uint16 )( __builtin_bswap16(val) )
#define SWAP32(val) (uint16 )( __builtin_bswap32(val) )
#define SWAP64(val) (uint16 )( __builtin_bswap64(val) )

#define FUNC_BY_TYPESIZE(x, size8, size16, size32, size64, sizef32, ...) \
  _Generic((x *)0,                              \
    float *: (sizef32),                         \
    default: _Generic((char (*)[sizeof(x)])0,   \
      char (*)[1]: (size8),                     \
      char (*)[2]: (size16),                    \
      char (*)[4]: (size32),                    \
      char (*)[8]: (size64)                     \
    )                                           \
  )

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

extern u8str _fgets(u8str s, usize size, SceUID stream);

extern void makedirs(const u8str path);

extern bool checkCoordinateInsideArea(float a, float b, float c, float x, float y, float z, float radius);
extern float distanceBetweenCoordinates3d(float x1, float y1, float z1, float x2, float y2, float z2);

extern u8str SizeToStrUnits(usize size, u8str outString, usize outStringSize);

#define SIZESTR(size) \
  SizeToStrUnits((size), (u8char[16]){ 0 }, 16)

extern bool stringEndsWith(const u8str path, const u8str extension);
extern usize getExtensionLength(const u8str path);

extern u8str StrAppend(u8str dst, usize capacity, u8str src);

extern u8str removeNewLineFromString(u8str in);

extern uint32 hash(const u8str key, usize len, uint32 seed);

extern usize sized2_wcslen(const wstr s);

typedef struct {
  void *data;
  usize size;
  usize used;
} DataPool;

extern void *DataPool_InsertData(DataPool *pool, const void *data, usize dataSize);
extern void DataPool_ResetPtr(DataPool *pool);

// TODO: Remove this (it's here cause of lm shit -_-)
// For now, don't take this off
extern int errno;
extern int *__errno (void);

#endif /* __PUTILS_H__ */