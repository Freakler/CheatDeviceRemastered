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

#ifndef __CHEATS_H__
#define __CHEATS_H__

#include <psptypes.h>
#include "storiesrwsdk.h"

#include "main.h"

extern bool PatchLCS(uaddr addr);
extern bool PatchVCS(uaddr addr);

#define MAKE_CALL(a, f) _sw(0x0C000000 | (((uaddr)(f) >> 2) & 0x03FFFFFF), a);
#define MAKE_JUMP(a, f) _sw(0x08000000 | (((uaddr)(f) & 0x0FFFFFFC) >> 2), a);
// Reverse a JAL call and extract the address it's jumping to
#define REV_JAL(a) (uaddr)( ((a + sizeof(uaddr)) & 0xF0000000) | ((_lw(a) & 0x3FFFFFF) << 2) )

#define HIJACK_FUNCTION(a, f, ptr) { \
  uaddr _func_ = a; \
  static uaddr patch_buffer[3]; \
  _sw(_lw(_func_), (uaddr)patch_buffer); \
  _sw(_lw(_func_ + sizeof(uaddr)), (uaddr)patch_buffer + 8);\
  MAKE_JUMP((uaddr)patch_buffer + sizeof(uaddr), _func_ + 8); \
  _sw(0x08000000 | (((uaddr)(f) >> 2) & 0x03FFFFFF), _func_); \
  _sw(0, _func_ + sizeof(uaddr)); \
  ptr = (void *)patch_buffer; \
}

#define REDIRECT_FUNCTION(a, f) { \
  uaddr _func_ = a; \
  _sw(0x08000000 | (((uaddr)(f) >> 2) & 0x03FFFFFF), _func_); \
  _sw(0, _func_ + sizeof(uaddr)); \
}

#define MAKE_DUMMY_FUNCTION(a, r) { \
  uaddr _func_ = a; \
  if (r == 0) { \
    _sw(0x03E00008, _func_); \
    _sw(0x00001021, _func_ + sizeof(uaddr)); \
  } else { \
    _sw(0x03E00008, _func_); \
    _sw(0x24020000 | r, _func_ + sizeof(uaddr)); \
  } \
}

/// Calls
extern SceInt64 sceKernelGetSystemTimeWidePatched(void);

extern uaddr (* GetPPLAYER)();
extern uaddr (* GetPOBJ)();
extern uaddr (* GetPCAR)();

extern void (* CWeather_ForceWeather)(int16 weather);
extern void (* CWeather_ForceWeatherNow)(int16 weather);
extern void (* CWeather_ReleaseWeather)(void);

extern void (* TaskCharWith)(uint32 ped, int val, uint32 object);
extern void (* WarpPedIntoVehicle)(int ped, int vehicle); // FUN_001b90ec_warpPedIntoVehicle(int ped, int veh) (has more attributes in VCS!!!!)
extern void (* WarpPedIntoVehicleAsPassenger)(int ped, int vehicle, int seat); // FUN_001b9470_warpPedIntoVehicleAsPassenger(int ped, int veh, int seat)
extern void (* RequestModel)(uint32 model_id, uint32 param_2); // , uint32 param_3, uint32 param_4, uint32 param_5);
extern int (* GiveWeaponAndAmmo)(int ped_obj, int param_2, uint32 ammo); // , uint32 param_4, uint32 param_5);
extern void (* SetActorSkinTo)(int ped_obj, const char *name); // name must be lower case!!
extern void (* LoadAllModelsNow)(char x);
extern void (* RefreshActorSkin)(int ped_obj);
extern void (* TaskDuckLCS)(int ped_obj);
extern void (* TaskDuckVCS)(int ped_obj, int duration, char x);
extern void (* TaskUnDuck)(int ped_obj, char x);

extern int (* SetWantedLevel)(int pplayer, int stars);
extern int (* SetMaxWantedLevel)(int stars);

extern int (* StartNewScript)(int ip);

