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

#include <string.h>
#include <stdarg.h>
#include <stdio.h>
#include <pspsysmem.h>
#include <pspiofilemgr.h>
#include <pspstdio.h>

#include "logs.h"
#include "main.h"
#include "versioning.h"
#include "putils.h"
#include "platform.h"

#if LOGGING

static u8str LogTypeToString[] =
{
  "DEBUG", "INFO ", "WARNG", "ERROR", "PATCH", "MEMRY", "USRSC", "GAME ", "CONFG"
};

static bool AbleToLog = true;

void Log(LogLevel level, const char *fileName, uint32 lineNumber, u8str message, ...)
{
  if ( !AbleToLog || STR_EMPTY(message) ) return;

  u8char finalMessage[LOG_MESSAGE_MAX_LENGTH/2];
  u8char formattedMessage[LOG_MESSAGE_MAX_LENGTH];

  va_list args; va_start(args, message);
  vsnprintf(finalMessage, sizeof(finalMessage), message, args);
  va_end(args);

  snprintf(formattedMessage, sizeof(formattedMessage), "[" PLUGIN_NAME "] [%s:%lu, %s]: %s\n", fileName, lineNumber, LogTypeToString[level], finalMessage);

  bool WriteLogToConsole = false;

  switch (PlatformManager.CFW.type)
  {
    case CFW_NONE:
      WriteLogToConsole = PlatformManager.Platform.type == PLTF_PPSSPP;
      break;

    // case CFW_ARK5: // Would be nice mr Acid_Snake :)
    case CFW_EPINEPHRINE: // Through TTY redirection
      WriteLogToConsole = true;
      break;

    default:
      WriteLogToConsole = false;
      break;
  }

  SceUID fd;

  if ( WriteLogToConsole )
  {
    fd = (level == LOG_ERROR) ? sceKernelStderr() : sceKernelStdout();
  }
  else
  {
    fd = sceIoOpen(PLUGIN_LOGS_FILE, PSP_O_WRONLY | PSP_O_CREAT | PSP_O_APPEND, 0777);
    if ( fd < 0 )
    {
      AbleToLog = false; // No logs!
      return;
    }
  }
  
  sceIoWrite(fd, formattedMessage, strlen(formattedMessage));
  if ( !WriteLogToConsole )
  {
    sceIoClose(fd);
  }
}

#endif