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

#include "mctypes.h"
#include "putils.h"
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

typedef enum : iaddr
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

typedef struct
{
  const uaddr       LowestMemoryAddr;
  uaddr             HighestMemoryAddr;
  PspMemConfigType  MemoryConfig;
  bool              ExtraMemory;
} DeviceMemory;

extern DeviceMemory pluginMemory;

extern void GetMemConfig(DeviceMemory *memory);
extern bool ValidMemAddress(uaddr address);

extern uint8  ReadMemory8(uaddr address);
extern uint16 ReadMemory16(uaddr address);
extern uint32 ReadMemory32(uaddr address);
extern uint64 ReadMemory64(uaddr address);
extern float  ReadMemoryFloat32(uaddr address);

extern uint16 ReadMemory16Unaligned(uaddr address);
extern uint32 ReadMemory32Unaligned(uaddr address);
extern uint64 ReadMemory64Unaligned(uaddr address);
extern float  ReadMemoryFloat32Unaligned(uaddr address);

extern void WriteMemory8(uaddr address, const uint8 value);
extern void WriteMemory16(uaddr address, const uint16 value);
extern void WriteMemory32(uaddr address, const uint32 value);
extern void WriteMemory64(uaddr address, const uint64 value);
extern void WriteMemoryFloat32(uaddr address, const float value);

extern void WriteMemory16Unaligned(uaddr address, const uint16 value);
extern void WriteMemory32Unaligned(uaddr address, const uint32 value);
extern void WriteMemory64Unaligned(uaddr address, const uint64 value);
extern void WriteMemoryFloat32Unaligned(uaddr address, const float value);

#if MEMCHECK

#define Read(T, address)  \
  (T)(FUNC_BY_TYPESIZE(T, \
    ReadMemory8,          \
    ReadMemory16,         \
    ReadMemory32,         \
    ReadMemory64,         \
    ReadMemoryFloat32     \
  )((address)))

#define Write(T, address, value)  \
  FUNC_BY_TYPESIZE(T,             \
    WriteMemory8,                 \
    WriteMemory16,                \
    WriteMemory32,                \
    WriteMemory64,                \
    WriteMemoryFloat32            \
  )((address), (value))

#else

#define Read(T, address) \
  *(T*)(address)

#define Write(T, address, ...) \
  *(T*)(address) = __VA_ARGS__

#endif

#define ReadUnaligned(T, address) \
  (T)(FUNC_BY_TYPESIZE(T,         \
    ReadMemory8,                  \
    ReadMemory16Unaligned,        \
    ReadMemory32Unaligned,        \
    ReadMemory64Unaligned,        \
    ReadMemoryFloat32Unaligned    \
  )((address)))



#define WriteUnaligned(T, address, value) \
  FUNC_BY_TYPESIZE(T,                     \
    WriteMemory8,                         \
    WriteMemory16Unaligned,               \
    WriteMemory32Unaligned,               \
    WriteMemory64Unaligned,               \
    WriteMemoryFloat32Unaligned           \
  )((address), (value))

extern bool ReadBit(uaddr address, uint8 pos);
extern uint8 ReadNibble(uaddr address, uint8 nibble);
extern u8str ReadString(uaddr address, bool unicode);

extern void WriteBit(uaddr address, bool value, uint8 pos);
extern void WriteNibble(uaddr address, uint8 value, uint8 nibble);

#endif