extern void (* TankControl)(int handle);
extern void (* BlowupVehiclesInPath)(int handle);

extern void (* DoHoverSuspensionRatios)(int handle);

extern int (* IsPlayerOnAMission)(void);
extern void (* SetBridgeState)(int state);

extern bool (*CWorld_ProcessVerticalLine)(const CVector *point1, float z2, void *point, CEntity **entity, bool checkBuildings,
                                          bool checkVehicles, bool checkPeds, bool checkObjects, bool checkDummies,
                                          bool ignoreSeeThrough, CStoredCollPoly *poly, bool unk);

extern wstr (*CText_Get)(void *this, char *key);
extern wstr CText_GetPatched(void *this, char *key);

extern int (* GetTEST)(); // for testing

/// Hijacks
extern void (* CPad_Update)(CPad *this, int16 pad);
extern void CPad_UpdatePatched(CPad *this, int16 pad);

extern void (* cWorldStream_Render)(void *this, int mode);
extern void cWorldStream_Render_Patched(void *this, int mode);

extern void (* FUN_002c22a0)(int param_1);
extern void FUN_002c22a0_patched(int param_1);

extern void (* FUN_002db0c0)(int param_1);
extern void FUN_002db0c0_patched(int param_1);

extern int (*_checkCustomTracksReady)(int param_1);
extern int _checkCustomTracksReady_patched(int param_1);

extern uint32 (*loadSplashScreen)(int* x,int y,int z, int a, int b);
extern uint32 loadSplashScreen_patched(int* x,int y,int z, int a, int b);

extern void (*Loadscreen)(char * string1, char * string2, char *txdname, uint32 param_4);
extern void Loadscreen_patched(char * string1, char * string2, char *txdname, uint32 param_4);

extern void (*DrawLoadingBar)(float param_1);
extern void DrawLoadingBar_patched(float param_1);

extern void (*UpdatePosition)(u32 handle);
extern void UpdatePosition_patched(u32 handle);

#if SWIM
extern int (*FUN_00109dac_CWaterLevel_GetWaterLevel)(float param_1,float param_2,float *param_3);
extern int (*FUN_000e7d70_CCam_IsTargetInWater)(int param_1);
extern int FUN_000e7d70_CCam_IsTargetInWater_patched(int param_1);
extern void (*FUN_001a8d9c_CPed_ProcessBuoyancy)(int param_1);
extern void *FUN_001a8d9c_CPed_ProcessBuoyancy_patched(int param_1);
#endif

extern void (*FUN_000B0A18)(uaddr data);
extern void FUN_000B0A18_Patched(uaddr data);

extern void (*CHud_DrawHealthBar_LCS)(int16 value);
extern void CHud_DrawHealthBar_LCS_Patched(int16 value);
extern void (*CHud_DrawArmourBar_LCS)(int16 value);
extern void CHud_DrawArmourBar_LCS_Patched(int16 value);

extern void (*CHud_DrawHealthBar_VCS)(void *param_1, int16 value);
extern void CHud_DrawHealthBar_VCS_Patched(void *param_1, int16 value);
extern void (*CHud_DrawArmourBar_VCS)(void *param_1);
extern void CHud_DrawArmourBar_VCS_Patched(void *param_1);

extern void (*CBike_KnockOffRider)(void * this, uint32 weaponType, uint8 direction, CPed * ped, bool bGetBackOn);
extern void CBike_KnockOffRider_Patched(void * this, uint32 weaponType, uint8 direction, CPed * ped, bool bGetBackOn);

