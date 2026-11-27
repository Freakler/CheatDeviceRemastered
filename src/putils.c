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

#include <pspkernel.h>
#include <stdio.h>
#include <dirent.h>
#include <string.h>
#include <stdlib.h>
#include <math.h>
#include <stdarg.h>
#include <psprtc.h>

#include "putils.h"
#include "main.h"
#include "logs.h"

extern u8str file_log;
extern const u8str basefolder;

// Check if file exists
bool doesFileExist(const u8str path)
{
  SceIoStat stat; memset(&stat, 0, sizeof(SceIoStat));

  if ( sceIoGetstat(path, &stat) < 0 ) {
    DEBUG_LOG("doesFileExist('%s') -> false", path);
    return false;
  }

  DEBUG_LOG("doesFileExist('%s') -> %s", path, BOOLSTR(FIO_SO_ISREG(stat.st_attr)));

  return FIO_SO_ISREG(stat.st_attr);
}

// Check if dir exists
bool doesDirExist(const u8str path)
{
  SceIoStat stat; memset(&stat, 0, sizeof(SceIoStat));

  if ( sceIoGetstat(path, &stat) < 0 ) {
    DEBUG_LOG("doesDirExist('%s') -> false", path);
    return false;
  }

    DEBUG_LOG("doesDirExist('%s') -> %s", path, BOOLSTR(FIO_SO_ISDIR(stat.st_attr)));

  return FIO_SO_ISDIR(stat.st_attr);
}

usize countFilesInFolder(const u8str path) {
  SceIoDirent d_dir; memset(&d_dir, 0, sizeof(SceIoDirent)); // prevents a crash
  usize file_count = 0;

  if ( !doesDirExist(path) ) return 0;

  SceUID fd = sceIoDopen(path);
  if( fd >= 0 )  {
    while( sceIoDread(fd, &d_dir) > 0 )  {
      if( FIO_SO_ISREG(d_dir.d_stat.st_attr) ) { // if entry is a regular file
        file_count++;
      }
    }
    sceIoDclose(fd);
  } else return fd;
  
  return file_count;
}

usize countFoldersInFolder(const u8str path) {
  SceIoDirent d_dir; memset(&d_dir,0,sizeof(SceIoDirent)); // prevents a crash
  usize folder_count = 0;

  if ( !doesDirExist(path) ) return 0;

  SceUID fd = sceIoDopen(path);
  if( fd >= 0 )  {
    while( sceIoDread(fd, &d_dir) > 0 )  {
      if( FIO_SO_ISDIR(d_dir.d_stat.st_attr) && !STR_STARTSWITH_CHAR(d_dir.d_name, '.') ) { // if entry is a regular file
        folder_count++;
      }
    }
    sceIoDclose(fd);
  } else return fd;

  return folder_count;
}

#ifdef SAVEDITOR
func_stat setFolderModificationDateNow(const u8str folder)
{
  DEBUG_LOG("setFolderModificationDateNow('%s')", folder);

  int ret;
  SceIoStat d_stat; memset(&d_stat, 0, sizeof(SceIoStat));

  ret = sceIoGetstat(folder, &d_stat);
  DEBUG_LOG("sceIoGetstat() returned %i", ret);
  DEBUG_LOG("%04u-%02u-%02u  %02d:%02d:%02d", d_stat.sce_st_mtime.year, d_stat.sce_st_mtime.month, d_stat.sce_st_mtime.day, d_stat.sce_st_mtime.hour, d_stat.sce_st_mtime.minute, d_stat.sce_st_mtime.second );

  ScePspDateTime timetest;
  sceRtcGetCurrentClockLocalTime(&timetest); // https://github.com/pspdev/pspsdk/blob/master/src/rtc/psprtc.h

  d_stat.sce_st_mtime.year   = timetest.year;
  d_stat.sce_st_mtime.month  = timetest.month;
  d_stat.sce_st_mtime.day    = timetest.day;
  d_stat.sce_st_mtime.hour   = timetest.hour;
  d_stat.sce_st_mtime.minute = timetest.minute;
  d_stat.sce_st_mtime.second = timetest.second;

  DEBUG_LOG("new: %04u-%02u-%02u  %02d:%02d:%02d", d_stat.sce_st_mtime.year, d_stat.sce_st_mtime.month, d_stat.sce_st_mtime.day, d_stat.sce_st_mtime.hour, d_stat.sce_st_mtime.minute, d_stat.sce_st_mtime.second );

  ret = sceIoChstat(folder, &d_stat, 0x0020); // 0x0001 is passed for file mode, 0x0008 for creation time, 0x0020 modify time
  DEBUG_LOG("sceIoChstat() returned %i", ret);

  return ret;
}

