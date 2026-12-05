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

#include <pspuser.h>

#include "memory.h"
#include "putils.h"
#include "main.h"
#include "logs.h"

static const PspMemConfig pspMemConfigs[] =
{
  /*  |---------|
   *  |         | PSP-1000
   *  |         | Epinephrine's (Adrenaline v8) High Memory Layout  -> Force Disabled
   *  |         | ARK-5's Use Extra Memory                          -> Off
   *  | 32  MiB | PRO CFW's High Memory Layout                      -> OFF
   *  |         | (L)ME 2.3 CFW's High Memory Layout                -> OFF
   *  |         | Adrenaline v7 or earlier's Extra Memory           -> OFF
   *  |         | PPSSPP's plugin.ini memory                        -> 32
   *  |---------| */
  { 0x0A000000, PSP_MEM_32MB },

  /*  |---------|
   *  |         | Epinephrine's (Adrenaline v8) High Memory Layout  -> Force Stable
   *  | 48  MiB | ARK-5's Use Extra Memory                          -> +16MiB
   *  |         | PPSSPP's plugin.ini memory                        -> 48
   *  |---------| */
  { 0x0B000000, PSP_MEM_48MB },

  /*  |---------|
   *  |         | Epinephrine's (Adrenaline v8) High Memory Layout  -> Force Max
   *  |         | ARK-5's Use Extra Memory                          -> MAX
   *  |         | PRO CFW's High Memory Layout                      -> ON
   *  | 64  MiB | (L)ME 2.3 CFW's High Memory Layout                -> ON
   *  |         | Adrenaline v7 or earlier's Extra Memory           -> ON
   *  |         | PPSSPP's plugin.ini memory                        -> 64
   *  |         |
   *  |---------| */
  { 0x0C000000, PSP_MEM_64MB },

  /*  |---------|
   *  | 93  MiB | PPSSPP's plugin.ini memory                        -> 93
   *  |---------| */
  { 0x0DD00000, PSP_MEM_93MB },
}; static const array_size pspMemConfigsSize = ARRAY_SIZE(pspMemConfigs);

void GetMemConfig(DeviceMemory *memory)
{
  // PSP Fat -> ~24 MB
  // PSP Slim/Go/Street (~54 MB with High Memory Layout)

  /***************************************************************************************
                Normal          High Memory
  Adrenaline    0x09FC0000      0x0BBC0000      -> you can always access the higher memory in Adrenaline up to 0x0C000000 without crashing.. (although the games wont use it)
  ARK-4         0x09FC0000      0x0B2BF700      -> you can always access the higher memory here too. (4.20.69 r151)
  ME 2.3        0x09FC0000      0x09FC0000      -> feature not working? (access yes, available to game no)
  PRO-C2        0x09FC0000      0x09FC0000      -> feature not working? (access yes, available to game no)
  PPSSPP (64)   0x0C000000
  PPSSPP (93)   0x0DD00000

  ***************************************************************************************/

  // in PRO-C2 CFW basically plugins load first and extra ram is enabled second
  // https://github.com/MrColdbird/procfw/blob/d9435ff4af6ba60466b46019393f6bbd1fc72ac0/SystemControl/mediasync_patch.c#L152

  // For high memory support there are always two patches:
  //  One to make the memory read/write for user
  //  One to force it into p2 (the user partition)

  if ( !memory ) return;

  SceUID memID = sceKernelAllocPartitionMemory(PSP_MEMORY_PARTITION_USER, "Highest Address Check", PSP_SMEM_High, 0x100, NULL);
  if ( memID < 0 )
  {
    ERROR_LOG("sceKernelAllocPartitionMemory() failed!");
    goto DEFAULT_MEM_CONFIG;
  }

  uaddr highestAddress = (uaddr)sceKernelGetBlockHeadAddr(memID);
  if ( !highestAddress ) goto DEFAULT_MEM_CONFIG;

  sceKernelFreePartitionMemory(memID);
  highestAddress += 0x100;

  // Find correct mem config type
  for (array_uidx i = 0; i < pspMemConfigsSize; i++)
  {
    const PspMemConfig *memConfig = &pspMemConfigs[i];

    // If it's lower or equal to memconfig's highest mem address, then we found our memconfig!
    if ( highestAddress <= memConfig->highMemAddr )
    {
      memory->MemoryConfig = memConfig->configType;
      memory->HighestMemoryAddr = memConfig->highMemAddr;
      memory->ExtraMemory = memConfig->configType != PSP_MEM_32MB;
      return;
    }
  }

  DEFAULT_MEM_CONFIG:
  {
    // Config not found...
    memory->MemoryConfig = PSP_MEM_UNK_SIZE;
    memory->HighestMemoryAddr = 0x0A000000;
    memory->ExtraMemory = false;
  }
}

