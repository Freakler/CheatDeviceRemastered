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

#ifndef __MAIN_H__
#define __MAIN_H__

#include "mctypes.h"
#include "versioning.h"
#include "controls.h"

/** FEATURE-FLAGS *****************************************************************************************************/

#define LITE                OFF  // 'Lite' version with less features for more memory on PSP-1000 (around -105 KB of binary size + no large mem allocations)
#define MEMCHECK            ON  // Memory bounds check (faster and lighter memory operations if disabled but crash on out-of-bounds access)

#define NAMERESOLVE         ON  // ( ~3   KB ) Name resolver system for translating hashes
#define FREECAM             ON  // ( ~13  KB ) 
#define CONFIG              ON  // ( ~8   KB )
#define HEXEDITOR           ON  // ( ~24  KB )
#define USERSCRIPTS         ON  // ( ~23  KB )

// TODO: Remove Lite version (we still need those 100KB in order for more game stability, we're closer though)
#if LITE
#define EDITORS             OFF // ( ~97  KB ) 
#define LANG                OFF // ( ~8   KB )
#else
#define EDITORS             ON  // ( ~97  KB )
#define LANG                ON  // ( ~8   KB )
#endif

// Experimental / Test / Debug features
#define DEBUG               OFF // Debug mode  ("Debug" watermark, extra monitor, lang stuff, options etc)
#define PREVIEW             OFF // Preview mode ("Preview" watermark, WIP cheats & custom spawn-teleport etc)
#define SWIM                OFF // Experimental LCS Swimming cheat
#define SPECIAL_VEHICLES    OFF // TODO: LCS: spawn "HELI" (0xC6)  VCS: Plane crashes because of something else
#define SAVEDITOR           OFF // Removed feature
#define MEMORY_USAGE        OFF // Display memory usage on screen (LCS US v3.00 only)

#define LOGGING             ON // General Logging (DEBUG, INFO, WARNING, ERROR)

#if LOGGING
#define PATCH_LOGGING       OFF // Debug logging for detected patch locations only
#define MEMORY_LOGGING      OFF // Log bad memory accesses to console
#define USERSCRIPT_LOGGING  OFF // Debug logging for userscripts only
#define GAME_LOGGING        OFF  // Display developer logs on screen + to console (LCS US v3.00 only)
#define CONFIG_LOGGING      OFF // Config file related logs
#endif

/**********************************************************************************************************************/

/** PATHS *************************************************************************************************************/

#define PLUGIN_BASE_PATH              "ms0:/PSP/PLUGINS/" PLUGIN_NAME "/"
#define PLUGIN_ASSETS_PATH            PLUGIN_BASE_PATH        "assets/"

#if USERSCRIPTS
#define PLUGIN_USERSCRIPTS_PATH       PLUGIN_ASSETS_PATH      "userscripts/"
#define PLUGIN_USERSCRIPTS_GAME_PATH  PLUGIN_USERSCRIPTS_PATH "%s/" // LCS or VCS is added at runtime
#endif

#if LANG
#define PLUGIN_LANG_PATH              PLUGIN_ASSETS_PATH      "translations/"
#endif

#if PREVIEW
#define PLUGIN_USERCHEATS_PATH        PLUGIN_ASSETS_PATH      "cheats/"
#define PLUGIN_USERCHEATS_GAME_PATH   PLUGIN_USERCHEATS_PATH  "%s/" // LCS or VCS is added at runtime
#define PLUGIN_TEXTURES_PATH          PLUGIN_ASSETS_PATH      "textures/"
#endif

#if CONFIG
#define PLUGIN_CONFIG_FILE            PLUGIN_ASSETS_PATH      PLUGIN_NAME ".cfg"
#endif

#if NAMERESOLVE
#define PLUGIN_NAMES_PATH             PLUGIN_ASSETS_PATH      "names/"
#define PLUGIN_NAMES_GAME_FILE        PLUGIN_NAMES_PATH       "%s.ini" // LCS or VCS is added at runtime
#endif

#if LOGGING
#define PLUGIN_LOGS_PATH              PLUGIN_ASSETS_PATH      "logs/"
#define PLUGIN_LOGS_FILE              PLUGIN_LOGS_PATH        "latest.log"
#endif

/**********************************************************************************************************************/

typedef union
{
  Input32 *inputPtr;
  Input32  input;
} CDRMenuItemCommandInput;

typedef struct
{
  CDRMenuItemCommandInput input;
  u8str                   name;
  bool                    inputIsConfig; // Determines if we're gonna use inputPtr or input
} CDRMenuItemCommand;

#define ICMDS(...)                   (CDRMenuItemCommand *[]){ __VA_ARGS__, NULL }
#define ICMD(inputcmd, namecmd)     &(CDRMenuItemCommand){ .input.input = inputcmd, .name = namecmd, .inputIsConfig = false }
#define ICMDCFG(inputcmd, namecmd)  &(CDRMenuItemCommand){ .input.inputPtr = &Control.config.controlsMenu.inputcmd, .name = namecmd, .inputIsConfig = true }

