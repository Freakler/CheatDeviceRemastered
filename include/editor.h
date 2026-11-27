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

#ifndef __EDITOR_H__
#define __EDITOR_H__

#include "main.h"
#include "mctypes.h"

enum {
  HEX, // 0
  DEC  // 1
};

enum {
  EDITOR_SAVEDITOR_SIMP,
  EDITOR_SAVEDITOR_SRPT,
  EDITOR_SAVEDITOR_GRGE,
  EDITOR_SAVEDITOR_PLYR,
  EDITOR_SAVEDITOR_STAT,
  EDITOR_SAVEDITOR_OVER,
  EDITOR_GARAGE,
  EDITOR_PEDOBJ,
  EDITOR_VEHICLEOBJ,
  EDITOR_WORLDOBJ,
  EDITOR_BUSINESSOBJ,
  EDITOR_PICKUPS,
  EDITOR_MAPICONS,
  EDITOR_STATS,
  EDITOR_HANDLINGCFG,
  EDITOR_VEHWORLDSPAWNS,
  EDITOR_EMPIRE,
  EDITOR_BUILDINGSIPL,
  EDITOR_TREADABLESIPL,
  EDITOR_DUMMYSIPL,
  EDITOR_CARCOLSDAT,
  EDITOR_PEDCOLSDAT,
  EDITOR_PEDSTATSDAT,
  EDITOR_PARTICLECFG,
  EDITOR_WEAPONDAT,
  EDITOR_TIMECYCDAT,
  EDITOR_IDE
};

typedef struct {
  union {
    Bit32Var customArg;
    Bit32Var customArg2;
  };
  usize slot;
  usize steps;
} EditorItemFuncArgs;

#define EDITMARGS(...) (EditorItemFuncArgs){ __VA_ARGS__ }

typedef void *(*EditorItemFunc)(MenuItemFuncCallInfo callInfo, uaddr baseAddress, uaddr address, EditorItemFuncArgs args);

typedef struct {
  const u8str     name;
  const u8str     postfix;
  const uaddr     addr_offset;
  const bool      edit_bool; // can be edited in editor (if false it will be greyed out, only for info)
  const uint8     type;
  const uint8     precision; // float accuracy after dot / bitflag position
  EditorItemFunc  function;
  const float     step;
} EditorItem;

extern const EditorItem lcs_ide_menu[];
extern const EditorItem lcs_ide_obj_menu[];
extern const EditorItem lcs_ide_tobj_menu[];
extern const EditorItem lcs_ide_weap_menu[];
extern const EditorItem lcs_ide_hier_menu[];
extern const EditorItem lcs_ide_cars_menu[];
extern const EditorItem lcs_ide_ped_menu[];
extern const EditorItem vcs_ide_menu[];
extern const EditorItem vcs_ide_obj_menu[];
extern const EditorItem vcs_ide_tobj_menu[];
extern const EditorItem vcs_ide_weap_menu[];
extern const EditorItem vcs_ide_hier_menu[];
extern const EditorItem vcs_ide_cars_menu[];
extern const EditorItem vcs_ide_ped_menu[];

extern void *editor_garage(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *editor_stats(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *editor_vehicolors(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *editor_pedobj(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *editor_vehicleobj(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *editor_worldobj(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *editor_businessobj(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *editor_pickups(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *editor_mapicons(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *editor_vehspawns(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *editor_empire(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *editor_ide(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *editor_buildingsipl(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *editor_treadablesipl(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *editor_dummysipl(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *editor_carcolsdat(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *editor_pedcolsdat(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *editor_handlingcfg(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *editor_particlecfg(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *editor_pedstatsdat(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *editor_weapondat(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *editor_timecycdat(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);


/// editor helper functions
extern void *garage_vehicle(MenuItemFuncCallInfo callInfo, uaddr baseAddress, uaddr address, EditorItemFuncArgs args);
extern void *radiostation(MenuItemFuncCallInfo callInfo, uaddr baseAddress, uaddr address, EditorItemFuncArgs args);
extern void *mapicon_name(MenuItemFuncCallInfo callInfo, uaddr baseAddress, uaddr address, EditorItemFuncArgs args);
extern void *mapicon_color(MenuItemFuncCallInfo callInfo, uaddr baseAddress, uaddr address, EditorItemFuncArgs args);
extern void *mapicon_type(MenuItemFuncCallInfo callInfo, uaddr baseAddress, uaddr address, EditorItemFuncArgs args);
extern void *mapicon_slot(MenuItemFuncCallInfo callInfo, uaddr baseAddress, uaddr address, EditorItemFuncArgs args);
extern void *vehicle_enginetype(MenuItemFuncCallInfo callInfo, uaddr baseAddress, uaddr address, EditorItemFuncArgs args);
extern void *vehicle_lights_front(MenuItemFuncCallInfo callInfo, uaddr baseAddress, uaddr address, EditorItemFuncArgs args);
extern void *vehicle_lights_rear(MenuItemFuncCallInfo callInfo, uaddr baseAddress, uaddr address, EditorItemFuncArgs args);
extern void *vehicle_transtype(MenuItemFuncCallInfo callInfo, uaddr baseAddress, uaddr address, EditorItemFuncArgs args);
extern void *handling_flag(MenuItemFuncCallInfo callInfo, uaddr baseAddress, uaddr address, EditorItemFuncArgs args);
extern void *model_flag(MenuItemFuncCallInfo callInfo, uaddr baseAddress, uaddr address, EditorItemFuncArgs args);

extern void *empire_owner(MenuItemFuncCallInfo callInfo, uaddr baseAddress, uaddr address, EditorItemFuncArgs args);
extern void *empire_type(MenuItemFuncCallInfo callInfo, uaddr baseAddress, uaddr address, EditorItemFuncArgs args);
extern void *empire_state(MenuItemFuncCallInfo callInfo, uaddr baseAddress, uaddr address, EditorItemFuncArgs args);
extern void *empire_scale(MenuItemFuncCallInfo callInfo, uaddr baseAddress, uaddr address, EditorItemFuncArgs args);
extern void *empire_condition(MenuItemFuncCallInfo callInfo, uaddr baseAddress, uaddr address, EditorItemFuncArgs args);
extern void *empire_damage(MenuItemFuncCallInfo callInfo, uaddr baseAddress, uaddr address, EditorItemFuncArgs args);
#endif