u8str getFolderModificationDate(const u8str folder, u8str out, usize size)
{
  DEBUG_LOG("getFolderModificationDate('%s')", folder);

  SceIoStat d_stat; memset(&d_stat, 0, sizeof(SceIoStat));
  int ret = sceIoGetstat(folder, &d_stat);
  DEBUG_LOG("sceIoGetstat() returned %i", ret);
  if( ret >= 0 )
    snprintf(out, size, "%04u-%02u-%02u  %02d:%02d:%02d", d_stat.sce_st_mtime.year, d_stat.sce_st_mtime.month, d_stat.sce_st_mtime.day, d_stat.sce_st_mtime.hour, d_stat.sce_st_mtime.minute, d_stat.sce_st_mtime.second );
  else
    strncpy(out, "error", size);
  return out;
}
#endif

void clearICacheFor(uaddr address)
{
  /// https://wololo.net/talk/viewtopic.php?t=11656
  /// https://www.romhacking.net/forum/index.php?topic=25734.0
  /// http://www.ethernut.de/en/documents/arm-inline-asm.html
  /// https://wiki.osdev.org/Inline_Assembly
  /// asm(code : output operand list : input operand list : clobber list);

  //__asm__("li $t0,0x08A0E898\n"); //this works.. but i want to store "address"

  // DEBUG_LOG("clearICacheFor(0x%08X)", address);

  __asm__ volatile ( // volatile so compiler won't mess with this
    "cache 8, 0(%0)\n"
    :
    : "r"(address)
    : "memory"
  );
}


// because of memory alignment
void writeShort(byte *address, short value)
{
  memcpy(address, &value, sizeof(value));
}

// because of memory alignment
void writeInteger(byte *address, int value)
{
  memcpy(address, &value, sizeof(value));
}

// because of memory alignment
void writeFloat(byte *address, float value)
{
  memcpy(address, &value, sizeof(value));
}

u8str _fgets(u8str s, usize size, SceUID stream) {
  int read = sceIoRead(stream, s, size - 1);
  if( read <= 0 )
    return NULL;

  array_uidx i = 0;
  while( i < read ) {
    if( s[i++] == '\n' )
      break;
  }
  s[i] = '\0';
  if(read - i)
    sceIoLseek32(stream, -(read - i), PSP_SEEK_CUR);
  return s;
}

// recursively create path
void makedirs(const u8str path)
{
  u8str sep = strrchr(path, '/');

  if( sep != NULL )
  {
    *sep = '\0';
    makedirs(path);
    *sep = '/';
  }

  if( sceIoMkdir(path, 0777) < 0 )
  {
    ERROR_LOG("Unable to create '%s'", path);
  }
}

/*void FillVRAM(u32 color){
  //sceDisplaySetMode(0, 480, 272);
  //sceDisplaySetFrameBuf((void*)0x44000000,512,1,0);
  //sceDisplaySetFrameBufferInternal(0,(void*)0x44000000,512,1,0);
  for( uaddr i = 0x44000000; i < 0x44100000; i += sizeof(uaddr) ) {
    (((u32 *)i)[0]) = color;
  }
} */