DeviceMemory pluginMemory =
{
  .LowestMemoryAddr           = 0x08400000, // PSP's lowest valid address
  .HighestMemoryAddr          = 0x0A000000, // PSP's highest valid address (set at plugin start)
  .MemoryConfig               = PSP_MEM_32MB,
  .ExtraMemory                = false,
};

void ClearICache(uaddr address)
{
  /// https://wololo.net/talk/viewtopic.php?t=11656
  /// https://www.romhacking.net/forum/index.php?topic=25734.0
  /// http://www.ethernut.de/en/documents/arm-inline-asm.html
  /// https://wiki.osdev.org/Inline_Assembly
  /// asm(code : output operand list : input operand list : clobber list);

  // DEBUG_LOG("ClearICache(0x%08X)", address);

  __asm__ volatile ( // volatile so compiler won't mess with this
    "cache 8, 0(%0)\n"
    :
    : "r"(address)
    : "memory"
  );
}

bool ValidMemAddress(uaddr address) {
  return (address >= pluginMemory.LowestMemoryAddr && address < pluginMemory.HighestMemoryAddr);
}

#if MEMCHECK

#define CHECKMEMADDR(a, type, onfail)                     \
  if ( !ValidMemAddress(a) || ( a % sizeof(type) ) != 0)  \
  {                                                       \
    MEM_LOG("Invalid addr: 0x%08X", a);                   \
    onfail;                                               \
  }                                                       \

#else

#define CHECKMEMADDR(a, type, onfail)

#endif

static const uint8 ReadFailedValue8       = 0;
static const uint16 ReadFailedValue16     = 0;
static const uint32 ReadFailedValue32     = 0;
static const uint64 ReadFailedValue64     = 0;
static const float ReadFailedValueFloat32 = 0.0f;

uint8 ReadMemory8(uaddr address)
{
  CHECKMEMADDR(address, uint8, { return ReadFailedValue8; });
  return *(volatile uint8*)(address);
}

uint16 ReadMemory16(uaddr address)
{
  CHECKMEMADDR(address, uint16, { return ReadFailedValue16; });
  return *(volatile uint16*)(address);
}

uint16 ReadMemory16Unaligned(uaddr address)
{
  CHECKMEMADDR(address, uint8, { return ReadFailedValue16; });
  uint16 return16 = 0;
  memcpy(&return16, (const void*)(address), sizeof(uint16));
  return return16;
}

uint32 ReadMemory32(uaddr address)
{
  CHECKMEMADDR(address, uint32, { return ReadFailedValue32; });
  return *(volatile uint32*)(address);
}

uint32 ReadMemory32Unaligned(uaddr address)
{
  CHECKMEMADDR(address, uint8, { return ReadFailedValue32; });
  uint32 return32 = 0;
  memcpy(&return32, (const void*)(address), sizeof(uint32));
  return return32;
}

uint64 ReadMemory64(uaddr address)
{
  CHECKMEMADDR(address, uint64, { return ReadFailedValue64; });
  return *(volatile uint64*)(address);
}