typedef enum : uint8 {
  FUNC_GET_STATUS,
  FUNC_GET_STRING,
  FUNC_APPLY,
  FUNC_CHECK,
  FUNC_GET_VALUE,
  FUNC_READ_INPUT,
  FUNC_SET
} MenuItemFuncCallType;

typedef enum : uint8 {
  /// special
  CAT_DEBUG,
  CAT_WIP,
  CAT_MAIN,
  CAT_MULTI,
  CAT_ALIAS,
  CAT_DUMMY,
  CAT_CHDEV,
  CAT_CATGRY,
  CAT_GAME,

  /// actual categories
  CAT_PLAYER,
  CAT_VEHICL,
  CAT_TELEP,
  CAT_SAVE,
  CAT_WORLD,
  CAT_CHEATS,
  CAT_CAMERA,
  CAT_MISSN,
  CAT_STCKCHT,
  CAT_MISSON,
  CAT_MAP,
  CAT_MISC,
  CAT_COLOR,
  CAT_TRFFIC,
  CAT_PEDS,

  CAT_COUNTER // my little counter (must be last)
} MenuItemCategory;

typedef struct
{
  Input32 callTypeInput;
  MenuItemFuncCallType callType;
  bool toggleItemManually;
  int8 AlternativeExecID;
  MenuItemCategory category;
} MenuItemFuncCallInfo;

#define FUNC_CT(calltype) (MenuItemFuncCallInfo){ .callType = calltype }
#define FUNC_CI(calltype, extra) (MenuItemFuncCallInfo){ .callType = calltype, extra }
#define FUNC_NONE (MenuItemFuncCallInfo){ 0 }

typedef void *(*MenuItemFunc)(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);

typedef enum : uint8 {
  MENU_DUMMY,
  MENU_CATEGORY,
  MENU_FUNCTION,  // simple function call - no check calls no returns
  MENU_VALUE,     // list with options (left/right)
  MENU_SWITCH,    // simple ON/OFF switch
  MENU_VALSWITCH, // list with options (left/right) with ON/OFF switch

  MENU_CDR_FREECAM,
  MENU_CDR_USER,
  MENU_CDR_USCM,
  MENU_CDR_HEX,
  MENU_CDR_EDITOR,
  MENU_CDR_FILES,

  MENU_CONFIG     // special args
} MenuItemType;

typedef struct {
  u8str                 path;
  MenuItemCategory      cat;
  MenuItemType          type;
  bool8                 LC : 2;   // for Liberty City Stories
  bool8                 VC : 2;   // for Vice City Stories
  bool8                 SP : 2;   // for Singleplayer
  bool8                 MP : 2;   // for Multiplayer
  uint16                conf_id;  // previously: char *configname;    0x1xxx = Cheat, 0x2xxx = Category, 0x3xxx = Setting, 0x4xxx = Editor
  int8                  def_stat;
  MenuItemFunc          function;
  CDRMenuItemCommand  **commands;
  u8str                 desc;
} CDRMenuItem;


enum {
  TYPE_DUMMY,
  TYPE_BIT,
  TYPE_NIBBLE_LOW,
  TYPE_NIBBLE_HIGH,
  TYPE_BYTE,
  TYPE_SHORT,
  TYPE_INTEGER,
  TYPE_FLOAT,
  TYPE_BOOL,
  TYPE_STRING,
  TYPE_BYTE_AS_FLT
};

typedef bool (*PatchFunc)(uaddr addr);

extern void draw();
extern void stopMenu();
extern void closeMenu();

extern void buttonInput();
extern void applyCheats();
extern void applyOnce();
extern void checkCheats();

extern void menu_draw();
extern void menu_ctrl();
extern void menu_apply();
extern void menu_check();

extern void *category_toggle(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);

extern const CDRMenuItem main_menu[];
extern const array_size main_menu_size;

/////////////////////////////////////////////

#include "editor.h"
extern void editor_create(uint8 mode, array_size toptions, const u8str editortitle, const EditorItem *editor_menu, uaddr first_obj, usize block_size, usize blocks);

#if PREVIEW
extern void usercheats_create();
extern void usercheats_draw();
extern void usercheats_ctrl();
#endif

#if USERSCRIPTS

#define CUSTOM_GXT_POOL_SIZE  (8 * 1024)
#define MAX_GXT_STRING_SIZE   (256)
#define MAX_CUSTOM_GXTS       (128)

extern wstr CustomGXTPoolText[MAX_CUSTOM_GXTS];

typedef struct
{
  u8str   path; // Allocated when needed
  uint32  attr;
  usize   files_folders_count;
} userscript_entry;

extern void free_userscripts_array();
extern void userscripts_create();
#endif

#if SAVEDITOR
extern void saveselector_create();
extern void saveselector_draw();
extern void saveselector_ctrl();

extern void saveditor_create();
extern void saveditor_draw();
extern void saveditor_ctrl();
#endif

#if FREECAM
extern void freecam_create();
#endif

#if HEXEDITOR
extern void address_create();
extern void hexeditor_create(uaddr hexadr, int hexmode, uaddr lowbound, uaddr highbound, const u8str infostring);
extern void hex_marker_addx(uaddr address, usize size);
extern void hex_marker_clear();

#endif

extern void free_alloc_mem_cdr();

#endif