static const PspMemConfig pspMemConfigs[] =
{
  /*  |---------|
   *  |         | PSP-1000
   *  |         | Epinephrine's (Adrenaline v8) High Memory Layout  -> Force Disabled
   *  |         | ARK-5's (Adrenaline v8) Use Extra Memory          -> Off
   *  | 32  MiB | PRO CFW's High Memory Layout                      -> OFF
   *  |         | (L)ME 2.3 CFW's High Memory Layout                -> OFF
   *  |         | Adrenaline v7 or earlier's Extra Memory           -> OFF
   *  |         | PPSSPP's plugin.ini memory                        -> 32
   *  |---------| */
  { 0x0A000000, PSP_MEM_32MB },

  /*  |---------|
   *  |         | Epinephrine's (Adrenaline v8) High Memory Layout  -> Force Stable
   *  | 48  MiB | ARK-5's (Adrenaline v8) Use Extra Memory          -> +16MiB
   *  |         | PPSSPP's plugin.ini memory                        -> 48
   *  |---------| */
  { 0x0B000000, PSP_MEM_48MB },

  /*  |---------|
   *  |         | Epinephrine's (Adrenaline v8) High Memory Layout  -> Force Max
   *  |         | ARK-5's (Adrenaline v8) Use Extra Memory          -> MAX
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

void GetMemConfig(CFWMemory *memory)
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

bool checkCoordinateInsideArea(float a, float b, float c, float x, float y, float z, float radius)
{
  const float xdist = a - x;
  const float ydist = b - y;
  const float zdist = c - z;
  const float dist2 = ( xdist * xdist + ydist * ydist + zdist * zdist );

  return dist2 <= (radius * radius);
}

float distanceBetweenCoordinates3d(float x1, float y1, float z1, float x2, float y2, float z2)
{
  const float xdist = x2 - x1;
  const float ydist = y2 - y1;
  const float zdist = z2 - z1;
  const float dist2 = ( xdist * xdist + ydist * ydist + zdist * zdist );

  return sqrtf(dist2);
}

/**
 * Convert a raw size number to a size with byte units.
 * @param size Raw size.
 * @param outString Output string.
 * @param outStringSize Output string size.
 * @returns `outString` on success, `NULL` otherwise.
 */
u8str SizeToStrUnits(usize size, u8str outString, usize outStringSize)
{
  if ( STR_NULL(outString) || outStringSize == 0 ) return NULL;

  // Yes I'm using the correct metric unit (which is a power of 2)
  static const u8str sizeUnits[] = { "B", "KiB", "MiB", "GiB", "TiB", "PiB", "EiB", "ZiB", "YiB" };

  // Unrealistically large, probably negative
  if ( size > 4000000000 ) size = 0;

  float fsize = (float)size;
  uint8 exp = 0;

  while( fsize >= 1024.0f ) {
    fsize /= 1024.0f;
    exp++;
    if ( exp == 8 ) break; // Max unit reached
  }

  snprintf(outString, outStringSize, "%.*f %s", ( exp == 0 ) ? 0 : 2, fsize, sizeUnits[exp]);
  return outString;
}

// Check if filename (or path) ends with extension
bool stringEndsWith(const u8str string, const u8str endswith)
{
  if ( STR_NULL(string) || STR_NULL(endswith) || STR_EMPTY(string) || STR_EMPTY(endswith) ) return 0;

  return !strcasecmp(string + strlen(string) - strlen(endswith), endswith);
}

// Get extension length
usize getExtensionLength(const u8str path)
{
  if ( STR_NULL(path) || STR_EMPTY(path) ) return 0;

  const u8str dot = strrchr(path, '.'); // Find last dot
  if ( !dot ) return 0;

  return strlen(path) - (usize)(dot - path);
}

// FUNC: MurmurHash3 hash function
uint32 hash(const u8str key, usize len, uint32 seed)
{
  uint32 c1 = 0xcc9e2d51;
  uint32 c2 = 0x1b873593;
  uint32 r1 = 15;
  uint32 r2 = 13;
  uint32 m = 5;
  uint32 n = 0xe6546b64;
  uint32 h = seed;
  uint32 k = 0;
  const uint8 *d = (const uint8 *)key;
  const uint32 *chunks = (const uint32 *)(d);
  const uint8 *tail = (const uint8 *)(d + (len / 4) * 4);

  usize l = len / 4;

  // Process the body (4-byte chunks)
  for (usize i = 0; i < l; ++i) {
    k = chunks[i];
    k *= c1;
    k = (k << r1) | (k >> (32 - r1));
    k *= c2;

    h ^= k;
    h = (h << r2) | (h >> (32 - r2));
    h = h * m + n;
  }

  k = 0;

  // Process the tail (remaining bytes)
  switch (len & 3)
  {
    case 3:
      k ^= (tail[2] << 16);
      break;

    case 2:
      k ^= (tail[1] << 8);
      break;

    case 1: k ^= tail[0];
            k *= c1;
            k = (k << r1) | (k >> (32 - r1));
            k *= c2;
            h ^= k;
            break;
  }

  h ^= len;
  h ^= (h >> 16);
  h *= 0x85ebca6b;
  h ^= (h >> 13);
  h *= 0xc2b2ae35;
  h ^= (h >> 16);

  return h;
}

u8str StrAppend(u8str dst, usize capacity, u8str src)
{
  if ( STR_NULL(dst) || capacity == 0 )
    return dst;

  if ( capacity == 1 ) {
    CLEAR_STR(dst);
    return dst;
  }

  if ( STR_NULL(src) || STR_EMPTY(src) )
    return dst;

  usize used = strnlen(dst, capacity);
  if ( used >= capacity ) {
    dst[capacity - 1] = '\0';
    return dst;
  }

  usize available = capacity - used - 1;
  usize src_len = strnlen(src, available);
  if ( src_len < strnlen(src, available + 1) )
    return dst;

  memcpy(dst + used, src, src_len);
  dst[used + src_len] = '\0';
  return dst;
}

uchar const character_jp_map[95] = {
  0x20, 0x21, 0x22, 0x3E, 0x23, 0x24, 0x25, 0x26, 0x27, 0x28, 0x29, 0x2A, 0x2B, 0x2C, 0x2D, 0x2E,
  0x2F, 0x30, 0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37, 0x38, 0x39, 0x3A, 0x3B, 0x3C, 0x3D, 0x3E,
  0x3E, 0x3F, 0x40, 0x41, 0x42, 0x43, 0x44, 0x45, 0x46, 0x47, 0x48, 0x49, 0x4A, 0x4B, 0x4C, 0x4D,
  0x4E, 0x4F, 0x50, 0x51, 0x52, 0x53, 0x54, 0x55, 0x56, 0x57, 0x58, 0x59, 0x3E, 0x5A, 0x3E, 0x5B,
  0x3E, 0x5C, 0x5D, 0x5E, 0x5F, 0x60, 0x61, 0x62, 0x63, 0x64, 0x65, 0x66, 0x67, 0x68, 0x69, 0x6A,
  0x6B, 0x6C, 0x6D, 0x6E, 0x6F, 0x70, 0x71, 0x72, 0x73, 0x74, 0x75, 0x76, 0x3E, 0x77, 0x78
};

uchar const reverse_character_jp_map[89] = {
  0x20, 0x21, 0x22, 0x24, 0x25, 0x26, 0x27, 0x28, 0x29, 0x2A, 0x2B, 0x2C, 0x2D, 0x2E, 0x2F, 0x30,
  0x31, 0x32, 0x33, 0x34, 0x35, 0x36, 0x37, 0x38, 0x39, 0x3A, 0x3B, 0x3C, 0x3D, 0x3E, 0x3F, 0x41,
  0x42, 0x43, 0x44, 0x45, 0x46, 0x47, 0x48, 0x49, 0x4A, 0x4B, 0x4C, 0x4D, 0x4E, 0x4F, 0x50, 0x51,
  0x52, 0x53, 0x54, 0x55, 0x56, 0x57, 0x58, 0x59, 0x5A, 0x5B, 0x5D, 0x5F, 0x61, 0x62, 0x63, 0x64,
  0x65, 0x66, 0x67, 0x68, 0x69, 0x6A, 0x6B, 0x6C, 0x6D, 0x6E, 0x6F, 0x70, 0x71, 0x72, 0x73, 0x74,
  0x75, 0x76, 0x77, 0x78, 0x79, 0x7A, 0x7B, 0x7D, 0x7E
};
u8str convertStrToVCSJP(u8str in, u8str out, usize outSize)
{
  if ( STR_NULL(in) || STR_NULL(out) || outSize == 0 )
    return out;

  if ( outSize == 1 )
  {
    CLEAR_STR(out);
    return out;
  }

  usize inLen = strlen(in);
  if ( inLen > outSize - 1 ) inLen = outSize - 1;

  array_uidx i = 0;
  for ( ; i < inLen; i++ )
  {
    out[i] = CHARJP(in[i]);
  } out[i] = '\0';

  return out;
}

u8str convertVCSJPStrToStr(u8str in, u8str out, usize outSize)
{
  if ( STR_NULL(in) || STR_NULL(out) || outSize == 0 )
    return out;

  if ( outSize == 1 )
  {
    CLEAR_STR(out);
    return out;
  }

  usize inLen = strlen(in);
  if ( inLen > outSize - 1 ) inLen = outSize - 1;   // leave room for '\0'

  array_uidx i = 0;
  for ( ; i < inLen; i++ )
  {
    out[i] = REVCHARJP(in[i]);
  }
  out[i] = '\0';

  return out;
}

u8str removeNewLineFromString(u8str in)
{
  if ( STR_NULL(in) ) return NULL;

  usize inlen = strlen(in);
  while (inlen > 0 && (in[inlen - 1] == '\n' || in[inlen - 1] == '\r'))
    in[--inlen] = ' '; // using \0 can get buggy sometimes (idk why)

  return in;
}

// TODO: Remove this (it's here cause of newlib math -_-)
// Don't take this off, otherwise plugin bloats by like 20KB (annoying linker)
static int errno;
static int *__errno (void)
{
  return &errno;
}