uint64 ReadMemory64Unaligned(uaddr address)
{
  CHECKMEMADDR(address, uint8, { return ReadFailedValue64; });
  uint64 return64 = 0;
  memcpy(&return64, (const void*)(address), sizeof(uint64));
  return return64;
}

float ReadMemoryFloat32(uaddr address)
{
  CHECKMEMADDR(address, float, { return ReadFailedValueFloat32; });
  return *(volatile float*)(address);
}

float ReadMemoryFloat32Unaligned(uaddr address)
{
  CHECKMEMADDR(address, uint8, { return ReadFailedValueFloat32; });
  float returnFloat32 = 0.0f;
  memcpy(&returnFloat32, (const void*)(address), sizeof(float));
  return returnFloat32;
}

void WriteMemory8(uaddr address, const uint8 value)
{
  CHECKMEMADDR(address, uint8, return);
  *(volatile uint8 *)(address) = value;
}

void WriteMemory16(uaddr address, const uint16 value)
{
  CHECKMEMADDR(address, uint16, return);
  *(volatile uint16 *)(address) = value;
}

void WriteMemory16Unaligned(uaddr address, const uint16 value)
{
  CHECKMEMADDR(address, uint8, return);
  memcpy((void*)(address), &value, sizeof(uint16));
}

void WriteMemory32(uaddr address, const uint32 value)
{
  CHECKMEMADDR(address, uint32, return);
  *(volatile uint32 *)(address) = value;
}

void WriteMemory32Unaligned(uaddr address, const uint32 value)
{
  CHECKMEMADDR(address, uint8, return);
  memcpy((void*)(address), &value, sizeof(uint32));
}

void WriteMemory64(uaddr address, const uint64 value)
{
  CHECKMEMADDR(address, uint64, return);
  *(volatile uint64 *)(address) = value;
}

void WriteMemory64Unaligned(uaddr address, const uint64 value)
{
  CHECKMEMADDR(address, uint8, return);
  memcpy((void*)(address), &value, sizeof(uint64));
}

void WriteMemoryFloat32(uaddr address, const float value)
{
  CHECKMEMADDR(address, float, return);
  *(volatile float *)(address) = value;
}

void WriteMemoryFloat32Unaligned(uaddr address, const float value)
{
  CHECKMEMADDR(address, uint8, return);
  memcpy((void*)(address), &value, sizeof(float));
}

bool ReadBit(uaddr address, uint8 pos)
{
  return (Read(uint8, address) & BIT(pos & (BitsByte-1))) != 0;
}

void WriteBit(uaddr address, bool value, uint8 pos)
{
  uint8 mask = BIT(pos & (BitsByte-1));
  uint8 byte = Read(uint8, address);

  Write(uint8, address, value ? (byte | mask) : (byte & ~mask));
}

uint8 ReadNibble(uaddr address, uint8 nibble)
{
  return (Read(uint8, address) >> ((nibble & 1) * 4)) & 0xF;
}

void WriteNibble(uaddr address, uint8 value, uint8 nibble)
{
  uint8 shift = (nibble & 1) * 4;
  uint8 mask  = 0xF << shift;
  uint8 byte  = Read(uint8, address);

  Write(uint8, address, (byte & ~mask) | ((value & 0xF) << shift));
}

#define MAX_STRING_SIZE 256
u8str ReadString(uaddr address, bool unicode)
{
  static u8char str[MAX_STRING_SIZE]; // string to return
  const uint32 step = 1 + (uint32)unicode; // smart lol
  CHECKMEMADDR(address, u8char, { CLEAR_STR(str); return str; });
  
  uint32 i = 0;
  for (; i < MAX_STRING_SIZE - 1; i++) {
    u8char c = *(const u8str)(address + i * step);
    if ( !c ) break; // No more string
    str[i] = c;
  } str[i] = '\0';

  return str;
}