/// Cheat functions
extern void *debug_monitor(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *debug_vars(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);

extern void *fps_toggle(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *mem_toggle(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *coords_toggle(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *speedometer_toggle(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);

extern void *fps_cap(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *neverfalloffbike(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *skip_intros(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *teleporter(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *godmode(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *warp_out_water(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *warp_out_water_veh(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *invisible(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *ignored(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *unlimited_ammo(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *heavy_player(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *aim_of_death(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *indestr_vehicle(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *lockdoors(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *hover_vehicle(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *heavy_vehicle(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *world_weather(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *world_gravity(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *vehicle_base_color(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *vehicle_stripe_color(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *stepthroughwall(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *traffic_density(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *traffic_freeze(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *peds_density(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *peds_killaiming(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *peds_freeze(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *max_health(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *max_armor(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *powerjump(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *mission_select(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
// extern void *load_building(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *wanted_level(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *world_time(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *world_realtimeclock(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *no_cheating_warning(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *traffic_radiostation(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *world_waterlevel(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *world_waveheight(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *powerbrake(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *nitro(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *tank(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *driveonwater(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *automaticflipover(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) ;
extern void *driveonwalls(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *unlimited_sprinting(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *unlimited_swimming(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *fireproof_cheat(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *pickup_spawner(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *player_model(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *vehicle_spawner(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *teleport_next(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *menu_teleport_marker(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *menu_teleport_mission(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *menu_kill_all_targets(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *menu_freeze_all_targets(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *menu_mission_selector(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *down_button(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *up_button(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *markonmap(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *debug_loadscreens(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *random_loadscreens(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *disable_textures(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *touch_pedestrian(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *touch_vehicle(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *touch_object(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *camera_centered(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *fieldofview(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *camera_topdown(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *gamespeed(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *dev_flag(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *freeze_timers(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *onmission(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *world_liftcontrol(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *walking_speed(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *pedwalking_speed(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *gather_spell(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *rocketboost(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *untouchable(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *bmxjumpheight(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *policechaseheli(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *fake_swimming(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);

extern void *menu_bttncht_givehealth(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *menu_bttncht_givearmor(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *menu_bttncht_givemoney(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *menu_bttncht_weaponset1(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *menu_bttncht_weaponset2(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *menu_bttncht_weaponset3(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *menu_bttncht_carsonwater(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue); // LCS only
extern void *menu_bttncht_playcredits(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue); // LCS only
extern void *bttncht_randomplayer(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue); // LCS only
extern void *menu_bttncht_unlockmult100(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *menu_bttncht_perftraction(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *menu_bttncht_blowupcars(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *menu_bttncht_spawnrhino(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *menu_bttncht_bubblehead(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue); // LCS only
extern void *menu_bttncht_pedsweapons(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *menu_bttncht_pedsattack(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *menu_bttncht_pedsriot(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *menu_bttncht_agrodrivers(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *menu_bttncht_traffichrome(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);

extern void *cdr_showpopular(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *cdr_collapsecats(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *cdr_alternativefont(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *cdr_autostartmenu(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *cdr_freezegameinmenu(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *cdr_uselegend(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *cdr_allowuiblocking(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *cdr_liveconfig(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *cdr_swapacceleration(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *cdr_swapinteractbutton(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);

#if CONFIG
void *menu_save_config(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
void *menu_load_config(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
#endif

#if LANG
extern void *update_lang_strings(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *cdr_changelang(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
#endif

extern void load_defaults();
extern void *menu_load_defaults(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *menu_exit_game(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);

#if PREVIEW
extern void *user_cheats(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
#endif

#if USERSCRIPTS
extern void *user_scripts(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
#endif

#if FREECAM
extern void *freecam(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
#endif

#if HEXEDITOR
extern void *hexeditor(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *hexeditpplayer(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *hexeditpcar(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
#endif

extern void *mp_test(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);

#if PREVIEW
extern void *menu_test_func(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
extern void *test_switch(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue);
#endif

#ifdef GAME_LOGGING
extern void (*debugprint)(const u8str text, ...);
extern void debugprint_patched(const u8str text, ...);
extern void drawGameLog();
#endif

#if MEMORY_USAGE
// MEMORY
extern void drawMemoryUsage();
#endif

#endif
