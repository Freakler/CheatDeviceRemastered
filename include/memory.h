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

#ifndef MEMORY_H_
#define MEMORY_H_

#include <mctypes.h>
#include "main.h"
#include "logs.h"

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

typedef enum
{
  PSP_MEM_UNK_SIZE  = -1,
  PSP_MEM_32MB      = MiB(32),
  PSP_MEM_48MB      = MiB(48),
  PSP_MEM_64MB      = MiB(64),
  PSP_MEM_93MB      = MiB(93), // PPSSPP
} PspMemConfigType;

typedef struct
{
  uaddr highMemAddr;
  PspMemConfigType configType;
} PspMemConfig;

extern void ClearICache(uaddr address);
extern bool ValidMemAddress(uaddr address);

typedef struct
{
  const uaddr       LowestMemoryAddr;
  uaddr             HighestMemoryAddr;
  PspMemConfigType  MemoryConfig;
  bool              ExtraMemory;
} DeviceMemory;

extern DeviceMemory pluginMemory;

extern void GetMemConfig(DeviceMemory *memory);

#if MEMCHECK
extern void ReadMemoryRaw(uaddr address, void *out, usize typeSize);
extern void WriteMemoryRaw(uaddr address, const void *value, usize typeSize);
#else

static inline void ReadMemoryRaw(uaddr address, void *out, usize typeSize)
{
  memcpy(out, (const void *)address, typeSize);
}
static inline void WriteMemoryRaw(uaddr address, const void *value, usize typeSize)
{
  memcpy((void *)address, value, typeSize);
}
#endif

#define Read(T, address) ({                  \
  T v_;                                      \
  ReadMemoryRaw((address), &v_, sizeof(T));  \
  v_;                                        \
})

#define Write(T, address, ...) ({                  \
  T wv__ = __VA_ARGS__;                            \
  WriteMemoryRaw((address), &wv__, sizeof(T));     \
})

extern bool ReadBit(uaddr address, uint8 pos);
extern uint8 ReadNibble(uaddr address, uint8 nibble);
extern u8str ReadString(uaddr address, bool unicode);

extern void WriteBit(uaddr address, bool value, uint8 pos);
extern void WriteNibble(uaddr address, uint8 value, uint8 nibble);

#endif