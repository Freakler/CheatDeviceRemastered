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

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <pspctrl.h>
#include <systemctrl.h>
#include <math.h>
#include <psprtc.h>
#include <controls.h>

#include "config.h"
#include "cheats.h"
#include "functions.h"
#include "main.h"
#include "putils.h"
#include "blitn.h"
#include "lang.h"
#include "logs.h"
#include "platform.h"
#include "game.h"
#include "main.h"
#include "memory.h"

uaddr gp_ = 0; // helper (also used in configs extern)

/* FUNCTIONS ****************************************************************************/

uaddr (*GetPPLAYER)();
uaddr (*GetPOBJ)();
uaddr (*GetPCAR)();
void (* CWeather_ForceWeather)(int16 weather);
void (* CWeather_ForceWeatherNow)(int16 weather);
void (* CWeather_ReleaseWeather)(void);
void  (*TaskCharWith)(uint32 ped, int val, uint32 object);
void  (*WarpPedIntoVehicle)(int ped, int vehicle); // FUN_001b90ec_warpPedIntoVehicle(int ped, int veh) (has more attributes in VCS!!!!)
void  (*WarpPedIntoVehicleAsPassenger)(int ped, int vehicle, int seat); // FUN_001b9470_warpPedIntoVehicleAsPassenger(int ped, int veh, int seat)
void  (*RequestModel)(uint32 model_id, uint32 param_2); // , uint32 param_3, uint32 param_4, uint32 param_5);
int   (*GiveWeaponAndAmmo)(int ped_obj, int param_2, uint32 ammo); // , uint32 param_4, uint32 param_5);
void  (*SetActorSkinTo)(int ped_obj, const char *name); // name must be lower case!!
void  (*LoadAllModelsNow)(char x);
void  (*RefreshActorSkin)(int ped_obj);
void  (*TaskDuckLCS)(int ped_obj);
void  (*TaskDuckVCS)(int ped_obj, int duration, char x);
void  (*TaskUnDuck)(int ped_obj, char x);
int   (*SetWantedLevel)(int pplayer, int stars);
int   (*SetMaxWantedLevel)(int stars);
int   (*StartNewScript)(int ip);
void  (*TankControl)(int handle);
void  (*BlowupVehiclesInPath)(int handle);
void  (*DoHoverSuspensionRatios)(int handle);
int   (*IsPlayerOnAMission)(void);
void  (*SetBridgeState)(int state);

/* FUNCTIONS ****************************************************************************/

/// externs
extern uint32 menuopendelay;

extern float SIZE_SMALL, SIZE_NORMAL, SIZE_BIG, SIZE_HUGE; // for drawString()

/**//**//**//**//**//**//**//**//**//**//**//**//**//**//**/

extern const GTAWorldLocation lcs_teleports[];
extern array_size lcs_teleportersize;

extern const GTAWorldLocation vcs_teleports[];
extern array_size vcs_teleportersize;

extern const GTAPickup lcs_pickups[];
extern array_size lcs_pickupsize;

extern const GTAPickup vcs_pickups[];
extern array_size vcs_pickupsize;

/**//**//**//**//**//**//**//**//**//**//**//**//**//**//**/

extern short showoptions;
extern bool category_index[];

extern uint8 flag_menu_start;
extern bool flag_menu_show;
extern bool flag_menu_running;
extern bool flag_draw_FPS;
extern bool flag_draw_MEM;
extern bool flag_draw_COORDS;
extern bool flag_draw_SPEEDO;
extern bool flag_draw_DEBUG;
extern bool flag_use_liveconfig; // #ifdef CONFIG
extern uint8 flag_customusic;
extern bool flag_coll_cats;
extern bool flag_freecam;
extern bool flag_use_cataltfont;
extern bool flag_ui_blocking;
extern bool flag_use_legend;

extern uint8 L,R,UP,DOWN,LEFT,RIGHT,CROSS,CIRCLE,SQUARE,TRIANGLE,NONE;
extern uint32 key_to_pad;

extern const u8str weather_lcs[];
extern const u8str weather_vcs[];


/// globals
u8char retbuf[64]; // return string for cheats

uaddr pplayer = 0;
uaddr pcar = 0;
uaddr pobj = 0;
uint16 pcar_id = 0;
uint8 pcar_type = 0;
uint32 gametimer = 0;
int32 island = 0;
int32 language = 0;
bool multiplayer = 0;

usize peds_max = 0;
array_uidx peds_cur = 0;
uaddr peds_base = 0;
usize vehicles_max = 0;
array_uidx vehicles_cur = 0;
uaddr vehicles_base = 0;
usize worldobjs_max = 0;
array_uidx worldobjs_cur = 0;
uaddr worldobjs_base = 0;
//usize businessobjs_max = 0;
//array_uidx businessobjs_cur = 0;
//uaddr businessobjs_base = 0;

array_uidx garage_cur = 0;
array_uidx pickups_cur = 0;
array_uidx mapicons_cur = 0;
array_uidx vehspawns_cur = 0;

uaddr dummysIPL_base = 0;
uaddr handlingcfg_cur = 0;
uaddr carcolsDAT_base = 0;
uaddr pedcolsDAT_base = 0; // VCS only
uaddr buildingsIPL_base = 0;
uaddr treadablesIPL_base = 0;


/// later set by PatchXCS //////////////////////////
uaddr addr_skipIntroMovie             = 0;
uaddr addr_neverFallOffBike_rollback  = 0;
uaddr addr_neverFallOffBike_hitobj    = 0;
uaddr addr_worldgravity               = 0;
uaddr addr_fpsCap                     = 0;
uaddr addr_buttoncheat                = 0;
uaddr addr_heliheight                 = 0;
#ifdef PREVIEW
uaddr addr_policechaseheli_1          = 0;
uaddr addr_policechaseheli_2          = 0;
uaddr addr_policechaseheli_3          = 0;
#endif
uaddr addr_randompedcheat             = 0;

uaddr global_weather          = 0;
uaddr global_trafficdensity   = 0;
uaddr global_peddensity       = 0;
uaddr global_freezegame       = 0;
uaddr global_gametimer        = 0;
uaddr global_timescale        = 0;
uaddr global_maxhealthmult    = 0;
uaddr global_maxarmormult     = 0;
uaddr global_unlimtedsprint   = 0;
uaddr global_unlimtedswim     = 0;
uaddr global_fireproof        = 0;
uaddr global_ismultiplayer    = 0;
uaddr global_clockmultiplier  = 0;
uaddr global_cheatusedboolean = 0;
uaddr global_cheatusedcounter = 0;
uaddr global_maxwantedlevel   = 0;
uaddr global_camera           = 0;
uaddr global_hudincutscene    = 0;
uaddr global_currentisland    = 0;
uaddr global_systemlanguage   = 0;
uaddr global_garagedata       = 0;

uaddr ptr_pedestriansobj      = 0;
uaddr ptr_vehiclesobj         = 0;
uaddr ptr_worldobj            = 0;
uaddr ptr_businessobj         = 0; // VCS only
uaddr ptr_audioscriptobj      = 0;

uaddr global_pickups          = 0;
uaddr global_ptr_water        = 0;
uaddr global_buttoninput      = 0;
uaddr global_radioarea        = 0;
uaddr global_custrackarea     = 0;
uaddr global_radarblips       = 0;
uaddr global_developerflag    = 0;
uaddr global_freezetimers     = 0;

uaddr global_ScriptSpace      = 0;
uaddr global_MainScriptSize   = 0;
uaddr global_LargestMissionScriptSize = 0;

uaddr global_mp_1             = 0;
uaddr global_mp_parameters    = 0;
uaddr global_OnAMissionFlag   = 0;
uaddr global_bridgeState      = 0;
uaddr global_m_pVehicleName   = 0;
uaddr global_m_pVehicleNameToPrint = 0;

uaddr global_Wind             = 0;
uaddr global_WindClipped      = 0;


uaddr global_displaysettings  = 0; // VCS only
uaddr global_radarbool        = 0; // LCS only
uaddr global_hudbool          = 0; // LCS only
uaddr global_maplegendbool    = 0; // LCS only


uaddr global_helpbox                = 0; // VCS only
uaddr global_helpbox_string         = 0; // LCS only
uaddr global_helpbox_timedisplayed  = 0; // LCS only
uaddr global_helpbox_displaybool    = 0; // LCS only
uaddr global_helpbox_permboxbool    = 0; // LCS only
uaddr global_helpbox_duration       = 0; // LCS only
uaddr global_dialog_string          = 0; // LCS only

uaddr global_bmxjumpmult      = 0; // VCS only

usize var_garageslots         = 0;
usize var_garageslotsize      = 0;

usize var_pickupslots         = 0;
usize var_pickupslotsize      = 0;

usize var_radarblipslots      = 0;
usize var_radarblipslotsize   = 0;
uaddr var_radarblipspadding   = 0;

usize var_pedobjsize          = 0;
usize var_vehobjsize          = 0;
usize var_wldobjsize          = 0;

usize var_bsnobjsize          = 0;

uaddr addr_vehiclesworldspawn        = 0;
usize var_vehiclesworldspawnslots    = 0;
usize var_vehiclesworldspawnslotsize = 0;


/// GAME.DTZ ////////////////////////
uaddr ptr_buildingsIPL          = 0;
usize buildingsIPL_max          = 0;
usize var_buildingsIPLslotsize  = 0;

uaddr ptr_treadablesIPL         = 0;
usize treadablesIPL_max         = 0;
usize var_treadablesIPLslotsize = 0;

uaddr ptr_dummysIPL             = 0;
usize dummysIPL_max             = 0;
usize var_dummysIPLslotsize     = 0;

uaddr ptr_handlingCFG           = 0;
usize var_handlingcfgslots      = 0;
usize var_handlingcfgslotsize   = 0;

uaddr ptr_particleCFG           = 0;
usize var_particleCFGslots      = 0;
usize var_particleCFGslotsize   = 0;

uaddr ptr_carcolsDAT            = 0;
usize var_carcolsdatslots       = 0;
usize var_carcolsdatslotsize    = 0;

uaddr ptr_pedstatTable          = 0;
usize var_pedstatDATslots       = 0;
usize var_pedstatDATslotsize    = 0;

uaddr ptr_weaponTable           = 0;
usize var_weaponDATslots        = 0;
usize var_weaponDATslotsize     = 0;

uaddr ptr_timecycDAT            = 0;

uaddr ptr_IDEs                  = 0;
uaddr ptr_IDETable              = 0;

uaddr ptr_gxtloadadr            = 0;
uaddr ptr_radarIconList         = 0;

uaddr var_radios                = 0;
uaddr render                    = 0;

uaddr ptr_memory_main           = 0;


/// savedataeditor - scraped since not working on emu and save space
#ifdef SAVEDITOR
uaddr savedatakey  = 0;
uaddr titleid      = 0;
uaddr saveprefix   = 0;
#endif

#ifdef PREVIEW
/** Test-Area ***********************************************************************************************/

  uaddr testoffs = -1; // offset address for testing only

  int test = 0;
  int runfunc = 0;
  bool patchonce = true;
  int TESTVAL1 = -1;
  int TESTVAL2 = -1;
  int TESTVAL3 = -1;

  ///  ///  ///  ///  ///  ///  ///  ///  ///  ///  ///  ///  ///  ///  ///  ///  ///  ///  ///  ///  ///

  void (*FUN_0028a9b8_CHEAT_ShowCredits)(int param_1);
  void (*FUN_00008bd0)(int param_1);

  ///  ///  ///  ///  ///  ///  ///  ///  ///  ///  ///  ///  ///  ///  ///  ///  ///  ///  ///  ///  ///


  int (*findFreeVehicleSlot)();
  void (*FUN_000bc3d4)(int param_1);

  int (*FUN_000bc6d4_checkForGround)(float *param_1, char *param_2,int *param_3,char param_4,char param_5, char param_6, uint32 param_7, uint32 param_8, uint32 param_9, u32 param_10,char param_11);

  int (*FUN_000bc6d4_checkForGround)(float *param_1, char *param_2,int *param_3,char param_4,char param_5, char param_6, uint32 param_7, uint32 param_8, uint32 param_9, u32 param_10,char param_11);

  void (*FUN_002cedc0_spawnParkedVehicles)(int *param_1);
  //int (*FUN_002ce7ec)(int *param_1);

  ////////////////////////////////////////////

  int (*FUN_001621e8)(char *file);
  int FUN_001621e8_patched(char *file) {
    DEBUG_LOG("FUN_002c302c_load: '%s'", file);
    return FUN_001621e8(file);
  }

  int (*redirectFile)(char* a);
  int redirectFile_patched(char* a) {

    int ret;
    DEBUG_LOG("loaded: '%s'", a);

    ///if( doesFileExist(


    //in FUN_002c2fe4_loadFile ---> fp = FUN_002549a4 (scIoOpen like?)
    //According to FUN_000b41b4_strFileOpen func FUN_002c2fe4_loadFile supports ms0!!!


    if( strcmp("DISC0:/PSP_GAME/USRDIR/DATA/MAIN.SCM", a) == 0 ) {
      DEBUG_LOG("found scm!");
      //ret = FUN_001621e8("ms0:LCS/DATA\\main.scm", "r", 1);
      return redirectFile("MS0:/LCS/DATA/MAIN.SCM");
      //ret = sceIoOpen("ms0:/LCS/DATA\\main.scm", 1, 0xFF);
      //ret = (int)sceIoOpen("DISC0:/PSP_GAME/USRDIR/TEXT/GERMAN.GXT", PSP_O_RDONLY, 0777);

    } else
      return redirectFile(a);


    return ret;
  }

  //int (*testfunc2)(int param_1);
  //void (*testfunc3)(int param_1);

  void (*FUN_00009138_CAutomobile_DoHoverSuspensionRatios)(int param_1);

  ////////////////////////////////////////////  ////////////////////////////////////////////  ////////////////////////////////////////////

  uint32 (*testfunc2)(int param_1, uint32 param_2);
  uint32 testfunc2_patched(int param_1, uint32 param_2) { //FUN_0016fcd0_CElementGroupModelInfo_GetNodeFromId
    int ret = testfunc2( param_1, param_2);
    DEBUG_LOG("ret = 0x%08X, param_1: 0x%08X, param_2: 0x%08lX", ret, param_1, param_2);
    static int last = -1;
    if( ret == 0 ) {
      return last;
      //0x160 block
    }
    last = ret;
    return 0;
  }

  void (*testfunc)(uaddr ide, int wheel_no, uint32 *vectors);
  void testfunc_patched(uaddr ide, int wheel_no, uint32 *vectors) { //FUN_0007243c_CVehicleModelInfo_GetWheelPosn
    //drawStringNoT(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, 20.0f, 20.0f, RED, "z = %.2f, xstick = %.2f, ystick = %.2f", test[0], xstick, ystick);

    DEBUG_LOG("ide: 0x%08X, wheel: %d, vectors: 0x%p", ide, wheel_no, vectors);

    //static int last = -1;

    if( ide == getAddressOfIdeSlotForID(0xC8) ) { // Aeroplane!
      DEBUG_LOG("airtrain!!");
      *vectors = 0x3F800000;
      vectors[1] = 0x3F800000;
      vectors[2] = 0x3F800000;

      //return testfunc(getAddressOfIdeSlotForID(0xA4), wheel_no, vectors);

    } else {
      testfunc(ide, wheel_no, vectors);
    }
    //DEBUG_LOG("ret: 0x%08X", last);
  }

  void (*FUN_123)(int vehicle);


/*********************************************************************************************************/
#endif

/**
 * @note GTA is a greedy bastard and eats all memory for itself, giving CDR no memory to allocate (e.g.: for languages).
 * So, the fix is lying to game saying that the system has less memory than it actually has.
 * You could also try patching the sizes of the `MainMemoryManager` and `StreamingHeap` manually.
 * We only do this when Extra Memory / High Memory Layout is active, as otherwise the game wouldn't have enough memory to run.
*/
SceSize sceKernelMaxFreeMemSize_patched(void)
{
  const SceSize memory_free = KiB(512); /* 512 KB */
  const SceSize memory_available = sceKernelMaxFreeMemSize();

  if ( pluginMemory.ExtraMemory ) return memory_available - memory_free;
  else return memory_available; /* No extra memory (32 MiB)? -> well, bad luck then */
}

bool PatchLCS(uaddr addr) { //Liberty City Stories

  #ifdef PREVIEW
  if( patchonce ) { // FOR TESTING ONLY

    ///MAKE_DUMMY_FUNCTION(TEXTADDR(0xea5c0), 0); //

    ///testfunc = (void*)(TEXTADDR(0x182ae0)); //make function call-able

    ///HIJACK_FUNCTION(TEXTADDR(0x182ae0), testfunc_patched, testfunc); //replace funtion

    ///_sw(0x00000000, TEXTADDR(0x290ea4)); //write to mem

  // // // // // // // // // // // // // // // // // // // // // // // // // // //


    /// Example ///// open trunk  /////////////////////////////////////
    // FUN_00008bd0 = (void*)(TEXTADDR(0x08bd0)); // opcode - open trunk?


    /// Example ///// play Credits Cheat -> calling works //////////////
    // FUN_0028a9b8_CHEAT_ShowCredits = (void*)(TEXTADDR(0x28a9b8));


    /// Example ///// give player an AK47 //////////////////////////////
    // FUN_001c6c28(0x114,1); //requestModel
    //  //not needed FUN_001c6f64(0); //something register model
    // FUN_0019b2f4(pplayer,0x1b,0x78); //GiveWeaponAndAmmo
    //  //not needed FUN_001c28e0(0x114); //something unloads model if not registered with FUN_001c6f64


    /// Example ///// loadscreen bar color (like alpha txd) ///////////
    ///red-ish loading bar
    // Write(byte, TEXTADDR(0x1bde30) + 0x00, 0x47 ); //R
    // Write(byte, TEXTADDR(0x1bde30) + 0x04, 0x0E ); //G
    // Write(byte, TEXTADDR(0x1bde30) + 0x08, 0x00 ); //B
    ///yellow background
    // Write(byte, TEXTADDR(0x1bddbc) + 0x00, 0xB3 ); //R
    // Write(byte, TEXTADDR(0x1bddbc) + 0x04, 0x8D ); //G
    // Write(byte, TEXTADDR(0x1bddbc) + 0x08, 0x00 ); //B

  // // // // // // // // // // // // // // // // // // // // // // // // // // //

    /// GTA native additions (LCS 3.00 only)
    if( PlatformManager.Platform.type == PLTF_PSVITA && GameManager.gameEboot == GTA_LCS_ULUS10041_3_00 ) { //ULUS-10041_v3.00

      /// Fix Stats
      //_sw(0x34050000 | 480, TEXTADDR(0x2DF9F0)); //stats values
      //_sw(0x34050000 | 480, TEXTADDR(0x2DFC2C)); //stats rating value
      //_sw(0x34040000 | 480, TEXTADDR(0x2DFC50)); //stats rating name

      /// Multiplayer Character & Lightbeam
      /*
      _sh(0x441B, TEXTADDR(0xB4AB8)); //lightbeam x (to 620.0)
      _sh(0x4348, TEXTADDR(0xB4AC0)); //lightbeam y (to 200.0)
      _sh(0x41C0, TEXTADDR(0xB4AC8)); //lightbeam (to 24.0)
      _sh(0x42C8, TEXTADDR(0xB4AD0)); //lightbeam scale (to 100.0)
      _sh(0x437A, TEXTADDR(0xB4AD8)); //lightbeam scale (to 250.0)
      _sh(0x3E2A, TEXTADDR(0xB4AE0)); //lightbeam (to 0.1666..)

      //_sh(0xC2B4, TEXTADDR(0xb4C8C)); //  [0xC2B40000 = -90.0f] to ???

      //_sh(0xBFF0, TEXTADDR(0xb4bbc)); //character view angle [0xbf70a3d7 = -0.939999997616]
      //_sh(0xC014, TEXTADDR(0xb4bcc)); //character view scale [0xc094cccd = -4.65000009537] (to -2.325 is twice the size)
      //_sh(0xBE4C, TEXTADDR(0xb4bdc)); //character view angle [0xbdcca3d7 = -0.099921874702]
      */

      /******************************************************************
      cc 2a 64 8e   lw   param_1,offset DAT_00352acc_ResolutionWidth(s3)
        param1 == a0 !!!
        can be replaced with
      0x3404___ '...4' - li         $a0, 0x___

      Examples:
      _sw(0x34040000 | 480, TEXTADDR(0x002DB7A8));  -> li $a0 (param_1), 480
      _sw(0x34050000 | 272, TEXTADDR(0x002db7b0));  -> li $a1 (param_2), 272
      _sw(0x34090000 | 480, TEXTADDR(0x00AAAAAA));  -> li $t1, 480
      _sw(0x340A0000 | 272, TEXTADDR(0x00AAAAAA));  -> li $t2, 272

      li
        $a0  = 0x34040000 (param_1)
        $a1  = 0x34050000 (param_2)
        $a2  = 0x34060000 (param_3)
        $a3  = 0x34070000 (param_4)

        $t0  = 0x34080000 (param_5)
        $t1  = 0x34090000 ...
        $t2  = 0x340A0000

      **********************************/

      /****************
      960 = C0 03 00 00
      544 = 20 02 00 00
      480 = E0 01
      272 = 10 01

      960 = 0x44700000
      544 = 0x44080000
      480 = 0x43F00000
      272 = 0x43880000
      *****************/
    }


    //FUN_001a1174 = (void*)(TEXTADDR(0x1a1174)); //setActorSkinTo
    //FUN_001c6f64 = (void*)(TEXTADDR(0x1c6f64)); //loadAllModelsNow
    //FUN_001a1210 = (void*)(TEXTADDR(0x1a1210)); //resfreshActorSkin

//  _sw(0x0C02b570, TEXTADDR(0x00ad86c)); //mode 4
//  _sw(0x34040004, TEXTADDR(0xad500)); //m

    //MAKE_DUMMY_FUNCTION(0x89C0FD0, 0); //for test

    //testoffs = TEXTADDR(0x0385da0); //can use here with  setVal(testoffs, xyz);

    //FUN_001621e8 = (void*)(TEXTADDR(0x2c302c));  //
    //HIJACK_FUNCTION(TEXTADDR(0x2c302c), FUN_001621e8_patched, FUN_001621e8); //replace funtion

    ///print loaded files from UMD



  //testfunc2 = (void*)(TEXTADDR(0x19a1a0));


  //MAKE_DUMMY_FUNCTION(TEXTADDR(0x0020a0e8), 0); //FUN_0020a0e8_CPhysical_ApplyMoveForce        Only when on ground
  //MAKE_DUMMY_FUNCTION(TEXTADDR(0x0020a1e4), 0); //FUN_0020a1e4_CPhysical_ApplyTurnForce        Only when on ground

  //MAKE_DUMMY_FUNCTION(TEXTADDR(0xce30), 0); //FUN_0000ce30_CAutomobile_ProcessControl
  //MAKE_DUMMY_FUNCTION(TEXTADDR(0x9138), 0); //FUN_00009138_CAutomobile_DoHoverSuspensionRatios    drive on water
  //MAKE_DUMMY_FUNCTION(TEXTADDR(0xbfc8), 0); //FUN_0000bfc8_CAutomobile_ProcessBuoyancy



  /// fake swimming
  //HIJACK_FUNCTION(TEXTADDR(0xe7d70), FUN_000e7d70_CCam_IsTargetInWater_patched, FUN_000e7d70_CCam_IsTargetInWater); // MAKE_DUMMY_FUNCTION(TEXTADDR(0xe7d70), 0); // FUN_000e7d70_CCam_IsTargetInWater
  //FUN_00109dac_CWaterLevel_GetWaterLevel = (void*)(TEXTADDR(0x109dac)); // needs to be called
  //HIJACK_FUNCTION(TEXTADDR(0x1a8d9c), FUN_001a8d9c_CPed_ProcessBuoyancy_patched, FUN_001a8d9c_CPed_ProcessBuoyancy);


  /// drive on water
  //FUN_00009138_CAutomobile_DoHoverSuspensionRatios = (void*)(TEXTADDR(0x9138));  //drive on water (without hover wheels!) -- call with pcar obj


  /// walk through water without effect
  //MAKE_DUMMY_FUNCTION(TEXTADDR(0x1a8d9c), 0); //FUN_001a8d9c_CPed_ProcessBuoyancy


  ////////////// /////////////// //////////// /////////// ///////////


  //testfunc2 = (void*)(TEXTADDR(0x16fcd0)); //FUN_00....

//  HIJACK_FUNCTION(TEXTADDR(0x16fcd0), testfunc2_patched, testfunc2); //replace funtion
//  HIJACK_FUNCTION(TEXTADDR(0x7243c), testfunc_patched, testfunc); //replace funtion

  //testoffs = TEXTADDR(0x1a853c); //can use here with  setVal(testoffs, xyz);

  //MAKE_DUMMY_FUNCTION(TEXTADDR(0x00ea37c), 0); //_camera_Using1stPersonWeaponMode

  //_sw(0x1200000C, TEXTADDR(0x0000FF30)); //0x0000FF30: 0x1600000C '....' - bnez       $s0, loc_0000FF64
  //ClearICache(TEXTADDR(0x0000FF30));

  //Write(uint32, TEXTADDR(0x0a23a4), 0);
  //ClearICache(TEXTADDR(0x0a23a4));

  //FUN_123 = (void*)(TEXTADDR(0x11bbb8));


  //MAKE_DUMMY_FUNCTION(TEXTADDR(0x10e8b4), 0); // calc waves
  //MAKE_DUMMY_FUNCTION(TEXTADDR(0x2ae900), 0); // FUN_00




  // // // // // // // // // // // // // // // // // // // // // // // // // // //

    PATCH_LOG("patchonce() LCS ran!");
    patchonce = false;
  }
  #endif


  #if GAME_LOGGING
  static int patchlogonce = true;
  if( patchlogonce && GameManager.gameEboot == GTA_LCS_ULUS10041_3_00 ) { // ULUS-10041_v3.00

    /// Debug Prints ////////////////////////////////////////////
    HIJACK_FUNCTION(TEXTADDR(0x2f6558), debugprint_patched, debugprint); // error in cpp
    HIJACK_FUNCTION(TEXTADDR(0x2f59bc), debugprint_patched, debugprint); // general? opcodes etc?! 134
    HIJACK_FUNCTION(TEXTADDR(0x2e2e48), debugprint_patched, debugprint);
    HIJACK_FUNCTION(TEXTADDR(0x2d28d4), debugprint_patched, debugprint);
    HIJACK_FUNCTION(TEXTADDR(0x2d1090), debugprint_patched, debugprint); // error mpeg
    HIJACK_FUNCTION(TEXTADDR(0x2cc578), debugprint_patched, debugprint); // multiplayer
    HIJACK_FUNCTION(TEXTADDR(0x2c2f2c), debugprint_patched, debugprint); // UMD File IO
    HIJACK_FUNCTION(TEXTADDR(0x2bfdb8), debugprint_patched, debugprint);
    HIJACK_FUNCTION(TEXTADDR(0x2b3148), debugprint_patched, debugprint);
    HIJACK_FUNCTION(TEXTADDR(0x2b9664), debugprint_patched, debugprint);
    HIJACK_FUNCTION(TEXTADDR(0x2aee08), debugprint_patched, debugprint);
    HIJACK_FUNCTION(TEXTADDR(0x2a12d8), debugprint_patched, debugprint);
    HIJACK_FUNCTION(TEXTADDR(0x29f0b4), debugprint_patched, debugprint); // memory error prints HEAP
    HIJACK_FUNCTION(TEXTADDR(0x299050), debugprint_patched, debugprint); // ped density
    HIJACK_FUNCTION(TEXTADDR(0x28a378), debugprint_patched, debugprint);
    HIJACK_FUNCTION(TEXTADDR(0x288400), debugprint_patched, debugprint); // CGameLogic
    HIJACK_FUNCTION(TEXTADDR(0x287dfc), debugprint_patched, debugprint);

    // Crashes game when grabbing pickup???
    // HIJACK_FUNCTION(TEXTADDR(0x27ccc0), debugprint_patched, debugprint);

    HIJACK_FUNCTION(TEXTADDR(0x2566f8), debugprint_patched, debugprint); // entity
    HIJACK_FUNCTION(TEXTADDR(0x2566cc), debugprint_patched, debugprint); // create xyz
    HIJACK_FUNCTION(TEXTADDR(0x255a24), debugprint_patched, debugprint);
    HIJACK_FUNCTION(TEXTADDR(0x229bec), debugprint_patched, debugprint); // FindNthNodeClosestToCoor / CheckObjectSpawnPosition
    HIJACK_FUNCTION(TEXTADDR(0x2297c8), debugprint_patched, debugprint);
    HIJACK_FUNCTION(TEXTADDR(0x207768), debugprint_patched, debugprint); // StreamingHeap
    HIJACK_FUNCTION(TEXTADDR(0x203cc8), debugprint_patched, debugprint); // adhoc
    HIJACK_FUNCTION(TEXTADDR(0x2035ec), debugprint_patched, debugprint); // frame
    HIJACK_FUNCTION(TEXTADDR(0x1d15f4), debugprint_patched, debugprint); // car transfer / carjack
    HIJACK_FUNCTION(TEXTADDR(0x1d1380), debugprint_patched, debugprint); // volatile ram
    HIJACK_FUNCTION(TEXTADDR(0x1c15d8), debugprint_patched, debugprint); // anim, models "STREAM MODEL xyz"
    HIJACK_FUNCTION(TEXTADDR(0x1bc8cc), debugprint_patched, debugprint); // Files, Loadscreen etc
    HIJACK_FUNCTION(TEXTADDR(0x1bc098), debugprint_patched, debugprint); // cInterestZoneManager
    HIJACK_FUNCTION(TEXTADDR(0x19af68), debugprint_patched, debugprint); // weapon model
    HIJACK_FUNCTION(TEXTADDR(0x198dcc), debugprint_patched, debugprint); // ClearWaitState
    HIJACK_FUNCTION(TEXTADDR(0x193810), debugprint_patched, debugprint); // splash screen
    HIJACK_FUNCTION(TEXTADDR(0x1816b0), debugprint_patched, debugprint); // collision
    HIJACK_FUNCTION(TEXTADDR(0x17e524), debugprint_patched, debugprint); // "  anim %i: blend %f %f time %f spd %f anm %i, %i flags %i"
    HIJACK_FUNCTION(TEXTADDR(0x17e4f8), debugprint_patched, debugprint);
    HIJACK_FUNCTION(TEXTADDR(0x17b738), debugprint_patched, debugprint);
    HIJACK_FUNCTION(TEXTADDR(0x17149c), debugprint_patched, debugprint);
    HIJACK_FUNCTION(TEXTADDR(0x1708d4), debugprint_patched, debugprint);
    HIJACK_FUNCTION(TEXTADDR(0x16fecc), debugprint_patched, debugprint); // SCE Errors
    HIJACK_FUNCTION(TEXTADDR(0x16af14), debugprint_patched, debugprint);
    HIJACK_FUNCTION(TEXTADDR(0x162528), debugprint_patched, debugprint); // marker
    HIJACK_FUNCTION(TEXTADDR(0x152f0c), debugprint_patched, debugprint); // CTheScripts
    HIJACK_FUNCTION(TEXTADDR(0x14bddc), debugprint_patched, debugprint); // cWorldStream
    HIJACK_FUNCTION(TEXTADDR(0x131774), debugprint_patched, debugprint); //media mp?
    HIJACK_FUNCTION(TEXTADDR(0x11bfb8), debugprint_patched, debugprint); // car transfer
    HIJACK_FUNCTION(TEXTADDR(0x119080), debugprint_patched, debugprint);
    HIJACK_FUNCTION(TEXTADDR(0x1157b8), debugprint_patched, debugprint); // pickups
    HIJACK_FUNCTION(TEXTADDR(0x109aac), debugprint_patched, debugprint);
    HIJACK_FUNCTION(TEXTADDR(0xe635c), debugprint_patched, debugprint); //camera & fade screen
    HIJACK_FUNCTION(TEXTADDR(0xd0484), debugprint_patched, debugprint);
    HIJACK_FUNCTION(TEXTADDR(0xb65d4), debugprint_patched, debugprint); // custom tracks
    HIJACK_FUNCTION(TEXTADDR(0xb4180), debugprint_patched, debugprint);
    HIJACK_FUNCTION(TEXTADDR(0xb14a0), debugprint_patched, debugprint); // libwav
    HIJACK_FUNCTION(TEXTADDR(0xac6c0), debugprint_patched, debugprint); // savedata stuff
    HIJACK_FUNCTION(TEXTADDR(0xa7c34), debugprint_patched, debugprint);
    HIJACK_FUNCTION(TEXTADDR(0xa2fc8), debugprint_patched, debugprint); // mp?
    HIJACK_FUNCTION(TEXTADDR(0x80810), debugprint_patched, debugprint);
    HIJACK_FUNCTION(TEXTADDR(0x74e38), debugprint_patched, debugprint); // heap info
    HIJACK_FUNCTION(TEXTADDR(0x6f1dc), debugprint_patched, debugprint); // "main: %i %i %i  streaming: %i %i  volatile: %i %i  kernel: %i  FPS: %.1f  GPU%%: %.1f  ptrnode: %i\n"
    HIJACK_FUNCTION(TEXTADDR(0x690d8), debugprint_patched, debugprint); // Adhoc
    HIJACK_FUNCTION(TEXTADDR(0x671a4), debugprint_patched, debugprint);
    HIJACK_FUNCTION(TEXTADDR(0x3f62c), debugprint_patched, debugprint); // audio stuff sound thread libwav
    HIJACK_FUNCTION(TEXTADDR(0x3f23c), debugprint_patched, debugprint); // audio stuff
    HIJACK_FUNCTION(TEXTADDR(0x38e64), debugprint_patched, debugprint);
    HIJACK_FUNCTION(TEXTADDR(0x35aac), debugprint_patched, debugprint); // cannot find with name
    HIJACK_FUNCTION(TEXTADDR(0x340cc), debugprint_patched, debugprint);
    HIJACK_FUNCTION(TEXTADDR(0x2786c), debugprint_patched, debugprint); // adhoc

    PATCH_LOG("patchlogonce() LCS ran!");
    patchlogonce = false;
  }
  #endif

  /// /// /// ULTRA CRITICAL ///  ///  ///  ///  ///  ///  ///  ///  ///  ///  ///  ///  ///  ///  ///  ///  ///  ///  ///  ///  ///  ///  ///

  /*** cWorldStream_Render() *****************
  * ULUS v1.05 -
  * ULUS v3.00 - 0x00150344
  * ULES v1.00 -
  * ULES v2.00 -
  * ULES v3.00 -
  * ULJM v1.01 -
  * ULUX v0.02 - OK
  *
  * Note:  */
  if( !cWorldStream_Render && _lw(addr + 0x50) == 0x0080A025 && _lw(addr + 0x5C) == 0x02002025 && _lw(addr + 0x88) == 0x2C840001 ) { // LCS US 3.00 -> 0x00150344
    PATCH_LOG("0x%08X (0x%08X) --> cWorldStream_Render()", FROMTEXTADDR(addr), addr);
    HIJACK_FUNCTION(addr, cWorldStream_Render_Patched, cWorldStream_Render);
    return true;
  }

  /// for stopMenu(); [in pause menu]
  if( !FUN_002db0c0 && ((_lw(addr + 0xC) == 0x00808025 && _lw(addr + 0x10) == 0x341101DD && _lw(addr + 0x28) == 0xAFB20018) || /* Normal  0x002DB0C0 */
                        (_lw(addr + 0x8) == 0x00808025 && _lw(addr + 0xC ) == 0x340401DD && _lw(addr + 0x28) == 0xAFBF0018) || /* ULUX    0x002433D0 */
                        (_lw(addr + 0xC) == 0x00808025 && _lw(addr + 0x10) == 0x341101DD && _lw(addr + 0x28) == 0xAFB20008)) ) { /* JP    0x002E3020 */
    PATCH_LOG("0x%08X (0x%08X) --> FUN_002db0c0()", FROMTEXTADDR(addr), addr);
    HIJACK_FUNCTION(addr, FUN_002db0c0_patched, FUN_002db0c0); //
    return true;
  } // TODO: ULUX-002 OK but ugly (functions are quite different)?

  /// disable Button Input --> same as VCS
  if( !CPad_Update && _lw(addr + 0x8) == 0x00808025 && _lw(addr + 0x14) == 0x26050034 ) {  //not save
    PATCH_LOG("0x%08X (0x%08X) --> CPad::Update()", FROMTEXTADDR(addr), addr);
    HIJACK_FUNCTION(addr, CPad_UpdatePatched, CPad_Update); // 0x00294E88
    return true;
  }

  ///for FPS stuff
  if ( !addr_fpsCap && _lw(addr - 0x70) == 0x3C043586  && _lw(addr + 0x18) == 0x00402025  && _lw(addr + 0x64) == 0x34040001 ) {  // LCS US 3.00 -> 0x002AF398
    /*******************************************************************
     *  0x002AF378: 0x2C840002 '...,' - sltiu      $a0, $a0, 2
    *******************************************************************/
    PATCH_LOG("0x%08X (0x%08X) -> addr_fpsCap", FROMTEXTADDR(addr-0x20), addr-0x20);
    addr_fpsCap = addr-0x20; // 0x002AF378

    /*******************************************************************
     *  0x002AF398: 0x0C0C1EF1 '....' - jal        ThreadManForUser_82BC5777
    *******************************************************************/
    PATCH_LOG("0x%08X (0x%08X) --> sceKernelGetSystemTimeWide()", FROMTEXTADDR(addr), addr);
    MAKE_CALL(addr, sceKernelGetSystemTimeWidePatched); //LCS US 3.00 -> 0x002AF398

    return true;
  }



  /// /// /// CRITICAL ///  ///  ///  ///  ///  ///  ///  ///  ///  (called in sceKernelGetSystemTimeWidePatched) ///  ///  ///  ///  ///  ///  ///  ///  ///  ///  ///  ///  ///  ///

  /// get pplayer function
  if( !GetPPLAYER && _lw(addr + 0x8) == 0x000429C0 && _lw(addr + 0xC) == 0x00A53021 && _lw(addr + 0x18) == 0x00A42023 && _lw(addr + 0x2C) == 0x8C820000 ) {  //0x1d18b0
    PATCH_LOG("0x%08X (0x%08X) --> GetPPLAYER()", FROMTEXTADDR(addr), addr);
    GetPPLAYER = (void*)(addr); //get pplayer
    return true;
  }

  /// get pobj function
  if( !GetPCAR && _lw(addr - 0x18) == 0x00000000 && _lw(addr + 0x8) == 0x000429C0 && _lw(addr + 0x24) == 0x00852021 && _lw(addr + 0x2C) == 0x10800006  ) {  //0x1d17b4
    PATCH_LOG("0x%08X (0x%08X) --> GetPCAR()", FROMTEXTADDR(addr), addr);
    GetPCAR = (void*)(addr); // get pcar
    return true;
  }

  /// global gametimer
  if( !global_gametimer && _lw(addr - 0xC) == 0x02002825 && _lw(addr - 0x4) == 0x00001025 && _lw(addr + 0x14) == 0x02002025 ) {
    /*******************************************************************
     *  0x001DB5EC: 0x3C040036 '6..<' - lui        $a0, 0x36
     *  0x001DB5F0: 0x8C84A144 'D...' - lw         $a0, -24252($a0)
    *******************************************************************/
    global_gametimer = (_lh(addr) * 0x10000) + (int16)_lh(addr+0x4); // actual address!
    PATCH_LOG("0x%08X (0x%08X) --> global_gametimer 0x%08X", FROMTEXTADDR(global_gametimer), global_gametimer, FROMTEXTADDR(addr)); // 0x35A144

    return true;
  }

  /// global timescale
  if ( !global_timescale && _lw(addr) == 0x3C053F80 && _lw(addr + 0x18) == 0xE48C0010 && _lw(addr + 0x20) == 0x2405FFFF ) { // 0x000e5fe0
    /*******************************************************************
     * 0x000E5FEC: 0x3C050036 '6..<' - lui        $a1, 0x36
     * 0x000E5FF0: 0xE4ADA158 'X...' - swc1       $fpr13, -24232($a1)
    *******************************************************************/
    global_timescale = (_lh(addr+0xC) * 0x10000) + (int16)_lh(addr+0x10); // actual address!
    PATCH_LOG("0x%08X (0x%08X) --> global_timescale 0x%08X", FROMTEXTADDR(global_timescale), global_timescale, FROMTEXTADDR(addr)); // DAT_0035a158_TimeScale

    return true;
  }

  /// global_currentisland & global_systemlanguage [this function sets lots of globals -> weather, clock, cheatsused, gamespeed]
  if ( !global_currentisland && _lw(addr + 0x20) == 0xAE040008  && _lw(addr + 0x18C) == 0xAE040070 ) {
    /*******************************************************************
     *  0x000ACA2C: 0x3C040036 '6..<' - lui        $a0, 0x36
     *  0x000ACA30: 0x8C84A46C 'l...' - lw         $a0, -23444($a0)
    *******************************************************************/
    global_currentisland = (_lh(addr+0x14) * 0x10000) + (int16)_lh(addr+0x18); // actual address!
    PATCH_LOG("0x%08X (0x%08X) --> global_currentisland", FROMTEXTADDR(global_currentisland), global_currentisland); // DAT_0035A46C

    /*******************************************************************
     *  0x000ACA40: 0x3C050035 '5..<' - lui        $a1, 0x35
     *  0x000ACA48: 0x8CA45C9C '.\..' - lw         $a0, 23708($a1)
    *******************************************************************/
    global_systemlanguage = (_lh(addr+0x28) * 0x10000) + (int16)_lh(addr+0x30); //actual address!
    PATCH_LOG("0x%08X (0x%08X) --> global_systemlanguage", FROMTEXTADDR(global_systemlanguage), global_systemlanguage); // DAT_00355c9c

    HIJACK_FUNCTION(addr, FUN_000B0A18_Patched, FUN_000B0A18);

    return true;
  }

  /// globals pointers to objects
  if ( !ptr_pedestriansobj && _lw(addr + 0x2C) == 0x02409825 &&  _lw(addr + 0x6C) == 0x00000000 && _lw(addr + 0xF0) == 0x02402025 ) { //0x00037714
    /*******************************************************************
     *  0x00037718: 0x3C040035 '5..<' - lui        $a0, 0x35
     *  0x00037720: 0x8C90853C '<...' - lw         $s0, -31428($a0)
     *
     *  0x00037744: 0x24040CB0 '...$' - li         $a0, 3248
    *******************************************************************/
    ptr_pedestriansobj = (_lh(addr+0x4) * 0x10000) + (int16)_lh(addr+0xC); // actual address!
    var_pedobjsize = (int16)_lh(addr+0x30); // 0xCB0
    PATCH_LOG("0x%08X (0x%08X) --> ptr_pedestriansobj", FROMTEXTADDR(ptr_pedestriansobj), ptr_pedestriansobj); // DAT_0034853c
    PATCH_LOG("var_pedobjsize = 0x%X", var_pedobjsize); //

    /*******************************************************************
     *  0x00037798: 0x3C040035 '5..<' - lui        $a0, 0x35
     *  0x0003779C: 0x8C908540 '@...' - lw         $s0, -31424($a0)
     *
     *  0x00037814: 0x2631F920 ' .1&' - addiu      $s1, $s1, -1760
    *******************************************************************/
    ptr_vehiclesobj = (_lh(addr+0x84) * 0x10000) + (int16)_lh(addr+0x88); // actual address!
    var_vehobjsize = 0x10000 - _lh(addr+0x100); // 0x6E0
    PATCH_LOG("0x%08X (0x%08X) --> ptr_vehiclesobj", FROMTEXTADDR(ptr_vehiclesobj), ptr_vehiclesobj); // DAT_00348540
    PATCH_LOG("var_vehobjsize = 0x%X", var_vehobjsize); //

    /*******************************************************************
     *  0x00037818: 0x3C040035 '5..<' - lui        $a0, 0x35
     *  0x0003781C: 0x8C92854C 'L...' - lw         $s2, -31412($a0)
     *
     *  0x00037884: 0x2673FDE0 '..s&' - addiu      $s3, $s3, -544
    *******************************************************************/
    ptr_worldobj = (_lh(addr+0x104) * 0x10000) + (int16)_lh(addr+0x108); // actual address!
    var_wldobjsize = 0x10000 - _lh(addr+0x170); // 0x220
    PATCH_LOG("0x%08X (0x%08X) --> ptr_worldobj", FROMTEXTADDR(ptr_worldobj), ptr_worldobj); // DAT_0034854c
    PATCH_LOG("var_wldobjsize = 0x%X", var_wldobjsize); //

    return true;
  }



  /// /// /// FOR CHEATS ///  ///  ///  ///  ///  ///  ///  ///  ///  ///  ///  ///  ///  ///  ///  ///  ///  ///  ///  ///  ///  ///  ///

  /// skip intro movies
  if ( !addr_skipIntroMovie && _lw(addr + 0x8) == 0x3C05005A && _lw(addr + 0x24) == 0x00002825  ) {
    PATCH_LOG("0x%08X (0x%08X) -> addr_skipIntroMovie", FROMTEXTADDR(addr), addr);
    addr_skipIntroMovie = addr; // 0x001BCFD0
    //MAKE_DUMMY_FUNCTION(0x89C0FD0, 0); //for test
    return true;
  }

  /// never fall off bike.. when rolling backwards
  if ( !addr_neverFallOffBike_rollback && _lw(addr-0x18) == 0x45000012 && _lw(addr-0xC) == 0x3405002C && _lw(addr - 0x4) == 0x02403825 && _lw(addr + 0x8) == 0x8E0401FC ) {
    PATCH_LOG("0x%08X (0x%08X) -> addr_neverFallOffBike_rollback", FROMTEXTADDR(addr), addr);
    addr_neverFallOffBike_rollback = addr; // 0x000DEF44
    return true;
  }

  /// never fall off bike.. when hitting object
  if ( !addr_neverFallOffBike_hitobj && _lw(addr - 0x4) == 0x34050027 && _lw(addr + 0x4) == 0x00004025 && _lw(addr + 0xB8) == 0x00000000 ) { // last one is #hacky
    PATCH_LOG("0x%08X (0x%08X) -> addr_neverFallOffBike_hitobj", FROMTEXTADDR(addr), addr);
    addr_neverFallOffBike_hitobj = addr; // 0x0023DBFC | ULUX -> 0x0020B2D8
    return true;
  }

  /// world gravity
  if ( !addr_worldgravity && _lw(addr - 0x18) == 0x30A50002 && _lw(addr) == 0x3C053C03 && _lw(addr + 0x4) == 0x34A5126F ) {
    PATCH_LOG("0x%08X (0x%08X) -> addr_worldgravity", FROMTEXTADDR(addr), addr);
    addr_worldgravity = addr; // 0x0020A898
    return true;
  }

  /// set weather function(s)
  if( !CWeather_ForceWeather && _lw(addr + 0x1C) == 0x2404FFFF  && _lw(addr - 0x14) == 0x03E00008 && _lw(addr - 0x8) == 0x03E00008 && _lw(addr+0x14) == 0x03E00008 ) {
    PATCH_LOG("0x%08X (0x%08X) -> CWeather_ForceWeather(), CWeather_ForceWeatherNow(), CWeather_ReleaseWeather()", FROMTEXTADDR(addr), addr);
    CWeather_ForceWeather = (void*)(addr-0xC);  // 0x12EDB0
    CWeather_ForceWeatherNow  = (void*)(addr);      // 0x12edbc
    CWeather_ReleaseWeather = (void*)(addr+0x1C); // 0x12EDD8
    /*******************************************************************
     *
     *
    *******************************************************************/
    global_weather = (_lh(addr+0x8) * 0x10000) + (int16)_lh(addr + 0xC); // actual address!  (only to READ current weather)
    PATCH_LOG("0x%08X (0x%08X) -> global_weather", FROMTEXTADDR(global_weather), global_weather); // 0x0035A484
    return true;
  }


  /// traffic density multiplier value
  if ( !global_trafficdensity && _lw(addr - 0x10) == 0x34060001 && _lw(addr - 0x18) == 0x02002025 && _lw(addr+0x8) == 0x100000B7 && _lw(addr+0xC) == 0x00001025 ) {
    /*******************************************************************
     *
     *
    *******************************************************************/
    global_trafficdensity = (_lh(addr) * 0x10000) + (int16)_lh(addr+0x4); // actual address!
    PATCH_LOG("0x%08X (0x%08X) -> global_trafficdensity", FROMTEXTADDR(global_trafficdensity), global_trafficdensity); // 0x00347CDC
    return true;
  }

  /// ped density multiplier value
  if ( !global_peddensity && _lw(addr + 0x38) == 0x00001025 && _lw(addr + 0x4C) == 0x00A62821 && _lw(addr + 0x84) == 0x00001025 ) {
    /*******************************************************************
     *
     *
    *******************************************************************/
    global_peddensity = (_lh(addr) * 0x10000) + (int16)_lh(addr+0x4); // actual address!
    PATCH_LOG("0x%08X (0x%08X) -> global_peddensity", FROMTEXTADDR(global_peddensity), global_peddensity); // 0x00352610
    return true;
  }


  /// global settings toggles (radar, hud and more)
  if ( !global_hudbool && _lw(addr - 0x10) == 0x34040120 && _lw(addr - 0x3C) == 0x34040001 ){
    global_hudbool = (_lh(addr) * 0x10000) + (int16)_lh(addr+0x4); // actual address!
    PATCH_LOG("0x%08X (0x%08X) -> global_hudbool", FROMTEXTADDR(global_hudbool), global_hudbool); // 0x00355C4A

    global_radarbool = global_hudbool + 0x2; // hehe-hacky (actual address!)
    PATCH_LOG("0x%08X (0x%08X) -> global_radarbool", FROMTEXTADDR(global_radarbool), global_radarbool); // DAT_00355c4c_ui_radar

    global_maplegendbool = global_hudbool + 0x23; // hehe-hacky (actual address!)
    PATCH_LOG("0x%08X (0x%08X) -> global_maplegendbool", FROMTEXTADDR(global_maplegendbool), global_maplegendbool); // DAT_00355c6d_mapLegendBool
    return true;
  }

  /// global max health & armor multiplier
  if ( !global_maxhealthmult && _lw(addr - 0x24) == 0x00001025 &&  _lw(addr - 0x14) == 0x02002025 && _lw(addr + 0x64) == 0x02002025 && _lw(addr + 0xF8) == 0x00408825  ) {
    /*******************************************************************
     *  0x00192274: 0x3C050038 '8..<' - lui        $a1, 0x38
     *  0x0019228C: 0x24A55B10 '.[.$' - addiu      $a1, $a1, 23312
     *  0x00192294: 0x90850167 'g...' - lbu        $a1, 359($a0)
    *******************************************************************/
    global_maxhealthmult = (_lh(addr) * 0x10000) + (int16)_lh(addr+0x18) + _lh(addr+0x20); // actual address!
    PATCH_LOG("0x%08X (0x%08X) -> global_maxhealthmult", FROMTEXTADDR(global_maxhealthmult), global_maxhealthmult); // 0x00385c77

    /*******************************************************************
     *  0x001922EC: 0x3C050038 '8..<' - lui        $a1, 0x38
     *  0x00192304: 0x24A55B10 '.[.$' - addiu      $a1, $a1, 23312
     *  0x0019230C: 0x90850168 'h...' - lbu        $a1, 360($a0)
    *******************************************************************/
    #ifdef PREVIEW
    TESTVAL1 = _lh(addr);
    TESTVAL2 = _lh(addr+0x18);
    TESTVAL3 = _lh(addr+0x20);
    #endif

    global_maxarmormult = (_lh(addr+0x78) * 0x10000) + (int16)_lh(addr+0x90) + _lh(addr+0x98); // actual address!
    PATCH_LOG("0x%08X (0x%08X) -> global_maxarmormult", FROMTEXTADDR(global_maxarmormult), global_maxarmormult); // 0x00385c78
    return true;
  }



  /// global never get tired from sprinting & Multiplayer bool
  if ( !global_ismultiplayer && _lw(addr + 0x28) == 0x3C05C316 && _lw(addr + 0x84) == 0x3C063F00 && _lw(addr + 0xA8) == 0x3C0543FA ) { // 0x0013F37C (in LCS FUN_0013f37c, VCS FUN_001447a0)
    /*******************************************************************
     *  0x0013F37C: 0x3C050035 '5..<' - lui        $a1, 0x35
     *  0x0013F380: 0x90A52C7C '|,..' - lbu        $a1, 11388($a1)
    *******************************************************************/
    global_ismultiplayer = (_lh(addr) * 0x10000) + (int16)_lh(addr+0x4); // actual address!
    PATCH_LOG("0x%08X (0x%08X) -> global_ismultiplayer", FROMTEXTADDR(global_ismultiplayer), global_ismultiplayer); // DAT_00352c7c_isMultiplayerActive

    /*******************************************************************
     *  0x0013F3D8: 0x3C060038 '8..<' - lui        $a2, 0x38
     *  0x0013F3DC: 0x24C65B10 '.[.$' - addiu      $a2, $a2, 23312
     *  0x0013F3E0: 0x00A62821 '!(..' - addu       $a1, $a1, $a2
     *  0x0013F3E4: 0x90A50164 'd...' - lbu        $a1, 356($a1)
    *******************************************************************/
    global_unlimtedsprint = (_lh(addr+0x5C) * 0x10000) + (int16)_lh(addr+0x60) + _lh(addr+0x68); //actual address!
    global_fireproof = global_unlimtedsprint + 0x2; // Only 2 bytes in front!
    PATCH_LOG("0x%08X (0x%08X) -> global_unlimtedsprint", FROMTEXTADDR(global_unlimtedsprint), global_unlimtedsprint); // DAT_00385c74_playerNeverGetsTired
    return true;
  }


  /// SetWantedLevel function
  if( !SetWantedLevel && _lw(addr + 0x64) == 0x00409025 && (_lw(addr - 0xE0) == 0x340400CA || /* JP */ _lw(addr - 0xE4) == 0x340400CA) ) { // 0x00140DF4
    PATCH_LOG("0x%08X (0x%08X) -> SetWantedLevel()", FROMTEXTADDR(addr), addr);
    SetWantedLevel = (void*)(addr);
    return true;
  }

  /// SetMaxWantedLevel function + global
  if( !SetMaxWantedLevel && _lw(addr + 0x10) == 0x2C850007 && _lw(addr + 0x90) == 0x34060005 ) { // 0x002C9570
    PATCH_LOG("0x%08X (0x%08X) -> SetMaxWantedLevel()", FROMTEXTADDR(addr), addr);
    SetMaxWantedLevel = (void*)(addr);
    /*******************************************************************
     *  0x002C958C: 0x3C050035 '5..<' - lui        $a1, 0x35
     *  0x002C95B4: 0xACA64B9C '.K..' - sw         $a2, 19356($a1)
    *******************************************************************/
    global_maxwantedlevel = (_lh(addr+0x1C) * 0x10000) + (int16)_lh(addr+0x44); // actual address!
    PATCH_LOG("0x%08X (0x%08X) -> global_maxwantedlevel", FROMTEXTADDR(global_maxwantedlevel), global_maxwantedlevel); // DAT_00354b9c
    return true;
  }


  /// global clock multiplier
  if ( !global_clockmultiplier && _lw(addr + 0x8) == 0x3404000C && _lw(addr - 0x14) == 0x00808025 && _lw(addr + 0xA0) == 0x00000000 ) { // 0x0003834C
    /*******************************************************************
     *  0x0003834C: 0x3C040036 '6..<' - lui        $a0, 0x36
     *  0x00038350: 0xAC90A1A4 '....' - sw         $s0, -24156($a0)
    *******************************************************************/
    global_clockmultiplier = (_lh(addr) * 0x10000) + (int16)_lh(addr+0x4); // actual address!
    PATCH_LOG("0x%08X (0x%08X) -> global_clockmultiplier", FROMTEXTADDR(global_clockmultiplier), global_clockmultiplier); // DAT_0035A1A4
    return true;
  }


  /// globals cheat used boolean & counter (from Cheat_WeaponSet1)
  if ( !global_cheatusedboolean && _lw(addr - 0x4) == 0x34040120 && _lw(addr - 0x1C) == 0x34040115 && _lw(addr - 0x5C) == 0x00402025 ) {  // 0x000B8FDC / ULUX -> 0x001F8E70
    /*******************************************************************
     *  0x0028FB20: 0x3C050036 '6..<' - lui        $a1, 0x36
     *  0x0028FB24: 0x3C040035 '5..<' - lui        $a0, 0x35
     *  0x0028FB28: 0x8CA6A38C '....' - lw         $a2, -23668($a1)
     *  0x0028FB2C: 0xA0902432 '2$..' - sb         $s0, 9266($a0)
    *******************************************************************/
    global_cheatusedboolean = (_lh(addr+0x4) * 0x10000) + (int16)_lh(addr+0xC); // actual address!
    global_cheatusedcounter = (_lh(addr) * 0x10000) + (int16)_lh(addr+0x8); // actual address!
    PATCH_LOG("0x%08X (0x%08X) -> global_cheatusedboolean", FROMTEXTADDR(global_cheatusedboolean), global_cheatusedboolean); // DAT_00352432
    PATCH_LOG("0x%08X (0x%08X) -> global_cheatusedcounter", FROMTEXTADDR(global_cheatusedcounter), global_cheatusedcounter); // DAT_0035A38C
    return true;
  }


  /// global_freezegame
  if ( !global_freezegame && _lw(addr + 0xE0) == 0x3405009E && _lw(addr + 0x30) == 0x02002025 ) { // 0x000B8FDC / ULUX -> 0x0010B00C
    /*******************************************************************
     *  0x000B8FDC: 0x3C040036 '6..<' - lui        $a0, 0x36
     *  0x000B8FE0: 0x9084A4F8 '....' - lbu        $a0, -23304($a0)
    *******************************************************************/
    global_freezegame = (_lh(addr) * 0x10000) + (int16)_lh(addr+0x4); // actual address!
    PATCH_LOG("0x%08X (0x%08X) -> global_freezegame", FROMTEXTADDR(global_freezegame), global_freezegame); // DAT_0035A4F8
    return true;
  }


  /// globals for helpbox (via "FUN_00182e94_ClearSmallPrints")
  if ( !global_helpbox_string && _lw(addr - 0x10) == 0x14C0FFF2 && _lw(addr + 0x5C) == 0x28A90100 ) { // US 3.00 -> 0x00182E94 / ULUX -> 0x001599BC
    /*******************************************************************
     *  0x00182EB4: 0x3C080065 'e..<' - lui        $t0, 0x65
     *  0x00182EC8: 0x25089DC0 '...%' - addiu      $t0, $t0, -25152
    *******************************************************************/
    global_helpbox_string = (_lh(addr+0x20) * 0x10000) + (int16)_lh(addr+0x34); // actual address!
    PATCH_LOG("0x%08X (0x%08X) -> global_helpbox_string", FROMTEXTADDR(global_helpbox_string), global_helpbox_string); // DAT_00649dc0
    /*******************************************************************
     *  0x00182EFC: 0x3C050036 '6..<' - lui        $a1, 0x36
     *  0x00182F00: 0xACA0A808 '....' - sw         $zr, -22520($a1)
    *******************************************************************/
    global_helpbox_timedisplayed = (_lh(addr+0x68) * 0x10000) + (int16)_lh(addr+0x6C); // actual address!
    PATCH_LOG("0x%08X (0x%08X) -> global_helpbox_timedisplayed", FROMTEXTADDR(global_helpbox_timedisplayed), global_helpbox_timedisplayed); // DAT_0035a808
    /*******************************************************************
     *  0x00182F0C: 0x3C050036 '6..<' - lui        $a1, 0x36
     *  0x00182F10: 0xACA0A810 '....' - sw         $zr, -22512($a1)
    *******************************************************************/
    global_helpbox_displaybool = (_lh(addr+0x78) * 0x10000) + (int16)_lh(addr+0x7C); // actual address!
    PATCH_LOG("0x%08X (0x%08X) -> global_helpbox_displaybool", FROMTEXTADDR(global_helpbox_displaybool), global_helpbox_displaybool); // DAT_0035a810
    /*******************************************************************
     *  0x00182F1C: 0x3C050036 '6..<' - lui        $a1, 0x36
     *  0x00182F20: 0xA0A0A815 '....' - sb         $zr, -22507($a1)
    *******************************************************************/
    global_helpbox_permboxbool = (_lh(addr+0x88) * 0x10000) + (int16)_lh(addr+0x8C); // actual address!
    PATCH_LOG("0x%08X (0x%08X) -> global_helpbox_permboxbool", FROMTEXTADDR(global_helpbox_permboxbool), global_helpbox_permboxbool); // DAT_0035a815
    /*******************************************************************
     *  0x00182F5C: 0x3C060036 '6..<' - lui        $a2, 0x36
     *  0x00182F64: 0xE4CCA818 '....' - swc1       $fpr12, -22504($a2)
    *******************************************************************/
    global_helpbox_duration = (_lh(addr+0xC8) * 0x10000) + (int16)_lh(addr+0xD0); // actual address!
    PATCH_LOG("0x%08X (0x%08X) -> global_helpbox_duration", FROMTEXTADDR(global_helpbox_duration), global_helpbox_duration); // DAT_0035a818


    /** BONUS *****************************************************************
     *  0x00182EC0: 0x3C040065 'e..<' - lui        $a0, 0x65
     *  0x00182ED4: 0x24849BC0 '...$' - addiu      $a0, $a0, -25664
    *******************************************************************/
    global_dialog_string = (_lh(addr+0x2C) * 0x10000) + (int16)_lh(addr+0x40); // actual address!
    PATCH_LOG("0x%08X (0x%08X) -> global_dialog_string", FROMTEXTADDR(global_dialog_string), global_dialog_string); // DAT_00649bc0
    return true;
  }


  /// global camera stuff
  if ( !global_camera && _lw(addr - 0x18) == 0x108001E6 && _lw(addr - 0x28) == 0x30840001 && _lw(addr + 0xA0) == 0x34110006 ) { // 0x001E1818 / ULUX -> 0x00192A90
    /*******************************************************************
     *  0x001E1818: 0x3C040038 '8..<' - lui        $a0, 0x38
     *  0x001E1820: 0x2484F3A0 '...$' - addiu      $a0, $a0, -3168
    *******************************************************************/
    global_camera = (_lh(addr) * 0x10000) + (int16)_lh(addr+0x8); //actual address!
    PATCH_LOG("0x%08X (0x%08X) -> global_camera", FROMTEXTADDR(global_camera), global_camera); // DAT_0037F3A0
    return true;
  }


  /** UNCENSOR GERMAN/JAPANESE VERSION **************** https://www.eg.bucknell.edu/~csci320/mips_web/ ********************************
  *
  * If the flag is set to 0x0 like in the German/Japanese version it will have the following effects on the gameplay:
  * - player can't kick peds on ground
  * - no head exploding with sniper when headshot
  * - dead peds don't drop money
  * - bloody tire tracks
  * - no bonecracking sound when running over peds
  * - people wasted stat missing in stats menu
  *
  * Other differences
  * - Rampages missing
  ****************************************************************************************************************************/
  if( _lw(addr+0x4) == 0xA4440082 && _lw(addr) == 0x34040002 && _lw(addr+0x8) == 0x34150002 ) { // 0x001BCE54 (in FUN_001BCDE8 called once at game startup)
    PATCH_LOG("UNCENSOR GERMAN/JAPANESE VERSION 1/2! (0x%08X)", FROMTEXTADDR(addr));

    /// set "isUncut" flag to 0x1
    /*******************************************************************
     *  0xA2204C74  sb  $zr, 19572($s1)   ->  0xA2334C74  $s3, 19572($s1)   [$s3 holds 0x1]
     *******************************************************************/
    if( _lh(addr+0x2E) == 0xA220 ) _sh(0xA233, addr+0x2E); // 0x001BCE80 - just to be sure
    if( _lh(addr+0x4E) == 0xA220 ) _sh(0xA233, addr+0x4E); // 0x001BCEA0 - just to be sure
    if( _lh(addr+0xA2) == 0xA220 ) _sh(0xA233, addr+0xA2); // 0x001BCEF4

    /// set "isGerman" flag to 0x0 (set later in other function via language check like other game versions)
    /*******************************************************************
     *  $s3, 19574($s2) ->  $zr, 19574($s2)
     *******************************************************************/
    /*
    if( _lh(addr+0x26) == 0xA253 ) _sh(0xA240, addr+0x26); // just to be sure
    if( _lh(addr+0x6E) == 0xA253 ) _sh(0xA240, addr+0x6E); // just to be sure
    if( _lh(addr+0x86) == 0xA253 ) _sh(0xA240, addr+0x86); // just to be sure
    if( _lh(addr+0xA6) == 0xA253 ) _sh(0xA240, addr+0xA6); // just to be sure
    */

    return true;
  }
  if( _lw(addr) == 0x34040994 && (_lw(addr-0xDC) == 0x34150001 || /* JP */ _lw(addr-0xDC) == 0x34140001) && (_lw(addr+0x40) == _lw(addr+0x90)) ) {  //0x002D695C (in FUN_002D6838 called when ???)
    PATCH_LOG("UNCENSOR GERMAN/JAPANESE VERSION 2/2! (0x%08X)", FROMTEXTADDR(addr));

    /*******************************************************************
     *  0xA2C04C74  sb  $zr, 19572($s6)   ->  0xA2D54C74  sb   $s5 19572 $s6          [$s5 holds 0x1]
     *******************************************************************/
    if( _lh(addr+0x42) == 0xA2C0 || /* JP */ _lh(addr+0x42) == 0xA2A0 ) _sh(0xA2D5, addr+0x42); // 0x002D699C - set "isUncut" flag 0x1

    /// set "isGerman" 0x0 here -> set if language matches right after
    /*******************************************************************
     *  0xA0954C76 $s5, 19574($a0) -> $zr, 19574($a0)
     *******************************************************************/
    //if( _lh(addr+0x3E) == 0xA095 ) _sh(0xA080, addr+0x3E); // just to be sure

    /*******************************************************************
     *  0xA2C04C74 sb   $zr, 19572($s6)   ->  0xA2D54C76 (create "isGerman" flag instead like other gameversions use)
     *******************************************************************/
    if( _lh(addr+0x92) == 0xA2C0 || /* JP */ _lh(addr+0x92) == 0xA2A0 ) { // replace flag from "isGerman" to "isUncut" like the other game versions and enable
      _sh(0xA2D5, addr+0x92);
      _sh(_lh(addr+0x3C), addr+0x90);
    }

    return true;
  }


  /// global_hudincutscene
  if ( !global_hudincutscene && _lw(addr + 0x7C) == 0x34120096  && _lw(addr + 0x60) == 0x34110118 && _lw(addr + 0x24) == 0x34130001  ) {
    /*******************************************************************
     *  0x00163198: 0x3C040036 '6..<' - lui        $a0, 0x36
     *  0x0016319C: 0x9084A214 '....' - lbu        $a0, -24044($a0)
    *******************************************************************/
    global_hudincutscene = (_lh(addr+0x3C) * 0x10000) + (int16)_lh(addr+0x40); // actual address!
    PATCH_LOG("0x%08X (0x%08X) -> global_hudincutscene", FROMTEXTADDR(global_hudincutscene), global_hudincutscene); // DAT_0035a214
    return true;
  }


  /// global_ptr_water
  if ( !global_ptr_water && ((_lw(addr + 0x118) == 0x90A50129 && _lw(addr + 0x40) == 0x3404000C) || /* JP */ (_lw(addr + 0x3C4) == 0x90840129 && _lw(addr + 0x2F4) == 0x3404000C))) {
    /*******************************************************************
     *  0x00109ADC: 0x3C040033 '3..<' - lui        $a0, 0x33
     *  0x00109AE8: 0xAC851FE0 '....' - sw         $a1, 8160($a0)
    *******************************************************************/
    global_ptr_water = (_lh(addr+0x4) * 0x10000) + (int16)_lh(addr+0x10); // actual address!
    PATCH_LOG("0x%08X (0x%08X) -> global_ptr_water", FROMTEXTADDR(global_ptr_water), global_ptr_water); // DAT_00331fe0_toWater
    return true;
  }


  /// global_buttoninput (used for to trigger stock cheats)
  if ( !global_buttoninput && _lw(addr + 0x10) == 0x3053FFFF && _lw(addr + 0x44) == 0x0093282A ) {  // 0x0025A5C4
    /*******************************************************************
     *  0x0025A5C4: 0x3C040038 '8..<' - lui        $a0, 0x38
     *  0x0025A5C8: 0x24955DA0 '.].$' - addiu      $s5, $a0, 23968
    *******************************************************************/
    global_buttoninput = (_lh(addr) * 0x10000) + (int16)_lh(addr+0x4); // actual address!
    PATCH_LOG("0x%08X (0x%08X) -> global_buttoninput", FROMTEXTADDR(global_buttoninput), global_buttoninput); // 0x00385DA0
    return true;
  }

  /// addr_buttoncheat (used for to trigger stock cheats)
  if ( !addr_buttoncheat && _lw(addr + 0x10) == 0x34050032 && _lw(addr - 0x24) == 0x34050031 ) { // 0x00292B20
    /*******************************************************************
     *  0x00292B20: 0x10800004 '....' - beqz       $a0, loc_00292B34
    *******************************************************************/
    PATCH_LOG("0x%08X (0x%08X) -> addr_buttoncheat", FROMTEXTADDR(addr), addr);
    addr_buttoncheat = addr; // 0x00292B20
    return true;
  }

  /// global_garagedata
  /*************************************
   * ULUS-10041 v1.05 | 0x001376B4 | OK!
   * ULUS-10041 v3.00 |
   * ULES-00182 v1.00 |
   * ULES-00182 v2.00 |
   * ULES-00151 v1.05 |
   * ULES-00151 v2.00 |
   * ULES-00151 v3.00 |
   * ULES-00151 v4.00 |
   * ULJM-05255 v1.01 |
   * ULET-00361 v0.02 |
   * ULET-00362 v0.01 |
   * ULUX-80142 v0.02 | 0x0026D218 | OK!
   **************************************/
  if ( !global_garagedata && _lw(addr - 0x20) == 0x2404FFFF && _lw(addr + 0x30) == 0x29040004 ) { //

    /*******************************************************************
     *  0x001376B4: 0x3C050063 'c..<' - lui        $a1, 0x63
     *  0x001376C0: 0x24A54A88 '.J.$' - addiu      $a1, $a1, 19080
    *******************************************************************/
    global_garagedata = (_lh(addr) * 0x10000) + (int16)_lh(addr+0xC); // actual address!
    PATCH_LOG("0x%08X: 0x%08X -> global_garagedata", FROMTEXTADDR(addr), FROMTEXTADDR(global_garagedata)); // 0x634A88

    /*******************************************************************
     *  0x001376D4: 0x28E9000C '...(' - slti       $t1, $a3, 12
     *  0x001376EC: 0x24C6002C ',..$' - addiu      $a2, $a2, 44
     *******************************************************************/
    var_garageslots = *(char*)(addr+0x20); // 0xC = 12 slots (4 in each garage)
    var_garageslotsize = *(char*)(addr+0x38); // 0x2C
    PATCH_LOG("var_garageslots = 0x%08X", var_garageslots); //
    PATCH_LOG("var_garageslotsize = 0x%08X", var_garageslotsize); //

    return true;
  }

  /// LCS Pickups
  /*************************************
   * ULUS-10041 v1.05 |
   * ULUS-10041 v3.00 |
   * ULES-00182 v1.00 |
   * ULES-00182 v2.00 |
   * ULES-00151 v1.05 |
   * ULES-00151 v2.00 |
   * ULES-00151 v3.00 |
   * ULES-00151 v4.00 |
   * ULJM-05255 v1.01 |
   * ULET-00361 v0.02 |
   * ULET-00362 v0.01 |
   * ULUX-80142 v0.02 |
   **************************************/
  if ( !global_pickups && _lw(addr - 0x74) == 0x30870003 && _lw(addr + 0x44) == 0x00001025 &&  _lw(addr + 0x4) == 0x34050000  ) { // 0x0027E680
    /*******************************************************************
     *  0x0027E680: 0x3C020062 'b..<' - lui        $v0, 0x62
     *  0x0027E688: 0x24424980 '.IB$' - addiu      $v0, $v0, 18816
    *******************************************************************/
    global_pickups = (_lh(addr) * 0x10000) + (int16)_lh(addr+0x8); // actual address!
    PATCH_LOG("0x%08X (0x%08X) -> global_pickups", FROMTEXTADDR(global_pickups), global_pickups); // 0x00624980

    /*******************************************************************
     *
     *
    *******************************************************************/
    var_pickupslots = (int16)_lh(addr+0x34); // *(short*)(addr+0x34);
    var_pickupslotsize = (int16)_lh(addr+0x3C); // *(char*)(addr+0x3C);
    PATCH_LOG("var_pickupslots = 0x%08X", var_pickupslots); // 0x14F ? 0x150
    PATCH_LOG("var_pickupslotsize = 0x%08X", var_pickupslotsize); // 0x60
    return true;
  }


  /// Custom Music
  /*************************************
   * ULUS-10041 v1.05 |
   * ULUS-10041 v3.00 |
   * ULES-00182 v1.00 |
   * ULES-00182 v2.00 |
   * ULES-00151 v1.05 |
   * ULES-00151 v2.00 |
   * ULES-00151 v3.00 |
   * ULES-00151 v4.00 |
   * ULJM-05255 v1.01 |
   * ULET-00361 v0.02 |
   * ULET-00362 v0.01 |
   * ULUX-80142 v0.02 |
   **************************************/
  if( !_checkCustomTracksReady && _lw(addr + 0x2C) == 0x8C84000C && _lw(addr + 0x38) == 0x01094021 && _lw(addr + 0x64) == 0x00000000 ) {
    PATCH_LOG("0x%08X (0x%08X) --> _checkCustomTracksReady()", FROMTEXTADDR(addr), addr);
    HIJACK_FUNCTION(addr, _checkCustomTracksReady_patched, _checkCustomTracksReady); // sub_00034A28
    return true;
  } // not for ULUX
  if ( !global_radioarea && _lw(addr + 0x24) == 0x2A040038 && _lw(addr - 0x28) == 0x34050016 ) {  // 0x00296958
    /*******************************************************************
     *  0x00296958: 0x3C040039 '9..<' - lui        $a0, 0x39
     *  0x00296960: 0x2484B4F8 '...$' - addiu      $a0, $a0, -19208
    *******************************************************************/
    global_radioarea = (_lh(addr) * 0x10000) + (int16)_lh(addr+0x8); // actual address!
    PATCH_LOG("0x%08X (0x%08X) -> global_radioarea", FROMTEXTADDR(global_radioarea), global_radioarea); // 0x0038B4F8
    return true;
  }

  /*************************************
   * ULUS-10041 v1.05 | 0x000AD924 | OK!
   * ULUS-10041 v3.00 |
   * ULES-00182 v1.00 |
   * ULES-00182 v2.00 |
   * ULES-00151 v1.05 |
   * ULES-00151 v2.00 |
   * ULES-00151 v3.00 |
   * ULES-00151 v4.00 |
   * ULJM-05255 v1.01 |
   * ULET-00361 v0.02 |
   * ULET-00362 v0.01 |
   * ULUX-80142 v0.02 | too different!
   **************************************/
  if ( !global_custrackarea && _lw(addr + 0x4C) == 0x34060014 && _lw(addr + 0x74) == 0x34060160 ) { // 0x000AD924
    /*******************************************************************
     *  0x000AD924: 0x3C040035 '5..<' - lui        $a0, 0x35
     *  0x000AD928: 0x8C846F70 'po..' - lw         $a0, 28528($a0)
    *******************************************************************/
    global_custrackarea = (_lh(addr) * 0x10000) + (int16)_lh(addr+0x4); // actual address!
    PATCH_LOG("0x%08X (0x%08X) -> global_custrackarea", FROMTEXTADDR(global_custrackarea), global_custrackarea); // DAT_00356f70_CustomTracksArea
    return true;
  }


  /// LCS Radar Blips
  /*************************************
   * ULUS-10041 v1.05 |
   * ULUS-10041 v3.00 |
   * ULES-00182 v1.00 |
   * ULES-00182 v2.00 |
   * ULES-00151 v1.05 |
   * ULES-00151 v2.00 |
   * ULES-00151 v3.00 |
   * ULES-00151 v4.00 |
   * ULJM-05255 v1.01 |
   * ULET-00361 v0.02 |
   * ULET-00362 v0.01 |
   * ULUX-80142 v0.02 |
   **************************************/
  if ( !global_radarblips && _lw(addr + 0x80) == 0x3C043F80 && _lw(addr + 0x3C) == 0x24420001 &&  _lw(addr + 0x14) == 0x01094021  ) { // FUN_00163e40
    /*******************************************************************
     *  0x00163E58: 0x3C090064 'd..<' - lui        $t1, 0x64
     *  0x00163E5C: 0x25296A20 ' j)%' - addiu      $t1, $t1, 27168
    *******************************************************************/
    global_radarblips = (_lh(addr+0x18) * 0x10000) + (int16)_lh(addr+0x1C); // actual address!
    PATCH_LOG("0x%08X (0x%08X) -> global_radarblips", FROMTEXTADDR(global_radarblips), global_radarblips); // DAT_00646A20

    /*******************************************************************
     *  0x00163E6C: 0x2C48004B 'K.H,' - sltiu      $t0, $v0, 75
    *******************************************************************/
    var_radarblipslots = (int16)_lh(addr+0x2C);
    PATCH_LOG("var_radarblipslots = 0x%08X", var_radarblipslots); //0x4B

    /*******************************************************************
     *  0x00163E7C: 0x24420001 '..B$' - addiu      $v0, $v0, 1      dec 1 = bits: ....000001
     *  0x00163E8C: 0x00024180 '.A..' - sll        $t0, $v0, 6      shift bits to left by 6   = ..01000000 = 0x40 (64)
     *  0x00163E90: 0x00024900 '.I..' - sll        $t1, $v0, 4      shift bits to left by 4    =   ..010000 = 0x10 (16)
     *  0x00163E94: 0x01094021 '!@..' - addu       $t0, $t0, $t1    add t0 and t1 = 0x50 (80)
     *******************************************************************/
    var_radarblipslotsize = 0x50; // TODO:
    PATCH_LOG("var_radarblipslotsize = 0x%08X", var_radarblipslotsize); //0x50
    return true;
  }


  /// GAME.DTZ - FUN_000673bc_loadGAMEDTZ (contains pointers (& ptr to ptrs) to all files packed in the dtz) (GAME.DTZ is loaded to 0xC05380)
  /*************************************
   * ULUS-10041 v1.05 | 0x000673BC | OK!
   * ULUS-10041 v3.00 |
   * ULES-00182 v1.00 |
   * ULES-00182 v2.00 |
   * ULES-00151 v1.05 |
   * ULES-00151 v2.00 |
   * ULES-00151 v3.00 |
   * ULES-00151 v4.00 |
   * ULJM-05255 v1.01 |
   * ULET-00361 v0.02 |
   * ULET-00362 v0.01 |
   * ULUX-80142 v0.02 | too different!
   **************************************/
  if ( !ptr_memory_main && _lw(addr + 0x98) == 0x3C044754 && _lw(addr + 0xC0) == 0x30A500FF ) {  // FUN_000673bc
    /*******************************************************************
     *  0x000673E4: 0x3C040038 '8..<' - lui        $a0, 0x38
     *  0x000673F0: 0x2484D640 '@..$' - addiu      $a0, $a0, -10688
    *******************************************************************/
    ptr_memory_main = (_lh(addr+0x28) * 0x10000) + (int16)_lh(addr+0x34);
    PATCH_LOG("0x%08X (0x%08X) -> ptr_memory_main", FROMTEXTADDR(ptr_memory_main), ptr_memory_main); // DAT_0037d640


     /*******************************************************************
     *  0x000675B8: 0x3C050035 '5..<' - lui        $a1, 0x35
     *  0x000675BC: 0xACA41F14 '....' - sw         $a0, 7956($a1)
    *******************************************************************/
    ptr_handlingCFG = (_lh(addr+0x1FC) * 0x10000) + (int16)_lh(addr+0x200);
    PATCH_LOG("0x%08X (0x%08X) -> ptr_handlingCFG", FROMTEXTADDR(ptr_handlingCFG), ptr_handlingCFG); // DAT_00351f14_PTR_handling.cfg
    var_handlingcfgslots     = 80; // TODO: where to find?
    var_handlingcfgslotsize   = 0xF0; // TODO: where to find?


    /*******************************************************************
     *  0x0006749C: 0x3C050035 '5..<' - lui        $a1, 0x35
     *  0x000674A0: 0xACA48544 'D...' - sw         $a0, -31420($a1)
    *******************************************************************/
    ptr_buildingsIPL = (_lh(addr+0xE0) * 0x10000) + (int16)_lh(addr+0xE4);
    var_buildingsIPLslotsize = 0x60; // TODO:
    PATCH_LOG("0x%08X (0x%08X) -> ptr_buildingsIPL", FROMTEXTADDR(ptr_buildingsIPL), ptr_buildingsIPL); // DAT_00348544_PTR_toPTRtoMapParts1


    /*******************************************************************
     *  0x000674A8: 0x3C050035 '5..<' - lui        $a1, 0x35
     *  0x000674AC: 0xACA48548 'H...' - sw         $a0, -31416($a1)
    *******************************************************************/
    ptr_treadablesIPL = (_lh(addr+0xEC) * 0x10000) + (int16)_lh(addr+0xF0);
    var_treadablesIPLslotsize = 0x60; // TODO:
    PATCH_LOG("0x%08X (0x%08X) -> ptr_treadablesIPL", FROMTEXTADDR(ptr_treadablesIPL), ptr_treadablesIPL); // DAT_00348548_PTR_toPTRtoMapParts2


    /*******************************************************************
     *  0x000674B4: 0x3C050035 '5..<' - lui        $a1, 0x35
     *  0x000674B8: 0xACA48550 'P...' - sw         $a0, -31408($a1)
    *******************************************************************/
    ptr_dummysIPL = (_lh(addr+0xF8) * 0x10000) + (int16)_lh(addr+0xFC);
    var_dummysIPLslotsize = 0x60; // TODO:
    PATCH_LOG("0x%08X (0x%08X) -> ptr_dummysIPL", FROMTEXTADDR(ptr_dummysIPL), ptr_dummysIPL); // DAT_00348550_PTR_toPTRtoMapParts3


    /*******************************************************************
     *  0x000675F0: 0x3C050036 '6..<' - lui        $a1, 0x36
     *  0x000675F4: 0xACA4A42C ',...' - sw         $a0, -23508($a1)
    *******************************************************************/
    ptr_particleCFG = (_lh(addr+0x234) * 0x10000) + (int16)_lh(addr+0x238);
    var_particleCFGslots   = 82; // TODO: where to find?
    var_particleCFGslotsize = 0x94; // TODO: where to find?
    PATCH_LOG("0x%08X (0x%08X) -> ptr_particleCFG", FROMTEXTADDR(ptr_particleCFG), ptr_particleCFG); // DAT_0035a42c_particle.cfg


    /*******************************************************************
     *  0x000675D0: 0x3C040035 '5..<' - lui        $a0, 0x35
     *  0x000675D4: 0x8C841980 '....' - lw         $a0, 6528($a0)
    *******************************************************************/
    ptr_timecycDAT = (_lh(addr+0x214) * 0x10000) + (int16)_lh(addr+0x218);
    PATCH_LOG("0x%08X (0x%08X) -> ptr_timecycDAT", FROMTEXTADDR(ptr_timecycDAT), ptr_timecycDAT); // PTR_DAT_00351980_timecyc.dat

    // TODO: get more file locations here

    return true;
  }
  if ( !ptr_memory_main && _lw(addr + 0x94) == 0x3C044754 && _lw(addr + 0xC4) == 0x30A500FF ) { // 0x00011E84 - ULUX ONLY VERSION (because DTZ func too different)
    PATCH_LOG("ptr_buildingsIPL, ptr_treadablesIPL, ptr_dummysIPL, ptr_handlingCFG, ptr_particleCFG, ptr_timecycDAT, ptr_memory_main");

    ptr_memory_main = (_lh(addr+0x24) * 0x10000) + (int16)_lh(addr+0x30);

    ptr_buildingsIPL = (_lh(addr+0xF8) * 0x10000) + (int16)_lh(addr+0xFC);
    var_buildingsIPLslotsize = 0x60; // TODO: ?!

    ptr_treadablesIPL = (_lh(addr+0x104) * 0x10000) + (int16)_lh(addr+0x108);
    var_treadablesIPLslotsize = 0x60; // TODO: ?

    ptr_dummysIPL = (_lh(addr+0x110) * 0x10000) + (int16)_lh(addr+0x114);
    var_dummysIPLslotsize = 0x60; // TODO: ?

    ptr_handlingCFG = (_lh(addr+0x218) * 0x10000) + (int16)_lh(addr+0x21C);
    var_handlingcfgslots   = 80; // TODO: where to find?
    var_handlingcfgslotsize = 0xF0; // TODO: where to find?

    ptr_particleCFG = (_lh(addr+0x250) * 0x10000) + (int16)_lh(addr+0x254);
    var_particleCFGslots   = 82; // TODO: where to find?
    var_particleCFGslotsize = 0x94; // TODO: where to find?

    ptr_timecycDAT = (_lh(addr+0x230) * 0x10000) + (int16)_lh(addr+0x234);

    return true;
  }

  /// carcols.dat (in DTZ but need to get global from other location)
  /*************************************
   * ULUS-10041 v1.05 |
   * ULUS-10041 v3.00 |
   * ULES-00182 v1.00 |
   * ULES-00182 v2.00 |
   * ULES-00151 v1.05 |
   * ULES-00151 v2.00 |
   * ULES-00151 v3.00 |
   * ULES-00151 v4.00 |
   * ULJM-05255 v1.01 |
   * ULET-00361 v0.02 |
   * ULET-00362 v0.01 |
   * ULUX-80142 v0.02 |
   **************************************/
  if ( !ptr_carcolsDAT && _lw(addr + 0x24) == 0x2A64000B && _lw(addr - 0x3C) == 0x02A03025 ) { // 0x0000974C
    /*******************************************************************
     *  0x0000974C: 0x3C050033 '3..<' - lui        $a1, 0x33
     *  0x00009750: 0x8CA5FC50 'P...' - lw         $a1, -944($a1)
    *******************************************************************/
    ptr_carcolsDAT = (_lh(addr) * 0x10000) + (int16)_lh(addr+0x4);
    PATCH_LOG("0x%08X (0x%08X) -> ptr_carcolsDAT", FROMTEXTADDR(ptr_carcolsDAT), ptr_carcolsDAT); // DAT_0032fc50_PTR_carcols.dat
    var_carcolsdatslots   = 128; // TODO: where to find?
    var_carcolsdatslotsize   = 0x4; // TODO: where to find?

    return true;
  }

  /// pedstat.dat (in DTZ but need to get globals from other location)
  /*************************************
   * ULUS-10041 v1.05 |
   * ULUS-10041 v3.00 |
   * ULES-00182 v1.00 |
   * ULES-00182 v2.00 |
   * ULES-00151 v1.05 |
   * ULES-00151 v2.00 |
   * ULES-00151 v3.00 |
   * ULES-00151 v4.00 |
   * ULJM-05255 v1.01 |
   * ULET-00361 v0.02 |
   * ULET-00362 v0.01 |
   * ULUX-80142 v0.02 |
   **************************************/
   if ( !ptr_pedstatTable && (_lw(addr - 0x34) == 0x24A50088 || /* JP */ _lw(addr - 0x38) == 0x24A50088) && (_lw(addr + 0x14) == 0x8C840000 || /* JP */ _lw(addr + 0xC) == 0x8C840000) ) { // 0x0017DBEC (inside FUN_0017db24)
    /*******************************************************************
     *  0x0017DBEC: 0x3C050036 '6..<' - lui        $a1, 0x36
     *  0x0017DBF0: 0x8CA5A14C 'L...' - lw         $a1, -24244($a1)
    *******************************************************************/
    ptr_pedstatTable = (_lh(addr) * 0x10000) + (int16)_lh(addr+0x4);
    PATCH_LOG("0x%08X (0x%08X) -> ptr_pedstatTable", FROMTEXTADDR(ptr_pedstatTable), ptr_pedstatTable); // DAT_0035a14c_pedstats.dat

    var_pedstatDATslots   = 42; // TODO: where to find?
    var_pedstatDATslotsize = 0x34; // TODO: where to find?

    return true;
  }

  /// IDEs (in DTZ but need to get globals from other location)
  /*************************************
   * ULUS-10041 v1.05 |
   * ULUS-10041 v3.00 |
   * ULES-00182 v1.00 |
   * ULES-00182 v2.00 |
   * ULES-00151 v1.05 |
   * ULES-00151 v2.00 |
   * ULES-00151 v3.00 |
   * ULES-00151 v4.00 |
   * ULJM-05255 v1.01 |
   * ULET-00361 v0.02 |
   * ULET-00362 v0.01 |
   * ULUX-80142 v0.02 |
   **************************************/
   if ( !ptr_IDEs && _lw(addr + 0x54) == 0x90850010 && _lw(addr + 0x6C) == 0x8CA50004 ) { // FUN_00224af4_IDE
    /*******************************************************************
     *  0x00224B00: 0x3C140036 '6..<' - lui        $s4, 0x36
     *  0x00224B18: 0xAE84A140 '@...' - sw         $a0, -24256($s4)
    *******************************************************************/
    ptr_IDEs = (_lh(addr+0xC) * 0x10000) + (int16)_lh(addr+0x24);
    PATCH_LOG("0x%08X (0x%08X) -> ptr_IDEs", FROMTEXTADDR(ptr_IDEs), ptr_IDEs); // DAT_0035a140_VAR_IDEoffsets


    /*******************************************************************
     *  0x00224B04: 0x3C130035 '5..<' - lui        $s3, 0x35
     *  0x00224B28: 0xAE6593BC '..e.' - sw         $a1, -27716($s3)
    *******************************************************************/
    ptr_IDETable = (_lh(addr+0x10) * 0x10000) + (int16)_lh(addr+0x34);
    PATCH_LOG("0x%08X (0x%08X) -> ptr_IDETable", FROMTEXTADDR(ptr_IDETable), ptr_IDETable); //DAT_003493bc_PTR_IDETable

    return true;
  }


  /// world vehicle spawns
  /*************************************
   * ULUS-10041 v1.05 |
   * ULUS-10041 v3.00 |
   * ULES-00182 v1.00 |
   * ULES-00182 v2.00 |
   * ULES-00151 v1.05 |
   * ULES-00151 v2.00 |
   * ULES-00151 v3.00 |
   * ULES-00151 v4.00 |
   * ULJM-05255 v1.01 |
   * ULET-00361 v0.02 |
   * ULET-00362 v0.01 |
   * ULUX-80142 v0.02 |
   **************************************/
   if ( !addr_vehiclesworldspawn && _lw(addr + 0x40) == 0x01601825 && _lw(addr + 0x90) == 0x2442FFFF ) { // FUN_002cec38_checkSetVehicleWorldSpawn
    /*******************************************************************
     *  0x002CECA8: 0x3C020065 'e..<' - lui        $v0, 0x65
     *  0x002CECAC: 0x2442AAC0 '..B$' - addiu      $v0, $v0, -21824
    *******************************************************************/
    addr_vehiclesworldspawn = (_lh(addr+0x70) * 0x10000) + (int16)_lh(addr+0x74);

    /*******************************************************************
     *  0x002CEC70: 0x284300C3 '..C(' - slti       $v1, $v0, 195
    *******************************************************************/
    var_vehiclesworldspawnslots = (int16)_lh(addr+0x38);

    /*******************************************************************
     *    0x002CEC98: 0x00022100 '.!..' - sll        $a0, $v0, 4
     *    0x002CEC9C: 0x00821023 '#...' - subu       $v0, $a0, $v0
     *    0x002CECA0: 0x00021080 '....' - sll        $v0, $v0, 2
     *    0x002CECA4: 0x00442023 '# D.' - subu       $a0, $v0, $a0
    *******************************************************************/
    var_vehiclesworldspawnslotsize = 0x2C; // TODO: get from code is complicated here

    PATCH_LOG("0x%08X (0x%08X) -> addr_vehiclesworldspawn", FROMTEXTADDR(addr_vehiclesworldspawn), addr_vehiclesworldspawn); // 0x64aac0
    PATCH_LOG("var_vehiclesworldspawnslots = 0x%08X", var_vehiclesworldspawnslots);
    PATCH_LOG("var_vehiclesworldspawnslotsize = 0x%08X", var_vehiclesworldspawnslotsize);

    return true;
  }


  /// for loadscreen TXDs replacement
  /*************************************
   * ULUS-10041 v1.05 |
   * ULUS-10041 v3.00 |
   * ULES-00182 v1.00 |
   * ULES-00182 v2.00 |
   * ULES-00151 v1.05 |
   * ULES-00151 v2.00 |
   * ULES-00151 v3.00 |
   * ULES-00151 v4.00 |
   * ULJM-05255 v1.01 |
   * ULET-00361 v0.02 |
   * ULET-00362 v0.01 |
   * ULUX-80142 v0.02 |
   **************************************/
   /* if( _lw(addr + 0x9C) == 0x26A5FFE0 && _lw(addr + 0xFC) == 0x00000000 ) { // FUN_001bd8dc_loadSplashScreen
    PATCH_LOG("0x%08X (0x%08X) --> loadSplashScreen()", FROMTEXTADDR(addr), addr);
    HIJACK_FUNCTION(addr, loadSplashScreen_patched, loadSplashScreen);
    return true;
  } */

  /// CText::Get
  if( !CText_Get && (_lw(addr + 0x44) == 0x92240022 || /* JP */ _lw(addr + 0x3C) == 0x92240022) && (_lw(addr + 0x70) == 0x03E00008 || /* JP */ _lw(addr + 0x64) == 0x03E00008) ) {

    PATCH_LOG("0x%08X (0x%08X) --> CText::Get()", FROMTEXTADDR(addr), addr);
    CText_Get = (wstr (*)(void *this, char *key))(addr);
    HIJACK_FUNCTION(addr, CText_GetPatched, CText_Get);
    return true;
  }

  if ( !ptr_gxtloadadr && _lw(addr + 0x28) == 0x0040B025 && _lw(addr + 0x64) == 0x2408FFFF ) { // 0x00028EDC near "MP_SNEW"
    /*******************************************************************
     *  0x00028EDC: 0x3C140033 '3..<' - lui        $s4, 0x33
     *  0x00028EE0: 0x8E84207C '| ..' - lw         $a0, 8316($s4)
    *******************************************************************/
    ptr_gxtloadadr = (_lh(addr) * 0x10000) + (int16)_lh(addr+0x4);
    PATCH_LOG("0x%08X (0x%08X) -> ptr_gxtloadadr", FROMTEXTADDR(ptr_gxtloadadr), ptr_gxtloadadr); //DAT_0033207c_gxtLoadAdr
    return true;
  }

  /// radarIcon (for names)
  if ( !ptr_radarIconList && _lw(addr + 0x20) == 0x00402025 && _lh(addr + 0x12) == 0x3C04 && _lh(addr + 0x4A) == 0x24A5 && _lw(addr + 0xC) == 0x00000000 ) { // FUN_00162bac_loadRadarIcons
    /*******************************************************************
     *  0x00162BD0: 0x3C040036 '6..<' - lui        $a0, 0x36
     *  0x00162BD8: 0x2484A6C0 '...$' - addiu      $a0, $a0, -22848
    *******************************************************************/
    ptr_radarIconList = (_lh(addr+0x24) * 0x10000) + (int16)_lh(addr+0x2C);
    PATCH_LOG("0x%08X (0x%08X) -> ptr_radarIconList", FROMTEXTADDR(ptr_radarIconList), ptr_radarIconList); // DAT_0035a6c0_radarIcon_0
    return true;
  }

  /// radio stations count
  /*************************************
   * ULUS-10041 v1.05 |
   * ULUS-10041 v3.00 | 0x000B9164
   * ULES-00182 v1.00 |
   * ULES-00182 v2.00 |
   * ULES-00151 v1.05 |
   * ULES-00151 v2.00 |
   * ULES-00151 v3.00 |
   * ULES-00151 v4.00 |
   * ULJM-05255 v1.01 | 0x000BBC70
   * ULET-00361 v0.02 |
   * ULET-00362 v0.01 |
   * ULUX-80142 v0.02 | 0x0010B180
   **************************************/
  if ( !var_radios && _lh(addr - 0x4) == 0xFF && _lh(addr + 0x10) == 0xFF && _lw(addr + 0x24) == 0x00000000 && (_lw(addr) == _lw(addr + 0x14)) ) { // 0x000B9164
    /*******************************************************************
     *  0x000B9164: 0x2A44000B '..D*' - slti       $a0, $s2, 11
    *******************************************************************/
    var_radios = (int16)_lh(addr);
    var_radios -= 0x1;
    PATCH_LOG("var_radios = 0x%08X", var_radios);
    return true;
  }

  /// render global (used for cWorldStreamRender)
  if ( !render && _lw(addr + 0x20) == 0x34050002 && _lh(addr + 0x2A) == 0x1480 && _lw(addr - 0x34) == 0x00000000 && _lw(addr + 0x44) == 0x00000000  ) { // 0x001BEA9C
    /*******************************************************************
     *  0x001BEA9C: 0x3C110035 '5..<' - lui        $s1, 0x35
     *  0x001BEAA0: 0x8E247144 'Dq$.' - lw         $a0, 28996($s1)
    *******************************************************************/
    render = (_lh(addr) * 0x10000) + (int16)_lh(addr+0x4);
    PATCH_LOG("0x%08X (0x%08X) -> render", FROMTEXTADDR(render), render); //DAT_00357144_render
    return true;
  }

  #ifdef SAVEDITOR

  /// savedata stuff (scraped since not working on emu and save space)
  /*************************************
   * ULUS-10041 v1.05 | OK!
   * ULUS-10041 v3.00 | OK!
   * ULES-00182 v1.00 | OK! own version below
   * ULES-00182 v2.00 | OK! own version below
   * ULES-00151 v1.05 | OK!
   * ULES-00151 v2.00 | OK!
   * ULES-00151 v3.00 | OK!
   * ULES-00151 v4.00 | OK!
   * ULJM-05255 v1.01 |
   * ULET-00361 v0.02 |
   * ULET-00362 v0.01 |
   * ULUX-80142 v0.02 | OK! (doesn't use a key)
   **************************************/
  if( _lh(addr + 0x2C) == 0x004C  && _lh(addr - 0x8) == 0x0007  && _lh(addr - 0x1C) == 0x0005) { // 0xAEDD8

    if( _lh(addr + 0x98) == 0x0010 ) { // decryption key for later / patched Versions
      /*******************************************************************
       *  0x000AEE54: 0x3C050033 '3..<' - lui        $a1, 0x33
       *  0x000AEE78: 0x24A5017C '|..$' - addiu      $a1, $a1, 380
      *******************************************************************/
      savedatakey = (_lh(addr+0x7C) * 0x10000) + (int16)_lh(addr+0xA0);
      PATCH_LOG("0x%08X (0x%08X) -> savedatakey (later)", FROMTEXTADDR(savedatakey), savedatakey); // DAT_0033017c_SAVEKEY
    }
    if( _lh(addr + 0x9C) == 0x0010 ) { // decryption key for initial versions (like US v1.05)
      /*******************************************************************
       *  0x000AEEE8: 0x3C050033 '3..<' - lui        $a1, 0x33
       *  0x000AEF10: 0x24A5007C '|..$' - addiu      $a1, $a1, 124
      *******************************************************************/
      savedatakey = (_lh(addr+0x7C) * 0x10000) + (int16)_lh(addr+0xA4);
      PATCH_LOG("0x%08X (0x%08X) -> savedatakey (initial)", FROMTEXTADDR(savedatakey), savedatakey);
    }

    /*******************************************************************
     *  0x000AEDD8: 0x3C040031 '1..<' - lui        $a0, 0x31
     *  0x000AEDDC: 0x2493DB7C '|..$' - addiu      $s3, $a0, -9348
    *******************************************************************/
    titleid = (_lh(addr) * 0x10000) + (int16)_lh(addr+0x4);
    PATCH_LOG("0x%08X (0x%08X) -> titleid", FROMTEXTADDR(titleid), titleid); //s_ULUS10041_0030db7c

    saveprefix = titleid + 0xC;

    return true;
  }
  if( _lh(addr + 0x34) == 0x004C  && _lh(addr + 0x4) == 0x0007  && _lh(addr - 0x14) == 0x0005 ) { // German Version is too different  0x000AEE14

    if( _lh(addr + 0xA4) == 0x0010 ) { //decryption key for GER v1.00
      /*******************************************************************
       *  0x000AEE98: 0x3C050033 '3..<' - lui        $a1, 0x33
       *  0x000AEEC0: 0x24A5003C '<..$' - addiu      $a1, $a1, 60
      *******************************************************************/
      savedatakey = (_lh(addr+0x84) * 0x10000) + (int16)_lh(addr+0xAC); // 0x0033003C
      PATCH_LOG("0x%08X (0x%08X) -> savedatakey (GERMAN v1.00)", FROMTEXTADDR(savedatakey), savedatakey);
    }
    if( _lh(addr + 0xA0) == 0x0010 ) { //decryption key for GER v2.00
      /*******************************************************************
       *  0x000AEE98: 0x3C050033 '3..<' - lui        $a1, 0x33
       *  0x000AEEC0: 0x24A5003C '<..$' - addiu      $a1, $a1, 60
      *******************************************************************/
      savedatakey = (_lh(addr+0x84) * 0x10000) + (int16)_lh(addr+0xA8); // 0x0033003C
      PATCH_LOG("0x%08X (0x%08X) -> savedatakey (GERMAN v2.00)", FROMTEXTADDR(savedatakey), savedatakey);
    }

    /*******************************************************************
     *  0x000AEE14: 0x3C040031 '1..<' - lui        $a0, 0x31
     *  0x000AEE1C: 0x2494DBBC '...$' - addiu      $s4, $a0, -9284
    *******************************************************************/
    titleid = (_lh(addr) * 0x10000) + (int16)_lh(addr+0x8); // 0x0030DBBC "ULES00182" v1.00 (0x30DAFC v2.00)

    PATCH_LOG("0x%08X (0x%08X) -> titleid (GERMAN)", FROMTEXTADDR(titleid), titleid);

    saveprefix = titleid + 0xC; //"S"

    return true;
  }

  #endif


  /// global_developerflag (read from multiplayer menu function)
  if ( !global_developerflag && _lw(addr + 0x30) == 0x340800A0 && _lw(addr - 0xC) == 0x28440002 ) { // 0x0002E0A0
    /*******************************************************************
     *  0x0002E0A0: 0x3C040033 '3..<' - lui        $a0, 0x33
     *  0x0002E0A4: 0x9084010E '....' - lbu        $a0, 270($a0)
    *******************************************************************/
    global_developerflag = (_lh(addr) * 0x10000) + (int16)_lh(addr+0x4);
    PATCH_LOG("0x%08X (0x%08X) -> global_developerflag", FROMTEXTADDR(global_developerflag), global_developerflag); // DAT_0033010e_developerFlag

    return true;
  }

  /// global_freezetimers
  if ( !global_freezetimers && _lw(addr + 0x14) == 0x2406FFFE && _lw(addr + 0x34) == 0x02402025 /*_lw(addr + 0x14) == 0x2406FFFE && _lw(addr - 0x30) == 0x34050004*/ ) { // 0x00154400
    /*******************************************************************
     *  0x00154400: 0x3C040039 '9..<' - lui        $a0, 0x39
     *  0x00154404: 0x2484E388 '...$' - addiu      $a0, $a0, -7288
     *  0x00154408: 0xA080014D 'M...' - sb         $zr, 333($a0)
    *******************************************************************/
    global_freezetimers = (_lh(addr) * 0x10000) + (int16)_lh(addr+0x4) + (int16)_lh(addr+0x8);
    PATCH_LOG("0x%08X (0x%08X) -> global_freezetimers", FROMTEXTADDR(global_freezetimers), global_freezetimers); // DAT_0038e4d5_freezeOnScreenTimer
    return true;
  }


  /// ped task function
  if( !TaskCharWith && _lw(addr + 0x30) == 0x34050037  && _lw(addr + 0x4C) == 0x8E040254 ) {
    PATCH_LOG("0x%08X (0x%08X) -> TaskCharWith()", FROMTEXTADDR(addr), addr);

    /******************************
    * 0x8 = kill ped on foot
    * 0x9 = kill ped by any means
    * 0xA = flee ped on foot till safe
    * 0xB = avoid ped on foot always
    * 0xC = go to ped on foot
    * 0xD = go to ped
    *
    * 0x10 = leave vehicle
    * 0x11 = enter car as passenger
    * 0x12 = enter car as driver
    * 0x15 = destroy object
    * 0x16 = destroy vehicle
    *
    * 0x1D = set leader
    *
    * 0x29 = leave vehicle and flee
    * 0x2E = aim gun at ped
    * 0x32 =
    */
    TaskCharWith = (void*)(addr);  // 0x8f0f0

    /******************************************************************************
      this function only works within apply not hooked func for drawing!!!
      AND from inside another void returning function!!! WTF!
    *******************************************************************************/

    return true;
  }

  /// warp ped to vehicle
  if( !WarpPedIntoVehicle && _lw(addr + 0x10) == 0x34120012  && (_lw(addr + 0x3C) == 0x34040001 || /* JP */ _lw(addr + 0x38) == 0x34040001)) {
    PATCH_LOG("0x%08X (0x%08X) -> WarpPedIntoVehicle()", FROMTEXTADDR(addr), addr);
    WarpPedIntoVehicle = (void*)(addr); // 0x1b90ec
    return true;
  }
  /// warp ped to vehicle as passenger
  if( !WarpPedIntoVehicleAsPassenger && _lw(addr + 0x14) == 0x34080012  && _lw(addr + 0x3C) == 0x34040001 ) {
    PATCH_LOG("0x%08X (0x%08X) -> WarpPedIntoVehicleAsPassenger()", FROMTEXTADDR(addr), addr);
    WarpPedIntoVehicleAsPassenger = (void*)(addr); // 0x1b9470
    return true;
  }

  /// request model
  if( !RequestModel && _lw(addr + 0x14) == 0x28941324  && _lw(addr + 0x34) == 0x00102100 ) {
    PATCH_LOG("0x%08X (0x%08X) -> RequestModel()", FROMTEXTADDR(addr), addr);
    RequestModel = (void*)(addr); // 0x1c6c28
    return true;
  }
  /// GiveWeaponAndAmmo
  if( !GiveWeaponAndAmmo && _lw(addr + 0x6C) == 0x269205A0  && _lw(addr + 0x38) == 0x00132140 ) {
    PATCH_LOG("0x%08X (0x%08X) -> GiveWeaponAndAmmo()", FROMTEXTADDR(addr), addr);
    GiveWeaponAndAmmo = (void*)(addr); // 0x19b2f4
    return true;
  }

  /// SetActorSkinTo (needs name to be lower case!)
  if( !SetActorSkinTo && _lw(addr + 0x28) == 0x340500A1  && _lw(addr + 0x44) == 0x24840040 ) {
    PATCH_LOG("0x%08X (0x%08X) -> SetActorSkinTo()", FROMTEXTADDR(addr), addr);
    SetActorSkinTo = (void*)(addr);  // 0x001a1174
    return true;
  }
  /// LoadAllModelsNow
  if( !LoadAllModelsNow && (_lw(addr + 0x4) == 0x308400FF  && _lw(addr + 0x50) == 0x3C100002) /* || ULUX (func params diff) --> (_lw(addr + 0x4) == 0x308500FF  && _lw(addr + 0x44) == 0x0016B080) */ ) { // FUN_001c6f64_LoadAllRequestedModels
    PATCH_LOG("0x%08X (0x%08X) -> LoadAllModelsNow()", FROMTEXTADDR(addr), addr);
    LoadAllModelsNow = (void*)(addr); // 0x001c6f64
    return true;
  }
  /// RefreshActorSkin
  if( !RefreshActorSkin && _lw(addr + 0x38) == 0xAE04034C  && _lw(addr + 0x10) == 0x2404FFFF ) {
    PATCH_LOG("0x%08X (0x%08X) -> RefreshActorSkin()", FROMTEXTADDR(addr), addr);
    RefreshActorSkin = (void*)(addr); // 0x001a1210
    return true;
  }

  /// TaskDuckLCS
  if( !TaskDuckLCS && _lw(addr + 0x18) == 0x34050099  && _lw(addr + 0x70) == 0x34840010 ) { // FUN_000835fc_taskDuck
    PATCH_LOG("0x%08X (0x%08X) -> TaskDuckLCS()", FROMTEXTADDR(addr), addr);
    TaskDuckLCS = (void*)(addr); // 0x000835fc
    return true;
  }
  /// TaskUnDuck
  if( !TaskUnDuck && _lw(addr + 0x20) == 0x34050099  && _lw(addr + 0x64) == 0x3C06C080 ) { // FUN_000837d0_unduck
    PATCH_LOG("0x%08X (0x%08X) -> TaskUnDuck()", FROMTEXTADDR(addr), addr);
    TaskUnDuck = (void*)(addr); // 0x000837d0
    return true;
  }


  /// for loadscreen debug text
  /*************************************
   * ULUS-10041 v1.05 |
   * ULUS-10041 v3.00 | 0x001BDBF8 | OK!
   * ULES-00182 v1.00 |
   * ULES-00182 v2.00 |
   * ULES-00151 v1.05 |
   * ULES-00151 v2.00 |
   * ULES-00151 v3.00 |
   * ULES-00151 v4.00 |
   * ULJM-05255 v1.01 |
   * ULET-00361 v0.02 |
   * ULET-00362 v0.01 |
   * ULUX-80142 v0.02 | func too different for my patch
   **************************************/
  if( !DrawLoadingBar && _lw(addr + 0x34) == 0x3C053E80 && _lw(addr + 0x18) == 0x3C044040 ) { // FUN_001bdbf8_DrawLoadingBar
    PATCH_LOG("0x%08X (0x%08X) --> DrawLoadingBar()", FROMTEXTADDR(addr), addr);
    HIJACK_FUNCTION(addr, DrawLoadingBar_patched, DrawLoadingBar); // ULUX OK!
    return true;
  }

  if( !Loadscreen && _lh(addr + 0x18) == 0x00FF && _lw(addr + 0x14) == 0x00C09825 && _lw(addr + 0x40) == 0x3C0408B2 ) { // FUN_001bde98_DrawLoadscreen
    PATCH_LOG("0x%08X (0x%08X) --> DrawLoadscreen()", FROMTEXTADDR(addr), addr);
    HIJACK_FUNCTION(addr, Loadscreen_patched, Loadscreen);
    return true;
  }

  /// addr_heliheight
  if ( !addr_heliheight && _lh(addr) == 0x42A0 && _lh(addr +0x20) == 0x428C && _lw(addr + 0x14) == 0x00000000 ) {  // 0x0009F778
    /*******************************************************************
     *  0x0009F778: 0x3C0442A0 '.B.<' - lui        $a0, 0x42A0 (default 80.0f)
    *******************************************************************/
    PATCH_LOG("0x%08X (0x%08X) -> addr_heliheight", FROMTEXTADDR(addr), addr);
    addr_heliheight = addr; // 0x0009F778
    if( PlatformManager.Platform.type == PLTF_PPSSPP ) setHeliHeightLimit(996.0f); // set as early as possible so that PPSSPP is happy (crash on real hardware)
    return true;
  }


  /// StartNewScript
  if( !StartNewScript && _lw(addr - 0xC) == 0x2402FFFF  && _lw(addr + 0x30) == 0x24C70001 && _lw(addr + 0x58) == 0x34040001 ) { // FUN_015415c
    PATCH_LOG("0x%08X (0x%08X) -> StartNewScript()", FROMTEXTADDR(addr), addr);
    StartNewScript = (void*)(addr); // 0x15415c
    return true;
  }
  /// globals: ScriptSpace & MainScriptSize
  if ( !global_ScriptSpace && _lw(addr - 0x34) == 0x26100008 && _lw(addr + 0x28) == 0x34040001 ) { // 0x000E0FA0
    /*******************************************************************
     *  0x000E0FA0: 0x3C100033 '3..<' - lui        $s0, 0x33
     *  0x000E0FA4: 0x8E054D7C '|M..' - lw         $a1, 19836($s0)
    *******************************************************************/
    global_ScriptSpace = (_lh(addr) * 0x10000) + (int16)_lh(addr+0x4);
    PATCH_LOG("0x%08X (0x%08X) -> global_ScriptSpace", FROMTEXTADDR(global_ScriptSpace), global_ScriptSpace); // DAT_00334d7c_ScriptSpace

    /*******************************************************************
     *  0x000E0FA8: 0x3C110036 '6..<' - lui        $s1, 0x36
     *  0x000E0FAC: 0x8E27A4BC '..'.' - lw         $a3, -23364($s1)
    *******************************************************************/
    global_MainScriptSize = (_lh(addr+0x8) * 0x10000) + (int16)_lh(addr+0xC);
    PATCH_LOG("0x%08X (0x%08X) -> global_MainScriptSize", FROMTEXTADDR(global_MainScriptSize), global_MainScriptSize); // DAT_0035a4bc_MainScriptSize

    /// TODO: ?
    if( GameManager.gameEboot == GTA_LCS_ULUX80146_0_02 )
      global_LargestMissionScriptSize = global_MainScriptSize - 0x4;  // ULUX
    else
      global_LargestMissionScriptSize = global_MainScriptSize - 0x18;

    PATCH_LOG("0x%08X (0x%08X) -> global_LargestMissionScriptSize", FROMTEXTADDR(global_LargestMissionScriptSize), global_LargestMissionScriptSize); // DAT_0035a4a4_LargestMissionScriptSize

    return true;
  } // ULUX OK


  /// TankControl
  if( !TankControl && _lw(addr + 0x50) == 0x3C04BFB2  && _lw(addr + 0x78) == 0x3C04403C ) { // FUN_0001c7f8
    PATCH_LOG("0x%08X (0x%08X) -> TankControl()", FROMTEXTADDR(addr), addr);
    TankControl = (void*)(addr); //
    return true;
  }
  /// BlowupVehiclesInPath
  if( !BlowupVehiclesInPath && _lw(addr + 0x38) == 0x3C053DCC  && _lw(addr + 0x58) == 0x30840004 ) { // FUN_00008900
    PATCH_LOG("0x%08X (0x%08X) -> BlowupVehiclesInPath()", FROMTEXTADDR(addr), addr);
    BlowupVehiclesInPath = (void*)(addr); //
    return true;
  }


  /// areas: multiplayer
  if ( !global_mp_parameters && _lw(addr + 0x10) == 0x2C850007 && _lw(addr + 0x1C) == 0x00042080 && _lw(addr - 0xC) == 0x00000000 ) { // 0x00171100
    /*******************************************************************
     *  0x00171100: 0x3C040038 '8..<' - lui        $a0, 0x38
     *  0x00171108: 0x2484D768 'h..$' - addiu      $a0, $a0, -10392
    *******************************************************************/
    global_mp_parameters = (_lh(addr) * 0x10000) + (int16)_lh(addr+0x8);
    PATCH_LOG("0x%08X (0x%08X) -> global_mp_parameters", FROMTEXTADDR(global_mp_parameters), global_mp_parameters); // DAT_0037d768

    /*******************************************************************
     *  0x00171134: 0x3C040035 '5..<' - lui        $a0, 0x35
     *  0x00171138: 0x8C846DF8 '.m..' - lw         $a0, 28152($a0)
    *******************************************************************/
    global_mp_1 = (_lh(addr+0x34) * 0x10000) + (int16)_lh(addr+0x38);
    PATCH_LOG("0x%08X (0x%08X) -> global_mp_1", FROMTEXTADDR(global_mp_1), global_mp_1); // DAT_00356df8


    return true;
  }



  /// IsPlayerOnAMission
  if( !IsPlayerOnAMission && _lw(addr + 0x20) == 0x14860003 && _lw(addr + 0x2C) == 0x34020001  ) { // FUN_001541f0 _CTheScripts_IsPlayerOnAMission
    PATCH_LOG("0x%08X (0x%08X) -> IsPlayerOnAMission()", FROMTEXTADDR(addr), addr);
    IsPlayerOnAMission = (void*)(addr); //

    /*******************************************************************
     *  0x001541F0: 0x3C040036 '6..<' - lui        $a0, 0x36
     *  0x001541F4: 0x8C84A48C '....' - lw         $a0, -23412($a0)
    *******************************************************************/
    global_OnAMissionFlag = (_lh(addr) * 0x10000) + (int16)_lh(addr+0x4);
    PATCH_LOG("0x%08X (0x%08X) -> global_OnAMissionFlag", FROMTEXTADDR(global_OnAMissionFlag), global_OnAMissionFlag); // DAT_0035a48c_OnAMissionFlag

    return true;
  }

  /// SetBridgeState
  if( !SetBridgeState && _lw(addr + 0x3C) == 0x3C06C3A5 && _lw(addr + 0x4) == 0x308400FF ) { // FUN_001615e4_SetBridgeState
    PATCH_LOG("0x%08X (0x%08X) -> SetBridgeState()", FROMTEXTADDR(addr), addr);
    SetBridgeState = (void*)(addr); //

    /*******************************************************************
     *  0x001615EC: 0x3C050036 '6..<' - lui        $a1, 0x36
     *  0x001615F8: 0xACA4A69C '....' - sw         $a0, -22884($a1)
    *******************************************************************/
    global_bridgeState = (_lh(addr+0x8) * 0x10000) + (int16)_lh(addr+0x14);
    PATCH_LOG("0x%08X (0x%08X) -> global_bridgeState", FROMTEXTADDR(global_bridgeState), global_bridgeState); // DAT_0035a69c_bridgeState

    return true;
  }


  /// globals VehicleName
  if ( !global_m_pVehicleName && _lw(addr - 0x14) == 0x34040004 && _lw(addr + 0x28) == 0x28850003 ) { // 0x00187400 (inside Draw())

    /*******************************************************************
     *  0x00187400: 0x3C040036 '6..<' - lui        $a0, 0x36
     *  0x00187404: 0x8C84A81C '....' - lw         $a0, -22500($a0)
    *******************************************************************/
    global_m_pVehicleName = (_lh(addr) * 0x10000) + (int16)_lh(addr+0x4);
    PATCH_LOG("0x%08X (0x%08X) -> global_m_pVehicleName", FROMTEXTADDR(global_m_pVehicleName), global_m_pVehicleName); // DAT_0035a81c_m_pVehicleName

    global_m_pVehicleNameToPrint = global_m_pVehicleName + 0x10;
    PATCH_LOG("0x%08X (0x%08X) -> global_m_pVehicleNameToPrint", FROMTEXTADDR(global_m_pVehicleNameToPrint), global_m_pVehicleNameToPrint); // DAT_0035a82c_m_pVehicleNameToPrint

    return true;
  }

  /// CalculateNewVelocity
  if( !UpdatePosition && _lw(addr + 0x4) == 0x8C850194  && _lw(addr + 0x10) == 0x30A40001 ) { // FUN_001a88c4_UpdatePosition
  //if( _lw(addr + 0x60) == 0x3C044334  && _lw(addr + 0x2C) == 0x00808025 ) { // FUN_001a8368_CalculateNewVelocity
    PATCH_LOG("0x%08X (0x%08X) -> UpdatePosition()", FROMTEXTADDR(addr), addr);
    HIJACK_FUNCTION(addr, UpdatePosition_patched, UpdatePosition); //
    return true;
  }


  /// weapon.dat (in DTZ but need to get globals from other location)
  /*************************************
   * ULUS-10041 v1.05 |
   * ULUS-10041 v3.00 | ok
   * ULES-00182 v1.00 |
   * ULES-00182 v2.00 |
   * ULES-00151 v1.05 |
   * ULES-00151 v2.00 |
   * ULES-00151 v3.00 |
   * ULES-00151 v4.00 |
   * ULJM-05255 v1.01 |
   * ULET-00361 v0.02 |
   * ULET-00362 v0.01 |
   * ULUX-80142 v0.02 |
   **************************************/
   if ( !ptr_weaponTable && _lw(addr + 0x18) == 0x10E00004 && _lw(addr + 0x4) == 0x000431C0 ) {  // FUN_0014997c
    /*******************************************************************
     *  0x0014998C: 0x3C050036 '6..<' - lui        $a1, 0x36
     *  0x00149990: 0x8CA5A660 '`...' - lw         $a1, -22944($a1)
    *******************************************************************/
    ptr_weaponTable = (_lh(addr+0x10) * 0x10000) + (int16)_lh(addr+0x14);
    PATCH_LOG("0x%08X (0x%08X) -> ptr_weaponTable", FROMTEXTADDR(ptr_weaponTable), ptr_weaponTable); // DAT_0035a660_weapon.dat

    var_weaponDATslots   = 37; // TODO: where to find?
    var_weaponDATslotsize = 0x70;

    return true;
  }


  /// DoHoverSuspensionRatios
  if( !DoHoverSuspensionRatios && _lw(addr + 0x60) == 0x84A40058  && (_lw(addr + 0xB8) == 0x34160000 || _lw(addr + 0xB8) == 0x34150000 /* JP version */) ) { // FUN_00009138
    PATCH_LOG("0x%08X (0x%08X) -> DoHoverSuspensionRatios()", FROMTEXTADDR(addr), addr);
    DoHoverSuspensionRatios = (void*)(addr); //
    return true;
  }

  #ifdef PREVIEW
  /// wind
  if ( !global_Wind && _lw(addr + 0x34) == 0x2A440015 && _lw(addr + 0x48) == 0x2A440014 ) { // 0x001307FC
  /*******************************************************************
     *  0x001307FC: 0x3C040036 '6..<' - lui        $a0, 0x36
     *  0x0013081C: 0xE490A1F8 '....' - swc1       $fpr16, -24072($a0)
    *******************************************************************/
    global_Wind = (_lh(addr) * 0x10000) + (int16)_lh(addr+0x20);
    PATCH_LOG("0x%08X (0x%08X) -> global_Wind", FROMTEXTADDR(global_Wind), global_Wind); // DAT_0035a1f8_Wind

    /*******************************************************************
     *  0x00130828: 0x3C040036 '6..<' - lui        $a0, 0x36
     *  0x0013082C: 0xE491A570 'p...' - swc1       $fpr17, -23184($a0)
    *******************************************************************/
    global_WindClipped = (_lh(addr+0x2C) * 0x10000) + (int16)_lh(addr+0x30);
    PATCH_LOG("0x%08X (0x%08X) -> global_WindClipped", FROMTEXTADDR(global_WindClipped), global_WindClipped); // DAT_0035a570_WindClipped
    /// nop out to stop game from setting it on its own (we take care of it in the cheat function)
  _sw(0x00000000, addr + 0x2c);
  _sw(0x00000000, addr + 0x30);

    return true;
  }
  #endif

  /// addr_randompedcheat
  if ( !addr_randompedcheat && _lw(addr - 0x14) == 0x2A04006D ) {  // 0x00290928
    /*******************************************************************
     *  0x00290928: 0x1211FFDF '....' - beq        $s0, $s1, loc_002908A8
    *******************************************************************/
    PATCH_LOG("0x%08X (0x%08X) -> addr_randompedcheat", FROMTEXTADDR(addr), addr);
    addr_randompedcheat = addr; // 0
    return true;
  }

  #ifdef SWIM
  /// swimming
  if( !FUN_000e7d70_CCam_IsTargetInWater && _lw(addr + 0x18) == 0x3C04C5BB && _lw(addr + 0x5C) == 0x3C04C5BB ) { // FUN_000e7d70_CCam_IsTargetInWater
    HIJACK_FUNCTION(addr, FUN_000e7d70_CCam_IsTargetInWater_patched, FUN_000e7d70_CCam_IsTargetInWater); // MAKE_DUMMY_FUNCTION(TEXTADDR(0xe7d70), 0);
    PATCH_LOG("0x%08X (0x%08X) -> CCam_IsTargetInWater", FROMTEXTADDR(addr), addr); //
    return true;
  }
  if( !FUN_00109dac_CWaterLevel_GetWaterLevel && _lw(addr + 0x0) == 0x3C064500 && _lw(addr + 0x2C) == 0x340A0080 ) { // FUN_00109dac_CWaterLevel_GetWaterLevel
    FUN_00109dac_CWaterLevel_GetWaterLevel = (void*)(addr); // needs to be called in "ProcessBuoyancy"
    PATCH_LOG("0x%08X (0x%08X) -> CWaterLevel_GetWaterLevel", FROMTEXTADDR(addr), addr); //
    return true;
  }
  if( !FUN_001a8d9c_CPed_ProcessBuoyancy && _lw(addr + 0x4) == 0x3C063F8C && _lw(addr + 0x44) == 0x34050037 ) { // FUN_001a8d9c_CPed_ProcessBuoyancy
    HIJACK_FUNCTION(addr, FUN_001a8d9c_CPed_ProcessBuoyancy_patched, FUN_001a8d9c_CPed_ProcessBuoyancy);
    PATCH_LOG("0x%08X (0x%08X) -> CPed_ProcessBuoyancy", FROMTEXTADDR(addr), addr); //
    return true;
  }
  #endif

  /**************************************
   * jal sceKernelMaxFreeMemSize
   **************************************
   * ULUS-10041 v1.05 | 0x002A0BF4 | OK!
   * ULUS-10041 v3.00 | 0x002A0B44 | OK!
   * ULES-00182 v1.00 | Unknown    | Not Tested
   * ULES-00182 v2.00 | 0x002A0A90 | OK!
   * ULES-00151 v1.05 | Unknown    | Not Tested
   * ULES-00151 v2.00 | Unknown    | Not Tested
   * ULES-00151 v3.00 | 0x002A0B44 | OK!
   * ULES-00151 v4.00 | Unknown    | Not Tested
   * ULJM-05255 v1.01 | Unknown    | Not Tested
   * ULET-00361 v0.02 | Unknown    | Not Tested
   * ULET-00362 v0.01 | Unknown    | Not Tested
   * ULUX-80142 v0.02 | Unknown    | Not Tested
   * ULUX-80146 v0.02 | 0x0027F7E8 | OK!
   **************************************/
  static uaddr jalSceKernelMaxFreeMemSizeInstruction = 0;
  if ( !jalSceKernelMaxFreeMemSizeInstruction && _lw(addr + 0x18) == 0x3C0400C0 && _lw(addr + 0x08) == 0x3C040160 && _lw(addr - 0xC) == 0x00022A82 )
  {
    /* Get jal instruction */
    jalSceKernelMaxFreeMemSizeInstruction = _lw(addr);

    PATCH_LOG("0x%08X (0x%08X) -> jal sceKernelMaxFreeMemSize", FROMTEXTADDR(addr), addr);
    PATCH_LOG("0x%08X (0x%08X) -> sceKernelMaxFreeMemSize Addr", FROMTEXTADDR(REV_JAL(addr)), REV_JAL(addr));

    /* Allow me (@daniemun) to explain what I'm doing here:
     *  We're basically re-running a search through memory again and looking for 'jal sceKernelMaxFreeMemSize' instructions and patching those.
     *  Why not simply patch sceKernelMaxFreeMemSize then?
     *  Because Adrenaline / Epinephrine actually hooks sceKernelMaxFreeMemSize later on and overwrites our patch:
     *  https://github.com/isage/Adrenaline/blob/55f202ac1830c960ac789c4a08422e50fb47d0f8/cef/core/systemctrl/src/game_patch.c#L318
     *  So, this is the most reliable way I could thought of doing this.
     * There's another way we could implement this:
     *  Grab the first sceKernelMaxFreeMemSize on the binary, and for later ones patch them (so no need to re-run a whole search through memory).
     *  Problem is ULUX-80146, where that first sceKernelMaxFreeMemSize call is done in a different "zone" of text. (as the function where it's inserted has more logs)
     *  So it's harder to reliably find it by checking address offsets (you would need another if statement most likely)
     *
     * Anyways, I'm not a big fan of this implementation, if anyone has suggestions to improve this, lemme know ;)
     */
    for( uaddr offset = 0; offset < GameManager.modInfo.TextSize; offset += sizeof(uaddr) )
    {
      uaddr curr_addr = TEXTADDR(offset);
      if ( _lw(curr_addr) == jalSceKernelMaxFreeMemSizeInstruction ) MAKE_CALL(curr_addr, sceKernelMaxFreeMemSize_patched);
    }

    return true;
  }

  /**************************************
   * CHud::DrawHealthBar
   **************************************
   * ULUS-10041 v1.05 | Unknown    | Not Tested
   * ULUS-10041 v3.00 | 0x001830BC | OK!
   * ULES-00182 v1.00 | Unknown    | Not Tested
   * ULES-00182 v2.00 | Unknown    | Not Tested
   * ULES-00151 v1.05 | Unknown    | Not Tested
   * ULES-00151 v2.00 | Unknown    | Not Tested
   * ULES-00151 v3.00 | Unknown    | Not Tested
   * ULES-00151 v4.00 | Unknown    | Not Tested
   * ULJM-05255 v1.01 | Unknown    | Not Tested
   * ULET-00361 v0.02 | Unknown    | Not Tested
   * ULET-00362 v0.01 | Unknown    | Not Tested
   * ULUX-80142 v0.02 | Unknown    | Not Tested
   * ULUX-80146 v0.02 | Unknown    | Not Tested
   **************************************/
  if ( _lw(addr + 0x98) == 0xC4ED04B8 )
  {
    if ( GameManager.IsJapanese() ) addr += 0x4; // lazy but whatever...
    PATCH_LOG("0x%08X (0x%08X) -> CHud::DrawHealthBar", FROMTEXTADDR(addr), addr);
    HIJACK_FUNCTION(addr, CHud_DrawHealthBar_LCS_Patched, CHud_DrawHealthBar_LCS);
    return true;
  }

  /**************************************
   * CHud::DrawArmourBar
   **************************************
   * ULUS-10041 v1.05 | Unknown    | Not Tested
   * ULUS-10041 v3.00 | 0x00183568 | OK!
   * ULES-00182 v1.00 | Unknown    | Not Tested
   * ULES-00182 v2.00 | Unknown    | Not Tested
   * ULES-00151 v1.05 | Unknown    | Not Tested
   * ULES-00151 v2.00 | Unknown    | Not Tested
   * ULES-00151 v3.00 | Unknown    | Not Tested
   * ULES-00151 v4.00 | Unknown    | Not Tested
   * ULJM-05255 v1.01 | Unknown    | Not Tested
   * ULET-00361 v0.02 | Unknown    | Not Tested
   * ULET-00362 v0.01 | Unknown    | Not Tested
   * ULUX-80142 v0.02 | Unknown    | Not Tested
   * ULUX-80146 v0.02 | Unknown    | Not Tested
   **************************************/
  if ( _lw(addr + 0x98) == 0xC4ED04BC )
  {
    if ( GameManager.IsJapanese() ) addr += 0x4; // lazy but whatever...
    PATCH_LOG("0x%08X (0x%08X) -> CHud::DrawArmourBar", FROMTEXTADDR(addr), addr);
    HIJACK_FUNCTION(addr, CHud_DrawArmourBar_LCS_Patched, CHud_DrawArmourBar_LCS);
    return true;
  }

  return false;
}


/*
void (*FUN_test)();
void FUN_test_patched() {

  /// TEXT
  CRGBA textcolor = WHITE;
  ResetFontStyling();
  SetFontStyle(1);
  SetColor(&textcolor);
  //SetScale_VCS(0.6f); // crashes when fontscale[i] and with different scales
  SetTextOriginPoint(0x0); // top left
  wchar_t wbuf[128];
  AsciiToUnicode("Hello World! Lorem Ipsum", wbuf);
  PrintString_VCS(wbuf, (int)25.0f, (int)80.0f);


  /// BOX
  CRGBA color = CHDVC_MAGENTA;
  float coordinates[4];
  float *ptr_coords = (float *)SetBoxCoords(50.0f, 20.0f, 400.0f, 100.0f, coordinates);
  DrawRect(ptr_coords, &color, 0x1);

  /// TEXT 2
  CRGBA textcolor2 = CHDVC_ORANGE;
  ResetFontStyling();
  SetFontStyle(1);
  SetColor(&textcolor2);
  //SetScale_VCS(0.6f); // crashes when fontscale[i] and with different scales
  SetTextOriginPoint(0x0); // top left
  wchar_t wbuf2[128];
  AsciiToUnicode("osidjv pijdf iojhs0iopsf", wbuf2);
  PrintString_VCS(wbuf2, (int)25.0f, (int)40.0f);

  /// BOX 2
  CRGBA color2 = WHITE;
  float coordinates2[4];
  float *ptr_coords2 = (float *)SetBoxCoords(100.0f, 50.0f, 350.0f, 130.0f, coordinates2);
  DrawRect(ptr_coords2, &color2, 0x1);

  FUN_test();
} */


void (*testfuncv)(int a, int b);
void testfuncv_patched(int a, int b) {
  //drawStringNoT(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, 20.0f, 20.0f, RED, "z = %.2f, xstick = %.2f, ystick = %.2f", test[0], xstick, ystick);

  DEBUG_LOG("a: 0x%08X, b: 0x%08X", a, b);
}

bool PatchVCS(uaddr addr) { // Vice City Stories
  #ifdef PREVIEW
  if( patchonce ) { // FOR TESTING ONLY
    /// fullscreen loading bar size (Like LCS) ///////
    // Write(byte, TEXTADDR(0x13168c) + 0x00, 0xD2 );
    // Write(byte, TEXTADDR(0x13168c) + 0x01, 0x43 );
    // Write(byte, TEXTADDR(0x131620) + 0x00, 0xE1 );
    // Write(byte, TEXTADDR(0x13158c) + 0x00, 0xE1 );
    // Write(byte, TEXTADDR(0x1314f0) + 0x00, 0xE3 );

    /// deactivate vehicle speed motion blur
    //MAKE_DUMMY_FUNCTION(TEXTADDR(0x021a6c0), 0);

    /// change Police-heli (0x113 = Hunter, 0 = disabled)
    //Write(uint16, TEXTADDR(0x02D4100), 0x113); // request model - addr_policechaseheli_1
    //Write(uint16, TEXTADDR(0x01ed254), 0x113); // check model
    //Write(uint16, TEXTADDR(0x01ed68c), 0x113); // call constructor

    /// drive on water
    //FUN_00009138_CAutomobile_DoHoverSuspensionRatios = (void*)(TEXTADDR(0x2f358));  //drive on water (without hover wheels!) -- call with pcar obj


  // // Samples // // // // // // // // // // // // // // // // // // // // // // // // //

    //FUN_002cf610 = (void*)(TEXTADDR(0x2cf610));
    //testfunc3 = (void*)(TEXTADDR(0x1a71f0));


    //testfunc = (void*)(TEXTADDR(0x131490));
    //TankControl = (void*)(TEXTADDR(0x02eb18));
    //HIJACK_FUNCTION(TEXTADDR(0x115cd8), testfunc_patched, testfunc);

    //_sw(0x00000000, addr_neverFallOffBike_rollback);

    //_sw(0x460d603e, TEXTADDR(0x1674c0)); // c.le.s f12,f13
    //ClearICache(TEXTADDR(0x1674c0));


  // // Test Area // // // // // // // // // // // // // // // // // // // // // // // // //

    //MAKE_DUMMY_FUNCTION(TEXTADDR(0x08c5f0), 0);



  // // // // // // // // // // // // // // // // // // // // // // // // // // //

    PATCH_LOG("patchonce() VCS ran!");
    patchonce = false;
  }
  #endif


  /// /// /// ULTRA CRITICAL ///  ///  ///  ///  ///  ///  ///  ///  ///  ///  ///  ///  ///  ///  ///  ///  ///  ///  ///  ///  ///  ///  ///

  /// cWorldStream_Render
  /*************************************
   * ULUS-10160 v1.01 |
   * ULUS-10160 v1.02 |
   * ULUS-10160 v1.03 | 0x00154D28
   * ULES-00502 v1.02 |
   * ULES-00503 v1.02 |
   * ULJM-05297 v1.01 |
   * ULET-00417 v0.06 | 0x0014DCBC
   * ULET-00417 v0.07 |
   **************************************/
  if( !cWorldStream_Render && _lw(addr + 0x84) == 0x3C043F80 && _lw(addr + 0x70) == 0x3C043D4C  ) {
    PATCH_LOG("[0] 0x%08X (0x%08X) --> cWorldStream_Render()", FROMTEXTADDR(addr), addr);
    HIJACK_FUNCTION(addr, cWorldStream_Render_Patched, cWorldStream_Render); // 0x00154D28
    return true;
  }

  /// for stopMenu(); [in pause menu]
  /*************************************
   * ULUS-10160 v1.03 | 0x002C22A0 | OK!
   * ULES-00502 v1.02 |  |
   * ULES-00503 v1.02 |  |
   * ULJM-05297 v1.01 |  |
   * ULET-00417 v0.06 | 0x0031C168 | OK!
   **************************************/
  if( !FUN_002c22a0 && _lw(addr + 0x8) == 0x00808025  && _lw(addr + 0x1C) == 0x00000000 && _lw(addr + 0x3C) == 0x308400FF ) {
    PATCH_LOG("[0] 0x%08X (0x%08X) --> FUN_002c22a0()", FROMTEXTADDR(addr), addr);
    HIJACK_FUNCTION(addr, FUN_002c22a0_patched, FUN_002c22a0); //
    return true;
  }

  /// disable Button Input --> same as LCS
  /*************************************
   * ULUS-10160 v1.03 | 0x0018A288 | OK!
   * ULES-00502 v1.02 |  |
   * ULES-00503 v1.02 |  |
   * ULJM-05297 v1.01 |  |
   * ULET-00417 v0.06 | 0x0018A8D8 | OK!
   **************************************/
  if( !CPad_Update && _lw(addr + 0x8) == 0x00808025 && _lw(addr + 0x14) == 0x26050034 ) {
    PATCH_LOG("[0] 0x%08X (0x%08X) --> CPad::Update()", FROMTEXTADDR(addr), addr);
    HIJACK_FUNCTION(addr, CPad_UpdatePatched, CPad_Update); // 0x0018A288
    return true;
  }

  /// for FPS calculation
  /*************************************
   * ULUS-10160 v1.03 | 0x002030D4 | OK!
   * ULES-00502 v1.02 |  |
   * ULES-00503 v1.02 |  |
   * ULJM-05297 v1.01 |  |
   * ULET-00417 v0.06 | 0x001FFE00 | OK!
   **************************************/
//if( _lw(addr - 0xC) == 0x1000FFF7 && _lw(addr + 0x4) == 0x00000000 && _lw(addr + 0x8) == 0x27A60010 && _lw(addr + 0x10) == 0x00602825 && _lw(addr + 0x1C) == 0x8FA40014 ) { // 0x002030D4
  if ( !addr_fpsCap && _lw(addr + 0x6C) == 0x34040006 && _lw(addr - 0x20) == 0x2C840002 ) { // 0x002030D4
    PATCH_LOG("0x%08X (0x%08X) -> addr_fpsCap", FROMTEXTADDR(addr-0x20), addr-0x20);
    addr_fpsCap = addr-0x20; // 0x002030B4

    PATCH_LOG("[0] 0x%08X (0x%08X) --> sceKernelGetSystemTimeWide()", FROMTEXTADDR(addr), addr);
    MAKE_CALL(addr, sceKernelGetSystemTimeWidePatched); // 0x002030D4

    return true;
  }


  /// /// /// CRITICAL ///  ///  ///  ///  ///  (checked in sceKernelGetSystemTimeWidePatched) ///  ///  ///  ///  ///  ///  ///  ///  ///  ///  ///  ///  ///  ///  ///  ///  ///  ///

  /// pplayer function
  /*************************************
   * ULUS-10160 v1.03 | 0x0015C424 | OK!
   * ULES-00502 v1.02 |  |
   * ULES-00503 v1.02 |  |
   * ULJM-05297 v1.01 |  |
   * ULET-00417 v0.06 | 0x00153DD8 | OK!
   * ULUS-10160 v1.01 | 0x00144a10 | OK!
   **************************************/
  if( !GetPPLAYER && _lw(addr + 0x8) == 0x00043200 && _lw(addr + 0x18) == 0x00C42021 && _lw(addr + 0x28) == 0x8C820000 ) {  // 0x0015c424
    PATCH_LOG("[1] 0x%08X (0x%08X) --> GetPPLAYER()", FROMTEXTADDR(addr), addr);
    GetPPLAYER = (void*)(addr); // get pplayer
    return true;
  }

  /// pcar function
  /*************************************
   * ULUS-10160 v1.03 | 0x0015C2C8 | OK!
   * ULES-00502 v1.02 | 0x0015C600 | OK!
   * ULES-00503 v1.02 | 0x0015C4C8 | OK!
   * ULJM-05297 v1.01 |  |
   * ULET-00417 v0.06 | 0x00153C7C | OK!
   * ULUS-10160 v1.01 | 0x00144920 | OK!
   **************************************/
  if( !GetPCAR && ((_lw(addr + 0x1C) == 0x00042140 && _lw(addr + 0x8) == 0x00842821 && _lw(addr + 0x38) == 0x00000000) ||  // 0x0015C2C8
      (_lw(addr + 0x10) == 0x00042140 && _lw(addr + 0x4) == 0x00842821 && _lw(addr - 0xC) == 0x24820140)) ) {  // ULUS v1.01
    PATCH_LOG("[1] 0x%08X (0x%08X) --> GetPCAR()", FROMTEXTADDR(addr), addr);
    GetPCAR = (void*)(addr); // get pcar
    return true;
  }

  /// global gametimer
  /*************************************
   * ULUS-10160 v1.03 | 0x00026BB8 | OK!
   * ULES-00502 v1.02 |  |
   * ULES-00503 v1.02 |  |
   * ULJM-05297 v1.01 |  |
   * ULET-00417 v0.06 | 0x0002F9AC | OK!
   **************************************/
  if ( !global_gametimer && _lw(addr + 0xC) == 0x00A6202B && _lw(addr - 0x20) == 0x03E00008 && _lw(addr + 0x50) == 0x00000000 ) {
    /*******************************************************************
     *  0x00026BB8: 0x8F851DEC '....' - lw         $a1, 7660($gp)
    *******************************************************************/

    bool jp = GameManager.IsJapanese();

    global_gametimer = (int16) _lh(addr); // WITHOUT GP!!
    PATCH_LOG("[1] 0x%08X --> global_gametimer", global_gametimer); // 0x1DEC

    global_timescale = global_gametimer + (jp ? 0x30 : 0xC);
    return true;
  }

  /// global_currentisland & global_systemlanguage [this function sets lots of globals -> weather, clock, cheatsused, gamespeed]
  /*************************************
   * ULUS-10160 v1.03 |  |
   * ULES-00502 v1.02 |  |
   * ULES-00503 v1.02 |  |
   * ULJM-05297 v1.01 |  |
   * ULET-00417 v0.06 |  |
   **************************************/
  if ( !global_currentisland && _lw(addr + 0x4c) == 0xAE040014  &&  _lw(addr + 0x1A8) == 0xA2040074 ) {
    /*******************************************************************
     *  0x002B2660: 0x8F851DE4 '....' - lw         $a1, 7652($gp)
    *******************************************************************/
    global_currentisland = (int16) _lh(addr+0xC); // WITHOUT GP!!
    PATCH_LOG("[1] 0x%08X --> global_currentisland", global_currentisland); // uGp00001de4

    /*******************************************************************
     *  0x002B2694: 0x8F841EBC '....' - lw         $a0, 7868($gp)
    *******************************************************************/
    global_systemlanguage = (int16) _lh(addr+0x40); // WITHOUT GP!!
    PATCH_LOG("[1] 0x%08X --> global_systemlanguage", global_systemlanguage); // uGp00001EBC

    HIJACK_FUNCTION(addr, FUN_000B0A18_Patched, FUN_000B0A18);

    return true;
  }

  /// globals pointers to objects
  if ( !ptr_pedestriansobj && _lw(addr + 0x88) == 0x340501DB && _lw(addr + 0x5C) == 0x34050028 && _lw(addr + 0x30) == 0x34050046 ) {
    /*******************************************************************
     *  0x0018C1C8: 0xAF90C198 '....' - sw         $s0, -15976($gp)
    *******************************************************************/
    ptr_pedestriansobj = (int16)_lh(addr+0x38); // WITHOUT GP!!
    PATCH_LOG("0x%08X --> ptr_pedestriansobj", ptr_pedestriansobj); // puGpffffc198

    /*******************************************************************
     *  0x0018C1F4: 0xAF90C19C '....' - sw         $s0, -15972($gp)
    *******************************************************************/
    ptr_vehiclesobj = (int16)_lh(addr+0x64); //WITHOUT GP!!
    PATCH_LOG("0x%08X --> ptr_vehiclesobj", ptr_vehiclesobj); // puGpffffc19c

    /*******************************************************************
     *  0x0018C220: 0xAF90C1A8 '....' - sw         $s0, -15960($gp)
    *******************************************************************/
    ptr_worldobj =  (int16)_lh(addr+0x90); // WITHOUT GP!!
    PATCH_LOG("0x%08X --> ptr_worldobj", ptr_worldobj); // puGpffffc1a8

    /*******************************************************************
     *  0x0018C24C: 0xAF90C1AC '....' - sw         $s0, -15956($gp)
    *******************************************************************/
    ptr_businessobj =  (int16)_lh(addr+0xBC); // WITHOUT GP!!
    PATCH_LOG("0x%08X --> ptr_businessobj", ptr_businessobj); // puGpffffc1ac

    /*******************************************************************
     *  0x0018C278: 0xAF91C1B4 '....' - sw         $s1, -15948($gp)
    *******************************************************************/
    ptr_audioscriptobj = (int16)_lh(addr+0xE8); // WITHOUT GP!!
    PATCH_LOG("0x%08X --> ptr_audioscriptobj", ptr_audioscriptobj); // puGpffffc1b4

    var_bsnobjsize = 0x160; // TODO: from where?

    return true;
  }
  /// add-on objects' sizes)
  if ( !var_pedobjsize && _lw(addr + 0xD4) == 0x2495FFFF && _lw(addr + 0xFC) == 0x02A4202A && _lw(addr + 0x190) == 0x02408825 ) {
    /*******************************************************************
     * 0x0008F5C8: 0x24040D10 '...$' - li         $a0, 3344
    *******************************************************************/
    var_pedobjsize = (int16)_lh(addr+0x3C); // 0xD10
    PATCH_LOG("var_pedobjsize = 0x%X", var_pedobjsize); //

    /*******************************************************************
     * 0x0008F708: 0x2673F7E0 '..s&' - addiu      $s3, $s3, -2080
    *******************************************************************/
    var_vehobjsize = 0x10000 - _lh(addr+0x17C); // 0x820
    PATCH_LOG("var_vehobjsize = 0x%X", var_vehobjsize); //

    /*******************************************************************
     * 0x0008F7A0: 0x2694FDE0 '...&' - addiu      $s4, $s4, -544
    *******************************************************************/
    var_wldobjsize = 0x10000 - _lh(addr+0x214); // 0x220
    PATCH_LOG("var_wldobjsize = 0x%X", var_wldobjsize); //

    return true;
  }



  /// /// /// FOR CHEATS ///  ///  ///  ///  ///  ///  ///  ///  ///  ///  ///  ///  ///  ///  ///  ///  ///  ///  ///  ///  ///  ///  ///

  /// skip intro movies --> (JP version black screen after patch)
  if ( !addr_skipIntroMovie && _lw(addr - 0x30) == 0x34050003 && _lw(addr + 0x4) == 0x34040001 && _lw(addr + 0x8) == 0xAFBF0000 ) { // JP version black screen after patch (0x08804000 + 0x001C7DD4)
    PATCH_LOG("0x%08X (0x%08X) -> addr_skipIntroMovie", FROMTEXTADDR(addr), addr);
    addr_skipIntroMovie = addr; // 0x001309A8
    return true;
  }

  /// never fall off bike.. when rolling backwards
  if ( !addr_neverFallOffBike_rollback && _lw(addr-0xC) == 0x3405002F && _lw(addr + 0x4) == 0x00004025 && _lw(addr - 0x28) == 0x3C04BF00 && _lw(addr - 0x68) == 0x00000000 ) {
    PATCH_LOG("0x%08X (0x%08X) -> addr_neverFallOffBike_rollback", FROMTEXTADDR(addr), addr);
    addr_neverFallOffBike_rollback = addr; // 0x000EBE8C - nop out function call
    return true;
  }

  /// never fall off bike.. when hitting object
  if ( !addr_neverFallOffBike_hitobj && _lw(addr - 0x54) == 0x00409025 && (_lw(addr + 0x1C) == 0x2404FFF6 || _lw(addr + 0x14) == 0x2404FFF6 ) ) { // 0x002614D4
    /*******************************************************************
     *  0x002614D4: 0x0C0C0345 'E...' - jal        sub_00300D14
    *******************************************************************/
    PATCH_LOG("0x%08X (0x%08X) -> addr_neverFallOffBike_hitobj", FROMTEXTADDR(addr), addr);
    addr_neverFallOffBike_hitobj = addr; // 0x002614D4 - nop out function call
    return true;
  }


  /// world gravity
  if ( !addr_worldgravity && _lw(addr - 0x10) == 0x30A50002 && _lw(addr) == 0x3C053C03 && _lw(addr + 0x4) == 0x34A5126F ) {
    PATCH_LOG("0x%08X (0x%08X) -> addr_worldgravity", FROMTEXTADDR(addr), addr);
    addr_worldgravity = addr; // 0x00263690
    return true;
  }

  /// set weather function
  if( !CWeather_ForceWeather && _lw(addr - 0x10) == 0x03E00008 && _lw(addr - 0x8) == 0x03E00008 && _lw(addr+0x8) == 0x03E00008 && _lw(addr+0x10) == 0x2404FFFF && _lw(addr+0x14) == 0x03E00008 ) {
    PATCH_LOG("0x%08X (0x%08X) -> CWeather_ForceWeather(), CWeather_ForceWeatherNow(), CWeather_ReleaseWeather()", FROMTEXTADDR(addr), addr);
    CWeather_ForceWeather = (void*)(addr-0x8);  // 0x2F74E0
    CWeather_ForceWeatherNow  = (void*)(addr);      // 0x2F74E8
    CWeather_ReleaseWeather = (void*)(addr+0x10); // 0x2F74F8
    /*******************************************************************
     *  0x002F74EC: 0xA7842098 '. ..' - sh         $a0, 8344($gp)
    *******************************************************************/
    global_weather = (int16)_lh(addr + 0x4); // WITHOUT GP!! (only to READ current weather)
    PATCH_LOG("0x%08X -> global_weather", global_weather); //0x2098
    return true;
  }

  /// global settings toggle (special! there should be an address at gp+global_displaysettings -> addr there + 0x13 is toggle radar
  if ( !global_displaysettings && _lw(addr - 0x4c) == 0x34050001 &&  _lw(addr + 0x8) == 0x14800004 && _lw(addr) == _lw(addr+0x18) ) {  // 0x001B679C
    /*******************************************************************
     *  0x001B6798: 0x00000000 '....' - nop
     *  0x001B679C: 0x8F8416F4 '....' - lw         $a0, 5876($gp)
     *  0x001B67A4: 0x14800004 '....' - bnez       $a0, loc_001B67B8
     *  0x001B67B0: 0x00000000 '....' - nop
    *******************************************************************/
    global_displaysettings = (int16)_lh(addr); //WITHOUT GP!!
    PATCH_LOG("0x%08X -> global_displaysettings", global_displaysettings); //16F4
    return true;
  }


  /// traffic & ped density multiplier value(s)
  if ( !global_trafficdensity && _lw(addr - 0x4) == 0x2412FFFF && _lw(addr + 0x4) == 0x00A08825 && _lw(addr + 0x2C) == 0x00000000  ) {
    /*******************************************************************
     *  0x00060E30: 0xE7941538 '8...' - swc1       $fpr20, 5432($gp)
    *******************************************************************/
    global_trafficdensity = (int16)_lh(addr); // WITHOUT GP!!
    PATCH_LOG("0x%08X -> global_trafficdensity", global_trafficdensity); // 0x1538

    /*******************************************************************
     *  0x00060E24: 0xE794D1C4 '....' - swc1       $fpr20, -11836($gp)
    *******************************************************************/
    global_peddensity = (int16)_lh(addr-0xC); // WITHOUT GP!!
    PATCH_LOG("0x%08X -> global_peddensity", global_peddensity); // 0xFFFFD1C4

    return true;
  }




  /// global max health & armor multiplier
  if ( !global_maxarmormult && _lw(addr - 0x2C) == 0x10000027 && _lw(addr - 0x8) == 0x00000000 && _lw(addr + 0x10) == 0x10000002 &&  _lw(addr + 0x3C) == 0x02002025 ) {
    /*******************************************************************
     *  0x003003F8: 0x3C04003E '>..<' - lui        $a0, 0x3E
     *  0x003003FC: 0x2484A4B0 '...$' - addiu      $a0, $a0, -23376
     *  0x00300400: 0x90840151 'Q...' - lbu        $a0, 337($a0)
    *******************************************************************/
    global_maxarmormult = (_lh(addr) * 0x10000) + (int16)_lh(addr+0x4) + _lh(addr+0x8); // actual address!
    PATCH_LOG("0x%08X (0x%08X) -> global_maxarmormult", FROMTEXTADDR(global_maxarmormult), global_maxarmormult); // 0x3DA601

    /*******************************************************************
     *  0x003003A0: 0x3C04003E '>..<' - lui        $a0, 0x3E
     *  0x003003A4: 0x2484A4B0 '...$' - addiu      $a0, $a0, -23376
     *  0x003003A8: 0x90840150 'P...' - lbu        $a0, 336($a0)
    *******************************************************************/
    global_maxhealthmult = (_lh(addr-0x58) * 0x10000) + (int16)_lh(addr-0x54) + _lh(addr-0x50); // actual address!
    PATCH_LOG("0x%08X (0x%08X) -> global_maxhealthmult", FROMTEXTADDR(global_maxhealthmult), global_maxhealthmult); // 0x3DA600

    return true;
  }


  /// global never get tired from sprinting & Multiplayer bool
  /*************************************
   * ULUS-10160 v1.03 | 0x001447A0 | OK!
   * ULES-00502 v1.02 |
   * ULES-00503 v1.02 |
   * ULJM-05297 v1.01 |
   * ULET-00417 v0.06 | 0x0013D734 | OK!
   **************************************/
  if ( !global_ismultiplayer && _lw(addr + 0x24) == 0x3C05C2C8 && _lw(addr + 0x80) == 0x3C053F00 && _lw(addr + 0xA4) == 0x3C0543FA ) { // 0x001447A0 (in FUN_001447a0)
    /*******************************************************************
     *  0x001447A0: 0x9385E458 'X...' - lbu        $a1, -7080($gp)
    *******************************************************************/
    global_ismultiplayer = (int16)_lh(addr); // WITHOUT GP!!
    PATCH_LOG("[1] 0x%08X -> global_ismultiplayer", global_ismultiplayer); // cGpffffe458

    /*******************************************************************
     *  0x001447F0: 0x3C06003E '>..<' - lui        $a2, 0x3E
     *  0x001447F4: 0x00E52821 '!(..' - addu       $a1, $a3, $a1
     *  0x001447F8: 0x24C6A4B0 '...$' - addiu      $a2, $a2, -23376
     *  0x001447FC: 0x00A62821 '!(..' - addu       $a1, $a1, $a2
     *  0x00144800: 0x90A5014D 'M...' - lbu        $a1, 333($a1)
    *******************************************************************/
    global_unlimtedsprint = (_lh(addr+0x50) * 0x10000) + (int16)_lh(addr+0x58) + _lh(addr+0x60); // actual address!
    global_unlimtedswim = global_unlimtedsprint-1; // Yes, it is always 1 byte behind unlimited_sprinting bool
    global_fireproof = global_unlimtedsprint + 0x2; // Only 2 bytes in front!
    PATCH_LOG("0x%08X (0x%08X) -> global_unlimtedsprint", FROMTEXTADDR(global_unlimtedsprint), global_unlimtedsprint); // DAT_003da5fd_playerNeverGetsTired

    return true;
  }

  /// SetWantedLevel function
  if( !SetWantedLevel && _lw(addr + 0x84) == 0x3405000C && _lw(addr - 0x6C) == 0x34020001 ) { // 0x00143470
    SetWantedLevel = (void*)(addr);
    PATCH_LOG("0x%08X (0x%08X) -> SetWantedLevel()", FROMTEXTADDR(addr), addr);

    return true;
  }
  /// SetMaxWantedLevel function + global
  if( !SetMaxWantedLevel && _lw(addr + 0xC) == 0x2C850007 && _lw(addr + 0x88) == 0x34040005 ) { // 0x002afe3c

    SetMaxWantedLevel = (void*)(addr);
    PATCH_LOG("0x%08X (0x%08X) -> SetMaxWantedLevel()", FROMTEXTADDR(addr), addr);

    /*******************************************************************
     *  0x002AFE78: 0xAF84F6E8 '....' - sw         $a0, -2328($gp)
    *******************************************************************/
    global_maxwantedlevel = (int16)_lh(addr+0x3C); // WITHOUT GP!!
    PATCH_LOG("0x%08X -> global_maxwantedlevel", global_maxwantedlevel); // uGpfffff6e8

    return true;
  }


  /*** global_clockmultiplier *****************
  * ULUS US  - 0x0013D91C
  * ULUS EU  - 0x001352DC
  * ULUS GER -
  * ULJM JP  - 0x00049AB8
  * ULET 006 -
  *
  * Note:  */
  /*************************************
   * ULUS-10160 v1.03 | 0x0013D91C
   * ULES-00502 v1.02 |
   * ULES-00503 v1.02 |
   * ULJM-05297 v1.01 | 0x00049AB8
   * ULET-00417 v0.06 |
   **************************************/
  //if( _lw(addr + 0x8) == 0x3404000C && _lw(addr + 0x18) == 0x3C043F80 && _lw(addr + 0x20) == 0x44846000 && _lw(addr + 0x50) == 0x00000000  ) { // 0x0013D91C
  if ( !global_clockmultiplier && ((_lw(addr - 0x3C) == 0x3C0242C8 && _lw(addr - 0x30) == 0x34050006 && _lw(addr + 0x8) == 0x3404000C) ||  // 0x0013D91C
      (_lw(addr - 0x80) == 0x3C0242C8 && _lw(addr - 0x74) == 0x34050006 && _lw(addr + 0x8) == 0x3404000C) || // ULUS v1.01 - 0x00130590
      (_lw(addr - 0x40) == 0x27848DEC && _lw(addr - 0x3C) == 0x8F8416AC && _lw(addr - 0x38) == 0x54800005) ) ) { // ULJM-05297 - 0x00049AB8
    /*******************************************************************
     *  0x0013D91C: 0xAF841DDC '....' - sw         $a0, 7644($gp)
    *******************************************************************/
    global_clockmultiplier = (int16)_lh(addr); // WITHOUT GP!!
    PATCH_LOG("0x%08X -> global_clockmultiplier", global_clockmultiplier); // uGp00001ddc
    return true;
  }

  /// globals cheat used boolean & counter
  if ( !global_cheatusedcounter && _lw(addr - 0x4) == 0x34040168 && _lw(addr - 0x1C) == 0x3404015D && _lw(addr - 0x5C) == 0x00402025 ) {
    /*******************************************************************
     *
    *******************************************************************/
    global_cheatusedcounter = (int16)_lh(addr); // WITHOUT GP!!
    PATCH_LOG("0x%08X -> global_cheatusedcounter", global_cheatusedcounter); // iGp00002448

    /*******************************************************************
     *
    *******************************************************************/
    global_cheatusedboolean = (int16)_lh(addr+0x4); // WITHOUT GP!!
    PATCH_LOG("0x%08X -> global_cheatusedboolean", global_cheatusedboolean); // uGpffffc0fe

    return true;
  }


  /// global_freezegame and global_hudincutscene
  if ( !global_freezegame && _lw(addr + 0xB8) == 0x340500CF && _lw(addr - 0x1C) == 0x00808025 ) {
    /*******************************************************************
     *  0x00086CA8: 0x938420A8 '. ..' - lbu        $a0, 8360($gp)
    *******************************************************************/
    global_freezegame = (int16)_lh(addr); // WITHOUT GP!!
    PATCH_LOG("0x%08X -> global_freezegame", global_freezegame); // 0x20A8

    /*******************************************************************
     *  0x00086CB8: 0x3C04003C '<..<' - lui        $a0, 0x3C
     *  0x00086CBC: 0x24843E30 '0>.$' - addiu      $a0, $a0, 15920
     *  0x00086CC0: 0x90840804 '....' - lbu        $a0, 2052($a0)
    *******************************************************************/
    global_hudincutscene = (_lh(addr+0x10) * 0x10000) + (int16)_lh(addr+0x14) + (int16)_lh(addr+0x18); // actual address!
    PATCH_LOG("0x%08X (0x%08X) -> global_hudincutscene", FROMTEXTADDR(global_hudincutscene), global_hudincutscene); // DAT_003c4634

    return true;
  }



  /// global for helpbox (special! there should be an address at gp+global_helpbox -> addr there + x
  if ( !global_helpbox && _lw(addr + 0x80) == 0x3404014B && _lw(addr + 0x258) == 0x34040168 ) { // 0x00184E28
    /**** from cheat give weapons 1 ***********************************
     * 0x00184E28: 0x8F8416D8 '....' - lw         $a0, 5848($gp)
    *******************************************************************/
    global_helpbox = (int16)_lh(addr); // WITHOUT GP!!
    PATCH_LOG("0x%08X -> global_helpbox", global_helpbox); // iGp000016d8

    return true;
  }

  /// global camera stuff (inside "FUN_002bfe5c_Load_GTA_VCDat")
  if ( !global_camera && _lw(addr + 0xC8) == 0x34150000 && _lw(addr + 0x16C) == 0x00003025 ) {
    /*******************************************************************
     *  0x002BFEE4: 0x3C10003C '<..<' - lui        $s0, 0x3C
     *  0x002BFEE8: 0x26103E30 '0>.&' - addiu      $s0, $s0, 15920
    *******************************************************************/
    global_camera = (_lh(addr) * 0x10000) + (int16)_lh(addr+0x4); // actual address!
    PATCH_LOG("0x%08X (0x%08X) -> global_camera", FROMTEXTADDR(global_camera), global_camera); // DAT_003C3E30

    return true;
  }


  /** UNCENSOR GERMAN/JAPANESE VERSION **************** https://www.eg.bucknell.edu/~csci320/mips_web/ ********************************
  *
  * If the flag is set to 0x0 like in the German/Japanese version it will have the following effects on the gameplay:
  * - player can't kick peds on ground
  * - no head exploading with sniper when headshot
  * - dead peds don't bleed
  * - dead peds don't drop money
  * - no bloody tire tracks
  * - no bonecracking sound when running over peds
  * - people wasted stat missing in stats menu
  *
  ****************************************************************************************************************************/
  if( _lw(addr+0x54) == 0x34120002 && _lw(addr+0xA0) == 0x34040008 && (_lw(addr+0x180) == 0x28850004 || /* JP */ _lw(addr+0x11C) == 0x28850004) ) { // FUN_00132e84
    PATCH_LOG("UNCENSOR GERMAN/JAPANESE VERSION! (0x%08X)", FROMTEXTADDR(addr));

    bool jp = GameManager.IsJapanese();

    /// set "isUncut" flag to 0x1    [$s0 holds 0x1]
    //if( _lh(addr+0x7A) == 0xA380 ) _sh(0xA390, addr+0x2A); // one of these makes
    //if( _lh(addr+0xAE) == 0xA380 ) _sh(0xA390, addr+0xAE); // PauseMenu crash???
    
    if( _lh(addr + (jp ? 0x252 : 0x2B6) ) == 0xA380 ) _sh(0xA390, addr + (jp ? 0x252 : 0x2B6)); // but works with this alone, so..

    return true;
  }

  /// global_ptr_water
  if ( !global_ptr_water && ((_lw(addr - 0x28) == 0x03A03025 && _lw(addr + 0x34) == 0x00094F82) ||  // 0x002F40FC
      (_lw(addr - 0x3C) == 0x02803025 && _lw(addr + 0x58) == 0x00074883) || // ULUS v1.01
      (_lw(addr + 0x38) == 0xAFB10020 && _lw(addr + 0x34) == 0x00094F82 && _lw(addr - 0x38) == 0x8F8416B0) ) ) { // ULJM v1.01 - 0x000F9770
    /*******************************************************************
     *  0x002F40FC: 0xAF85052C ',...' - sw         $a1, 1324($gp)
    *******************************************************************/
    global_ptr_water =  (int16)_lh(addr); // WITHOUT GP!!
    PATCH_LOG("0x%08X -> global_ptr_water", global_ptr_water); // uGp0000052c

    return true;
  }

  /// global_buttoninput (used for to trigger stock cheats)
  /*************************************
   * ULUS-10160 v1.03 |
   * ULES-00502 v1.02 |
   * ULES-00503 v1.02 |
   * ULJM-05297 v1.01 |
   * ULET-00417 v0.06 |
   **************************************/
  if ( !global_buttoninput && _lw(addr + 0x10) == 0x3053FFFF && _lw(addr + 0x44) == 0x0093282A ) { // 0x000C2934
    /*******************************************************************
     *  0x000C2934: 0x3C04003E '>..<' - lui        $a0, 0x3E
     *  0x000C2938: 0x2495A610 '...$' - addiu      $s5, $a0, -23024
    *******************************************************************/
    global_buttoninput = (_lh(addr) * 0x10000) + (int16)_lh(addr+0x4); // actual address!
    PATCH_LOG("0x%08X (0x%08X) -> global_buttoninput", FROMTEXTADDR(global_buttoninput), global_buttoninput); // 0x3da610

    return true;
  }

  /// addr_buttoncheat (used for to trigger stock cheats)
  if ( !addr_buttoncheat && _lw(addr + 0x10) == 0x34050032 && _lw(addr - 0x24) == 0x34050031 && _lw(addr - 0x74) == 0x3405004C ) { // 0x00187A10
    /*******************************************************************
     *  0x00187A10: 0x10800004 '....' - beqz       $a0, loc_00187A24
    *******************************************************************/
    PATCH_LOG("0x%08X (0x%08X) -> addr_buttoncheat", FROMTEXTADDR(addr), addr);

    addr_buttoncheat = addr; // 0x00187A10
    return true;
  }

  /// global_garagedata
  if ( !global_garagedata && _lw(addr - 0x10) == 0x2404FFFF && _lw(addr + 0x3C) == 0x24C60030 ) {  // 0x46F9B0
    /*******************************************************************
     *  0x00168E80: 0x3C050047 'G..<' - lui        $a1, 0x47
     *  0x00168E90: 0x24A5F9B0 '...$' - addiu      $a1, $a1, -1616
    *******************************************************************/
    global_garagedata = (_lh(addr) * 0x10000) + (int16)_lh(addr+0x10); // actual address!
    PATCH_LOG("0x%08X (0x%08X) -> global_garagedata", FROMTEXTADDR(global_garagedata), global_garagedata); //

    var_garageslots = *(char*)(addr+0x24); // 0xC = 12 slots (4 in each garage)
    var_garageslotsize = *(char*)(addr+0x3C); // 0x30
    PATCH_LOG("var_garageslots = 0x%08X", var_garageslots); //
    PATCH_LOG("var_garageslotsize = 0x%08X", var_garageslotsize); //

    return true;
  }

  /// VCS Pickups
  if ( !global_pickups && _lw(addr - 0x70) == 0x30870003 && _lw(addr + 0x44) == 0x00001025 &&  _lw(addr + 0x4) == 0x34050000  ) {  // 0x000EF880
    /*******************************************************************
     *  0x000EF880: 0x3C020046 'F..<' - lui        $v0, 0x46
     *  0x000EF888: 0x24423930 '09B$' - addiu      $v0, $v0, 14640
    *******************************************************************/
    global_pickups = (_lh(addr) * 0x10000) + (int16)_lh(addr+0x8); // actual address!
    PATCH_LOG("0x%08X (0x%08X) -> global_pickups", FROMTEXTADDR(global_pickups), global_pickups); // 0x00463930

    var_pickupslots = (int16)_lh(addr+0x34);
    var_pickupslotsize = (int16)_lh(addr+0x3C);
    PATCH_LOG("var_pickupslots = 0x%08X", var_pickupslots); // 0x14F ? 0x150
    PATCH_LOG("var_pickupslotsize = 0x%08X", var_pickupslotsize); // 0x40

    return true;
  }

  /// Custom Music
  /*************************************
   * ULUS-10160 v1.03 | 0x000B2860
   * ULES-00502 v1.02 |
   * ULES-00503 v1.02 |
   * ULJM-05297 v1.01 |
   * ULET-00417 v0.06 |
   **************************************/
  if( !_checkCustomTracksReady && _lw(addr + 0x2C) == 0x8C84000C && _lw(addr + 0x38) == 0x01094821 && _lw(addr + 0x64) == 0x00000000 ) {
    HIJACK_FUNCTION(addr, _checkCustomTracksReady_patched, _checkCustomTracksReady); // sub_000B2860
    PATCH_LOG("0x%08X (0x%08X) --> _checkCustomTracksReady()", FROMTEXTADDR(addr), addr);

    return true;
  }
  if ( !global_radioarea && _lw(addr + 0x24) == 0x2A04003A && _lw(addr - 0x10) == 0x00002825 ) {  // 0x001B34A4
    /*******************************************************************
     *  0x001B34A4: 0x3C04003D '=..<' - lui        $a0, 0x3D
     *  0x001B34AC: 0x2484BC10 '...$' - addiu      $a0, $a0, -17392
    *******************************************************************/
    global_radioarea = (_lh(addr) * 0x10000) + (int16)_lh(addr+0x8); // actual address!
    PATCH_LOG("0x%08X (0x%08X) -> global_radioarea", FROMTEXTADDR(global_radioarea), global_radioarea); // 0x003CBC10

    return true;
  }
  /*************************************
   * ULUS-10160 v1.03 |
   * ULES-00502 v1.02 |
   * ULES-00503 v1.02 |
   * ULJM-05297 v1.01 |
   * ULET-00417 v0.06 |
   **************************************/
  if ( !global_custrackarea && ((_lw(addr - 0x20) == 0x3404006D && _lw(addr + 0x44) == 0x00002025) ||  // 0x000842E8
      (_lw(addr + 0x2c) == 0x3412006D && _lw(addr - 0x14) == 0x00000000)) ) { // ULUS v1.01
    /*******************************************************************
     *  0x000842E8: 0x8F841708 '....' - lw         $a0, 5896($gp)
    *******************************************************************/
    global_custrackarea = (int16)_lh(addr); // WITHOUT GP!!
    PATCH_LOG("0x%08X -> global_custrackarea", global_custrackarea); // iGp00001708

    return true;
  }

  /// VCS Radar Blips
  if ( !var_radarblipspadding && _lw(addr + 0x1c) == 0x340A0000 && _lw(addr + 0x48) == 0x254A0001 &&  _lw(addr + 0x84) == 0x2406FFFE  ) { // FUN_0000A03C
    /*******************************************************************
     *  0x0000A06C: 0x81220290 '..".' - lb         $v0, 656($t1)  <----- 0x290     ?????
     *
     *  0x000a0a0: 70 02 25 ad     sw         param_2,0x270(t1)    <----- 0x270
    *******************************************************************/
    var_radarblipspadding = (int16)_lh(addr+0x64);
    PATCH_LOG("var_radarblipspadding = 0x%08X", var_radarblipspadding); // 0x270


    /*******************************************************************
     *  0x0000A090: 0x2D48004B 'K.H-' - sltiu      $t0, $t2, 75
    *******************************************************************/
    var_radarblipslots = (int16)_lh(addr+0x54);
    PATCH_LOG("var_radarblipslots = 0x%08X", var_radarblipslots); // 0x4B


    /*******************************************************************
     *  0x0000A088: 0x25290030 '0.)%' - addiu      $t1, $t1, 48
     *******************************************************************/
    var_radarblipslotsize = (int16)_lh(addr+0x4C);
    PATCH_LOG("var_radarblipslotsize = 0x%08X", var_radarblipslotsize); // 0x30

    return true;
  }

  /*************************************
   * ULUS-10160 v1.03 |
   * ULES-00502 v1.02 |
   * ULES-00503 v1.02 |
   * ULJM-05297 v1.01 |
   * ULET-00417 v0.06 |
   **************************************/
   if ( !global_radarblips && _lw(addr + 0x60) == 0x26240080 && _lw(addr + 0x2c) == 0x2405FFFF && _lw(addr + 0xB4) == 0x00002825 ) { // FUN_0001fa2c
    /*******************************************************************
     *  0x0001FA64: 0x8F8416DC '....' - lw         $a0, 5852($gp)
    *******************************************************************/
    global_radarblips = _lh(addr+0x38); // WITHOUT GP!!
    PATCH_LOG("0x%08X -> global_radarblips", global_radarblips); // iGp000016dc

    return true;
  }

  /// world vehicle spawns
  if ( !addr_vehiclesworldspawn && _lw(addr + 0x54) == 0x01201825 && _lw(addr + 0xA8) == 0x00605825 ) { // FUN_002e9448_checkSetVehicleWorldSpawn
    /*******************************************************************
     *  0x002E94C0: 0x3C050068 'h..<' - lui        $a1, 0x68
     *  0x002E94C4: 0x24A5CA20 ' ..$' - addiu      $a1, $a1, -13792
    *******************************************************************/
    addr_vehiclesworldspawn = (_lh(addr+0x78) * 0x10000) + (int16)_lh(addr+0x7C); // 0x0067CA20

    /*******************************************************************
     *  0x002E947C: 0x28E300C3 '...(' - slti       $v1, $a3, 195
    *******************************************************************/
    var_vehiclesworldspawnslots = (int16)_lh(addr+0x34);

    /*******************************************************************
     *
     *
    *******************************************************************/
    var_vehiclesworldspawnslotsize = 0x30; // TODO: get from code is complicated here

    PATCH_LOG("0x%08X (0x%08X) -> addr_vehiclesworldspawn", FROMTEXTADDR(addr_vehiclesworldspawn), addr_vehiclesworldspawn); // 0x0067CA20
    PATCH_LOG("var_vehiclesworldspawnslots = 0x%08X", var_vehiclesworldspawnslots);
    PATCH_LOG("var_vehiclesworldspawnslotsize = 0x%08X", var_vehiclesworldspawnslotsize);

    return true;
  }

  /// for loadscreen TXDs replacement (VCS's Multiplayer loadscreen are lower quality and look quite bad. Furthermore VCS has random loadscreens already. And 12 singleplayer ones btw!!)
  /*************************************
   * ULUS-10160 v1.03 | 0x0013109C
   * ULES-00502 v1.02 |
   * ULES-00503 v1.02 |
   * ULJM-05297 v1.01 |
   * ULET-00417 v0.06 |
   **************************************/
  /*if( _lw(addr + 0x9C) == 0x30A50080 && _lw(addr + 0xD8) == 0x00402825 ) { // FUN_0013109c_loadSplashScreen
    PATCH_LOG("[0] 0x%08X (0x%08X) --> loadSplashScreen()", FROMTEXTADDR(addr), addr);
    HIJACK_FUNCTION(addr, loadSplashScreen_patched, loadSplashScreen);
    return true;
  }*/


  /// GAME.DTZ - FUN_0024f6f0_loadGAMEDTZ (contains pointers to all files packed in the dtz) (GAME.DTZ is loaded to 0x   )
  /*************************************
   * ULUS-10160 v1.01 | 0x0022303C (FUN_00223044)
   * ULUS-10160 v1.02 |
   * ULUS-10160 v1.03 | 0x0024f6f0
   * ULES-00502 v1.02 |
   * ULES-00503 v1.02 |
   * ULJM-05297 v1.01 |
   * ULET-00417 v0.06 |
   * ULET-00417 v0.07 |
   **************************************/
   if ( !ptr_memory_main && (_lw(addr + 0xA4) == 0x3C044754) /*&& _lw(addr + 0xA8) == 0x24844147*/ ) { // FUN_0024f6f0

    bool jp = GameManager.IsJapanese();
    if ( jp ) addr -= 0x4;

    /*******************************************************************
     *  0x0024F720: 0x3C04003C '<..<' - lui        $a0, 0x3C
     *  0x0024F72C: 0x24842500 '.%.$' - addiu      $a0, $a0, 9472
    *******************************************************************/
    ptr_memory_main = (_lh(addr+0x30) * 0x10000) + (int16)_lh(addr+0x3C);
    PATCH_LOG("0x%08X (0x%08X) -> ptr_memory_main", FROMTEXTADDR(ptr_memory_main), ptr_memory_main); // DAT_003c2500

    /*******************************************************************
     *  0x0024F940: 0xAF842700 '.'..' - sw         $a0, 9984($gp)
     * Handling isn't linked in VCS????      I need these for config though
    *******************************************************************/
    //ptr_handlingCFG = _lh(addr+0x250); //WITHOUT GP!!
    //PATCH_LOG("0x%08X -> ptr_handlingCFG", ptr_handlingCFG); //uGp00002700
    //ptr_handlingCFG     = 0x000018;
    //var_handlingcfgslots     = 53; // TODO: where to find
    //var_handlingcfgslotsize   = 0xE0; // TODO: where to find

    /// TODO: get more here

    /*******************************************************************
     *  0024f7e4 a0 c1 84 af     sw         a0,-0x3e60(gp)
    *******************************************************************/
    ptr_buildingsIPL = (int16) _lh(addr + (jp ? 0x10C : 0xF4)); // WITHOUT GP!!
    var_buildingsIPLslotsize = 0x60; // TODO:
    PATCH_LOG("0x%08X -> ptr_buildingsIPL", ptr_buildingsIPL); // uGpffffc1a0

    /*******************************************************************
     * 0024f7ec a4 c1 84 af     sw         a0,-0x3e5c(gp)
    *******************************************************************/
    ptr_treadablesIPL = (int16) _lh(addr + (jp ? 0x114 : 0xFC)); // WITHOUT GP!!
    var_treadablesIPLslotsize = 0x60; // TODO:
    PATCH_LOG("0x%08X -> ptr_treadablesIPL", ptr_treadablesIPL); // uGpffffc1a4

    /*******************************************************************
     * 0024f7f4 b0 c1 84 af     sw         a0,-0x3e50(gp)
    *******************************************************************/
    ptr_dummysIPL = (int16) _lh(addr + (jp ? 0x11C : 0x104)); // WITHOUT GP!!
    var_dummysIPLslotsize = 0x60; // TODO:
    PATCH_LOG("0x%08X -> ptr_dummysIPL", ptr_dummysIPL); // uGpffffc1b0

    /*******************************************************************
     * 0x0024F95C: 0xAF842270 'p"..' - sw         $a0, 8816($gp)
    *******************************************************************/
    ptr_particleCFG = (int16) _lh(addr + (jp ? 0x274 : 0x26C)); // WITHOUT GP!!
    var_particleCFGslots   = 90; // TODO: where to find?
    var_particleCFGslotsize = 0x84; // TODO: where to find?
    PATCH_LOG("0x%08X -> ptr_particleCFG", ptr_particleCFG); // uGp00002270

    /*******************************************************************
     * 0x0024f8dc d0 16 84 8f     lw         a0,LAB_000016d0(gp)
    *******************************************************************/
    ptr_carcolsDAT = (int16) _lh(addr + (jp ? 0x1F4 : 0x1EC)); // WITHOUT GP!!
    PATCH_LOG("0x%08X -> ptr_carcolsDAT", ptr_carcolsDAT); // ptr at iGp000016d0 + 8
    var_carcolsdatslots   = 128; // TODO: where to find?
    var_carcolsdatslotsize   = 0x3; // TODO: where to find?

    /*******************************************************************
     * 0x0024F93C: 0x8F85A470 'p...' - lw         $a1, -23440($gp)
    *******************************************************************/
    ptr_timecycDAT = (int16) _lh(addr + (jp ? 0x254 : 0x24C)); // WITHOUT GP!!
    PATCH_LOG("0x%08X -> ptr_timecycDAT", ptr_timecycDAT); // ptr at piGpffffa470

    return true;
  }


  /// IDEs (in DTZ but need to get globals from other location)
  /*************************************
   * ULUS-10160 v1.01 | 0x002C1ED0
   * ULUS-10160 v1.02 |
   * ULUS-10160 v1.03 | 0x002E8884
   * ULES-00502 v1.02 | 0x002E8C64
   * ULES-00503 v1.02 | 0x002E8ADC
   * ULJM-05297 v1.01 |
   * ULET-00417 v0.06 | 0x002E3E90
   * ULET-00417 v0.07 | 0x002E8C64
   **************************************/
  if ( !ptr_IDEs && _lw(addr + 0x28) == 0x34100006 && _lw(addr + 0x44) == 0x90850010 ) {  // FUN_002e8884_IDE
    /*******************************************************************
     *  0x002E8898: 0xAF841DE8 '....' - sw         $a0, 7656($gp)
    *******************************************************************/
    ptr_IDEs = (int16) _lh(addr+0x14); // WITHOUT GP!!
    PATCH_LOG("0x%08X (0x%08X) -> ptr_IDEs = 0x%08X", FROMTEXTADDR(addr+0x14), addr+0x14, ptr_IDEs); //uGp00001de8

    /*******************************************************************
     *  0x002E88A8: 0xAF850018 '....' - sw         $a1, 24($gp)
    *******************************************************************/
    ptr_IDETable = (int16) _lh(addr+0x24); // WITHOUT GP!!
    PATCH_LOG("0x%08X (0x%08X) -> ptr_IDETable = 0x%08X", FROMTEXTADDR(addr+0x24), addr+0x24, ptr_IDETable); // iGp00000018

    return true;
  }

  /// pedstat.dat (in DTZ but need to get globals from other location)
  if ( !ptr_pedstatTable && _lw(addr - 0x30) == 0x24A5008C && _lw(addr + 0x8) == 0x8C840000 ) { // 0x001D0528 (inside FUN_001d0480)
    /*******************************************************************
     *  0x001D0528: 0x8F851DA4 '....' - lw         $a1, 7588($gp)
    *******************************************************************/
    ptr_pedstatTable = (int16) _lh(addr); // WITHOUT GP!!
    PATCH_LOG("0x%08X -> ptr_pedstatTable", ptr_pedstatTable); // iGp00001da4

    var_pedstatDATslots   = 42; // TODO: where to find?
    var_pedstatDATslotsize = 0x34; // TODO: where to find?

    return true;
  }

  /// CText::Get
  if( !CText_Get && _lw(addr + 0x3C) == 0x92240022 && _lw(addr + 0x64) == 0x03E00008 ) {
    PATCH_LOG("0x%08X (0x%08X) --> CText::Get()", FROMTEXTADDR(addr), addr);
    CText_Get = (wstr (*)(void *this, char *key))(addr);
    HIJACK_FUNCTION(addr, CText_GetPatched, CText_Get);
    return true;
  }
  
  if ( !ptr_gxtloadadr && _lw(addr - 0x8) == 0x02209025 && _lw(addr + 0x24) == 0x240AFFFF ) { // 0x00070F80
    /*******************************************************************
     *  00070f80 e8 d9 84 8f     lw         param_1,-0x2618(gp)
    *******************************************************************/
    ptr_gxtloadadr = (int16) _lh(addr); // WITHOUT GP!!
    PATCH_LOG("0x%08X -> ptr_gxtloadadr", ptr_gxtloadadr); // ppiGpffffd9e8

    return true;
  }

  /// radarIcon (for names)
  if ( !ptr_radarIconList && _lw(addr + 0x20) == 0x00402025 && _lh(addr + 0x26) == 0x2604 && _lh(addr + 0x1A) == 0x2784 ) { // FUN_0000c1b8_loadRadarIcons
    /*******************************************************************
     *  0x0000C1DC: 0x260419E0 '...&' - addiu      $a0, $s0, 6624
    *******************************************************************/
    ptr_radarIconList = (int16) _lh(addr+0x24); // its just an offset in this case to calc with
    PATCH_LOG("0x%08X -> ptr_radarIconList", ptr_radarIconList); // 0x19E0

    return true;
  }

  /// radio stations count
  if ( !var_radios && _lh(addr + 0x10) == 0xFF && _lw(addr + 0x24) == 0x00000000 && (_lw(addr) == _lw(addr + 0x14)) && _lw(addr - 0xC) == 0x00000000 ) { // 0x000B9164
    /*******************************************************************
     *  0x000B9164: 0x2A44000B '..D*' - slti       $a0, $s2, 11
    *******************************************************************/
    var_radios = (int16)_lh(addr);
    var_radios -= 0x1;
    PATCH_LOG("var_radios = 0x%08X", var_radios);
    return true;
  }


  /// render global (used for cWorldStreamRender)
  if ( !render && _lw(addr + 0x8) == 0x34050002 && _lh(addr + 0x12) == 0x1480 && _lw(addr - 0x18) == 0x00000000 && _lw(addr + 0x2C) == 0x00000000  ) { // 0x0013218C
    /*******************************************************************
     *  0x0013218C: 0x8F8416E8 '....' - lw         $a0, 5864($gp)
    *******************************************************************/
    render = (int16) _lh(addr);
    PATCH_LOG("render -> 0x%08X", render); // iGp000016e8
    return true;
  }


  /// savedata stuff (found twice! but thats fine I guess) (scraped since not working on emu and save space)
  /*************************************
   * ULUS-10160 v1.03 | OK!
   * ULES-00502 v1.02 | OK!
   * ULES-00503 v1.02 | OK!
   * ULJM-05297 v1.01 | should be
   * ULET-00417 v0.06 | should be too
   **************************************/
  /* if( _lw(addr + 0x20) == 0x34060010 && _lw(addr - 0x14) == 0x00403025 && _lw(addr - 0x80) == 0x34040001 ) { // 0x2b3a14
    *******************************************************************
     *  0x002B3A14: 0x2785F748 'H..'' - addiu      $a1, $gp, -2232
    *******************************************************************
    savedatakey = (int16) _lh(addr);
    PATCH_LOG("savedatakey -> 0x%08X", savedatakey); // gp0xfffff748


    *******************************************************************
     *  0x002B39A4: 0x2792F7DC '...'' - addiu      $s2, $gp, -2084
    *******************************************************************
    if( _lh(addr + 0x58) == 0x9 ) // all versions
      titleid = (int16) _lh(addr-0x70);
    else // German version
      titleid = (int16) _lh(addr-0x74);

    PATCH_LOG("titleid -> 0x%08X", titleid); // gp0xfffff7dc

    saveprefix = titleid + 0xC;

    return true;
  } */

  /// global_freezetimers
  if ( !global_freezetimers && _lw(addr - 0x34) == 0x2405FFFF && _lw(addr - 0x28) == 0x34150001 ) { // 0x00060FE8
    /*******************************************************************
     *  0x00060FE8: 0x3C04003F '?..<' - lui        $a0, 0x3F
     *  0x00060FEC: 0x24845AE0 '.Z.$' - addiu      $a0, $a0, 23264
     *  0x00060FF0: 0xA080014D 'M...' - sb         $zr, 333($a0)
    *******************************************************************/
    global_freezetimers = (_lh(addr) * 0x10000) + (int16)_lh(addr+0x4) + (int16)_lh(addr+0x8);
    PATCH_LOG("0x%08X (0x%08X) -> global_freezetimers", FROMTEXTADDR(global_freezetimers), global_freezetimers); // DAT_003f5c2d_freezeOnScreenTimer

    return true;
  }

  /// ped task function
  if( !TaskCharWith && _lw(addr + 0x38) == 0x3405003A  && _lw(addr + 0x70) == 0x30840200 ) {
    PATCH_LOG("0x%08X (0x%08X) -> TaskCharWith()", FROMTEXTADDR(addr), addr);
    TaskCharWith = (void*)(addr);  // 0x002c9698
    return true;
  }

  /// warp ped to vehicle
  if( !WarpPedIntoVehicle && _lw(addr + 0x10) == 0x34120012 && _lw(addr + 0x14) == 0x00808825 ) {
    PATCH_LOG("0x%08X (0x%08X) -> WarpPedIntoVehicle()", FROMTEXTADDR(addr), addr);
    WarpPedIntoVehicle = (void*)(addr);  // 0x00127a54
    return true;
  }
  /// warp ped to vehicle as passenger
  if( !WarpPedIntoVehicleAsPassenger && _lw(addr + 0x14) == 0x34080012 && _lw(addr + 0x1C) == 0x00809025 ) {
    PATCH_LOG("0x%08X (0x%08X) -> WarpPedIntoVehicleAsPassenger()", FROMTEXTADDR(addr), addr);
    WarpPedIntoVehicleAsPassenger = (void*)(addr);  // 0x00127dc4
    return true;
  }
  /// request model
  if( !RequestModel && _lw(addr + 0x4) == 0x00C03825 && _lw(addr + 0x40) == 0x00003025 && _lw(addr + 0xC) == _lw(addr + 0x30) ) {
    PATCH_LOG("0x%08X (0x%08X) -> RequestModel()", FROMTEXTADDR(addr), addr);
    RequestModel = (void*)(addr); // 0x2cf258
    return true;
  }
  /// GiveWeaponAndAmmo
  if( !GiveWeaponAndAmmo && _lw(addr + 0x48) == 0x0204A021  && _lw(addr + 0xC) == 0x00A08825 ) {
    PATCH_LOG("0x%08X (0x%08X) -> GiveWeaponAndAmmo()", FROMTEXTADDR(addr), addr);
    GiveWeaponAndAmmo = (void*)(addr); // 0x001177DC
    return true;
  }

  /// SetActorSkinTo (needs name to be lower case!)
  if( !SetActorSkinTo && _lw(addr + 0x2C) == 0x340600A0  && _lw(addr + 0x48) == 0x24840048 ) {
    PATCH_LOG("0x%08X (0x%08X) -> SetActorSkinTo()", FROMTEXTADDR(addr), addr);
    SetActorSkinTo = (void*)(addr); // 0x0010ae04
    return true;
  }
  /// LoadAllModelsNow
  if( !LoadAllModelsNow && _lw(addr + 0x4) == 0x308600FF  && _lw(addr + 0x14) == 0x34050001  && _lw(addr - 0x10) == 0x00003025 ) {
    PATCH_LOG("0x%08X (0x%08X) -> LoadAllModelsNow()", FROMTEXTADDR(addr), addr);
    LoadAllModelsNow = (void*)(addr); //0x002cf610
    return true;
  }
  /// RefreshActorSkin
  if( !RefreshActorSkin && _lw(addr + 0x1C) == 0x24C40030  && _lw(addr + 0x3C) == 0x34050001 ) {
    PATCH_LOG("0x%08X (0x%08X) -> RefreshActorSkin()", FROMTEXTADDR(addr), addr);
    RefreshActorSkin = (void*)(addr); // 0x0010af00
    return true;
  }

  /// TaskDuckVCS
  if( !TaskDuckVCS && _lw(addr + 0x34) == 0x34060099  && _lw(addr + 0x90) == 0x34842000 ) { // FUN_001a71f0_taskDuck
    PATCH_LOG("0x%08X (0x%08X) -> TaskDuckVCS()", FROMTEXTADDR(addr), addr);
    TaskDuckVCS = (void*)(addr); // 0x001a71f0
    return true;
  }
  /// TaskUnDuck
  if( !TaskUnDuck && _lw(addr + 0x20) == 0x34060099  && _lw(addr + 0x6C) == 0x3C06C080 ) { // FUN_001a74fc_unDuck
    PATCH_LOG("0x%08X (0x%08X) -> TaskUnDuck()", FROMTEXTADDR(addr), addr);
    TaskUnDuck = (void*)(addr); // 0x001a74fc
    return true;
  }

  /// for loadscreen debug text
  /*************************************
   * ULUS-10160 v1.03 | OK!
   * ULES-00502 v1.02 |
   * ULES-00503 v1.02 |
   * ULJM-05297 v1.01 |
   * ULET-00417 v0.06 |
   **************************************/
   if( !DrawLoadingBar && _lw(addr + 0x2C) == 0x3C043E80 && _lw(addr + 0x10) == 0x3C044040 ) { // FUN_00131490_DrawLoadingBar
    PATCH_LOG("0x%08X (0x%08X) --> DrawLoadingBar()", FROMTEXTADDR(addr), addr);
    HIJACK_FUNCTION(addr, DrawLoadingBar_patched, DrawLoadingBar);
    return true;
  }
  if( !Loadscreen && _lw(addr + 0x18) == 0x30F100FF && _lw(addr + 0x14) == 0x00C09025 ) { // FUN_0013170c_DrawLoadscreen
    PATCH_LOG("0x%08X (0x%08X) --> DrawLoadscreen()", FROMTEXTADDR(addr), addr);
    HIJACK_FUNCTION(addr, Loadscreen_patched, Loadscreen);
    return true;
  }

  /// StartNewScript
  if( !StartNewScript && _lw(addr - 0xC) == 0x2402FFFF  && _lw(addr + 0x28) == 0x24A60001 && _lw(addr + 0x4C) == 0x34040001 ) { // FUN_0005F470
    PATCH_LOG("0x%08X (0x%08X) -> StartNewScript()", FROMTEXTADDR(addr), addr);
    StartNewScript = (void*)(addr); // 0x0005F470
    return true;
  }
  /// globals: ScriptSpace & MainScriptSize
  if ( !global_ScriptSpace && _lw(addr + 0x2C) == 0xA204020A && _lw(addr + 0x28) == 0x34040001 ) { // 0x002B8118
    /*******************************************************************
     *  0x002B8118: 0x8F858E24 '$...' - lw         $a1, -29148($gp)
    *******************************************************************/
    global_ScriptSpace = (int16)_lh(addr); // WITHOUT GP!!
    PATCH_LOG("0x%08X -> global_ScriptSpace", global_ScriptSpace); // iGpffff8e24 aka ScriptSpace

    /*******************************************************************
     *  0x002B811C: 0x8F861F44 'D...' - lw         $a2, 8004($gp)
    *******************************************************************/
    global_MainScriptSize = (int16)_lh(addr+0x4); // WITHOUT GP!!
    PATCH_LOG("0x%08X -> global_MainScriptSize", global_MainScriptSize); // iGp00001f44 aka MainScriptSize

    /*******************************************************************
     *  0x02b8100: 50 1f 90 8f     lw         s0,LAB_00001f50(gp)
    *******************************************************************/
    global_LargestMissionScriptSize = (int16)_lh(addr-0x18); // WITHOUT GP!!
    PATCH_LOG("0x%08X -> global_LargestMissionScriptSize", global_LargestMissionScriptSize); // iGp00001f50 aka LargestMissionScriptSize

    return true;
  }

  /// TankControl
  if( !TankControl && _lw(addr + 0x50) == 0x3C04BFB2  && _lw(addr + 0x78) == 0x3C04403C ) { // FUN_00043c68_TankControl
    PATCH_LOG("0x%08X (0x%08X) -> TankControl()", FROMTEXTADDR(addr), addr);
    TankControl = (void*)(addr); //
    return true;
  }
  /// BlowupVehiclesInPath
  if( !BlowupVehiclesInPath && _lw(addr + 0x38) == 0x3C053DCC  && _lw(addr + 0x58) == 0x30840080 ) { // FUN_0002eb18_blowupVehiclesInPath
    PATCH_LOG("0x%08X (0x%08X) -> BlowupVehiclesInPath()", FROMTEXTADDR(addr), addr);
    BlowupVehiclesInPath = (void*)(addr); //
    return true;
  }

  /// areas: multiplayer
  if ( !global_mp_parameters && _lw(addr + 0x10) == 0x2C85000A && _lw(addr + 0x1C) == 0x00042080 && _lw(addr - 0x10) == 0x00000000 ) { // 0x0006CE78

    /*******************************************************************
     *  0x0006CE78: 0x3C04003C '<..<' - lui        $a0, 0x3C
     *  0x0006CE80: 0x24844FC0 '.O.$' - addiu      $a0, $a0, 20416
    *******************************************************************/
    global_mp_parameters = (_lh(addr) * 0x10000) + (int16)_lh(addr+0x8);
    PATCH_LOG("0x%08X (0x%08X) -> global_mp_parameters", FROMTEXTADDR(global_mp_parameters), global_mp_parameters); // DAT_003c4fc0


    /*******************************************************************
     *  0x0006CEAC: 0x8F841704 '....' - lw         $a0, 5892($gp)
    *******************************************************************/
    global_mp_1 = (int16)_lh(addr+0x34); // WITHOUT GP!!
    PATCH_LOG("0x%08X -> global_mp_1", global_mp_1); // iGp00001704

    return true;
  }

  /// IsPlayerOnAMission
  if( !IsPlayerOnAMission && _lw(addr + 0x1C) == 0x14860003 && _lw(addr + 0x28) == 0x34020001  ) { // FUN_0005f4f8 _CTheScripts_IsPlayerOnAMission
    PATCH_LOG("0x%08X (0x%08X) -> IsPlayerOnAMission()", FROMTEXTADDR(addr), addr);
    IsPlayerOnAMission = (void*)(addr); //

    /*******************************************************************
     *  0x0005F4F8: 0x8F841F20 ' ...' - lw         $a0, 7968($gp)
    *******************************************************************/
    global_OnAMissionFlag = (int16)_lh(addr); // WITHOUT GP!!
    PATCH_LOG("0x%08X -> global_OnAMissionFlag", global_OnAMissionFlag); // iGp00001f20

    return true;
  }

  /// CalculateNewVelocity
  if( !UpdatePosition && _lw(addr + 0x4) == 0x8C8501C8  && _lw(addr + 0x10) == 0x30A40001 ) { // FUN_00115cd8_UpdatePosition
  //if( _lw(addr + 0x118) == 0x3C044334  && _lw(addr + 0x28) == 0x00808025 ) { // FUN_00115480_CalculateNewVelocity
    PATCH_LOG("0x%08X (0x%08X) -> UpdatePosition()", FROMTEXTADDR(addr), addr);
    HIJACK_FUNCTION(addr, UpdatePosition_patched, UpdatePosition); //
    return true;
  }


  /// weapon.dat (in DTZ but need to get globals from other location)
  /*************************************
   * ULUS-10160 v1.03 | OK!
   * ULES-00502 v1.02 |
   * ULES-00503 v1.02 |
   * ULJM-05297 v1.01 |
   * ULET-00417 v0.06 |
   **************************************/
   if ( !ptr_weaponTable && _lw(addr + 0x10) == 0x10C00004 && _lw(addr) == 0x000439C0 ) {  // FUN_0031bd70
    /*******************************************************************
     *  0x0031BD7C: 0x8F852950 'P)..' - lw         $a1, 10576($gp)
    *******************************************************************/
    ptr_weaponTable = (int16)_lh(addr+0xC); // WITHOUT GP!!
    PATCH_LOG("0x%08X (0x%08X) -> ptr_weaponTable", FROMTEXTADDR(ptr_weaponTable), ptr_weaponTable); // piGp00002950

    var_weaponDATslots   = 40; // TODO: where to find?
    var_weaponDATslotsize = 0x70;

    return true;
  }


  /// bmx jump multiplier (bmx can't jump in ULUS v1.01 and older!)
  if ( !global_bmxjumpmult && _lw(addr - 0x1C) == 0x3C053F80 && _lw(addr - 0x28) == 0xC48C0630 ) { // in FUN_001658c8_bmx_jumping
    /*******************************************************************
     *  0x00165950: 0xC78EBC34 '4...' - lwc1       $fpr14, -17356($gp)
    *******************************************************************/
    global_bmxjumpmult = (int16)_lh(addr); // WITHOUT GP!!
    PATCH_LOG("0x%08X -> global_bmxjumpmult", global_bmxjumpmult); // fGpffffbc34

    return true;
  }


  /// police chase helicopter model
  #ifdef PREVIEW
  if ( !addr_policechaseheli_1 && _lw(addr) == 0x34050105 && _lw(addr + 0x1C) == 0x34050105 ) { // 0x02d4100 in FUN_002d3e94_StreamVehiclesAndPeds
    /*******************************************************************
     *  0x002D4100: 0x34050105 '...4' - li         $a1, 0x105
    *******************************************************************/
    PATCH_LOG("0x%08X (0x%08X) -> addr_policechaseheli_1", FROMTEXTADDR(addr), addr);
    addr_policechaseheli_1 = addr;
    return true;
  }
  if ( !addr_policechaseheli_2 && _lw(addr) == 0x34040105 && _lw(addr - 0xC) == 0x24A50004 ) { // 0x01ed254 in FUN_001ed12c
    /*******************************************************************
     *  0x001ED254: 0x34040105 '...4' - li         $a0, 0x105
    *******************************************************************/
    PATCH_LOG("0x%08X (0x%08X) -> addr_policechaseheli_2", FROMTEXTADDR(addr), addr);
    addr_policechaseheli_2 = addr;
    return true;
  }
  if ( !addr_policechaseheli_3 && _lw(addr) == 0x34050105 && _lw(addr + 0x8) == 0x34060001 ) { // 0x01ed68c in FUN_001ed600
    /*******************************************************************
     *  0x001ED68C: 0x34050105 '...4' - li         $a1, 0x105
    *******************************************************************/
    PATCH_LOG("0x%08X (0x%08X) -> addr_policechaseheli_3", FROMTEXTADDR(addr), addr);
    addr_policechaseheli_3 = addr;
    return true;
  }
  #endif

  /// DoHoverSuspensionRatios
  if( !DoHoverSuspensionRatios && _lw(addr + 0x60) == 0x84A40056  && _lw(addr + 0x90) == 0x8C950000 ) { // FUN_0002f358
    PATCH_LOG("0x%08X (0x%08X) -> DoHoverSuspensionRatios()", FROMTEXTADDR(addr), addr);
    DoHoverSuspensionRatios = (void*)(addr); //
    return true;
  }

  /// pre-load garage vehicles when player spawns (this "feature" is what causes the famous garage bug) (not present in ULUS v1.01 and older!)
  if( _lw(addr + 0x1C) == 0x2A440005 && _lw(addr - 0x24) == 0x34040000 ) { // 0x002D0EF4
    /*******************************************************************
     *  0x002D0EF4: 0x0C05A8CE '....' - jal        sub_0016A338
    *******************************************************************/
    PATCH_LOG("0x%08X (0x%08X) -> 'garage bug fix'", FROMTEXTADDR(addr), addr);
    _sw(0x00000000, addr); // nop function
    return true;
  }

  /// addr_heliheight (also planes)
  if ( !addr_heliheight && _lh(addr) == 0x42A0 && _lh(addr + 0x18) == 0xBF80 && _lw(addr + 0xC) == 0x00000000 ) {  // 0x002FDDA0
    /*******************************************************************
     *  0x002FDDA0: 0x3C0442A0 '.B.<' - lui        $a0, 0x42A0
    *******************************************************************/
    PATCH_LOG("0x%08X (0x%08X) -> addr_heliheight", FROMTEXTADDR(addr), addr);
    addr_heliheight = addr; // 0x002FDDA0
    if( PlatformManager.Platform.type == PLTF_PPSSPP ) setHeliHeightLimit(996.0f); // set as early as possible so that PPSSPP is happy (crash on real hardware)
    return true;
  }

  #ifdef PREVIEW
  /// wind
  if ( !global_Wind && _lw(addr + 0x14) == 0x3C053F33 && _lw(addr + 0x2C) == 0x28850015  ) { // 0x002F8E04
    /*******************************************************************
     *  0x002F8E04: 0xE78F209C '. ..' - swc1       $fpr15, 8348($gp)
    *******************************************************************/
    global_Wind = (int16)_lh(addr); // WITHOUT GP!!
    PATCH_LOG("0x%08X -> global_Wind", global_Wind); // fGp0000209c

    /*******************************************************************
     *  0x002F8E24: 0xE7901E50 'P...' - swc1       $fpr16, 7760($gp)
    *******************************************************************/
    global_WindClipped = (int16)_lh(addr+0x20); // WITHOUT GP!!
    PATCH_LOG("0x%08X -> global_WindClipped", global_WindClipped); // fGp00001e50

    /// nop out to stop game from setting it on its own (we take care of it in the cheat function)
    _sw(0x00000000, addr + 0x20); // 0x002f8e24

    return true;
  }
  #endif

  /*************************************
   * jal sceKernelMaxFreeMemSize
   *************************************
   * ULUS-10160 v1.03 | 0x002BBEAC | OK!
   * ULES-00502 v1.02 | 0x002BC240 | OK!
   * ULES-00503 v1.02 | 0x002BC0B8 | OK!
   * ULJM-05297 v1.01 | 0x002FD80C | OK!
   * ULET-00417 v0.06 | 0x002B00E4 | OK!
   **************************************/
  static uaddr jalSceKernelMaxFreeMemSizeInstruction = 0;
  if ( !jalSceKernelMaxFreeMemSizeInstruction && _lw(addr - 0x4) == 0x24847800 && _lw(addr - 0xc) == 0x3C0400C1 && _lw(addr + 0x8) == 0x3C040053 )
  {
    /* Get jal instruction */
    jalSceKernelMaxFreeMemSizeInstruction = _lw(addr);

    PATCH_LOG("0x%08X (0x%08X) -> jal sceKernelMaxFreeMemSize", FROMTEXTADDR(addr), addr);
    PATCH_LOG("0x%08X (0x%08X) -> sceKernelMaxFreeMemSize Addr", FROMTEXTADDR(REV_JAL(addr)), REV_JAL(addr));

    /* Read this same code in PatchLCS for more info / context. */
    for( uaddr offset = 0; offset < GameManager.modInfo.TextSize; offset += sizeof(uaddr) )
    {
      uaddr curr_addr = TEXTADDR(offset);
      if ( _lw(curr_addr) == jalSceKernelMaxFreeMemSizeInstruction ) MAKE_CALL(curr_addr, sceKernelMaxFreeMemSize_patched);
    }

    return true;
  }

  /**************************************
   * CHud::DrawHealthBar
   **************************************
   * ULUS-10160 v1.03 | 0x001B7B18 | OK!
   * ULES-00502 v1.02 | Unknown    | Not Tested
   * ULES-00503 v1.02 | Unknown    | Not Tested
   * ULJM-05297 v1.01 | Unknown    | Not Tested
   * ULET-00417 v0.06 | Unknown    | Not Tested
   **************************************/
  if ( _lw(addr + 0xA0) == 0xC4ED04E4 )
  {
    PATCH_LOG("0x%08X (0x%08X) -> CHud::DrawHealthBar", FROMTEXTADDR(addr), addr);
    HIJACK_FUNCTION(addr, CHud_DrawHealthBar_VCS_Patched, CHud_DrawHealthBar_VCS);
    return true;
  }

  /**************************************
   * CHud::DrawArmourBar
   **************************************
   * ULUS-10160 v1.03 | 0x001BB4F0 | OK!
   * ULES-00502 v1.02 | Unknown    | Not Tested
   * ULES-00503 v1.02 | Unknown    | Not Tested
   * ULJM-05297 v1.01 | Unknown    | Not Tested
   * ULET-00417 v0.06 | Unknown    | Not Tested
   **************************************/
  if ( _lw(addr + 0x134) == 0xC4AC04E8 && _lw(addr + 0x4) == 0x90852431 )
  {
    PATCH_LOG("0x%08X (0x%08X) -> CHud::DrawArmourBar", FROMTEXTADDR(addr), addr);
    HIJACK_FUNCTION(addr, CHud_DrawArmourBar_VCS_Patched, CHud_DrawArmourBar_VCS);
    return true;
  }

  return false;
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#if GAME_LOGGING
#define LOG_LINES 14
#define LOG_STRING_SIZE 128
static u8char logstr[LOG_LINES][LOG_STRING_SIZE] = { 0 };

void (*debugprint)(const u8str text, ...);
void debugprint_patched(const u8str text, ...) {
  va_list list;
  u8char finalstring[LOG_STRING_SIZE];

  va_start(list, text);
  vsnprintf(finalstring, LOG_STRING_SIZE, text, list);
  va_end(list);

  memmove(logstr[1], logstr[0], (LOG_LINES - 1) * LOG_STRING_SIZE); // Move all logs up by 1

  size_t len_string = strlen(finalstring);
  strncpy(logstr[0], finalstring, len_string); // Add new log to logstr array
  logstr[0][len_string] = '\0'; // Null-terminate

  /// output to console as well
  GAME_LOG("%s", finalstring);
}

void drawGameLog() { // print log array
  const uint8 colorAlphaStep = (uint8)(0xFA / (LOG_LINES / 2));
  CRGBA color = WHITE;
  const float textsize = 0.5f;
  const float x = 470.0f;
  float y = 225.0f;
  const float ypad = 10.0f;

  for ( int i = 0; i < LOG_LINES; i++ )
  {
    if ( i > (LOG_LINES / 2) ) color.a -= colorAlphaStep;
    drawStringNoT(ALIGN_RIGHT, FONT_DIALOG, textsize, SHADOW_OFF, x, y, color, logstr[i]);
    y -= ypad;
  }
}
#endif

#ifdef MEMORY
int (*FUN_0029febc)(int param_1); // calc "free"
int (*FUN_0029fed4)(int param_1); // calc "largest free"

extern char buffer[256];

void drawMemoryUsage() {
  drawStringNoT(ALIGN_RIGHT, FONT_DIALOG, SIZE_SMALL, SHADOW_OFF, 350.0f, 20.0f, RED, "sceKernelTotalFreeMemSize = %s", SIZESTR(sceKernelTotalFreeMemSize()));
  drawStringNoT(ALIGN_RIGHT, FONT_DIALOG, SIZE_SMALL, SHADOW_OFF, 350.0f, 35.0f, RED, "sceKernelMaxFreeMemSize = %s", SIZESTR(sceKernelMaxFreeMemSize()));

  FUN_0029febc = (void*)(TEXTADDR(0x29febc)); // calc "free"
  FUN_0029fed4 = (void*)(TEXTADDR(0x29fed4)); // calc "largest free"

  uaddr _main = TEXTADDR(0x37d640); // DAT_0037d640 "ptr_memory_main"
  drawStringNoT(ALIGN_LEFT, FONT_DIALOG, SIZE_SMALL, SHADOW_OFF, 30.0f, 40.0f, WHITE, "main");
  drawStringNoT(ALIGN_LEFT, FONT_DIALOG, SIZE_SMALL, SHADOW_OFF, 40.0f, 50.0f, RED, "total: %s", SIZESTR(Read(usize, _main)));
  drawStringNoT(ALIGN_LEFT, FONT_DIALOG, SIZE_SMALL, SHADOW_OFF, 40.0f, 60.0f, RED, "free: %s", SIZESTR(FUN_0029febc(_main)));
  drawStringNoT(ALIGN_LEFT, FONT_DIALOG, SIZE_SMALL, SHADOW_OFF, 40.0f, 70.0f, RED, "largest: %s", SIZESTR(FUN_0029fed4(_main)));

  uaddr _streaming = TEXTADDR(0x385870); // DAT_00385870
  drawStringNoT(ALIGN_LEFT, FONT_DIALOG, SIZE_SMALL, SHADOW_OFF, 30.0f, 90.0f, WHITE, "streaming");
  drawStringNoT(ALIGN_LEFT, FONT_DIALOG, SIZE_SMALL, SHADOW_OFF, 40.0f, 100.0f, RED, "total: %s", SIZESTR(Read(usize, _streaming)));
  drawStringNoT(ALIGN_LEFT, FONT_DIALOG, SIZE_SMALL, SHADOW_OFF, 40.0f, 110.0f, RED, "free: %s", SIZESTR(FUN_0029febc(_streaming)));
  drawStringNoT(ALIGN_LEFT, FONT_DIALOG, SIZE_SMALL, SHADOW_OFF, 40.0f, 120.0f, RED, "largest: %s", SIZESTR(FUN_0029fed4(_streaming)));

  uaddr _volatile = TEXTADDR(0x3859a0); // DAT_003859a0
  drawStringNoT(ALIGN_LEFT, FONT_DIALOG, SIZE_SMALL, SHADOW_OFF, 30.0f, 140.0f, WHITE, "volatile");
  drawStringNoT(ALIGN_LEFT, FONT_DIALOG, SIZE_SMALL, SHADOW_OFF, 40.0f, 150.0f, RED, "total: %s", SIZESTR(Read(usize, _volatile)));
  drawStringNoT(ALIGN_LEFT, FONT_DIALOG, SIZE_SMALL, SHADOW_OFF, 40.0f, 160.0f, RED, "free: %s", SIZESTR(FUN_0029febc(_volatile)));
  drawStringNoT(ALIGN_LEFT, FONT_DIALOG, SIZE_SMALL, SHADOW_OFF, 40.0f, 170.0f, RED, "largest: %s", SIZESTR(FUN_0029fed4(_volatile)));
}
#endif

/// Game's Function Calls & Hijacks //////////////////////////////////////////////////////////////////////////////////////////////////

SceInt64 cur_micros = 0, delta_micros = 0, last_micros = 0;
usize frames = 0;
float fps = 0.0f;
float fps_deltaTime = 0.0f;
usize memory_main_free = 0;

SceInt64 sceKernelGetSystemTimeWidePatched(void) { // LCS & VCS

  static bool got_gp = false;
  static uaddr game_gp = 0;
  if ( !got_gp )
  {
    __asm__ volatile ("move %0, $gp" : "=r"(game_gp));
    gp_ = GameManager.game == GTA_LCS ? 0x0 : game_gp;
    got_gp = true;
  }

  SceInt64 cur_micros = sceKernelGetSystemTimeWide();
  if( cur_micros >= (last_micros + tousec(0.5f)) ) { // every half second
    delta_micros = cur_micros - last_micros;
    last_micros = cur_micros;
    fps = (frames / (float)delta_micros) * (float)tousec(1.0f);
    fps_deltaTime = 1.0f / fps;
    frames = 0;
  } frames++;

  memory_main_free = Read(usize, ptr_memory_main + 0x10) - Read(usize, ptr_memory_main + 0xC) - Read(usize, ptr_memory_main + 0x14); // basically what FUN_0029febc does

  static bool debug_skgstwp   = true;
  static bool debug_skgstwp2  = true;
  if( debug_skgstwp2 && !debug_skgstwp ) {
    DEBUG_LOG("%lu: sceKernelGetSystemTimeWidePatched() ran the SECOND time", getGametime());
    debug_skgstwp2 = false;
  }
  if( debug_skgstwp ) {
    DEBUG_LOG("%lu: sceKernelGetSystemTimeWidePatched() ran the FIRST time", getGametime());

    /// config read/create & default values
    DEBUG_LOG("> setting menu and cheat defaults.. (plus config)");
    load_defaults(); // to be save


    #ifdef CONFIG
    if( doesFileExist(PLUGIN_CONFIG_FILE) )
      load_config(); // load config
    #endif

    debug_skgstwp = false;
  }

  /// pplayer
  pplayer = GetPPLAYER();

  /// pcar & more
  pcar = GetPCAR();
  pcar_id = getVehicleID(pcar);
  if( pcar )
    pcar_type = getVehicleTypeByID(pcar_id);

  /// pobj
  pobj = (pcar == 0) ? pplayer : pcar;

  /// gametimer
  gametimer = getGametime();

  /// island
  island = getIsland();

  /// language
  language = getLanguage();

  /// is multiplayer active
  multiplayer = getMultiplayer();


    /// Objects

    /* LCS
    0x00348534 -A-> PTR_PtrNode
    0x00348538 -A-> PTR_EntryInfoNode
    0x0034853C -B-> ptr_pedestriansobj
    0x00348540 -B-> ptr_vehiclesobj
    0x00348544 -A-> ptr_buildingsIPL
    0x00348548 -A-> ptr_treadablesIPL
    0x0034854C -B-> ptr_worldobj
    0x00348550 -A-> ptr_dummysIPL
    0x00348554 -B-> ptr_audioscriptobj
    */

    /* VCS
    0xFFFFC190 -A-> PTR_PtrNode
    0xFFFFC194 -A-> PTR_EntryInfoNode
    0xFFFFC198 -B-> ptr_pedestriansobj
    0xFFFFC19C -B-> ptr_vehiclesobj
    0xFFFFC1A0 -A-> ptr_buildingsIPL
    0xFFFFC1A4 -A-> ptr_treadablesIPL
    0xFFFFC1A8 -B-> ptr_worldobj
    0xFFFFC1AC -B-> ptr_businessobj
    0xFFFFC1B0 -A-> ptr_dummysIPL
    0xFFFFC1B4 -B-> ptr_audioscriptobj
    */

  uaddr temp;

  /// Pedestrians
  temp = Read(uaddr, ptr_pedestriansobj + gp_);
  if( ValidMemAddress(temp) ) {
    peds_base = Read(uaddr, temp); // memory address of first PED Object
    peds_max = Read(usize, temp + 0x8); // maximum ped objs possible -> SP: 60 LCS | 70 VCS
    peds_cur = getPedActiveObjects(peds_base, peds_max, var_pedobjsize);
  }

  /// Vehicles
  temp = Read(uaddr, ptr_vehiclesobj + gp_);
  if( ValidMemAddress(temp) ) {
    vehicles_base = Read(uaddr, temp); // memory address of first Vehicle Object
    vehicles_max = Read(usize, temp + 0x8); // maximum vehcile objs possible -> SP:
    vehicles_cur = getVehicleActiveObjects(vehicles_base, vehicles_max, var_vehobjsize);
  }


  /// World Objects
  temp = Read(uaddr, ptr_worldobj + gp_);
  if( ValidMemAddress(temp) ) {
    worldobjs_base = Read(uaddr, temp);
    worldobjs_max = Read(usize, temp + 0x8);
    worldobjs_cur = getWorldActiveObjects(worldobjs_base, worldobjs_max, var_wldobjsize);
  }


  /// Business Objects
/*if( GameManager.game == GTA_VCS ) {
    temp = Read(uaddr, ptr_businessobj + gp_);
    if( ValidMemAddress(temp) ) {
      businessobjs_base = Read(uaddr, temp);
      businessobjs_max = Read(usize, temp + 0x8);
      businessobjs_cur = getWorldActiveObjects(businessobjs_base, businessobjs_max, var_bsnobjsize); // THIS IS THE OBJ FUNCTION!
    }
  }*/

  /// Buildings.ipl
  temp = Read(uaddr, ptr_buildingsIPL + gp_);
  if( ValidMemAddress(temp) ) {
    buildingsIPL_base = Read(uaddr, temp);
    buildingsIPL_max = Read(usize, temp + 0x8); // LCS: 6315 slots
  }

  /// Treadables.ipl
  if( GameManager.game == GTA_LCS ) { // missing ptr for VCS ? :/
    temp = Read(uaddr, ptr_treadablesIPL + gp_);
    if( ValidMemAddress(temp) ) {
      treadablesIPL_base = Read(uaddr, temp);
      treadablesIPL_max = Read(usize, temp + 0x8); // LCS: 1219 slots
    }
    }

  /// Dummys.ipl
  temp = Read(uaddr, ptr_dummysIPL + gp_);
  if( ValidMemAddress(temp) ) {
    dummysIPL_base = Read(uaddr, temp);
    dummysIPL_max = Read(usize, temp + 0x8); // LCS: 2575 slots
  }


  /// pedcols.dat (VCS only) & carcols.dat
  if( GameManager.game == GTA_VCS )  {
    temp = Read(uaddr, ptr_carcolsDAT + gp_);
    if( ValidMemAddress(temp) ) {
      pedcolsDAT_base = Read(uaddr, temp + 0x8);
      carcolsDAT_base = pedcolsDAT_base + (var_carcolsdatslotsize * var_carcolsdatslots); // vcs carcols are right behind pedcols
    }
  } else { // LCS carcols.dat
    carcolsDAT_base = Read(uaddr, ptr_carcolsDAT) + 0x4; // 0x4 padding
  }


  /// Currently used Objects
  pickups_cur   = getPickupsActiveObjects(global_pickups, var_pickupslots, var_pickupslotsize);
  mapicons_cur  = getMapiconsActiveObjects(GameManager.game == GTA_LCS ? global_radarblips : (Read(uaddr, global_radarblips+gp_)+var_radarblipspadding), var_radarblipslots, var_radarblipslotsize);
  vehspawns_cur = getVehicleWorldSpawnSlotActiveObjects(addr_vehiclesworldspawn);
  garage_cur    = getGarageVehicleActiveObjects(global_garagedata);


  /// trigger Stock Button Cheats
  if( key_to_pad ) { // by ugly gamecode patching to make this work (easier than calling func)
    DEBUG_LOG("%lu: key_to_pad = 0x%lu", getGametime(), key_to_pad );
    Write(byte, addr_buttoncheat + 0x3, 0x14); //bne

    if( key_to_pad != 0x32 ) { // no need to set if R Trigger
      Write(byte, addr_buttoncheat + 0x10, key_to_pad); // custom key
    }
    key_to_pad = 0x00;

  } else { // code restore taken care of next in loop..
    if( Read(byte, addr_buttoncheat + 0x3) == 0x14 ) { // reset
      Write(byte, addr_buttoncheat + 0x3, 0x10); // beq (reset)

      if( Read(byte, addr_buttoncheat + 0x10) != 0x32 ) {
        Write(byte, addr_buttoncheat + 0x10, 0x32); // reset "R-Trigger"
      }
    }
  } ClearICache(addr_buttoncheat); // has to be here?! (otherwise R Trigger crashes VCS)


  /// after teleport with vehicle handler
  SetPlayerPositionFixForVehicle();


  /// check cheats FUNC_CHECK
  checkCheats();


  /// patch some things once after spawn (custom vehicle colors, make rc vehicles driveable etc..)
  static bool once = true;
  if( gametimer < menuopendelay*2 && gametimer >= menuopendelay ) { // window between gametime 2000 to 4000
    if( once ) {
      applyOnce();
      /* if( flag_use_advaconfig ) { // scrapped because config gets too big on PSP to handle :(
      load_config_block(GameManager.game == GTA_LCS ? "LVEH" : "VVEH", addr_vehiclesworldspawn); // custom spawns from config
      load_config_block(GameManager.game == GTA_LCS ? "LVCO" : "VVCO", carcolsDAT_base); // custom vehicle colors from config
      if(LCS) load_config_block(GameManager.game == GTA_LCS ? "LHND" : "VHND", Read(uaddr, ptr_handlingCFG + gp_) + 0x20); // TODO: VCS
      load_config_block(GameManager.game == GTA_LCS ? "LPTC" : "VPTC", Read(uaddr, ptr_particleCFG + gp_)); // particles
      load_config_block(GameManager.game == GTA_LCS ? "LPST" : "VPST", Read(uaddr, Read(uaddr, ptr_pedstatTable+gp_))); // Pedstats
      load_config_block(GameManager.game == GTA_LCS ? "LWPN" : "VWPN", Read(uaddr, Read(uaddr, ptr_weaponTable+gp_) + 4)); // Weapon.dat
      } */ once = false; // has been applied
    }
  } else once = true; // re-set to 1 for next time (out of window at this point)

  /// apply cheats FUNC_APPLY
  if( gametimer >= menuopendelay )
    applyCheats();

  /////////////////////////////////////////////

  //sceKernelDcacheWritebackAll();
  //sceKernelDcacheWritebackInvalidateAll();

  return cur_micros;
}

void (* CPad_Update)(CPad *this, int16 pad);
void CPad_UpdatePatched(CPad *this, int16 pad) { // LCS & VCS
  CPad_Update(this, pad);

  static bool debug_btap = true;
  if( debug_btap ) {
    DEBUG_LOG("%lu: CPad::UpdatePatched() ran the first time", getGametime() );
    debug_btap = false;
  }

  /// process button inputs
  buttonInput();

  /// block button inputs for game
  if( Control.blockMainGameControls ) {
    this->NewState.LeftShoulder1   = 0;
    this->NewState.RightShoulder1  = 0;
    this->NewState.DPadUp          = 0;
    this->NewState.DPadDown        = 0;
    this->NewState.DPadLeft        = 0;
    this->NewState.DPadRight       = 0;
    this->NewState.Select          = 0;
    this->NewState.Square          = 0;
    this->NewState.Triangle        = 0;
    this->NewState.Cross           = 0;
    this->NewState.Circle          = 0;
  }
}


/** cWorldStream_Render **************************************
mode 0 - streets, some buildings
mode 1 - more detailed buildings and interior
mode 2 - everything with transparency like trees, windows etc
**************************************************************/
void (* cWorldStream_Render)(void *this, int mode);
void cWorldStream_Render_Patched(void *this, int mode) { // World is rendered -> allow cheat menu

  static bool debug_cwsrp = true;
  if( debug_cwsrp ) {
    DEBUG_LOG("%lu: cWorldStream::Render_Patched() ran the first time", getGametime() );
    debug_cwsrp = false;
  }

  #if GAME_LOGGING
  if( mode == 0 )
    drawGameLog(); // TODO: move to different hooked func
  #endif

  #ifdef MEMORY
  if( GameManager.gameEboot == GTA_LCS_ULUS10041_3_00 && mode == 0 )
    drawMemoryUsage(); // TODO: move to different hooked func
  #endif

  if( mode == 0 )
  {
    if( gametimer >= menuopendelay ) // delay after new game
      draw();

    if ( gametimer >= 1000 )
    {
      #if !LITE
      if ( pluginMemory.ExtraMemory )
      {
        #ifdef LANG
        static bool lang_ran = false;
        if (!lang_ran)
        {
          langTableSetup(currLanguageID);
          lang_ran = true;
        }
        #endif
      }
      #endif
    }
  }

  cWorldStream_Render(this, mode); // continue
}

void (* FUN_002c22a0)(int param_1); // something with initiate text render attributes in PauseMenu -> game is paused -> do not allow menu
void FUN_002c22a0_patched(int param_1) { // VCS
  stopMenu();
  FUN_002c22a0(param_1); // continue
}

void (* FUN_002db0c0)(int param_1); // something when in PauseMenu -> game is paused -> do not allow menu
void FUN_002db0c0_patched(int param_1) { // LCS
  stopMenu();
  FUN_002db0c0(param_1); // continue
}

int (*_checkCustomTracksReady)(int param_1); // return 1 if there is at least one custom track file in the savegame
int _checkCustomTracksReady_patched(int param_1) {
  if( flag_customusic > 0 )
    return true; // found at least 1 track

  return _checkCustomTracksReady(param_1);
}

char *msg1 = NULL;
char *msg2 = NULL;

void (*Loadscreen)(char * string1, char * string2, char *txdname, uint32 param_4);
void Loadscreen_patched(char * string1, char * string2, char *txdname, uint32 param_4) {
  //if( txdname != NULL )
    //DEBUG_LOG("%lu: Loadscreen_patched(%s)", getGametime(), txdname);

  /// backup debug messages for use in "DrawLoadingBar_patched"
  msg1 = string1;
  msg2 = string2;

  if( random_loadscreens(FUNC_CT(FUNC_GET_STATUS), false, -1) ) {
    static int prev = -1;
    int new = -1;

    usize whitelist_size = 12;
    const u8str whitelist[] = { "loadsc0", // replace if matches one of these
                  "loadsc1",
                  "loadsc2",
                  "loadsc3",
                  "loadsc4", // VCS
                  "loadsc5", // VCS
                  "loadsc6", // VCS
                  "loadsc7", // VCS
                  "loadsc8", // VCS
                  "loadsc9", // VCS
                  "loadsc10", // VCS
                  "loadsc11" }; // VCS

    usize lcs_replacers_size = 12;
    const u8str lcs_replacers[] = { "loadsc0", // the replacements to use for LCS
                    "loadsc1",
                    "loadsc2",
                    "loadsc3",
                    "mpload0", // 5
                    "mpload1",
                    "mpload2",
                    "mpload3",
                    "mpload4",
                    "mpload5", // 10
                    "mpload6",
                    "mpload7" };

    usize vcs_replacers_size = 22;
    const u8str vcs_replacers[] = { "loadsc0", // the replacements to use for VCS
                    "loadsc1",
                    "loadsc2",
                    "loadsc3",
                    "loadsc4",
                    "loadsc5",
                    "loadsc6",
                    "loadsc7",
                    "loadsc8",
                    "loadsc9",
                    "loadsc10",
                    "loadsc11",
                    "mpload0", // mp loadscreens are lower quality and look quite bad :/
                    "mpload1",
                    "mpload2",
                    "mpload3",
                    "mpload4",
                    "mpload5",
                    "mpload6",
                    "mpload7",
                    "mpload8",
                    "mpload9" };


    if( txdname != NULL ) { // load new splash (if 0 then the game uses the previously loaded)
      DEBUG_LOG("%lu: Loadscreen_patched() original: '%s'", getGametime(), txdname);
      for( array_uidx i = 0; i < whitelist_size; i++ ) {
        if( strcmp(whitelist[i], txdname) == 0 ) {
          do {
            new = rand() % (GameManager.game == GTA_LCS ? lcs_replacers_size : vcs_replacers_size); // decide which to use
            DEBUG_LOG("%lu: Loadscreen_patched() ..random new: %i aka '%s'", getGametime(), new, (GameManager.game == GTA_LCS ? lcs_replacers[new] : vcs_replacers[new]));
          } while( new == prev ); // don't use the same twice (generate new if it happoens to be the same)
          prev = new;
          DEBUG_LOG("%lu: Loadscreen_patched() ..replacing '%s' with '%s'!", getGametime(), txdname, (GameManager.game == GTA_LCS ? lcs_replacers[new] : vcs_replacers[new]));
          txdname = (char *)(GameManager.game == GTA_LCS ? lcs_replacers[new] : vcs_replacers[new]); // replace!!
        }
      }
    }
  }
  Loadscreen(string1,string2,txdname,param_4);
}

void (*DrawLoadingBar)(float param_1);
void DrawLoadingBar_patched(float param_1) {
  DrawLoadingBar(param_1);
  if( debug_loadscreens(FUNC_CT(FUNC_GET_STATUS), false, -1) ) { // only if CHEAT status is ON
    if( msg1 != NULL ) {
      if( GameManager.game == GTA_LCS ) drawStringLCS(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, 32.0f, 200.0f, WHITE, msg1);
      else drawStringVCS(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, 25.0f,  25.0f, WHITE, msg1); // alt. 210.0f (right above bar)
    }
    if( msg2 != NULL ) {
      if( GameManager.game == GTA_LCS ) drawStringLCS(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, 32.0f, 215.0f, WHITE, msg2);
      else drawStringVCS(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, 25.0f,  40.0f, WHITE, msg2); // alt. 225.0f (right above bar)
    }

  }
}

wstr (*CText_Get)(void *this, char *key);
wstr CText_GetPatched(void *this, char *key)
{
  wstr ret = CText_Get(this, key);

  #ifdef USERSCRIPTS
  if( strncmp(key, "CUST_", 5) == 0 ) // CUST_00, CUST_01, ...
  {
    array_uidx index = (array_uidx)(((key[5] - '0') * 10) + (key[6] - '0')); // sigh..
    USERSCRIPT_LOG("%s: 0x%08X", key, (uaddr)CustomGXTPoolText[index]);
    return CustomGXTPoolText[index];
  }
  #endif

  return ret;
}


#ifdef SWIM
/// fake swimming
int (*FUN_000e7d70_CCam_IsTargetInWater)(int param_1);
int FUN_000e7d70_CCam_IsTargetInWater_patched(int param_1) {
  return (fake_swimming(FUNC_CT(FUNC_GET_STATUS), -1, -1) ? 0 : FUN_000e7d70_CCam_IsTargetInWater(param_1));
}

void (*FUN_001a8d9c_CPed_ProcessBuoyancy)(int param_1);
int (*FUN_00109dac_CWaterLevel_GetWaterLevel)(float param_1,float param_2,float *param_3);
void *FUN_001a8d9c_CPed_ProcessBuoyancy_patched(int param_1) {
  FUN_001a8d9c_CPed_ProcessBuoyancy(param_1); // do buoyancy stuff first so that checkPedIsInWater() works

  //DEBUG_LOG("> %.2f %.2f 0%.2f Car: 0x%08X -> 0x%08X 0x%08X 0x%08X 0x%08X 0x%02X", param_1, param_2, param_3, param_4, param_5, param_6, param_7, param_8, param_9);

  if( fake_swimming(FUNC_CT(FUNC_GET_STATUS), -1, -1) && checkPedIsInWater(pplayer) ) {
    float test[4];
    FUN_00109dac_CWaterLevel_GetWaterLevel(Read(float, pplayer+0x30),Read(float, pplayer+0x34), test);

    float boost = 0.05f;
    int cross = (!flag_menu_running && (Control.BeingPressed(Control.config.controlsMenu.InteractItem))) ? 1 : 0; // is cross pressed bool
    float crawl = ((Control.LeftStick.y < 0.0f) && cross) ? -Control.LeftStick.y*0.3f : 0.0f; // only if stick forward & cross pressed

    //drawStringNoT(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, 20.0f, 20.0f, RED, "z = %.2f, xstick = %.2f, ystick = %.2f", test[0], xstick, ystick);

   /** TODO: ********
    * - make boost static so that player accelerates and keeps some momentum
    * - animation?! FUN_00286f88_CAnimManager_BlendAnimation
    * - camera front is where player should swim to (like player on land)
    * -
    *
   ***/

    /// TODO: turn with camera
    //Write(float, pplayer+0x10, Read(float, global_camera + 0xC4));
    //Write(float, pplayer+0x14, Read(float, global_camera + 0xC8));


    /// turn with stick
    if( Control.LeftStick.x < -0.20 || Control.LeftStick.x > 0.20 ) {
      Write(float, pplayer + 0xA8, -0.005 * Control.LeftStick.x); //turn player
    } else { // stop turning (since game thinks we are falling)
      Write(float, pplayer + 0x88, 0.0f);
    }

    /// add more speed when cross pressed
    if( cross ) {
     boost = 0.1f;
    }

    /// small jump
    if( (Control.WasPressedThisFrame(INPUT_SQUARE)) && !cross ) {
     Write(float, pplayer+0x98, 0.1f );
    }

    /// forward-thrust
    if( Control.LeftStick.y < -0.25 ) { // stick forward
      float walkingspeed_mult = 1.0f;
      if ( walking_speed(FUNC_CT(FUNC_GET_STATUS), false, -1) )
      {
        extern float walkspd_mult; // to allow "Walking Speed" cheat have effect on swim speed as well
        walkingspeed_mult = walkspd_mult;
      }

      Write(float, GTA_ADDR(pplayer, 0x70, 0x140), -Read(float, pplayer+4)*fabsf(Control.LeftStick.y*boost*walkingspeed_mult)); // thrust
      Write(float, GTA_ADDR(pplayer, 0x74, 0x144), Read(float, pplayer)*fabsf(Control.LeftStick.y*boost*walkingspeed_mult));  // thrust
    }

    /// adjust player height in water
    if( Read(float, pplayer+0x38) < test[0]-0.4f+crawl) { // -0.4f so that player is right height (lower under water)
      Write(float, pplayer+0x38, test[0]-0.4f+crawl);   // +crawl adjust (add height depending on leaning forward)
    }

    /// lean forward
    if( Control.LeftStick.y < 0.05f ) { // only forward
     Write(float, pplayer + 0x18,  Control.LeftStick.y*0.4f); // just a little
     if( cross ) // even more when cross pressed
       Write(float, pplayer + 0x18,  Control.LeftStick.y); // -0.9f
    }

    /// disable roll after falling (when getting on land again)
    Write(float, pplayer+0x4E0, Read(float, pplayer+0x4E4)); // continuously setting current dir

    /// set current weapon to be fist slot
    //Write(byte, pplayer + 0xB84, 0x00);

    /// set camera to not go below sea level
    // TODO: although only nice to have

    /// blocks falling animation
    //Write(float, pplayer + 0x1A8, 0.0f);

  }

  return 0;
}
#endif

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#ifdef PREVIEW
void *user_cheats(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {
  switch( callInfo.callType ) {
    case FUNC_READ_INPUT:
      if( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) ) {
        usercheats_create();
      }
      break;
    
    default:
      break;
  }
  return NULL;
}
#endif

#ifdef USERSCRIPTS
void *user_scripts(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {
  switch( callInfo.callType ) {
    case FUNC_READ_INPUT:
      if( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) ) {
        userscripts_create();
      }
      #ifdef HEXEDITOR
      else if( Control.WasPressedThisFrame(Control.config.controlsMenu.RunAlternativeItemFunction) ) {
        //hexeditor_create(Read(uaddr, global_ScriptSpace + gp_), 0, pluginMemory.LowestMemoryAddr, pluginMemory.HighestMemoryAddr, "> ScriptSpace");
        uaddr scriptspace = Read(uaddr, global_ScriptSpace + gp_);
        hexeditor_create(scriptspace, 1, scriptspace, scriptspace + Read(usize, global_MainScriptSize + gp_) + Read(usize, global_LargestMissionScriptSize + gp_), "> ScriptSpace");

      //} else if( Control.WasPressedThisFrame(Control.config.controlsMenu.OpenWithHexEditor) ) {
      //  hexeditor_createRead(uaddr, global_ScriptSpace + gp_) + Read(usize, global_MainScriptSize + gp_), 0, pluginMemory.LowestMemoryAddr, pluginMemory.HighestMemoryAddr, "> ScriptSpace + MainScriptSize");

      } else if( Control.WasPressedThisFrame(Control.config.controlsMenu.OpenWithHexEditor) ) {
        hexeditor_create(Read(uaddr, global_ScriptSpace + gp_) + Read(usize, global_MainScriptSize + gp_) + Read(usize, global_LargestMissionScriptSize + gp_) - 4096, 0, pluginMemory.LowestMemoryAddr, pluginMemory.HighestMemoryAddr, "> ScriptSpace + MainScriptSize + LargestMission - 4096");
      }
      #endif
      break;
    default:
      break;
  }
  return NULL;
}
#endif

#ifdef HEXEDITOR
void *hexeditor(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue)
{
  switch (callInfo.callType)
  {
    case FUNC_READ_INPUT:
      if ( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) )
        address_create();

    default:
      break;
  }

  return NULL;
}

void *hexeditpplayer(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue)
{
  switch (callInfo.callType)
  {
    case FUNC_READ_INPUT:
      if ( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) && pplayer )
        hexeditor_create(pplayer, 1, pplayer, pplayer + var_pedobjsize, "> pplayer"); // (GameManager.game == GTA_LCS ? 0xCB0 : 0xD10)

    default:
      break;
  }

  return NULL;
}

void *hexeditpcar(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue)
{
  switch (callInfo.callType)
  {
    case FUNC_READ_INPUT:
      if ( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) && pcar )
        hexeditor_create(pcar, 1, pcar, pcar + var_vehobjsize, "> pcar"); // (GameManager.game == GTA_LCS ? 0x6E0 : 0x820)

    default:
      break;
  }

  return NULL;
}
#endif

#ifdef FREECAM
void *freecam(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {

  switch( callInfo.callType ) {
    case FUNC_READ_INPUT:
      if( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) ) {
        freecam_create();

      } else if( Control.WasPressedThisFrame(Control.config.controlsMenu.OpenWithHexEditor) ) {
        #ifdef HEXEDITOR
        hex_marker_clear();

        hex_marker_addx(GTA_ADDR(global_camera, 0x340, 0x90), sizeof(float)); // camera_x
        hex_marker_addx(GTA_ADDR(global_camera, 0x344, 0x94), sizeof(float)); // camera_y
        hex_marker_addx(GTA_ADDR(global_camera, 0x348, 0x98), sizeof(float)); // camera_z

        hex_marker_addx(GTA_ADDR(global_camera, 0x254, 0x198), sizeof(float)); // fov

        hex_marker_addx(GTA_ADDR(global_camera, 0x330, 0x80), sizeof(float)); // cam_coord_x1
        hex_marker_addx(GTA_ADDR(global_camera, 0x334, 0x84), sizeof(float)); // cam_coord_y1
        hex_marker_addx(GTA_ADDR(global_camera, 0x338, 0x88), sizeof(float)); // cam_coord_z1

        hex_marker_addx(GTA_ADDR(global_camera, 0x360, 0xD0), sizeof(float)); // cam_coord_x2
        hex_marker_addx(GTA_ADDR(global_camera, 0x364, 0xD4), sizeof(float)); // cam_coord_y2
        hex_marker_addx(GTA_ADDR(global_camera, 0x368, 0xD8), sizeof(float)); // cam_coord_z2

        hex_marker_addx(GTA_ADDR(global_camera, 0xCC, 0x798), sizeof(float)); // in vehicle camera mode (used to unbind cam)
        hexeditor_create(global_camera, 1, global_camera, pluginMemory.HighestMemoryAddr, "> camera location");
        #endif
      }
      break;
    
    default:
      break;
  }
  return NULL;
}
#endif

/////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

void *fps_toggle(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {
  static bool status;

  switch( callInfo.callType ) {
    case FUNC_GET_STATUS:
      return (int*)status;

    case FUNC_READ_INPUT:
      if( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) ) { // CROSS
        flag_draw_FPS = status = !status;
      } break;
    
    case FUNC_SET:
      flag_draw_FPS = status = defaultStatus;
      break;
    
    default:
      break;
  }

  return NULL;
}

void *mem_toggle(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {
  static bool status;

  switch( callInfo.callType ) {
    case FUNC_GET_STATUS:
      return (int*)status;

    case FUNC_READ_INPUT:
      if( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) ) { // CROSS
        flag_draw_MEM = status = !status;
      } break;

    case FUNC_SET:
      flag_draw_MEM = status = defaultStatus;
      break;
    
    default:
      break;
  }

  return NULL;
}


void *coords_toggle(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {
  static bool status;

  switch( callInfo.callType ) {
    case FUNC_GET_STATUS:
      return (int*)status;

    case FUNC_READ_INPUT:
      if( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) ) { // CROSS
        flag_draw_COORDS = status = !status;
      } break;

    case FUNC_SET:
      flag_draw_COORDS = status = defaultStatus;
      break;
    
    default:
      break;
  }

  return NULL;
}

char speed[16];
char gear[16];
void *speedometer_toggle(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {
  static bool status;
  static bool real = false;
  static uint8 unit = 0; // 0 -> mp/h, 1 -> km/h

  switch( callInfo.callType ) {
    case FUNC_GET_STATUS:
      return (int*)status;

    case FUNC_GET_VALUE:
      return (int*)(int)unit;

    case FUNC_GET_STRING:
      return (real ? BOOLSTRCUSTOM(unit == 0, "mph (real)", "km/h (real)") : BOOLSTRCUSTOM(unit == 0, "mph", "km/h"));

    case FUNC_APPLY:
      if( pcar ) {
        /// speed (Example: "ESPRIT" 1.065 (fMaxVelocity) * 180 * 1.2 = 230 km/h as set in beta handling.cfg)  See: https://github.com/guard3/g3DTZ/blob/e22a1a2295fe136e702153aabb391453be9f6305/source/core/HandlingMgr.cpp#L13
        snprintf(speed, sizeof(speed), BOOLSTRCUSTOM(unit == 0, "%.0f mph", "%.0f km/h"), getVehicleSpeed() * 180.0f * (real ? 1 : 1.2f) * (unit == 1 ? 1 : 0.621371f)); // og CD used raw speed calculated from moving vector

        /// gears
        snprintf(gear, sizeof(speed), _t("Gear: %X"), getVehicleCurrentGear( pcar ) );
      }
      break;

    case FUNC_READ_INPUT:
      if( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) ) { // CROSS
        flag_draw_SPEEDO = status = !status;
      } else if( Control.WasPressedThisFrame(Control.config.controlsMenu.RunAlternativeItemFunction) ) { // SQUARE
        real = !real;
      } else if( Control.MenuDirectionalBeingHeld(INPUT_LEFT) ) { // LEFT
        unit = 0; // mp/h
      } else if( Control.MenuDirectionalBeingHeld(INPUT_RIGHT) ) { // RIGHT
        unit = 1; // km/h
      } break;

    case FUNC_SET:
      flag_draw_SPEEDO = status = defaultStatus;

      if( defaultValue >= 0 && defaultValue < 2 ) unit = (uint8)defaultValue;
      else unit = 0; // mp/h
      break;
    
    default:
      break;
  }

  return NULL;
}


#ifdef DEBUG
extern bool flag_draw_DBGVALS;
void *debug_vars(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {
  static bool status;

  switch( callInfo.callType ) {
    case FUNC_GET_STATUS:
      return (int*)status;

    case FUNC_READ_INPUT:
      if( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem)) { // CROSS
        flag_draw_DBGVALS = status = !status;
      }
      break;

    case FUNC_SET:
      status = flag_draw_DBGVALS = defaultStatus;
      break;
    
    default:
      break;
  }

  return NULL;
}
void *debug_monitor(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {

  static bool status;
  static array_uidx i = 0; // default position
  static const u8str list_names[] = {"General",  // 0
                                        "Globals",  // 1
                                        "Player",   // 2
                                        "Vehicle",  // 3
                                        "tests",    // 4
                                        "5"};       // 5

  static array_size list_size = ARRAY_SIZE(list_names) - 1;

  switch( callInfo.callType ) {
    case FUNC_GET_STATUS:
      return (int*)status;

    case FUNC_GET_VALUE: // for config
      return (int*)(int)i;

    case FUNC_GET_STRING:
      return (void *)list_names[i];

    case FUNC_APPLY:
      if( !flag_menu_running ) {
        if( i == 0 ) { // General
          drawStringNoTVarg(ALIGN_CENTER, FONT_DIALOG, SIZE_SMALL, SHADOW_OFF, 240.0f, 5.0f, AZURE, "General");

          /// Text Address
          drawStringNoT(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, 10.0f, 20.0f, WHITE, "TextAddr = 0x%08lX", GameManager.modInfo.TextAddr);

          /// Text Size
          drawStringNoT(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, 10.0f, 40.0f, WHITE, "TextSize = 0x%08lX", GameManager.modInfo.TextSize);

          /// Data Size
          drawStringNoT(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, 10.0f, 60.0f, WHITE, "DataSize = 0x%08lX", GameManager.modInfo.DataSize);

          /// Global Pointer Register
          drawStringNoT(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, 10.0f, 80.0f, WHITE, "$gp = 0x%08X (0x%08lX)", gp_, FROMTEXTADDR(gp_));

          /// Current Platform
          drawStringNoT(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, 10.0f, 120.0f, WHITE, "Platform: %s", PlatformManager.fullName);

        } else if( i == 1 ) { // Globals
          drawStringNoT(ALIGN_CENTER, FONT_DIALOG, SIZE_SMALL, SHADOW_OFF, 240.0f, 5.0f, AZURE, "Globals");

          /// gametimer
          drawStringNoT(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, 10.0f, 20.0f, YELLOW, "gametimer = %i", gametimer);


          /// weather globals
          if ( GameManager.game == GTA_LCS )
          {
            drawStringNoT(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, 10.0f, 40.0f, YELLOW, "weather: %i, %i, %i",
              Read(int16, global_weather), Read(int16, global_weather + 0x2), Read(int16, global_weather + 0x84));
          }
          else
          {
            drawStringNoT(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, 10.0f, 40.0f, YELLOW, "weather: %i, %i, %i",
              Read(int16, global_weather + gp_), Read(int16, global_weather + 0x8 + gp_), Read(int16, global_weather + 0x794 + gp_));
          }

           /// global_currentisland
          drawStringNoT(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, 10.0f, 60.0f, YELLOW, "island = %i", island);

          /// global_systemlanguage
          drawStringNoT(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, 10.0f, 80.0f, YELLOW, "language = %i", language);

          /// global_ismultiplayer
          drawStringNoT(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, 10.0f, 100.0f, YELLOW, "multiplayer = %i", multiplayer);


          //drawStringNoT(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, 40.0f, 70.0f, CYAN, "DAT_0035a288: 0x%X", Read(uint32, TEXTADDR(0x035a288)));
          //drawStringNoT(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, 40.0f, 90.0f, CYAN, "DAT_0035a28c: 0x%X", Read(uint32, TEXTADDR(0x035a28C)));
          //drawStringNoT(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, 40.0f, 110.0f, CYAN, "DAT_00354b9c: 0x%X (max)", Read(usize, (TEXTADDR(0x0354b9c)));
          //drawStringNoT(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, 40.0f, 130.0f, CYAN, "DAT_00354ba0: 0x%X (media max)", Read(usize, TEXTADDR(0x0354ba0));

        } else if( i == 2 ) { // pplayer
          drawStringNoTVarg(ALIGN_CENTER, FONT_DIALOG, SIZE_SMALL, SHADOW_OFF, 240.0f, 5.0f, AZURE, "pplayer");

          if( pplayer ) {
            drawStringNoT(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, 10.0f, 20.0f, WHITE, "pplayer = 0x%08lX", pplayer);
            drawStringNoT(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, 10.0f, 40.0f, CYAN, "Mass = %.2f, %.2f", Read(float, pplayer+0xD0), Read(float, pplayer+0xD4));
            drawStringNoT(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, 10.0f, 60.0f, CYAN, "animation: 0x%0X", Read(byte, GTA_ADDR(pplayer, 0x250, 0x894)));
            drawStringNoT(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, 10.0f, 80.0f, CYAN, "health = %.2f", getPedHealth(pplayer));
            drawStringNoT(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, 10.0f, 100.0f, CYAN, "armor = %.2f", getPedArmor(pplayer));
            drawStringNoT(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, 10.0f, 120.0f, CYAN, "facing = %.2f", getPedFacingDirectionInDegree(pplayer));
            drawStringNoT(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, 10.0f, 140.0f, CYAN, "drowning = %s", BOOLSTR(getPedDrowning(pplayer)));
            drawStringNoT(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, 10.0f, 160.0f, CYAN, "isPedInAir = %s", BOOLSTR(isPedInAir(pplayer)));
          }


        } else if( i == 3 ) { // pcar
          drawStringNoTVarg(ALIGN_CENTER, FONT_DIALOG, SIZE_SMALL, SHADOW_OFF, 240.0f, 5.0f, AZURE, "pcar");

          if( pcar ) {
            drawStringNoT(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, 10.0f, 20.0f, WHITE, "pcar: 0x%08lX", pcar);
            drawStringNoT(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, 10.0f, 40.0f, AZURE, "pcar_id = 0x%02X", pcar_id);
            drawStringNoT(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, 10.0f, 60.0f, AZURE, "pcar_type = 0x%02X", pcar_type);
            drawStringNoT(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, 10.0f, 80.0f, AZURE, "isVehicleInWater = %s", BOOLSTR(isVehicleInWater(pcar)));
            drawStringNoT(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, 10.0f, 100.0f, AZURE, "isVehicleInAir = %X", isVehicleInAir(pcar));
            drawStringNoT(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, 10.0f, 120.0f, AZURE, "isVehicleUpsideDown = %X", isVehicleUpsideDown(pcar));
            drawStringNoT(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, 10.0f, 140.0f, AZURE, "health = %.2f", getVehicleHealth(pcar));
            drawStringNoT(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, 10.0f, 160.0f, AZURE, "speed = %.2f", getVehicleSpeed());
          }


        } else if( i == 4 ) { // tests
          drawStringNoTVarg(ALIGN_CENTER, FONT_DIALOG, SIZE_SMALL, SHADOW_OFF, 240.0f, 5.0f, AZURE, "tests");

          //drawStringNoT(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, 20.0f, 120.0f, WHITE, "TESTVAL1 = 0x%08X -> 0x%08X", TESTVAL1, *(int*)(TESTVAL1+gp_));
          //drawStringNoT(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, 20.0f, 120.0f, WHITE, "TESTVAL1 = 0x%08X", TESTVAL1);
          //drawStringNoT(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, 20.0f, 140.0f, WHITE, "TESTVAL2 = 0x%08X", TESTVAL2);
          //drawStringNoT(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, 20.0f, 160.0f, WHITE, "TESTVAL3 = 0x%08X", TESTVAL3);

        } else {
          //error
        }

      }
      break;

    case FUNC_READ_INPUT:
      if( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem)) { // CROSS
        if( status ) {
          flag_draw_DEBUG = false;
          status = false;
        } else {
          flag_draw_DEBUG = true;
          status = true;
        }

      } else if( Control.MenuDirectionalBeingHeld(INPUT_LEFT) && i > 0) { // LEFT
        i--;

      } else if( Control.MenuDirectionalBeingHeld(INPUT_RIGHT) && i < list_size) { // RIGHT
        i++;

      }
      break;

    case FUNC_SET:
      status = flag_draw_DEBUG = defaultStatus;
      i = 0;
      if( defaultValue >= 0 && defaultValue < list_size )
        i = defaultValue;
      break;
    
    default:
      break;
  }

  return NULL;
}
#endif


#ifdef LANG
void *update_lang_strings(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue)
{
  switch ( callInfo.callType )
  {
    case FUNC_READ_INPUT:
      if ( Control.WasReleasedThisFrame(Control.config.controlsMenu.InteractItem) )
        langTableUpdate(currLanguageID);
      break;

    default:
      break;
  }
  
  return NULL;
}
#endif

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


void *cdr_freezegameinmenu(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {
  static bool status;
  static int state = 0; // merry-go-round to acomplish one-time-apply only

  switch( callInfo.callType ) {
    case FUNC_GET_STATUS: return (int*)status;
    case FUNC_APPLY:
      if( state == 1 ) {
        freezegame_enable:
        setFreezeGame(ON);
        state = 2;
      }
      if(state == 3) {
        freezegame_disable:
        setFreezeGame(OFF);
        state = 0;
      }
      break;

    case FUNC_CHECK:
      if( state == 0 && flag_menu_running == 1 ) state = 1; // to be frozen
      if( state == 2 && !flag_menu_running ) state = 3; // to be unfrozen
      break;

    case FUNC_READ_INPUT:
      if( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) ) { // CROSS
        if( status ) {
          setFreezeGame(OFF);
          state = 0;
        }
        status = !status;
      } break;
    case FUNC_SET:
      status = defaultStatus;
      if(status && flag_menu_running ) goto freezegame_enable;
      else if(status && flag_menu_running ) goto freezegame_disable;
      break;
    
    default:
      break;
  }

  return NULL;
}


void *cdr_allowuiblocking(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {
  static bool status;

  switch( callInfo.callType ) {
    case FUNC_GET_STATUS: return (int*)status;
    case FUNC_READ_INPUT:
      if( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) ) { // CROSS
        flag_ui_blocking = status = !status;
      } break;
    case FUNC_SET:
      flag_ui_blocking = status = defaultStatus;
      break;
    
    default:
      break;
  }

  return NULL;
}


void *cdr_uselegend(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {
  static bool status;

  switch( callInfo.callType ) {
    case FUNC_GET_STATUS: return (int*)status;
    case FUNC_READ_INPUT:
      if( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) ) { // CROSS
        flag_use_legend = status;
        showoptions = status ? 13 : 15;
        status = !status;
      } break;
    case FUNC_SET:
      status = defaultStatus;
      flag_use_legend = !status;
      showoptions = !status ? 13 : 15;
      break;
    
    default:
      break;
  }
  return NULL;
}


void *cdr_alternativefont(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {
  static bool status;

  switch( callInfo.callType ) {
    case FUNC_GET_STATUS: return (int*)status;
    case FUNC_READ_INPUT:
      if( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) ) { // CROSS
        flag_use_cataltfont = status = !status;
      } break;
    case FUNC_SET:
      flag_use_cataltfont = status = defaultStatus;
      break;
    
    default:
      break;
  }

  return NULL;
}

void *cdr_swapacceleration(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {
  switch( callInfo.callType ) {
    case FUNC_GET_STATUS: return (int*)(Control.config.controlsOthers.AccelerateVehicle == INPUT_R);
    case FUNC_READ_INPUT:
      if( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) ) { // CROSS
        Control.config.controlsOthers.AccelerateVehicle = Control.config.controlsOthers.AccelerateVehicle == INPUT_CROSS ? INPUT_R : INPUT_CROSS;
      } break;
    case FUNC_SET:
      Control.config.controlsOthers.AccelerateVehicle = defaultStatus ? INPUT_R : INPUT_CROSS;
      break;
    
    default:
      break;
  }

  return NULL;
}

void *cdr_swapinteractbutton(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {
  static bool status;
  switch( callInfo.callType ) {
    case FUNC_GET_STATUS: return (int*)(status);
    case FUNC_READ_INPUT:
      if( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) ) { // CROSS
        status = !status;

        SETCONTROLFROMSTATUS:
        Control.config.controlsMenu.InteractItem = status ? INPUT_CIRCLE : INPUT_CROSS;
        Control.config.controlsMenu.DisableItem = status ? INPUT_CROSS : INPUT_CIRCLE;
        Control.config.controlsMenu.ExitEditor = status ? INPUT_CROSS : INPUT_CIRCLE;
      } break;
    case FUNC_SET:
      status = defaultStatus;
      goto SETCONTROLFROMSTATUS;
      break;
    
    default:
      break;
  }

  return NULL;
}

#ifdef CONFIG
void *cdr_liveconfig(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {
  static bool status;

  switch( callInfo.callType ) {
    case FUNC_GET_STATUS: return (int*)status;
    case FUNC_READ_INPUT:
      if( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) ) { // CROSS
        flag_use_liveconfig = status = !status;
      } break;
    case FUNC_SET:
      flag_use_liveconfig = status = defaultStatus;
      break;
    
    default:
      break;
  }

  return NULL;
}
#endif

void *cdr_showpopular(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {
  static bool status;

  switch( callInfo.callType ) {
    case FUNC_GET_STATUS: return (int*)status;
    case FUNC_READ_INPUT:
      if( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) ) { // CROSS
        category_index[CAT_ALIAS] = status = !status;
      } break;
    case FUNC_SET:
      category_index[CAT_ALIAS] = status = defaultStatus;
      break;
    
    default:
      break;
  }

  return NULL;
}

void *cdr_collapsecats(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {
  static bool status;

  switch( callInfo.callType ) {
    case FUNC_GET_STATUS: return (int*)status;
    case FUNC_READ_INPUT:
      if( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) ) { // CROSS
        flag_coll_cats = status = !status;
        if( status ) {
          collapsecats_disable:
          memset(&category_index, true, CAT_COUNTER);
          category_index[CAT_ALIAS] = false;
        }
      } break;
    case FUNC_SET:
      flag_coll_cats = status = defaultStatus;
      if( !status ) goto collapsecats_disable;
      break;
    
    default:
      break;
  }

  return NULL;
}

void *cdr_autostartmenu(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {
  static bool status;

  switch( callInfo.callType ) {
    case FUNC_GET_STATUS: return (int*)status;
    case FUNC_READ_INPUT:
      if( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) ) { // CROSS
        flag_menu_start = status = !status;
      } break;
    case FUNC_SET:
      flag_menu_start = status = defaultStatus;
      break;
    
    default:
      break;
  }

  return NULL;
}

#ifdef LANG

char langBuf[48];

void *cdr_changelang(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {
  static bool status;
  static LangID langID = LANG_ENGLISH;

  switch( callInfo.callType ) {

    case FUNC_GET_STATUS:
      return (int*)status;

    case FUNC_GET_VALUE:
      return (int*)langID;

    case FUNC_GET_STRING:

      // Lang files not found
      if ( !main_file_table || main_file_table->size==1 ) {
        snprintf(langBuf, sizeof(langBuf), "English (United States)");
        return (void*)langBuf;
      }

      // Versions don't match (probably old)
      if ( !STR_EMPTY(main_file_table->lang_files[langID]->version) && strcmp(main_file_table->lang_files[langID]->version, PLUGIN_VERSION) != 0 ) {
        snprintf(langBuf, sizeof(langBuf), "%s (%s)", main_file_table->lang_files[langID]->lang_name, main_file_table->lang_files[langID]->version);
        return (void*)langBuf;
      }

      snprintf(langBuf, sizeof(langBuf), "%s", main_file_table->lang_files[langID]->lang_name);
      return (void*)langBuf;

    case FUNC_READ_INPUT:
      if ( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) && currLanguageID != langID ) {
        langTableUpdate(langID);
        status = true;
      }

      else if( Control.MenuDirectionalBeingHeld(INPUT_LEFT) && langID > 0 && ( main_file_table && main_file_table->size > 1 )) {
        langID--;
        status = (currLanguageID == langID);
      }

      else if ( Control.MenuDirectionalBeingHeld(INPUT_RIGHT) && main_file_table && (usize)langID < main_file_table->size-1 ) {
        langID++;
        status = (currLanguageID == langID);
      }

	    else if ( Control.WasPressedThisFrame(Control.config.controlsMenu.DisableItem) ) {
        langID = LANG_ENGLISH;
        langTableUpdate(langID);
        status = true;
      }
      break;

    case FUNC_SET:
      status = defaultStatus;
      if ( defaultValue >= 0 && defaultValue <= LANG_FILES_LIMIT-1 ) {
        langID = (LangID)defaultValue;
      } else {
        langID = LANG_ENGLISH;
      }
      currLanguageID = langID;
      status = true;
      break;
    
    default:
      break;
  }

  return NULL;
}

#endif

void load_defaults() { // set all cheats to default value (values from main_menu_sp)
  // DEBUG_LOG("%lu: load_defaults()", getGametime());

  for( usize i = 0; i < main_menu_size; i++ ) {
    if( main_menu[i].conf_id != 0 && main_menu[i].def_stat != -1 ) {
      DEBUG_LOG("%lu: for: '0x%04X'", getGametime(), main_menu[i].conf_id);
      main_menu[i].function(FUNC_CI(FUNC_SET, .category = main_menu[i].cat), main_menu[i].def_stat, 0xDEADBEEF); // set def_stat from CDRMenuItem  -> the cheats have to reset themself to default value
      ///arg2: is default_value of cheat but is set inside FUNC_SET if necessary
    }
  }

  // For the 3 guys that happen to play the japanese version
  cdr_swapinteractbutton(FUNC_CT(FUNC_SET), GameManager.IsJapanese(), 0);
}

void *menu_load_defaults(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue)
{
  switch ( callInfo.callType )
  {
    case FUNC_READ_INPUT:
      if ( Control.WasReleasedThisFrame(Control.config.controlsMenu.InteractItem) )
        load_defaults();

    default:
      break;
  }

  return NULL;
}

#ifdef CONFIG
void *menu_save_config(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue)
{
  switch ( callInfo.callType )
  {
    case FUNC_READ_INPUT:
      if ( Control.WasReleasedThisFrame(Control.config.controlsMenu.InteractItem) )
        save_config();

    default:
      break;
  }
  
  return NULL;
}

void *menu_load_config(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue)
{
  switch ( callInfo.callType )
  {
    case FUNC_READ_INPUT:
      if ( Control.WasReleasedThisFrame(Control.config.controlsMenu.InteractItem) )
        load_config();

    default:
      break;
  }
  
  return NULL;
}
#endif

static void exit_game() {
  INFO_LOG("%lu: exit_game()", getGametime());

  /// TODO: needs a save_thread still running check probably
  flag_use_liveconfig = false; // in case its true
  closeMenu(); // config will not be saved now

  free_alloc_mem_cdr();
  sceKernelExitGame();
}

void *menu_exit_game(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue)
{
  switch ( callInfo.callType )
  {
    case FUNC_READ_INPUT:
      if ( Control.WasReleasedThisFrame(Control.config.controlsMenu.InteractItem) )
        exit_game();

    default:
      break;
  }
  
  return NULL;
}

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

static void bttncht_givehealth() {
  if( GameManager.game == GTA_LCS ) activateCheatCode(L, R, CROSS, L, R, SQUARE, L, R);
  else activateCheatCode(UP, DOWN, LEFT, RIGHT, CIRCLE, CIRCLE, L, R);
}

void *menu_bttncht_givehealth(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue)
{
  switch (callInfo.callType)
  {
    case FUNC_READ_INPUT:
      if ( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) )
        bttncht_givehealth();

    default:
      break;
  }

  return NULL;
}

static void bttncht_givearmor() {
  if( GameManager.game == GTA_LCS ) activateCheatCode(L, R, CIRCLE, L, R, CROSS, L, R);
  else activateCheatCode(UP, DOWN, LEFT, RIGHT, SQUARE, SQUARE, L, R);
}

void *menu_bttncht_givearmor(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue)
{
  switch (callInfo.callType)
  {
    case FUNC_READ_INPUT:
      if ( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) )
        bttncht_givearmor();

    default:
      break;
  }

  return NULL;
}

static void bttncht_givemoney() { // MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue

  /* switch( callInfo.callType ) {
    case FUNC_READ_INPUT:
      if( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) ) {*/
        if( GameManager.game == GTA_LCS ) activateCheatCode(L, R, TRIANGLE, L, R, CIRCLE, L, R);
        else activateCheatCode(UP, DOWN, LEFT, RIGHT, CROSS, CROSS, L, R);

      /*} else if( Control.WasPressedThisFrame(Control.config.controlsMenu.OpenWithHexEditor) ) {
        #ifdef HEXEDITOR
        hex_marker_clear();

        hex_marker_addx(GTA_ADDR(global_buttoninput, 0x95, 0xA9), sizeof(int));
        hex_marker_addx(GTA_ADDR(global_buttoninput, 0x95, 0xA9) + 0x4 , sizeof(int));

        hexeditor_create(GTA_ADDR(global_buttoninput, 0x95, 0xA9), 1, pluginMemory.LowestMemoryAddr, pluginMemory.HighestMemoryAddr, "> global_buttoninput");
        #endif
      }
      break;
  } */
}

void *menu_bttncht_givemoney(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue)
{
  switch (callInfo.callType)
  {
    case FUNC_READ_INPUT:
      if ( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) )
        bttncht_givemoney();

    default:
      break;
  }

  return NULL;
}

static void bttncht_weaponset1() {
  if( GameManager.game == GTA_LCS ) activateCheatCode(UP, SQUARE, SQUARE, DOWN, LEFT, SQUARE, SQUARE, RIGHT);
  else activateCheatCode(LEFT, RIGHT, CROSS, UP, DOWN, SQUARE, LEFT, RIGHT);
}

void *menu_bttncht_weaponset1(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue)
{
  switch (callInfo.callType)
  {
    case FUNC_READ_INPUT:
      if ( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) )
        bttncht_weaponset1();

    default:
      break;
  }

  return NULL;
}

static void bttncht_weaponset2() {
  if( GameManager.game == GTA_LCS ) activateCheatCode(UP, CIRCLE, CIRCLE, DOWN, LEFT, CIRCLE, CIRCLE, RIGHT);
  else activateCheatCode(LEFT, RIGHT, SQUARE, UP, DOWN, TRIANGLE, LEFT, RIGHT);
}

void *menu_bttncht_weaponset2(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue)
{
  switch (callInfo.callType)
  {
    case FUNC_READ_INPUT:
      if ( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) )
        bttncht_weaponset2();

    default:
      break;
  }

  return NULL;
}

static void bttncht_weaponset3() {
  if( GameManager.game == GTA_LCS ) activateCheatCode(UP, CROSS, CROSS, DOWN, LEFT, CROSS, CROSS, RIGHT);
  else activateCheatCode(LEFT, RIGHT, TRIANGLE, UP, DOWN, CIRCLE, LEFT, RIGHT);
}

void *menu_bttncht_weaponset3(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue)
{
  switch (callInfo.callType)
  {
    case FUNC_READ_INPUT:
      if ( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) )
        bttncht_weaponset3();

    default:
      break;
  }

  return NULL;
}

static void bttncht_carsonwater() {
  if( GameManager.game == GTA_LCS ) activateCheatCode(CIRCLE, CROSS, DOWN, CIRCLE, CROSS, UP, L, L);
}

void *menu_bttncht_carsonwater(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue)
{
  switch (callInfo.callType)
  {
    case FUNC_READ_INPUT:
      if ( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) )
        bttncht_carsonwater();

    default:
      break;
  }

  return NULL;
}

static void bttncht_blowupcars() {
  if( GameManager.game == GTA_LCS ) activateCheatCode(L, L, LEFT, L, L, RIGHT, CROSS, SQUARE);
  else activateCheatCode(L, R, R, LEFT, RIGHT, SQUARE, DOWN, R);
}

void *menu_bttncht_blowupcars(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue)
{
  switch (callInfo.callType)
  {
    case FUNC_READ_INPUT:
      if ( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) )
        bttncht_blowupcars();

    default:
      break;
  }

  return NULL;
}

static void bttncht_perftraction() {
  if( GameManager.game == GTA_LCS ) activateCheatCode(L, UP, LEFT, R, TRIANGLE, CIRCLE, DOWN, CROSS);
  else activateCheatCode(DOWN, LEFT, UP, L, R, TRIANGLE, CIRCLE, CROSS);
}

void *menu_bttncht_perftraction(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue)
{
  switch (callInfo.callType)
  {
    case FUNC_READ_INPUT:
      if ( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) )
        bttncht_perftraction();

    default:
      break;
  }

  return NULL;
}

static void bttncht_unlockmult100() {
  if( GameManager.game == GTA_LCS ) activateCheatCode(UP, UP, UP, TRIANGLE, TRIANGLE, SQUARE, L, R );
  else activateCheatCode(UP, UP, UP, TRIANGLE, TRIANGLE, CIRCLE, L, R );
}

void *menu_bttncht_unlockmult100(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue)
{
  switch (callInfo.callType)
  {
    case FUNC_READ_INPUT:
      if ( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) )
        bttncht_unlockmult100();

    default:
      break;
  }

  return NULL;
}

static void bttncht_spawnrhino() {
  if( GameManager.game == GTA_LCS ) activateCheatCode(L, L, LEFT, L, L, RIGHT, TRIANGLE, CIRCLE);
  else activateCheatCode(UP, L, DOWN, R, LEFT, L, RIGHT, R);
}

void *menu_bttncht_spawnrhino(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue)
{
  switch (callInfo.callType)
  {
    case FUNC_READ_INPUT:
      if ( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) )
        bttncht_spawnrhino();

    default:
      break;
  }

  return NULL;
}

static void bttncht_playcredits() {
  if( GameManager.game == GTA_LCS ) activateCheatCode(L, R, L, R, UP, DOWN, L, R);
}

void *menu_bttncht_playcredits(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue)
{
  switch (callInfo.callType)
  {
    case FUNC_READ_INPUT:
      if ( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) )
        bttncht_playcredits();

    default:
      break;
  }

  return NULL;
}

/*
static void bttncht_randomplayer() {
  if( GameManager.game == GTA_LCS ) activateCheatCode(L, L, LEFT, L, L, RIGHT, SQUARE, TRIANGLE);
}

void *menu_bttncht_randomplayer(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue)
{
  switch (callInfo.callType)
  {
    case FUNC_READ_INPUT:
      if ( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) )
        bttncht_randomplayer();

    default:
      break;
  }

  return NULL;
}
*/

void *bttncht_randomplayer(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {
  static int model = -1;

  switch( callInfo.callType ) {
    case FUNC_GET_VALUE: // for config
      return (int*)model;

    case FUNC_GET_STRING:
      if( model == -1 ) {
        snprintf(retbuf, sizeof(retbuf), "Random");
      } else {
        snprintf(retbuf, sizeof(retbuf), "%d", model);
        #ifdef NAMERESOLV
      snprintf(retbuf, sizeof(retbuf), "%d (%s)", model, getModelNameViaID(model, -1));
      #endif
      } return (void *)retbuf;

    case FUNC_READ_INPUT:
      if( Control.MenuDirectionalBeingHeld(INPUT_LEFT) && model > -1) { // LEFT
        model--;
    if( model == 8 ) model = 7; // skip crashing
    if( model == 78 ) model = 68;

      } else if( Control.MenuDirectionalBeingHeld(INPUT_RIGHT) && model < 104) { // RIGHT
        model++;
    if( model == 8 ) model = 9; // skip crashing
    if( model == 69 ) model = 79;

      } else if( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) ) { // CROSS
        activateCheatCode(L, L, LEFT, L, L, RIGHT, SQUARE, TRIANGLE);

      } else if( Control.WasPressedThisFrame(Control.config.controlsMenu.DisableItem) ) { // CIRCLE
        model = -1; // random

      } else if( Control.WasPressedThisFrame(Control.config.controlsMenu.RunAlternativeItemFunction) ) {
        // TODO: unstuck player

      } else if( Control.WasPressedThisFrame(Control.config.controlsMenu.OpenWithHexEditor) ) {
        #ifdef HEXEDITOR
        hex_marker_clear();
        hex_marker_addx(addr_randompedcheat, sizeof(int));
        hexeditor_create(addr_randompedcheat, 0, pluginMemory.LowestMemoryAddr, pluginMemory.HighestMemoryAddr, "");
        #endif
      }
    setRandomPedCheat(model);
      break;

    case FUNC_SET:
      if( defaultValue >= 0 && defaultValue<= 104 ) { // TODO:
        model = defaultValue;
        setRandomPedCheat(model);
      } else model = -1;
      break;
    
    default:
      break;
  }

  return NULL;
}

static void bttncht_bubblehead() {
  if( GameManager.game == GTA_LCS ) activateCheatCode(DOWN,DOWN,DOWN,CIRCLE,CIRCLE,CROSS,L,R);
}

void *menu_bttncht_bubblehead(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue)
{
  switch (callInfo.callType)
  {
    case FUNC_READ_INPUT:
      if ( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) )
        bttncht_bubblehead();

    default:
      break;
  }

  return NULL;
}

static void bttncht_pedsweapons() {
  if( GameManager.game == GTA_LCS ) activateCheatCode(R, R, L, R, R, L, RIGHT, CIRCLE);
  else activateCheatCode(UP, L, DOWN, R, LEFT, CIRCLE, RIGHT, TRIANGLE);
}

void *menu_bttncht_pedsweapons(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue)
{
  switch (callInfo.callType)
  {
    case FUNC_READ_INPUT:
      if ( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) )
        bttncht_pedsweapons();

    default:
      break;
  }

  return NULL;
}

static void bttncht_pedsattack() {
  if( GameManager.game == GTA_LCS ) activateCheatCode(L, L, R, L, L, R, UP, TRIANGLE);
  else activateCheatCode(DOWN, TRIANGLE, UP, CROSS, L, R, L, R);
}

void *menu_bttncht_pedsattack(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue)
{
  switch (callInfo.callType)
  {
    case FUNC_READ_INPUT:
      if ( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) )
        bttncht_pedsattack();

    default:
      break;
  }

  return NULL;
}

static void bttncht_pedsriot() {
  if( GameManager.game == GTA_LCS ) activateCheatCode(L, L, R, L, L, R, LEFT, SQUARE);
  else activateCheatCode(R, L, L, DOWN, LEFT, CIRCLE, DOWN, L);
}

void *menu_bttncht_pedsriot(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue)
{
  switch (callInfo.callType)
  {
    case FUNC_READ_INPUT:
      if ( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) )
        bttncht_pedsriot();

    default:
      break;
  }

  return NULL;
}

static void bttncht_agrodrivers() {
  if( GameManager.game == GTA_LCS ) activateCheatCode(SQUARE, SQUARE, R, CROSS, CROSS, L, CIRCLE, CIRCLE);
  else activateCheatCode(UP, UP, RIGHT, LEFT, TRIANGLE, CIRCLE, CIRCLE, SQUARE);
}

void *menu_bttncht_agrodrivers(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue)
{
  switch (callInfo.callType)
  {
    case FUNC_READ_INPUT:
      if ( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) )
        bttncht_agrodrivers();

    default:
      break;
  }

  return NULL;
}

static void bttncht_traffichrome() {
  if( GameManager.game == GTA_LCS ) activateCheatCode(TRIANGLE, R, L, DOWN, DOWN, R, R, TRIANGLE);
  else activateCheatCode(RIGHT, UP, LEFT, DOWN, TRIANGLE, TRIANGLE, L, R);
}

void *menu_bttncht_traffichrome(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue)
{
  switch (callInfo.callType)
  {
    case FUNC_READ_INPUT:
      if ( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) )
        bttncht_traffichrome();

    default:
      break;
  }

  return NULL;
}

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////



/** gamespeed ************************************************************************************
 *
 * Completion:
 *
 * TODO:
 *
 * Notes:
 **************************************************************************************************************************************/
void *gamespeed(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {
  static bool status;
  static float speed = 1.0f; // game default

  switch( callInfo.callType ) {
    case FUNC_GET_STATUS:
      return (int*)status;

    case FUNC_GET_VALUE: // for config
      return (int*) (int)(speed*10.0f);

    case FUNC_GET_STRING:
      snprintf(retbuf, sizeof(retbuf), "%.1f", speed);
      return (void *)retbuf;

    case FUNC_CHECK:
      if(!status) speed = getGamespeed();
      break;

    case FUNC_APPLY:
      setGamespeed(speed);
      break;

    case FUNC_READ_INPUT:
      if ( Control.MenuDirectionalBeingHeld(INPUT_LEFT) && speed > 0.1f ) { // LEFT
        speed -= 0.1f;
        status = true;

      } else if ( Control.MenuDirectionalBeingHeld(INPUT_RIGHT) && speed < 3.9f ) { // RIGHT
        speed += 0.1f;
        status = true;

      } else if ( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) ) { // CROSS
        status = !status;

      } else if ( Control.WasPressedThisFrame(Control.config.controlsMenu.DisableItem) ) { // CIRCLE
        status = false;
        setGamespeed(1.0f);

      } else if( Control.WasPressedThisFrame(Control.config.controlsMenu.OpenWithHexEditor) ) {
        #ifdef HEXEDITOR
        hex_marker_clear();
        hex_marker_addx(global_timescale + gp_, sizeof(float));
        hexeditor_create(global_timescale + gp_, 0, pluginMemory.LowestMemoryAddr, pluginMemory.HighestMemoryAddr, "> timescale");
        #endif
      }

      break;

    case FUNC_SET:
      status = defaultStatus;
      if( defaultValue > 0 && defaultValue <= 40 ) {
        speed = (float)defaultValue / 10.0f;
      } else speed = 1.0f;
      break;
    
    default:
      break;
  }

  return NULL;
}


/** Limit the "Frames per second" to a preset value ************************************************************************************
 *
 * Completion:   Working
 *
 * Notes:     Example:   60 / 2 = 30 FPS
 **************************************************************************************************************************************/
void *fps_cap(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {
  static bool status;
  static int i = 2; // 30 FPS (game default)

  switch( callInfo.callType ) {
    case FUNC_GET_STATUS:
      return (int*)status;

    case FUNC_GET_VALUE: // for config
      return (int*)i;

    case FUNC_GET_STRING:
      snprintf(retbuf, sizeof(retbuf), "%i", 60 / i); // 60:3 = 20 FPS
      return retbuf;

    case FUNC_READ_INPUT:
      if( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) ) { // CROSS
        if( status ) { // disable
          fpscap_disable:
          if( addr_fpsCap > 0 ) {
            _sh(2, addr_fpsCap);
            ClearICache(addr_fpsCap);
            status = false;
          }
        } else { // enable
          fpscap_enable:
          if( addr_fpsCap > 0 ) {
            _sh(i, addr_fpsCap);
            ClearICache(addr_fpsCap);
            status = true;
          }
        }
      }
      else if( Control.MenuDirectionalBeingHeld(INPUT_LEFT) && i < 7 ) { // LEFT
        i++;
        if( status ) goto fpscap_enable; // TODO: change this
      }
      else if( Control.MenuDirectionalBeingHeld(INPUT_RIGHT) && i > 1 ) { // RIGHT
        i--;
        if( status ) goto fpscap_enable; // TODO: change this
      }
      else if( Control.WasPressedThisFrame(Control.config.controlsMenu.OpenWithHexEditor) ) {
        #ifdef HEXEDITOR
        hex_marker_clear();
        hex_marker_addx(addr_fpsCap, sizeof(short)); // hour value
        hexeditor_create(addr_fpsCap, 0, pluginMemory.LowestMemoryAddr, pluginMemory.HighestMemoryAddr, "> fps cap");
        #endif
      } break;

    case FUNC_SET:
      status = defaultStatus;
      if( defaultValue >= 1 && defaultValue<= 7 )
        i = defaultValue;
      else // fix for bad config value
        i = 2;

      if( addr_fpsCap != 0 ) {
        if( status ) goto fpscap_enable; // TODO: change this
        else goto fpscap_disable; // TODO: change this
      }

      break;
    
    default:
      break;
  }

  return NULL;
}


/** Never fall off bikes **********************************************************************************************************
 *
 * Completion:   96% :|
 *
 * TODO:     - maybe check in noped game function for pplayer vs pped -> no need for FUNC_APPLY block
 *
 * Notes:     - Original cheat had 1 more nop'ed memory location though?
 *         - When you are on bike other bike peds can't fall off either!
          -> whole FUNC_APPLY block is only to re-enable checks for traffic bikr peds when you are on foot or on none-bike
 *********************************************************************************************************************************/
void *neverfalloffbike(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {
  static bool status;
  static u32 backup = 0;

  switch( callInfo.callType ) {
    case FUNC_GET_STATUS:
      return (int*)status;

    case FUNC_APPLY: // see notes
      if( pcar && pcar_type == VEHICLE_BIKE )  {
        if( backup == 0 ) backup = _lw(addr_neverFallOffBike_rollback); // backup jal reference for restoring
        _sw(0x00000000, addr_neverFallOffBike_rollback); // don't fall off when rolling backwards
        _sw(0x00000000, addr_neverFallOffBike_hitobj); // don't fall off bike when hitting object
      } else {
        if( backup != 0 ) {
          _sw(backup, addr_neverFallOffBike_rollback); // fall off when rolling backwards
          _sw(backup, addr_neverFallOffBike_hitobj); // fall off bike when hitting object
        }
      }
      ClearICache(addr_neverFallOffBike_rollback);
      ClearICache(addr_neverFallOffBike_hitobj);
      break;

    case FUNC_READ_INPUT:
      if( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) ) { // CROSS
        if( status ) { // disable
          neverfalloffbike_disable:
          if( backup != 0 ) {
            _sw(backup, addr_neverFallOffBike_rollback); // fall off when rolling backwards
            _sw(backup, addr_neverFallOffBike_hitobj); // fall off bike when hitting object
            status = false;
          }
        } else { // enable
          neverfalloffbike_enable:
          if( backup == 0 ) backup = _lw(addr_neverFallOffBike_rollback); // backup jal reference for restoring
          _sw(0x00000000, addr_neverFallOffBike_rollback); // don't fall off when rolling backwards
          _sw(0x00000000, addr_neverFallOffBike_hitobj); // don't fall off bike when hitting object
          status = true;
        }
        ClearICache(addr_neverFallOffBike_rollback);
        ClearICache(addr_neverFallOffBike_hitobj);
      } break;

    case FUNC_SET:
      status = defaultStatus;
      if( status ) goto neverfalloffbike_enable; // TODO: change this
      else goto neverfalloffbike_disable; // TODO: change this
      break;
    
    default:
      break;
  }

  return NULL;
}


/** Teleport Player or Player's Vehicle to preset locations ********************************************************************************************
 *
 * Completion:   100% :)
 *
 * Notes:     Because vehicles don't like teleportation there is an aditionl fix needed to "calm down" momentum values. see "SetPlayerPositionFixForVehicle()"
 ******************************************************************************************************************************************************/
void *teleporter(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {
  static array_uidx i = 0;

  switch( callInfo.callType ) {

    case FUNC_GET_VALUE: // for config
      return (int*)(int)i;

    case FUNC_GET_STRING:
      return (void *)(_t(GameManager.game == GTA_LCS ? lcs_teleports[i].name : vcs_teleports[i].name));

    case FUNC_READ_INPUT:
      if ( Control.MenuDirectionalBeingHeld(INPUT_LEFT) && i > 1 ) { // LEFT
        i--;

      } else if ( Control.MenuDirectionalBeingHeld(INPUT_RIGHT) ) { // RIGHT
        if( GameManager.game == GTA_LCS && i < lcs_teleportersize ) i++;
        else if( i < vcs_teleportersize ) i++;

      } else if ( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) ) { // CROSS
        const Vector3D *teleport_position = GameManager.game == GTA_LCS ? &lcs_teleports[i].position : &vcs_teleports[i].position;
        SetPlayerPosition(teleport_position->x, teleport_position->y, teleport_position->z);
        closeMenu();

      } else if( Control.WasPressedThisFrame(Control.config.controlsMenu.OpenWithHexEditor) ) {
        #ifdef HEXEDITOR
        hex_marker_clear();
        hex_marker_addx(pobj+0x30, sizeof(float));
        hex_marker_addx(pobj+0x34, sizeof(float));
        hex_marker_addx(pobj+0x38, sizeof(float));
        hexeditor_create(pobj+0x30, 0, pluginMemory.LowestMemoryAddr, pluginMemory.HighestMemoryAddr, "> world xyz coord");
        #endif
      }
      break;

    case FUNC_SET:
      if( defaultValue >= 0 && defaultValue <= (GameManager.game == GTA_LCS ? lcs_teleportersize : vcs_teleportersize) )
        i = defaultValue;
      else
        i = GameManager.game == GTA_LCS ? 26 : 27; // default teleport location in list

      break;
    
    default:
      break;
  }

  return NULL;
}



/**  ********************************************************************************************
 *
 * Completion:
 *
 * Notes:

 LCS https://gtamods.com/wiki/LCS/VCS_SCM

 start + 0xB has 0x43EC
    + 0xB has 0x6426
     + 0x18 = total_missions

 INITOB @ 0x41EBB
 INITHP @ 0x42769
 TAXIDR @ 0x4AF25

 0x643E total Missions 118
 0x6442 mission offsets
  for missions; ++4
    0 -> 0x041EB3 + 8 -> INITOB
    10 -> 0x04AF1D + 8 -> TAXIDR
      if there is opcode name_thread 0x03A9
        read name
      else
        unnamend thread

  DEBMENU 'threads

  LEVSKIP
  CVIEW
  BVIEW
  WEAPCH
  PLAYCH
  WETIME
  MOCAPS
  ANIMS

 ******************************************************************************************************************************************************/

int strToInt(const u8str str) {
  return (int)strtol(str, NULL, 0);
}

u8str readMissionNameFromSCM(int mission_number) {
  static int previous = -1;
  static u8char ret[8] = "UNSET";
  u8char buf[256] = "";
  u8char valstr[16] = "";
  int missions = 0, offset = 0;

  if( previous == mission_number ) //
    return ret;

  SceUID fd; fd = sceIoOpen(GameManager.game == GTA_LCS ? "disc0:/PSP_GAME/USRDIR/DATA/MAIN.SCM" : "disc0:/PSP_GAME/USRDIR/RUNDATA/MAIN.SCM", PSP_O_RDONLY, 0777);
  if( fd < 0  ) {
    snprintf(ret, sizeof(ret), "ERROR");
    return ret;
  }

  offset = 0; // first chunk address
  sceIoLseek(fd, offset, SEEK_SET); // got to chunk
  sceIoRead(fd, &buf, 0x10); // read in header
  if( buf[0x8] != 0x02 || buf[0xA] != 0x06 ) { // confirm syntax
    snprintf(ret, sizeof(ret), "ERROR");
    goto msngetexit;
  } snprintf(valstr, sizeof(valstr), "0x%02X%02X%02X", buf[0xD], buf[0xC], buf[0xB]); // next chunk address

  offset = strToInt(valstr);
  sceIoLseek(fd, offset, SEEK_SET); // got to chunk
  sceIoRead(fd, &buf, 0x10); // read in header
  if( buf[0x8] != 0x02 || buf[0xA] != 0x06 ) { //confirm syntax
    snprintf(ret, sizeof(ret), "ERROR");
    goto msngetexit;
  } snprintf(valstr, sizeof(valstr), "0x%02X%02X%02X", buf[0xD], buf[0xC], buf[0xB]); // next chunk address

  offset = strToInt(valstr);
  sceIoLseek(fd, offset, SEEK_SET); // got to chunk
  sceIoRead(fd, &buf, 0x10); // read in header
  if( buf[0x8] != 0x02 || buf[0xA] != 0x06 ) { // confirm syntax
    snprintf(ret, sizeof(ret), "ERROR");
    goto msngetexit;
  }

  /// read in total Missions
  offset = offset + 0x10 + 8; // headersize + two other values
  sceIoLseek(fd, offset, SEEK_SET);
  sceIoRead(fd, &buf, 0x4); // read in header
  snprintf(valstr, sizeof(valstr), "0x%02X%02X%02X%02X", buf[0x3], buf[0x2], buf[0x1], buf[0x0]); // next chunk address
  missions = strToInt(valstr);
  //DEBUG_LOG("total missions: %i", missions);


  if( mission_number >= missions ) {
    snprintf(ret, sizeof(ret), "ERROR");
    goto msngetexit;
  }

  /// loop mission offsets
  offset+=0x4; // first offset to mission
  for( array_uidx i = 0; i < missions; i++, offset+=0x4 ) {
    if( i == mission_number ) {
      sceIoLseek(fd, offset, SEEK_SET);
      sceIoRead(fd, &buf, 0x4); // read in header
      snprintf(valstr, sizeof(valstr), "0x%02X%02X%02X%02X", buf[0x3], buf[0x2], buf[0x1], buf[0x0]); //next chunk address
      //DEBUG_LOG("offset for mission %i: 0x%08X", mission_number, strToInt(valstr));
      break;
    }
  }

  /// retrieve thread name if possible
  offset = strToInt(valstr) + 8;
  sceIoLseek(fd, offset, SEEK_SET);
  sceIoRead(fd, &buf, 256); // read in some script data (256 should be enough)
  snprintf(ret, sizeof(ret), "NONAME");
  for( int i = 0; i < 256; i++ ) { // search the first instructions for name_thread
    if( buf[i] == (GameManager.game == GTA_LCS ? 0xA9 : 0x38) && buf[i+1] == (GameManager.game == GTA_LCS ? 0x03 : 0x02) ) { // name_thread opcode
      snprintf(ret, sizeof(ret), "%s", ReadString((uaddr)&buf[i+2], false)); // ugly but I was lazy
      //snprintf(ret, sizeof(ret), "%s", "DONE");
      break;
    }
  }

  msngetexit:
  sceIoClose(fd);
  return ret;
}

#ifdef PREVIEW
void *mission_select(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {
  static int i = 0;

  switch( callInfo.callType ) {

    case FUNC_GET_VALUE: // for config
      return (int*)i;

    case FUNC_GET_STRING:
      snprintf(retbuf, sizeof(retbuf), "%d - %s", i, readMissionNameFromSCM(i));
      //snprintf(retbuf, sizeof(retbuf), "%d", i);
      return (void*)retbuf;

    case FUNC_READ_INPUT:
      if ( Control.MenuDirectionalBeingHeld(INPUT_LEFT) && i > 0 ) { // LEFT
        i--;

      } else if ( Control.MenuDirectionalBeingHeld(INPUT_RIGHT) ) { // RIGHT
        i++;
        // TODO: get missions number

      } else if ( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) ) { // CROSS
        /*
        LCS

        NONAME_21_3285() progress story?

        NONAME_21_2757() teleport to corona?

        */
          //03EB: clear_help
          //00BE: clear_prints
          //03F0: clear_small_prints


          //0x38, 0x00, 0xCE, 0x30, 0x01,      ONMISSION = 1   `?


        static byte script_startmission[] = {  // must be static for CustomScriptExecut()!

          /// load_and_launch_mission_internal
          0x1C, 0x04,
          0x07, // byte
          0x3F, // mission_number

          /// terminate_this_script
          0x4E, 0x00
        }; *(byte*)&script_startmission[3] = (byte)i;

        if( GameManager.game == GTA_VCS ) {
          WriteUnaligned(uint16, (uaddr)&script_startmission[0], 0x0289);
          WriteUnaligned(uint16, (uaddr)&script_startmission[4], 0x0023);
        }


        //0289: start_mission 62
        //0023: end_thread
        /*byte script_startmission[] = {

          ///load_and_launch_mission_internal
          0x89, 0x02,
          0x07, //byte
          0x3C, //mission_number

          ///terminate_this_script
          0x23, 0x00
        };*/

        CustomScriptExecute((uaddr)&script_startmission); // make game execute it

        closeMenu();

      }
      break;

    case FUNC_SET:
      if( defaultValue >= 0 )
        i = defaultValue;
      else
        i = 0;

      break;
    
    default:
      break;
  }

  return NULL;
}
#endif

static void mission_selector() {
  closeMenu();

  static byte script[10];
  int pos = 0;
  uaddr temp = 0;
  uaddr address = 0;
  usize main_size = Read(usize, global_MainScriptSize + gp_);
  uaddr script_space = Read(uaddr, global_ScriptSpace + gp_);
  for(address = script_space; address < script_space + main_size; address++) {
    if( *(u8char*)address == 'L' && *(u8char*)(address+1) == 'E' ) { // first because faster
      if( strcmp("LEVSKIP", ReadString(address, false) )) {
        DEBUG_LOG("LEVSKIP found @ 0x%08X in mainscript", address - script_space);

        temp = address - script_space - 2; // 2 is opcode length
        if( GameManager.game == GTA_VCS ) temp--; // vcs has additional 0xA as string identifier
        address = (uaddr)&temp; // fugglyyy

        /// Opcode
        script[pos++] = 0x02;
        script[pos++] = 0x00;

        /// integer (4 Bytes)
        script[pos++] = 0x06;

        /// int value / address in main script
        script[pos++] = *(byte*)address;
        script[pos++] = *(byte*)(address+1);
        script[pos++] = *(byte*)(address+2);
        script[pos++] = *(byte*)(address+3);

        CustomScriptExecute((uaddr)&script); // make game execute it
        return;
      }
    }
  }
  setTimedTextbox("Error: LEVSKIP not found?!", 7.00f); // error
}

void *menu_mission_selector(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue)
{
  switch (callInfo.callType)
  {
    case FUNC_READ_INPUT:
      if ( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) )
        mission_selector();

    default:
      break;
  }

  return NULL;
}


//void *load_building(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {
//  static int i = 0;

  /*
  04C0: set_area_visible 1

  04FE: set_extra_colours 14 fade 0

  03BB: swap_nearest_building_model -380.597 311.117 75.141 radius 50.0 from #NEW_COLMANSN to #IZZY_DONMANROOM

  0368: set_visibility_of_closest_object_of_type 1126.642 -1124.689 14.299 radius 50.0 model #LODEHOUSE3Z visibility 1

  0635: swap_building 20 1@

  03D0: load_scene -380.597 311.117 75.141

  --------------

  03BB: swap_nearest_building_model 1126.642 -1124.689 14.299 radius 50.0 from #WAREHOUSE3Z to #IZ_VIN
  0368: set_visibility_of_closest_object_of_type 1126.642 -1124.689 14.299 radius 50.0 model #LODEHOUSE3Z visibility 0
  03D0: load_scene 1126.642 -1124.689 14.299

  03BB: swap_nearest_building_model 1126.642 -1124.689 14.299 radius 50.0 from #IZ_VIN to #WAREHOUSE3Z
  0368: set_visibility_of_closest_object_of_type 1126.642 -1124.689 14.299 radius 50.0 model #LODEHOUSE3Z visibility 1
  03D0: load_scene 1126.642 -1124.689 14.299
  */

  /**
  IDE:
  WAREHOUSE3Z = 974
  IZ_VIN = 3888


  swap_building:
  1
  ...
  19 = Marias Apartment
  20 = Vincenzos Warehouse
  21 = Sals Office
  ...
  32 =

  SCM TYPEs:
  04 = 2 Bytes upper part of float
  05 =
  06 =
  07 = 1 Byte
  08 = 2 Bytes
  09 = 4 Bytes

  **/

/*  typedef struct { ///buildings struct
    short no;
    char *name;
    short value;
    float x;
    float y;
    float z;
    float ide_x;
    float ide_y;
    float ide_z;
    short ide_on;
    short ide_off;
    short ide_lod;
  } buildings_pack;
*/
//  const buildings_pack lcs_buildings[] = {
  ///    no  name            value  x      y      z      ide_x    ide_y    ide_z    ide_on              ide_off                ide_lod (visibility)

//    { 1, "Callahan Bridge",        1,    767.00f,  -920.0f,  40.00f,    0.00f,    0.0f,    0.00f,    /* LOREM */    -1,  /* LOREM */    -1   ,  /* NONE */    -1    }, //

    //{ 2, "? Bridge",          1,    0.00f,    0.0f,    0.00f,    0.00f,    0.0f,    0.00f,    /* LOREM */    -1,  /* LOREM */    -1   ,  /* NONE */    -1    }, //
    //{ 3, "? SUBWAYGATE something",  1,    0.00f,    0.0f,    0.00f,    0.00f,    0.0f,    0.00f,    /* LOREM */    -1,  /* LOREM */    -1   ,  /* NONE */    -1    }, //
    //{ 4, "?",              1,    0.00f,    0.0f,    0.00f,    0.00f,    0.0f,    0.00f,    /* LOREM */    -1,  /* LOREM */    -1   ,  /* NONE */    -1    }, //
    //{ 5, "Shoreside Tunnel Barrier",  1,    0.00f,    0.0f,    0.00f,    0.00f,    0.0f,    0.00f,    /* LOREM */    -1,  /* LOREM */    -1   ,  /* NONE */    -1    }, //

//    {   6, "Portland Savehouse",    1,    1140.00f,  -244.0f,  23.50f,    1165.77f,  -248.814f,  19.875f,  /* TONISAPTINTERIOR1 */  3873,  /* IND_LAND097 */    1089  ,  /* NONE */        -1    }, //
//    {   7, "Staunton Savehouse",    1,    272.00f,  -417.0f,  61.50f,    284.6f,    -425.463f,  45.11f,    /* STAUNTONSAFEHOUSE */  3889,  /* TENKB_BUILDS11 */  2174   ,  /* LODKB_BUILDS11 */  2018  }, //
//    {   8, "Shoreside Savehouse",    1,    -838.00f,  292.0f,    42.00f,    -842.0f,  295.0f,    10.0f,    /* SHORESAFEHOUSE */  3884,  /* MANSION1 */      2794   ,  /* LODSION1 */      3113  }, //

//    {   9, "The Dolls House",      1,    1030.00f,  -355.0f,  15.00f,    1023.427f,  -342.928f,  21.87f,    /* INDHIBUILD9B */    3763,  /* INDHIBUILD9 */    3761  ,  /* NONE */        -1    }, //

//    {   10, "Drug Warehouse",      1,    990.00f,  -1105.0f,  13.50f,    985.0f,    -1100.0f,  10.0f,    /* DRUGWARE_MAINB */  3882,  /* DRUGWARE_MAIN */    3856  ,  /* NONE */        -1    }, //

//    {   11, "JD's Club (Revue Bar)",  0,    916.00f,  -417.0f,  15.00f,    900.1f,    -421.0f,  14.35f,    /* LUIGICLUBOUT1 */    3754,  /* LUIGICLUBOUT1 */    3754   ,  /* NONE */    -1    }, //
//    {   11, "JD's Club (Under constr.)",1,    916.00f,  -417.0f,  15.00f,    900.1f,    -421.0f,  14.35f,    /* LUIGICLUBOUT3 */    3756,  /* LUIGICLUBOUT1 */    3754   ,  /* NONE */    -1    }, //
//    {   11, "JD's Club (Sex Club 7)",  2,    916.00f,  -417.0f,  15.00f,    900.1f,    -421.0f,  14.35f,    /* LUIGICLUBOUT2 */    3757,  /* LUIGICLUBOUT1 */    3754   ,  /* NONE */    -1    }, //

//    {   12, "Fort Staunton",      1,    302.00f,  -413.0f,  68.50f,    0.00f,    0.0f,    0.00f,    /* LOREM */  -1,  /* LOREM */    -1   ,  /* NONE */    -1    }, //

//    {   13, "Church",          1,    -15.00f,  -1117.0f,  28.00f,    -28.992f,  -1102.797f,  53.216f,  /* IZZY_CHURCHINT */  3876,  /* CLNM_CTHDRLFCDE */  1540   ,  /* LODM_CTHDRLFCDE */  1796  }, //

//    {   14, "Casino",          1,    1140.50f,  -423.70f,  20.50f,    1160.787f,  -439.627f,  32.147f,  /* JM_GAMBLEDEN */    3782,  /* JM_GAMBLEDENB */    3783   ,  /* NONE */        -1    }, //

//    {   15, "Ship (none)",        0,    1443.00f,  -1159.0f,  12.00f,    1486.036f,  -1119.523f,  20.88f,    /* NULLSHIP */      3837,  /* NULLSHIP */      3837   ,  /* LODSHIP */      3842  }, //
//    {   15, "Ship",            1,    1443.00f,  -1159.0f,  12.00f,    1486.036f,  -1119.523f,  20.88f,    /* BIGSHIP */      3836,  /* NULLSHIP */      3837   ,  /* LODSHIP */      3842  }, //
//    {   15, "Ship (inside)",      2,    1493.00f,  -1117.0f,  6.00f,    1486.036f,  -1119.523f,  20.88f,    /* BIGSHIP_HOLD */    3875,  /* NULLSHIP */      3837  ,  /* LODSHIP */      3842  }, //

//    {   16, "Donald's Building",    1,    286.0f,    -1405.0f,  190.50f,  241.985f,  -1444.096f,  27.665f,  /* DONLOVE_BUILDING */  3851,  /* CSKY_SKYSCRP26B */  2146   ,  /* LODY_SKYSCRP26B */  2106  }, //

//    {   17, "Portland Strike Banners",  1,    0.00f,    0.0f,    0.00f,    0.00f,    0.0f,    0.00f,    /* LOREM */  -1,  /* LOREM */    -1   ,  /* NONE */    -1    }, //
    //{ 18, "Hangar Jet",        1,    0.00f,    0.0f,    0.00f,    0.00f,    0.0f,    0.00f,    /* LOREM */  -1,  /* LOREM */    -1   ,  /* NONE */    -1    }, //


//    {   19, "Maria's Apartment",    1,    1110.00f,  -478.00f,  33.00f,    1071.592f,  -439.308,  26.933f,   /* IZZY_MARIAAPTINT */  3886,  /* IND_MAINTEN3 */     909   ,  /* LOD_MAINTEN3 */     681   }, // MARIA_NULL
//    {   20, "Vincenzo's Warehouse",    1,    1127.00f,  -1099.50f,  12.00f,    1126.642f,  -1124.689f,  14.299f,  /* IZ_VIN */      3888,  /* WAREHOUSE3Z */    974   ,  /* LODEHOUSE3Z */    796   }, //
//    {   21, "Salvatore's Office",    1,    1481.00f,  -180.00f,  56.00f,    1457.589f,  -184.383f,  60.145f,  /* IZZY_SALOFFICE */  3885,  /* FRANKSCLB02 */    926   ,  /* LODNKSCLBASE */    696    }, //
//    {   22, "Shoreside Flophouse",    1,    -1012.00f,  -161.00f,  61.50f,    -1009.557f,  -161.335f,  63.531f,  /* IZ_SHRSDFLPHS */   3868,  /* DOC_SHEDBIG12 */    2866   ,  /* LOD_SHEDBIG12 */    2926  }, //
//    {   23, "Donald's Office",      1,    235.50f,  -1540.75f,  130.00f,  232.323f,  -1539.983f,  130.0f,    /* IZZY_DONOFFICE */  3871,  /* NULLY_DONOFFICE */  3872   ,  /* NONE */        -1    }, //
//    {   24, "Toshiko's Apartment",    1,    393.00f,  -1357.00f,  225.00f,  356.013f,  -1356.85f,  25.128f,  /* IZZY_TOSHAPT */    3890,  /* CSKY_SKYSCRP23 */  2166   ,  /* LODY_SKYSCRP23 */  1879  }, //
//    {   25, "Shoreside Police Room",  1,    -1241.00f,  -42.00f,  59.00f,    -1273.622f,  -34.021f,  57.955f,  /* IZ_SHRSDPLCRM */    3869,  /* POLICE_STATION_SUB */3183   ,  /* NONE */        -1    }, //
//    {   26, "Donald's Mansion Room",  1,    -383.00f,  312.00f,  65.00f,    -380.597f,  311.117f,  75.141f,  /* IZZY_DONMANROOM */  3891,  /* NEW_COLMANSN */    2774   ,  /* NONE */        -1    }, //
//    {   27, "Sawmill",          1,    1171.00f,  -1032.00f,  15.00f,    1173.36f,  -1024.54f,  22.719f,  /* JM_SAWMILL_INSIDE */  4022,  /* SAWMILL */      1170   ,  /* LODMILL */      784    }, //

    //{ 28, "?",            1,    0.00f,    0.0f,    0.00f,    0.00f,    0.0f,    0.00f,    /* LOREM */  -1,  /* LOREM */    -1   ,  /* NONE */    -1    }, //
    //{ 29, "?",            1,    0.00f,    0.0f,    0.00f,    0.00f,    0.0f,    0.00f,    /* LOREM */  -1,  /* LOREM */    -1   ,  /* NONE */    -1    }, //

//    {   30, "Subway",          1,    339.00f,  -158.00f,  -2.50f,    0.00f,    0.0f,    0.00f,    /* LOREM */  -1,  /* LOREM */    -1   ,  /* NONE */    -1    }, //

//    {   31, "Gravestone Mayor",      1,    -72.50f,  -1149.0f,  26.50f,    -69.477f,  -1143.93f,  25.073f,  /* IZZY_GRVSTN_MAYOR */  4076,  /* NULLY_GRVSTN_MAYOR */ 4026,  /* NONE */    -1    }, //
//    {   31, "Gravestone Paulie",    2,    -81.50f,  -1159.0f,  26.50f,    -86.854f,  -1156.676f,  24.963f,  /* IZZY_GRVSTN_PAULIE */4078,  /* NULLY_GRVSTN_PAULIE */4025,  /* NONE */    -1    }, //

//    {   32, "Staunton Liftbanner",    1,    -63.00f,  -653.0f,  26.50f,    0.00f,    0.0f,    0.00f,    /* LOREM */  -1,  /* LOREM */    -1   ,  /* NONE */    -1    }, //

/*  }; int lcs_buildingssize = ARRAY_SIZE(lcs_buildings)-1;

  byte script_swap[] = {
    ///0635: swap_building
    0x35, 0x06,
    0x07, 0x00, //ID
    0x07, 0x1,  //1 ON / 0 OFF
  };

  byte script_loadscene[] = {
    ///03D0: load_scene
    0xD0 ,0x03,
    0x09 ,0x00 ,0x00 ,0x00 ,0x00 , //x
    0x09 ,0x00 ,0x00 ,0x00 ,0x00 , //y
    0x09 ,0x00 ,0x00 ,0x00 ,0x00 , //z
  };

  byte script_swapnearest[] = {
    ///03BB: swap_nearest_building_model
    0xBB ,0x03,
    0x09 ,0x00 ,0x00 ,0x00 ,0x00 , //x
    0x09 ,0x00 ,0x00 ,0x00 ,0x00 , //y
    0x09 ,0x00 ,0x00 ,0x00 ,0x00 , //z
    0x04 ,0x16, 0x43 , //radius     (50 = 0x48, 0x42 | 150 = 0x16, 0x43)
    0x08 ,0x00 ,0x00 , //from #WAREHOUSE3Z
    0x08 ,0x00 ,0x00,  //to IDE (eg: IZ_VIN = #3888 = 0x0F30)
  };

  byte script_visibility[] = {
    ///0368: set_visibility_of_closest_object_of_type
    0x68 ,0x03,
    0x09 ,0x00 ,0x00 ,0x00 ,0x00 , //x
    0x09 ,0x00 ,0x00 ,0x00 ,0x00 , //y
    0x09 ,0x00 ,0x00 ,0x00 ,0x00 , //z
    0x04 ,0x16, 0x43 , //radius
    0x08 ,0x00 ,0x00, //model IDE
    0x07 ,0x00,  //visibility 0
  };

  byte script_terminate[] = {
    ///terminate_this_script
    0x4E, 0x00
  };

  switch( callInfo.callType ) {

    case FUNC_GET_VALUE: //for config
      return (int*)i;

    case FUNC_GET_STRING:
      snprintf(retbuf, sizeof(retbuf), "%d - %s", lcs_buildings[i].no, lcs_buildings[i].name);
      return (void*)retbuf;

    case FUNC_READ_INPUT:
      if ( Control.MenuDirectionalBeingHeld(INPUT_LEFT) && i > 0 ) { // LEFT
        i--;

      } else if ( Control.MenuDirectionalBeingHeld(INPUT_RIGHT) && i < lcs_buildingssize ) { // RIGHT
        i++;

      } else if ( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) ) { // CROSS

        ///    ///    ///    ///    ///    ///

        CustomScriptClearBuffer(); //clear previous stuff

        *(char*)&script_swap[3] = (char)lcs_buildings[i].no;
        *(char*)&script_swap[5] = (char)lcs_buildings[i].value;
        CustomScriptAdd(script_swap, ARRAY_SIZE(script_swap);

        if( lcs_buildings[i].ide_x != 0.0f && lcs_buildings[i].ide_on != -1 ) {
          WriteUnaligned(float, &script_swapnearest[3], lcs_buildings[i].ide_x);
          WriteUnaligned(float, &script_swapnearest[8], lcs_buildings[i].ide_y);
          WriteUnaligned(float, &script_swapnearest[13], lcs_buildings[i].ide_z);
          WriteUnaligned(uint16, &script_swapnearest[21], lcs_buildings[i].ide_off);
          WriteUnaligned(uint16, &script_swapnearest[24], lcs_buildings[i].ide_on);
          CustomScriptAdd(script_swapnearest, ARRAY_SIZE(script_swapnearest);
        }

        if( lcs_buildings[i].no == 1 ) { //Callahan Bridge
          // TODO:
          setTimedTextbox("Todo: Collision swap", 5.00f);
        }

        if( lcs_buildings[i].no == 12 ) { //Fort Staunton
          // TODO:
          setTimedTextbox("Todo: Collision swap", 5.00f);
        }

        if( lcs_buildings[i].no == 30 ) { //SUBWAY

          WriteUnaligned(float, &script_swapnearest[3], 210.0f);
          WriteUnaligned(float, &script_swapnearest[8], -65.0f);
          WriteUnaligned(float, &script_swapnearest[13], -4.35f);
          WriteUnaligned(uint16, &script_swapnearest[21], 4045); //#SUBWAYSECTION3_NUL
          WriteUnaligned(uint16, &script_swapnearest[24], 2102); //#SUBWAYSECTION3
          CustomScriptAdd(script_swapnearest, ARRAY_SIZE(script_swapnearest);

          WriteUnaligned(float, &script_swapnearest[3], 271.744f);
          WriteUnaligned(float, &script_swapnearest[8], -81.072f);
          WriteUnaligned(float, &script_swapnearest[13], -4.35f);
          WriteUnaligned(uint16, &script_swapnearest[21], 4050); //#SUBWAYSECTION4_NUL
          WriteUnaligned(uint16, &script_swapnearest[24], 2157); //#SUBWAYSECTION4
          CustomScriptAdd(script_swapnearest, ARRAY_SIZE(script_swapnearest);

          WriteUnaligned(float, &script_swapnearest[3], 267.143f);
          WriteUnaligned(float, &script_swapnearest[8], -69.786f);
          WriteUnaligned(float, &script_swapnearest[13], -4.333f);
          WriteUnaligned(uint16, &script_swapnearest[21], 4044); //#INTERSECTARCH_NUL
          WriteUnaligned(uint16, &script_swapnearest[24], 2095); //#INTERSECTARCHSS4
          CustomScriptAdd(script_swapnearest, ARRAY_SIZE(script_swapnearest);

          WriteUnaligned(float, &script_swapnearest[3], 330.0f);
          WriteUnaligned(float, &script_swapnearest[8], -74.737f);
          WriteUnaligned(float, &script_swapnearest[13], -6.365f);
          WriteUnaligned(uint16, &script_swapnearest[21], 4046); //#JM_SUBSECTION5_NUL
          WriteUnaligned(uint16, &script_swapnearest[24], 2163); //#JM_SUBWAYSECTION5
          CustomScriptAdd(script_swapnearest, ARRAY_SIZE(script_swapnearest);

          WriteUnaligned(float, &script_swapnearest[3], 370.0f);
          WriteUnaligned(float, &script_swapnearest[8], -65.0f);
          WriteUnaligned(float, &script_swapnearest[13], -4.35f);
          WriteUnaligned(uint16, &script_swapnearest[21], 4047); //#SUBWAYSECTION6_NUL
          WriteUnaligned(uint16, &script_swapnearest[24], 2162); //#SUBWAYSECTION6
          CustomScriptAdd(script_swapnearest, ARRAY_SIZE(script_swapnearest);

          WriteUnaligned(float, &script_swapnearest[3], 410.0f);
          WriteUnaligned(float, &script_swapnearest[8], -65.0f);
          WriteUnaligned(float, &script_swapnearest[13], -4.35f);
          WriteUnaligned(uint16, &script_swapnearest[21], 4048); //#SUBWAYSECTION7_NUL
          WriteUnaligned(uint16, &script_swapnearest[24], 2096); //#SUBWAYSECTION7
          CustomScriptAdd(script_swapnearest, ARRAY_SIZE(script_swapnearest);

          WriteUnaligned(float, &script_swapnearest[3], 321.491f);
          WriteUnaligned(float, &script_swapnearest[8], -144.571f);
          WriteUnaligned(float, &script_swapnearest[13], -0.757f);
          WriteUnaligned(uint16, &script_swapnearest[21], 4043); //#SUBWAYSTATION3_NUL
          WriteUnaligned(uint16, &script_swapnearest[24], 2099); //#SUBWAYSTATION3
          CustomScriptAdd(script_swapnearest, ARRAY_SIZE(script_swapnearest);

          WriteUnaligned(float, &script_swapnearest[3], 339.57f);
          WriteUnaligned(float, &script_swapnearest[8], -163.573f);
          WriteUnaligned(float, &script_swapnearest[13], -1.418f);
          WriteUnaligned(uint16, &script_swapnearest[21], 4042); //#RUBBLE1_NUL
          WriteUnaligned(uint16, &script_swapnearest[24], 2100); //#RUBBLE1
          CustomScriptAdd(script_swapnearest, ARRAY_SIZE(script_swapnearest);

          WriteUnaligned(float, &script_swapnearest[3], 365.205f);
          WriteUnaligned(float, &script_swapnearest[8], -199.129f);
          WriteUnaligned(float, &script_swapnearest[13], -4.45f);
          WriteUnaligned(uint16, &script_swapnearest[21], 4041); //#SUBWAYSECTION2_NUL
          WriteUnaligned(uint16, &script_swapnearest[24], 2093); //#SUBWAYSECTION2
          CustomScriptAdd(script_swapnearest, ARRAY_SIZE(script_swapnearest);

          WriteUnaligned(float, &script_swapnearest[3], 348.779f);
          WriteUnaligned(float, &script_swapnearest[8], -250.0f);
          WriteUnaligned(float, &script_swapnearest[13], -1.596f);
          WriteUnaligned(uint16, &script_swapnearest[21], 4040); //#SUB_MIDDLE_NUL
          WriteUnaligned(uint16, &script_swapnearest[24], 2165); //#SUB_MIDDLE
          CustomScriptAdd(script_swapnearest, ARRAY_SIZE(script_swapnearest);

          WriteUnaligned(float, &script_swapnearest[3], 351.078f);
          WriteUnaligned(float, &script_swapnearest[8], -306.744f);
          WriteUnaligned(float, &script_swapnearest[13], -4.45f);
          WriteUnaligned(uint16, &script_swapnearest[21], 4049); //#SUBWAYSECTION1_NUL
          WriteUnaligned(uint16, &script_swapnearest[24], 2094); //#SUBWAYSECTION1
          CustomScriptAdd(script_swapnearest, ARRAY_SIZE(script_swapnearest);

          WriteUnaligned(float, &script_swapnearest[3], 278.364f);
          WriteUnaligned(float, &script_swapnearest[8], -346.425f);
          WriteUnaligned(float, &script_swapnearest[13], -0.757f);
          WriteUnaligned(uint16, &script_swapnearest[21], 4039); //#SUBWAYSTATION1_NUL
          WriteUnaligned(uint16, &script_swapnearest[24], 2098); //#SUBWAYSTATION1
          CustomScriptAdd(script_swapnearest, ARRAY_SIZE(script_swapnearest);

          WriteUnaligned(float, &script_swapnearest[3], 260.46f);
          WriteUnaligned(float, &script_swapnearest[8], -355.346f);
          WriteUnaligned(float, &script_swapnearest[13], -0.861f);
          WriteUnaligned(uint16, &script_swapnearest[21], 4038); //#RUBBLE2_NUL
          WriteUnaligned(uint16, &script_swapnearest[24], 2097); //#RUBBLE2
          CustomScriptAdd(script_swapnearest, ARRAY_SIZE(script_swapnearest);

        }

        if( lcs_buildings[i].ide_lod != -1 ) {
          WriteUnaligned(float, &script_visibility[3], lcs_buildings[i].ide_x);
          WriteUnaligned(float, &script_visibility[8], lcs_buildings[i].ide_y);
          WriteUnaligned(float, &script_visibility[13], lcs_buildings[i].ide_z);
          WriteUnaligned(uint16, &script_visibility[21], lcs_buildings[i].ide_lod);
          *(char*)&script_visibility[24] = 0x00; //visibility = 0
          CustomScriptAdd(script_visibility, ARRAY_SIZE(script_visibility);
        }

        WriteUnaligned(float, &script_loadscene[3], lcs_buildings[i].ide_x);
        WriteUnaligned(float, &script_loadscene[8], lcs_buildings[i].ide_y);
        WriteUnaligned(float, &script_loadscene[13], lcs_buildings[i].ide_z);
        CustomScriptAdd(script_loadscene, ARRAY_SIZE(script_loadscene);

        CustomScriptAdd(script_terminate, ARRAY_SIZE(script_terminate);

        CustomScriptExecute((uaddr)&script_terminate); //make game execute it


        //closeMenu();

      } else if ( Control.WasPressedThisFrame(Control.config.controlsMenu.DisableItem) ) { ///CIRCLE

        ///    ///    ///    ///    ///    ///

        CustomScriptClearBuffer(); //clear previous stuff

        *(char*)&script_swap[3] = (char)lcs_buildings[i].no;
        *(char*)&script_swap[5] = 0x0; //default
        CustomScriptAdd(script_swap, ARRAY_SIZE(script_swap);


        WriteUnaligned(float, &script_swapnearest[3], lcs_buildings[i].ide_x);
        WriteUnaligned(float, &script_swapnearest[8], lcs_buildings[i].ide_y);
        WriteUnaligned(float, &script_swapnearest[13], lcs_buildings[i].ide_z);
        WriteUnaligned(uint16, &script_swapnearest[21], lcs_buildings[i].ide_on);
        WriteUnaligned(uint16, &script_swapnearest[24], lcs_buildings[i].ide_off);
        CustomScriptAdd(script_swapnearest, ARRAY_SIZE(script_swapnearest);

        if( lcs_buildings[i].ide_lod != -1 ) {
          WriteUnaligned(float, &script_visibility[3], lcs_buildings[i].ide_x);
          WriteUnaligned(float, &script_visibility[8], lcs_buildings[i].ide_y);
          WriteUnaligned(float, &script_visibility[13], lcs_buildings[i].ide_z);
          Write(uint16, &script_visibility[21], lcs_buildings[i].ide_lod);
          *(char*)&script_visibility[24] = 0x01; //visibility = 1
          CustomScriptAdd(script_visibility, ARRAY_SIZE(script_visibility);
        }

        WriteUnaligned(float, &script_loadscene[3], lcs_buildings[i].ide_x);
        WriteUnaligned(float, &script_loadscene[8], lcs_buildings[i].ide_y);
        WriteUnaligned(float, &script_loadscene[13], lcs_buildings[i].ide_z);
        CustomScriptAdd(script_loadscene, ARRAY_SIZE(script_loadscene);

        CustomScriptAdd(script_terminate, ARRAY_SIZE(script_terminate);

        CustomScriptExecute(0); //make game execute it

        ///    ///    ///    ///    ///    ///

        //closeMenu();

      } else if ( Control.WasPressedThisFrame(Control.config.controlsMenu.RunAlternativeItemFunction) ) { ///SQUARE

        ///    ///    ///    ///    ///    ///

        if( lcs_buildings[i].x != 0.00f ) {
          teleport(lcs_buildings[i].x, lcs_buildings[i].y, lcs_buildings[i].z);
        } else {
          if( lcs_buildings[i].ide_x != 0.00f )
            teleport(lcs_buildings[i].ide_x, lcs_buildings[i].ide_y, lcs_buildings[i].ide_z);
        }

        ///    ///    ///    ///    ///    ///

        closeMenu();

      }
      break;

    case FUNC_SET:
      if( defaultValue >= 0 )
        i = defaultValue;
      else
        i = 0;

      break;
    
    default:
      break;
  }

  return NULL;
}*/


/** Skip both intro movies when starting the game *************************************************************************************
 *
 * Completion:   100% :D
 *
 * Notes:
 **************************************************************************************************************************************/
void *skip_intros(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {
  static bool status;

  switch( callInfo.callType ) {
    case FUNC_GET_STATUS:
      return (int*)status;

    case FUNC_READ_INPUT:
      if( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) ) { // CROSS
        status = !status;
      } break;

    case FUNC_SET:
      status = defaultStatus;
      if( status ) {
        MAKE_DUMMY_FUNCTION(addr_skipIntroMovie, 0);
        ClearICache(addr_skipIntroMovie);
        ClearICache(addr_skipIntroMovie+0x4);
	  }
      break;
    
    default:
      break;
  }

  return NULL;
}


/** debug messages on loadscreen ******************************************************************************************************
 *
 * Completion:
 *
 * TODO:     - only do the patching stuff when cheat enabled?
 *
 * Notes:     Toggleing cheat will automatically write to config.ini!
 **************************************************************************************************************************************/
void *debug_loadscreens(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {
  static bool status;

  switch( callInfo.callType ) {
    case FUNC_GET_STATUS:
      return (int*)status;

    case FUNC_READ_INPUT:
      if( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) ) { // CROSS
        status = !status;
      } break;

    case FUNC_SET:
      status = defaultStatus;
      break;
    
    default:
      break;
  }

  return NULL;
}


/** Real random loadscreens for LCS and using multiplayer ones as well ****************************************************************
 *
 * Completion:   100%
 *
 * Notes:     VCS's Multiplayer loadscreen are lower quality and look quite bad.
        Furthermore VCS has random loadscreens already. And 12 singleplayer ones btw!! (LCS has 4 hardcoded only!)
 **************************************************************************************************************************************/
void *random_loadscreens(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {
  static bool status;

  switch( callInfo.callType ) {
    case FUNC_GET_STATUS:
      return (int*)status;

    case FUNC_READ_INPUT:
      if( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) ) { // CROSS
        status = !status;
      } break;

    case FUNC_SET:
      status = defaultStatus;
      break;
    
    default:
      break;
  }

  return NULL;
}


/** world textures **************************************************************************************************************
 *
 * Completion:  Its continuously removing texture-applying from loaded textures. It works but is ugly solution
 *
 * TODO:  - How to get texture from ID or model ID ?????????
 *        - Understand everything better
 *        - VCS has additional AREA files
 *
 * Notes:  https://translate.google.de/translate?hl=de&sl=ru&tl=en&u=http%3A%2F%2Fgtamodding.ru%2Fwiki%2FLVZ&prev=search
 *         https://translate.google.de/translate?hl=de&sl=ru&tl=en&u=http%3A%2F%2Fgtamodding.ru%2Fwiki%2FWRLD&prev=search&sandbox=1

All LCS:

   DAT_00357144  area:
        0 - 3        4 - 7        8 - B        C - F
  0x00    ?????        ?????        val        INT current Island / Subway = 4
  0x10  cur LVZ ptr to table  cur LVZ file
  0x20
  0x30
  0x40

  0x66BDD0 .lvz (WRLD) load address (depending on island and area)
  + 0x20 = resource ID table (each entry is 2 pointers?! size 0x9588 bytes -> makes 4785 objects?! STAUNTON)

    + 0xB30  --#358--> yellow line street


  GTA3PSPHR.IMG stuff:
  if  DAT_00345294_CStreamingInfo + 0xC + (id * 0x14) == 0x1   then model is loaded!

  TextureList is loaded around here. First 2 ptrs forward & backwards Third ptr to tm2
  0x873B310
  .........
  0x875CB80

 *
 **************************************************************************************************************************************/
void *disable_textures(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {
  static bool status;
  uaddr offs = 0;

  switch( callInfo.callType ) {
    case FUNC_GET_STATUS:
      return (int*)status;

    case FUNC_APPLY:

      /// WRLD textures (from eg: commer.lvz/.img)
      if( GameManager.game == GTA_LCS ) offs = Read(uaddr, Read(uaddr, Read(uaddr, render) + 0x10)) + 0x4;
      else offs = Read(uaddr, Read(uaddr, Read(uaddr, render+gp_) + 0x18)) + 0x4;

      while( true ) { // missing first ptr but whatever
        offs += (GameManager.game == GTA_LCS ? 0x8 : 0xC); // VCS has additional counter Integer

        if( Read(uaddr, offs) == 0 ) // not visible so not loaded.. nothing here
          continue;

        if( ValidMemAddress(Read(uaddr, offs)) ) { // if anything else found then list must have ended (fugly)
          if( Read(bool, Read(uaddr, offs)) )
            Write(bool, Read(uaddr, offs), false);
        } else break;
      }


      /// Textures from GTA3PPSHR.IMG (ui, effects, peds, vehicles etc..)
      /*offs = 0x873B310; //LCS ONLY
      while( Read(uaddr, offs) != 0 ) { //backwards following pointers
        if( Read(bool, offs + 0xC) )
          Write(bool, offs + 0xC, false);
        offs = Read(uaddr, offs);
      }
      do { //forwards following pointers
        if( Read(bool, offs + 0xC) )
          Write(byte, offs + 0xC, false);

        offs = Read(uaddr, offs + 0x4);

      } while( Read(uaddr, offs + 0x4) != 0 ); */

      break;

    case FUNC_READ_INPUT:
      if( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) ) { // CROSS
        status = !status;
      } else if( Control.WasPressedThisFrame(Control.config.controlsMenu.OpenWithHexEditor) ) {
        #ifdef HEXEDITOR
        hex_marker_clear();
        hex_marker_addx(render + gp_, sizeof(int)); // health value
        hexeditor_create(render + gp_, 0, pluginMemory.LowestMemoryAddr, pluginMemory.HighestMemoryAddr, "> Texturetable of WRLD");
        #endif
      } break;

    case FUNC_SET:
      status = defaultStatus;
      break;
    
    default:
      break;
  }

  return NULL;
}


/** Godmode **************************************************************************************************************
 *
 * Completion:  100% :)
 *
 * Notes:     /
 **************************************************************************************************************************************/
void *godmode(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {
  static bool status;

  switch( callInfo.callType ) {
    case FUNC_GET_STATUS:
      return (int*)status;

    case FUNC_APPLY:
      setPedHealthAndArmor(pplayer, 9999.00f, 9999.00f);
      setPedNeverOnFire(pplayer); //0 = true
      break;

    case FUNC_READ_INPUT:
      if( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) ) { // CROSS
        if( status ) { // disable
          setPedHealthAndArmor(pplayer, (float)(getMaxHealthMultiplier()), (float)(getMaxArmorMultiplier()));
        }
        status = !status;
      } else if( Control.WasPressedThisFrame(Control.config.controlsMenu.OpenWithHexEditor) ) {
        #ifdef HEXEDITOR
        hex_marker_clear();
        hex_marker_addx(GTA_ADDR(pplayer, 0x4B8, 0x4E4), sizeof(float)); // health value
        hex_marker_addx(GTA_ADDR(pplayer, 0x4BC, 0x4E8), sizeof(float)); // armor value
        hex_marker_addx(GTA_ADDR(pplayer, 0x6DC, 0x6B0), sizeof(int));   // on-fire boolean
        hexeditor_create(GTA_ADDR(pplayer, 0x4B8, 0x4E4), 0, pluginMemory.LowestMemoryAddr, pluginMemory.HighestMemoryAddr, "> pplayer health & armor");
        #endif
      } break;

    case FUNC_SET:
      status = defaultStatus;
      break;
    
    default:
      break;
  }

  return NULL;
}


/** powerjump **************************************************************************************************************
 *
 * Completion:
 *
 * Notes:     /
 **************************************************************************************************************************************/
void *powerjump(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {
  static bool status;

  switch( callInfo.callType ) {
    case FUNC_GET_STATUS:
      return (int*)status;

    case FUNC_APPLY:
      if( !pcar && !flag_menu_running ) {
        if( isPedInAir(pplayer) ) { // TODO: player not touching ground (better check)

          /// calc current speed
          float speed = sqrtf((Read(float, GTA_ADDR(pplayer, 0x70, 0x140)) * Read(float, GTA_ADDR(pplayer, 0x70, 0x140))) + (Read(float, GTA_ADDR(pplayer, 0x74, 0x144)) * Read(float, GTA_ADDR(pplayer, 0x74, 0x144)))); // sqrtf( x^2 + y^2 )

          /// forward-thrust
          Write(float, GTA_ADDR(pplayer, 0x70, 0x140), -Read(float, pplayer+4) * speed);
          Write(float, GTA_ADDR(pplayer, 0x74, 0x144), Read(float, pplayer) * speed);

          /// up-thrust
          if( Control.BeingPressed(INPUT_SQUARE) ) // SQUARE pressed
            Write(float, GTA_ADDR(pplayer, 0x98, 0x148), Read(float, GTA_ADDR(pplayer, 0x98, 0x148)) + 0.02f );

          /// turn
          Write(float, GTA_ADDR(pplayer, 0x88, 0x78), -0.02f * Control.LeftStick.x);

          /// set rolling after landing animation in the current direction
          Write(float, GTA_ADDR(pplayer, 0x4E0, 0x8D0), Read(float, GTA_ADDR(pplayer, 0x4E4, 0x8D4))); // continuously setting current dir
        }
      }
      break;

    case FUNC_READ_INPUT:
      if ( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) ) { // CROSS
        status = !status;
      } break;

    case FUNC_SET:
      status = defaultStatus;
      break;
    
    default:
      break;
  }

  return NULL;
}


/** Invisible **************************************************************************************************************
 *
 * Completion:  100%
 *
 * Notes:     VCS is handled differently. Using the same bitflag (which is at 0x1CF btw) unloads the ped?!
 **************************************************************************************************************************************/
void *invisible(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {
  static bool status;

  switch( callInfo.callType ) {
    case FUNC_GET_STATUS:
      return (int*)status;

    case FUNC_APPLY:
      setPedInvisible(pplayer, ON);
      break;

    case FUNC_READ_INPUT:
      if( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) ) { // CROSS
        status = !status;
        setPedInvisible(pplayer, status);
      } else if( Control.WasPressedThisFrame(Control.config.controlsMenu.OpenWithHexEditor) ) {
        #ifdef HEXEDITOR
        hex_marker_clear();
        if( GameManager.game == GTA_LCS ) hex_marker_addx(pplayer+0x19A, sizeof(byte));
        if( GameManager.game == GTA_VCS ) hex_marker_addx(pplayer+0x4C, sizeof(int16));
        hexeditor_create(GTA_ADDR(pplayer, 0x19A, 0x4C), 0, pluginMemory.LowestMemoryAddr, pluginMemory.HighestMemoryAddr, "> pplayer invisible");
        #endif
      } break;

    case FUNC_SET:
      status = defaultStatus;
      break;
    
    default:
      break;
  }

  return NULL;
}



/** ignored by everyone **************************************************************************************************************
 *
 * Completion:
 *
 * Notes:
 **************************************************************************************************************************************/
void *ignored(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {
  static bool status;

  switch( callInfo.callType ) {
    case FUNC_GET_STATUS:
      return (int*)status;

    case FUNC_APPLY:
      setPedIgnoredByEveryone(pplayer, ON);
      break;

    case FUNC_READ_INPUT:
      if( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) ) { // CROSS
        status = !status;
        setPedIgnoredByEveryone(pplayer, status);
      } else if( Control.WasPressedThisFrame(Control.config.controlsMenu.OpenWithHexEditor) ) {
        #ifdef HEXEDITOR
        int temp = GTA_ADDR(pplayer, 0x82E, 0x90E);
        hex_marker_clear();
        hex_marker_addx(temp, sizeof(bool));
        hexeditor_create(temp, 0, pluginMemory.LowestMemoryAddr, pluginMemory.HighestMemoryAddr, "");
        #endif
      } break;

    case FUNC_SET:
      status = defaultStatus;
      break;
    
    default:
      break;
  }

  return NULL;
}


/** warp_out_water **************************************************************************************************************
 *
 * Completion:
 *
 * Notes:
 **************************************************************************************************************************************/
void *warp_out_water(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {
  static uint32 timer = 0;
  static bool status;

  switch( callInfo.callType ) {
    case FUNC_GET_STATUS:
      return (int*)status;

    case FUNC_APPLY:
      if( !pcar && checkPedIsInWater(pplayer) && (gametimer > timer) ) {
        Write(float, pplayer+0x38, -500.0f); //let game take care of spawn point
        timer = gametimer + 2000; // 2 sec
      }
      break;

    case FUNC_READ_INPUT:
      if( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) ) { // CROSS
        status = !status;
      } /*else if( Control.WasPressedThisFrame(Control.config.controlsMenu.OpenWithHexEditor) ) {
        #ifdef HEXEDITOR
        int temp = pplayer + 0x142;
        hex_marker_clear();
        hex_marker_addx(temp, sizeof(bool));
        hexeditor_create(temp, 0, pluginMemory.LowestMemoryAddr, pluginMemory.HighestMemoryAddr, "");
        #endif
      }*/ break;

    case FUNC_SET:
      status = defaultStatus;
      break;
    
    default:
      break;
  }

  return NULL;
}

/** warp_out_water_veh **************************************************************************************************************
 *
 * Completion:
 *
 * Notes:
 **************************************************************************************************************************************/
void *warp_out_water_veh(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {
  static uint32 timer = 0;
  static bool status;

  switch( callInfo.callType ) {
    case FUNC_GET_STATUS:
      return (int*)status;

    case FUNC_APPLY:
      if( pcar && (pcar_type != VEHICLE_BOAT) && isVehicleInWater( pcar ) && (gametimer > timer)) {
        Write(float, pcar+0x38, -500.0f); // let game take care of spawn point
        timer = gametimer + 2000; // 2 sec
      }
      break;

    case FUNC_READ_INPUT:
      if( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) ) { // CROSS
        status = !status;
      } break;

    case FUNC_SET:
      status = defaultStatus;
      break;
    
    default:
      break;
  }

  return NULL;
}


/** Unlimited Ammo & No reloading ********************************************************************************************************
 *
 * Completion:   80%
 *
 * TODO:     - when reset -> set to correct ammo value
 *        - find function patch method to never loose ammo instead?
 *        - set default

        - use flag somehow?!: DAT_00385c75_playerFastReload (LCS)
 *
 * Notes:     /
 **************************************************************************************************************************************/
void *unlimited_ammo(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {
  static bool status;

  switch( callInfo.callType ) {
    case FUNC_GET_STATUS:
      return (int*)status;

    case FUNC_APPLY:
      setPedAmmoForWeapon(pplayer, WEAPON_GRENADE,     0, 99999); // Grenades
      setPedAmmoForWeapon(pplayer, WEAPON_HANDGUN, 10000, 99999); // Handgun
      setPedAmmoForWeapon(pplayer, WEAPON_SHOTGUN, 10000, 99999); // Shotgun
      setPedAmmoForWeapon(pplayer, WEAPON_SMG,     10000, 99999); // SMG
      setPedAmmoForWeapon(pplayer, WEAPON_ASSAULT, 10000, 99999); // Assault
      setPedAmmoForWeapon(pplayer, WEAPON_ROCKET,  10000, 99999); // Rocket & Minigun
      setPedAmmoForWeapon(pplayer, WEAPON_SNIPER,  10000, 99999); // Sniper
      // Breaks detonator :(
      // setPedAmmoForWeapon(pplayer, WEAPON_CAMERA,  10000, 99999); // Photos (Detonator in VCS?)
      break;

    case FUNC_READ_INPUT:
      if( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) ) { // CROSS
        status = !status;
        if(!status) { // TODO: reset default values once (these are not the default ones though)
          setPedAmmoForWeapon(pplayer, WEAPON_GRENADE,   0, 200); // Grenades
          setPedAmmoForWeapon(pplayer, WEAPON_HANDGUN, 100, 200); // Handgun
          setPedAmmoForWeapon(pplayer, WEAPON_SHOTGUN, 100, 200); // Shotgun
          setPedAmmoForWeapon(pplayer, WEAPON_SMG,     100, 200); // SMG
          setPedAmmoForWeapon(pplayer, WEAPON_ASSAULT, 100, 200); // Assault
          setPedAmmoForWeapon(pplayer, WEAPON_ROCKET,  100, 200); // Rocket & Minigun
          setPedAmmoForWeapon(pplayer, WEAPON_SNIPER,  100, 200); // Sniper
          // setPedAmmoForWeapon(pplayer, WEAPON_CAMERA,  100, 200); // Photos (Detonator in VCS?)
        }
      } break;

    case FUNC_SET:
      status = defaultStatus;
      break;
    
    default:
      break;
  }

  return NULL;
}


/** heavy player - so you can push cars etc ********************************************************************************************
 *
 * Completion:   100%
 *
 * TODO:     - jumping fix? maybe disable jumping completely?
 *        -
 *
 * Notes:     setPedMass(pplayer, 70, 100); is default
 **************************************************************************************************************************************/
void *heavy_player(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {
  static bool status;
  static uaddr pplyrbckp = 0;
  static int vehicleflag = 0;
  static float backup1 = 0;
  static float backup2 = 0;

  switch( callInfo.callType ) {
    case FUNC_GET_STATUS:
      return (int*)status;

    case FUNC_APPLY:
      if( pplayer && backup1 == 0 ) { // set once
        pplyrbckp = pplayer;
        backup1 = Read(float, pplayer+0xD0);
        backup2 = Read(float, pplayer+0xD4);
        if( backup1 < 10000 ) setPedMass(pplayer, backup1*10000, backup2*10000);
      }
      /// fix for weird vehicle momentum gaining behaviour with high player mass
      if( getPedsCurrentAnimation() == 0x12 && vehicleflag == 0 && backup1 != 0 ) { // disable while entering vehicle
        setPedMass(pplayer, backup1, backup2);
        vehicleflag = 1;
      }
      if( vehicleflag == 1 && getPedsCurrentAnimation() != 0x12 && backup1 != 0 ) {
        setPedMass(pplayer, backup1*10000, backup2*10000); // re-enable after vehicle entered
        vehicleflag = 0;
      }
      break;

    case FUNC_CHECK:
      if( pplyrbckp != pplayer && pplayer ) { // new pplayer object loaded -> let apply take care of re-setting
        backup1 = 0; backup2 = 0; pplyrbckp = 0; vehicleflag = 0;
      }
      break;

    case FUNC_READ_INPUT:
      if( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) ) { // CROSS
        if( status ) { // disable
          heavyplayer_disable:
          if( pplayer == pplyrbckp && backup1 > 0) { // if backups were made -> set them back
            setPedMass(pplayer, backup1, backup2);
            backup1 = 0; backup2 = 0; pplyrbckp = 0; vehicleflag = 0;
          }
          status = false;
        } else status = true;

      } else if( Control.WasPressedThisFrame(Control.config.controlsMenu.OpenWithHexEditor) ) {
        #ifdef HEXEDITOR
        hex_marker_clear();
        hex_marker_addx(pplayer+0xD0, sizeof(float));
        hex_marker_addx(pplayer+0xD4, sizeof(float));
        hexeditor_create(pplayer+0xD0, 0, pluginMemory.LowestMemoryAddr, pluginMemory.HighestMemoryAddr, "> pplayer mass");
        #endif
      } break;

    case FUNC_SET:
      status = defaultStatus;
      if( !status )
        goto heavyplayer_disable; // TODO: change this
      break;
    
    default:
      break;
  }

  return NULL;
}


/** heavy vehicle - so you can push other cars etc ********************************************************************************************
 *
 * Completion:  90 :)
 *
 * TODO:  - fix vehicle fall through water (isVehicleInWater() doesn't work)
 *        - disable when vehicle on roof (isVehicleUpsideDown( pcar ) && !isVehicleInAir( pcar ) )
 *
 * Notes:
 **************************************************************************************************************************************/
void *heavy_vehicle(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {
  static bool status;
  static int lastcar = 0;

  switch( callInfo.callType ) {
    case FUNC_GET_STATUS:
      return (int*)status;

    case FUNC_APPLY:
      if( !pcar && lastcar ) { // not in car anymore -> reset old car's stats
        Write(float, lastcar + 0xD0, Read(float, lastcar+0xD0)/1000);
        Write(float, lastcar + 0xD4, Read(float, lastcar+0xD4)/1000);
        lastcar = 0;
      }
      if (pcar && !lastcar) { // in car -> this will be applied only once!!
        lastcar = pcar;
        if( pcar_type != VEHICLE_BOAT ) { // don't apply for boats because they otherwise do weird stuff
          Write(float, pcar+0xD0, Read(float, pcar+0xD0)*1000);
          Write(float, pcar+0xD4, Read(float, pcar+0xD4)*1000);
        }
      }
      break;

    case FUNC_READ_INPUT:
      if( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) ) { // CROSS
        if( status ) {
          if( pcar && pcar_type != VEHICLE_BOAT ) { // in vehicle (not boat) -> reset to normal stats
            Write(float, pcar + 0xD0, Read(float, pcar+0xD0)/1000); //
            Write(float, pcar + 0xD4, Read(float, pcar+0xD4)/1000); // read actual values from handling.dat ??
            lastcar = 0;
          }
        }
        status = !status;
      }
      break;

    case FUNC_SET:
      status = defaultStatus;
      break;
    
    default:
      break;
  }

  return NULL;
}


/** power brake - stops vehicle immediately ********************************************************************************************
 *
 * Completion:
 *
 * TODO:     - maybe add delay before reversing
 *        -
 *
 * Notes: NOT Handbrake, only normal brake
 **************************************************************************************************************************************/
void *powerbrake(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {
  static bool status;

  switch( callInfo.callType ) {
    case FUNC_GET_STATUS:
      return (int*)status;

    case FUNC_APPLY:
      if( pcar && (Control.BeingPressed(INPUT_SQUARE)) && (getVehicleCurrentGear( pcar ) >= 0x2) ) { // activate power brake only if gear is 2 or higher
        Write(float, GTA_ADDR(pcar, 0x70, 0x140), 0.0f);
        Write(float, GTA_ADDR(pcar, 0x74, 0x144), 0.0f);

      }
      break;

    case FUNC_READ_INPUT:
      if( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) ) { // CROSS
        status = !status;
      }
      break;

    case FUNC_SET:
      status = defaultStatus;
      break;
    
    default:
      break;
  }

  return NULL;
}

/** NOS ********************************************************************************************
 *
 * Completion:
 *
 * Notes:
 **************************************************************************************************************************************/
void *nitro(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {
  static bool status;
  static uint32 nos_time = 0;
  static uaddr exhaust_backup = 0;
  static float thrust = 0.015f;

  switch( callInfo.callType ) {
    case FUNC_GET_STATUS:
      return (int*)status;

    case FUNC_APPLY:
      if( pcar && (Control.WasPressedThisFrame(INPUT_CIRCLE)) && (getVehicleCurrentGear( pcar ) >= 0x2) && !flag_menu_running ) { // activate nitro only if gear is 2 or higher
        nos_time = gametimer + 2000; // 2 sec
      }

      if( gametimer < nos_time ) {
        //drawStringNoTVargs(ALIGN_CENTER, FONT_DIALOG, SIZE_BIG, SHADOW_OFF, 240.0f, 10.0f, RED, "NITRO");

        /// backup and set Exhaust Color
        int exhaust_offs = getParticleOffsetFor("EXHAUST_FUMES");
        if( exhaust_offs != -1 ) {
          if( exhaust_backup == 0 ) {
            exhaust_backup = Read(uaddr, GTA_ADDR(exhaust_offs, 0x70, 0x60));
          }
          Write(uint32, GTA_ADDR(exhaust_offs, 0x70, 0x60), 0x00CC1111); // blue-ish
        }

        if( pcar && Control.BeingPressed(Control.config.controlsOthers.AccelerateVehicle) && !flag_menu_running && isVehicleInAir( pcar ) == 0 && isVehicleUpsideDown( pcar ) == 0 ) {

          /// FOV
          setFieldOfView( getFieldOfView() + 4.0f);

          /// SPEED
          Write(float, GTA_ADDR(pcar, 0x70, 0x140), Read(float, GTA_ADDR(pcar, 0x70, 0x140)) + Read(float, pcar+0x10) * thrust );
          Write(float, GTA_ADDR(pcar, 0x74, 0x144), Read(float, GTA_ADDR(pcar, 0x74, 0x144)) + Read(float, pcar+0x14) * thrust );
          Write(float, GTA_ADDR(pcar, 0x78, 0x148), Read(float, GTA_ADDR(pcar, 0x78, 0x148)) + Read(float, pcar+0x18) * thrust );
        }


      }
      if( nos_time != 0 && gametimer > nos_time ) {
        /// Reset Exhaust Color
        Write(uaddr, GTA_ADDR(getParticleOffsetFor("EXHAUST_FUMES"), 0x70, 0x60), exhaust_backup ); // blue-ish
        exhaust_backup = 0;

        /// Reset Nos Timer
        nos_time = 0;
      }
      break;

    case FUNC_READ_INPUT:
      if( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) ) { // CROSS
        if( status ) { // reset
          /// Reset Exhaust Color
          if( exhaust_backup ) {
            Write(uaddr, GTA_ADDR(getParticleOffsetFor("EXHAUST_FUMES"), 0x70, 0x60), exhaust_backup ); // blue-ish
            exhaust_backup = 0;
          }
          /// Reset Nos Timer
          nos_time = 0;
        }
        status = !status;
      }
      break;

    case FUNC_SET:
      status = defaultStatus;
      break;
    
    default:
      break;
  }

  return NULL;
}


/** Rocket Boost **********************************************************************************************************************
 *
 * Completion:
 *
 * Notes:
 **************************************************************************************************************************************/
#ifdef PREVIEW

void *rocketboost(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {
  static bool status;
  static bool disableInAirCheck;
  static int boost = 0;
  static float thrust = 0.002f;

  switch( callInfo.callType ) {
    case FUNC_GET_STATUS:
      return (int*)status;

    case FUNC_GET_VALUE:
      return (int*)boost;

    case FUNC_GET_STRING:
      snprintf(retbuf, sizeof(retbuf), "%i%s", boost, BOOLSTRCUSTOM(disableInAirCheck, " (air check off)", ""));
      return (void *)retbuf;

    case FUNC_APPLY:
      if( pcar && boost > 0 && Control.BeingPressed(Control.config.controlsOthers.AccelerateVehicle) && !flag_menu_running && isVehicleUpsideDown( pcar ) == 0 ) {

        /// boats are inWater = true and inAir = true
        if( (disableInAirCheck || isVehicleInAir( pcar ) == 0) /*|| driveonwater(FUNC_GET_STATUS, -1, -1)*/ /*|| ((pcar_type == VEHICLE_BOAT) && isVehicleInWater( pcar )*/ ) { // boats behave uncontrollable with boost and for VCS the "isVehicleInWater" is no bool? Sometimes 2 or 3 even?!

          /// SPEED
          Write(float, GTA_ADDR(pcar, 0x70, 0x140), Read(float, GTA_ADDR(pcar, 0x70, 0x140)) + Read(float, pcar+0x10) * ((boost+1) * thrust) );
          Write(float, GTA_ADDR(pcar, 0x74, 0x144), Read(float, GTA_ADDR(pcar, 0x74, 0x144)) + Read(float, pcar+0x14) * ((boost+1) * thrust) );
          Write(float, GTA_ADDR(pcar, 0x78, 0x148), Read(float, GTA_ADDR(pcar, 0x78, 0x148)) + Read(float, pcar+0x18) * ((boost+1) * thrust) );
        }
      }
      break;

    case FUNC_READ_INPUT:

      if ( Control.MenuDirectionalBeingHeld(INPUT_LEFT) && boost > 0 ) { // LEFT
        boost--;

      } else if ( Control.MenuDirectionalBeingHeld(INPUT_RIGHT) && boost < 50 ) { // RIGHT
        boost++;

      } else if ( Control.WasPressedThisFrame(Control.config.controlsMenu.DisableItem) ) { // CIRCLE
        boost = 0;
      }

      else if ( Control.WasPressedThisFrame(Control.config.controlsMenu.RunAlternativeItemFunction) ) { // CIRCLE
        disableInAirCheck = !disableInAirCheck;
      }

      status = boost != 0;
      break;

    case FUNC_SET:
      status = defaultStatus;
      if( defaultValue >= 0 && defaultValue <= 50 )
        boost = defaultValue;
      else // fix for bad config value
        boost = 0;
      break;
    
    default:
      break;
  }

  return NULL;
}

#else

void *rocketboost(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {
  static bool status;
  static int boost = 0;
  static float thrust = 0.002f;

  switch( callInfo.callType ) {
    case FUNC_GET_STATUS:
      return (int*)status;

    case FUNC_GET_VALUE:
      return (int*)boost;

    case FUNC_GET_STRING:
      snprintf(retbuf, sizeof(retbuf), "%i", boost);
      return (void *)retbuf;

    case FUNC_APPLY:
      if( pcar && boost > 0 && Control.BeingPressed(Control.config.controlsOthers.AccelerateVehicle) && !flag_menu_running && isVehicleUpsideDown( pcar ) == 0 ) {

        /// boats are inWater = true and inAir = true
        if( (isVehicleInAir( pcar ) == 0) /*|| driveonwater(FUNC_GET_STATUS, -1, -1)*/ /*|| ((pcar_type == VEHICLE_BOAT) && isVehicleInWater( pcar )*/ ) { // boats behave uncontrollable with boost and for VCS the "isVehicleInWater" is no bool? Sometimes 2 or 3 even?!

          /// SPEED
          Write(float, GTA_ADDR(pcar, 0x70, 0x140), Read(float, GTA_ADDR(pcar, 0x70, 0x140)) + Read(float, pcar+0x10) * ((boost+1) * thrust) );
          Write(float, GTA_ADDR(pcar, 0x74, 0x144), Read(float, GTA_ADDR(pcar, 0x74, 0x144)) + Read(float, pcar+0x14) * ((boost+1) * thrust) );
          Write(float, GTA_ADDR(pcar, 0x78, 0x148), Read(float, GTA_ADDR(pcar, 0x78, 0x148)) + Read(float, pcar+0x18) * ((boost+1) * thrust) );
        }
      }
      break;

    case FUNC_READ_INPUT:

      if ( Control.MenuDirectionalBeingHeld(INPUT_LEFT) && boost > 0 ) { // LEFT
        boost--;

      } else if ( Control.MenuDirectionalBeingHeld(INPUT_RIGHT) && boost < 50 ) { // RIGHT
        boost++;

      } else if ( Control.WasPressedThisFrame(Control.config.controlsMenu.DisableItem) ) { // CIRCLE
        boost = 0;
      }

      status = boost != 0;
      break;

    case FUNC_SET:
      status = defaultStatus;
      if( defaultValue >= 0 && defaultValue <= 50 )
        boost = defaultValue;
      else // fix for bad config value
        boost = 0;
      break;
    
    default:
      break;
  }

  return NULL;
}

#endif

/** untouchable **********************************************************************************************************************
 *
 * Completion:
 *
 * Notes: https://twitter.com/TheAdmiester/status/1571894351579545602
 **************************************************************************************************************************************/
void *untouchable(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {
  static bool status;
  //static forcemult = 0;

  switch( callInfo.callType ) {
    case FUNC_GET_STATUS:
      return (int*)status;

    case FUNC_APPLY:

   /// Tests
     //drawStringNoT(ALIGN_LEFT, FONT_DIALOG, SIZE_SMALL, SHADOW_OFF, 5.0f, 45.0f, WHITE, "forcemult: %f", forcemult);

      /// check if conditions meet
      //if( pcar && /*(Control.WasPressedThisFrame(INPUT_DOWN)) &&*/ !flag_menu_running ) {


        /// loop all vehicles
        uaddr base = vehicles_base;
        for( uint32 j = 0; j < vehicles_max; j++, base += var_vehobjsize ) {
          if( getVehicleObjectIsActive(base) && base != pcar ) { // ignore player's current vehicle
            float radius = 15.0f; // in which force should be applied
            float x1 = Read(float, pobj+0x30);
            float y1 = Read(float, pobj+0x34);
            float z1 = Read(float, pobj+0x38);
            float x2 = Read(float, base+0x30);
            float y2 = Read(float, base+0x34);
            float z2 = Read(float, base+0x38);

            /// "wake vehicle up" aka turn AI controlled "floating" to "physical" vehicle
            setVehicleMakePhysical(base);

            if( checkCoordinateInsideArea(x1, y1, z1, x2, y2, z2, radius) ) { // vehicle is in radius

              /// set vectors
              float distance = distanceBetweenCoordinates3d(x1, y1, z1, x2, y2, z2);
              float forcemult = distance * 100.0f / radius; // the lower the faster
              float x_obj = (x2 - x1) / forcemult;
              float y_obj = (y2 - y1) / forcemult;
              //float z_obj = (z2 - z1) / forcemult;
              Write(float, GTA_ADDR(base, 0x70, 0x140), Read(float, GTA_ADDR(base, 0x70, 0x140)) + x_obj);
              Write(float, GTA_ADDR(base, 0x74, 0x144), Read(float, GTA_ADDR(base, 0x74, 0x144)) + y_obj);
              //Write(float, GTA_ADDR(base, 0x78, 0x148), z_obj);
            }
          }
        }

        /// loop peds
        base = peds_base;
        for( uint32 j = 0; j < peds_max; j++, base += var_pedobjsize ) {
          if ( getPedObjectIsActive(base) && base != pplayer ) { // ignore player
            float radius = 15.0f; // in which force should be applied
            float x1 = Read(float, pobj+0x30);
            float y1 = Read(float, pobj+0x34);
            float z1 = Read(float, pobj+0x38);
            float x2 = Read(float, base+0x30);
            float y2 = Read(float, base+0x34);
            float z2 = Read(float, base+0x38);
            if( checkCoordinateInsideArea(x1, y1, z1, x2, y2, z2, radius) ) { // is in radius
              /// set vectors
              float distance = distanceBetweenCoordinates3d(x1, y1, z1, x2, y2, z2);
              float forcemult = distance * 100.0f / radius; // the lower the faster
              float x_obj = ((x2 - x1) / forcemult) * 1.5f;
              float y_obj = ((y2 - y1) / forcemult) * 1.5f;

              if (GameManager.game == GTA_LCS) WriteBit(base+0x194, false, 0); // bIsStanding set to false
              else Write(uint16, base+0x1c8, 0x1020); // Get player off ground

              Write(float, GTA_ADDR(base, 0x70, 0x140), Read(float, GTA_ADDR(base, 0x70, 0x140)) + x_obj);
              Write(float, GTA_ADDR(base, 0x74, 0x144), Read(float, GTA_ADDR(base, 0x74, 0x144)) + y_obj);
              Write(float, GTA_ADDR(base, 0x78, 0x148), Read(float, GTA_ADDR(base, 0x78, 0x148)) + 0.05f);
            }
          }
        }
      //}
      break;

    case FUNC_READ_INPUT:
      if( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) ) { // CROSS
        status = !status;
      }
      break;

    case FUNC_SET:
      status = defaultStatus;
      break;
    
    default:
      break;
  }

  return NULL;
}


/** tank ********************************************************************************************
 *
 * Completion:
 *
 * Notes:
 **************************************************************************************************************************************/
void *tank(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {
  static bool status;
  static bool toggle = true;

  switch( callInfo.callType ) {
    case FUNC_GET_STATUS:
      return (int*)status;

    case FUNC_APPLY:
      if( pcar ) {
        if( /* !PPSSPP && */ pcar_type == VEHICLE_BIKE ) // using on bike crashes (but not on PPSSPP prior to 1.16.x)
          break;

        TankControl( pcar );
        if( toggle ) BlowupVehiclesInPath( pcar );

      }
      break;

    case FUNC_READ_INPUT:
      if( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) ) { // CROSS
        status = !status;
      }
      if( Control.WasPressedThisFrame(Control.config.controlsMenu.RunAlternativeItemFunction) ) { // SQUARE
        toggle = !toggle;
      }
      break;

    case FUNC_SET:
      status = defaultStatus;
      break;
    
    default:
      break;
  }

  return NULL;
}

/** tank ********************************************************************************************
 *
 * Completion:
 *
 * Notes:
 **************************************************************************************************************************************/
void *driveonwater(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {
  static bool status;

  switch( callInfo.callType ) {
    case FUNC_GET_STATUS:
      return (int*)status;

    case FUNC_APPLY:
      if( pcar && pcar_type == VEHICLE_CAR) { // only works for cars
        DoHoverSuspensionRatios( pcar );
      }
      break;

    case FUNC_READ_INPUT:
      if( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) ) { // CROSS
        status = !status;
      }
      break;

    case FUNC_SET:
      status = defaultStatus;
      break;
    
    default:
      break;
  }

  return NULL;
}


/** automaticflipover ********************************************************************************************
 *
 * Completion:
 *
 * Notes:
 **************************************************************************************************************************************/
void *automaticflipover(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {
  static bool status;

  switch( callInfo.callType ) {
    case FUNC_GET_STATUS:
      return (int*)status;

    case FUNC_APPLY:
      if( pcar ) {
        //if( ) { //same for both Stories Games
          if( Read(float, pcar+0x28) < -0.85 ) { //-0.00 would be on side of car | -1 completely on roof

            /// invert the following vectors
            Write(float, pcar + 0x00, 0 - Read(float, pcar));
            Write(float, pcar + 0x04, 0 - Read(float, pcar+0x04));
            Write(float, pcar + 0x08, 0 - Read(float, pcar+0x08));

            Write(float, pcar + 0x20, 0 - Read(float, pcar+0x20));
            Write(float, pcar + 0x24, 0 - Read(float, pcar+0x24));
            Write(float, pcar + 0x28, 0 - Read(float, pcar+0x28));
          }
        //}
      }
      break;

    case FUNC_READ_INPUT:
      if( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) ) { // CROSS
        status = !status;
      }
      break;

    case FUNC_SET:
      status = defaultStatus;
      break;
    
    default:
      break;
  }

  return NULL;
}





/** indestr_vehicle ********************************************************************************************
 *
 * Completion:  100% :D
 *
 * TODO:  - maybe save health and restore (for special vehicles only? -> otherwise dumb idea probably)
        -> or read directly from handling
 *        - tanks!
 *        - Maybe Press Circle to visibly repair vehicle like cheat does
 *        - Opcode: 03F2   2   car handle, int   set upsidedown car not damaged
 *
 * Notes:
 **************************************************************************************************************************************/
void *indestr_vehicle(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {
  static bool status;
  static uaddr lastcar = 0;

  switch( callInfo.callType ) {
    case FUNC_GET_STATUS:
      return (int*)status;

    case FUNC_APPLY:
      if( pcar ) { // in vehicle
        if( lastcar == 0 ) lastcar = pcar;
        setVehicleHealth(pcar, 1000000.0f);
        setVehicleNoPhysicalDamage( pcar );
        setVehicleRepairTyres(pcar_type);

      } else if( !pcar && lastcar ) { // not in car anymore -> reset old car's stats
        setVehicleHealth(lastcar, 1000.0f); // reset car health
        lastcar = 0;
      }
      break;

    case FUNC_READ_INPUT:
      if( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) ) { // CROSS
        if( status ) { // reset
          setVehicleHealth(pcar, 1000.0f); // reset car health
          lastcar = 0;
        }
        status = !status;
      } else if( Control.WasPressedThisFrame(Control.config.controlsMenu.OpenWithHexEditor) ) {
        if( pcar ) {
          #ifdef HEXEDITOR

          uaddr temp = GTA_ADDR(pcar, 0x268, 0x27c);
          if (GameManager.gameEboot == GTA_VCS_ULUS10160_1_01) temp = pcar + 0x29C; // ULUS v1.01

          hex_marker_clear();
          hex_marker_addx(temp, sizeof(float));
          hexeditor_create(temp, 0, pluginMemory.LowestMemoryAddr, pluginMemory.HighestMemoryAddr, "> vehicle health value");
          #endif
        }
      }
      break;

    case FUNC_SET:
      status = defaultStatus;
      break;
    
    default:
      break;
  }

  return NULL;
}


/** lockdoors ********************************************************************************************
 *
 * Completion:
 *
 * Notes:
 **************************************************************************************************************************************/
void *lockdoors(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {
  static bool status;
  static uaddr lastcar = 0;

  switch( callInfo.callType ) {
    case FUNC_GET_STATUS:
      return (int*)status;

    case FUNC_APPLY:
      if( pcar ) { // in vehicle
        if( lastcar == 0 ) lastcar = pcar;
        setVehicleDoorsLocked(pcar, true);

      } else if( !pcar && lastcar ) { // not in car anymore -> reset
        setVehicleDoorsLocked(lastcar, false); //reset
        lastcar = 0;
      }
      break;

    case FUNC_READ_INPUT:
      if( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) ) { // CROSS
        if( status ) { // reset
          if( pcar )
            setVehicleDoorsLocked(pcar, false); // reset
          lastcar = 0;
        }
        status = !status;
      } else if( Control.WasPressedThisFrame(Control.config.controlsMenu.OpenWithHexEditor) ) {
        if( pcar ) {
          #ifdef HEXEDITOR
          int temp = GTA_ADDR(pcar, 0x294, 0x2A8);
          hex_marker_clear();
          hex_marker_addx(temp, sizeof(bool));
          hexeditor_create(temp, 0, pluginMemory.LowestMemoryAddr, pluginMemory.HighestMemoryAddr, "> vehicle lock doors");
          #endif
        }
      }
      break;

    case FUNC_SET:
      status = defaultStatus;
      break;
    
    default:
      break;
  }

  return NULL;
}

/** hover vehicle ********************************************************************************************
 *
 * Completion:
 *
 * TODO:     - restore default wheel camber value from handling file in memory
 *
 * Notes:

     The "handling" is still not great. It should take car mass and handling values into account.
     Also not instant apply force but calc new direction from momentum and front of car vectors. (LCS: 0x90 = 0x70s & 0x10s & mass)

 LCS: vehicle calc turn & move when on ground
 --------------------------------------------
 FUN_0000ce30_CAutomobile_ProcessControl
  FUN_0001e9b4_CAutomobile_ProcessCarWheelPair
    FUN_000a1b78_CVehicle_ProcessWheel
      FUN_0020a1e4_CPhysical_ApplyTurnForce
      FUN_0020a0e8_ApplyMoveForce

 **************************************************************************************************************************************/
void *hover_vehicle(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {
  static bool status = false;
  static int lastcar = 0; // for backup
  static float speed, xyspeed;
  static float wheels; // for backup
  static int hovermation = 2;
  static uint32 hovermation_time = 0;
  static const wchar_t *delo = L"Delorean";

  switch( callInfo.callType ) {
    case FUNC_GET_STATUS:
      return (int*)status;

    case FUNC_CHECK:

      /// The Delorean
      if( GameManager.game == GTA_LCS && pcar && pcar_id == 187 ) { // its a V8 Ghost
        if( lcs_getVehicleColorBase( pcar ) == 13 && lcs_getVehicleColorStripe( pcar ) == 0 ) { // color
          Write(uaddr, global_m_pVehicleNameToPrint, (uaddr)&delo[0]); // redirect m_pVehicleNameToPrint

          if( !status ) // only when real cheat is disabled (otherwise double apply)
            hover_vehicle(FUNC_CT(FUNC_APPLY), -1, -1); // apply hover cheat in loop

        } else {
          if( Read(uaddr, global_m_pVehicleNameToPrint) == (uaddr)&delo[0] ) { // fix - was delorean before -> do restore stuff
            Write(uaddr, global_m_pVehicleNameToPrint, Read(uaddr, global_m_pVehicleName)); // restore name to display
            setVehicleGravityApplies(pcar, true); // restore gravity for vehicle
            setVehicleWheelCamber(pcar, wheels); // restore wheels camber to default value
            wheels = 0;
            lastcar = 0;
          }

        }
      }
      if( GameManager.game == GTA_LCS && !pcar && lastcar ) { // not in car anymore -> reset old car's values
        setVehicleGravityApplies(lastcar, true); // restore gravity for vehicle
        setVehicleWheelCamber(lastcar, wheels); // restore wheels camber to default value
        wheels = 0;
        lastcar = 0;
      }
      break;

    case FUNC_APPLY:
      if( !pcar && lastcar ) { // not in car anymore -> reset old car's values
        setVehicleGravityApplies(lastcar, true); // restore gravity for vehicle
        setVehicleWheelCamber(lastcar, wheels);  // restore wheels camber to default value
        wheels = 0;
        lastcar = 0;
      }

      if( pcar && !lastcar ) { // in new car -> backup car's values (this will be done only once)
        wheels = getVehicleWheelCamber(pcar);
        lastcar = pcar;
      }

      if( pcar && (pcar_type == VEHICLE_CAR || pcar_type == VEHICLE_BIKE || pcar_type == VEHICLE_BOAT) ) { // in vehicle!
        /// get speed
        speed = getVehicleSpeed();
        xyspeed = sqrtf((Read(float, GTA_ADDR(pcar, 0x70, 0x140)) * Read(float, GTA_ADDR(pcar, 0x70, 0x140))) + (Read(float, GTA_ADDR(pcar, 0x74, 0x144)) * Read(float, GTA_ADDR(pcar, 0x74, 0x144)))); // sqrtf( x^2 + y^2 )

        /// disable world gravity for vehicle
        setVehicleGravityApplies(pcar, false);

        /// lower wheels slowly
        if( pcar_type == VEHICLE_CAR ) { // car
          if( getVehicleWheelCamber(pcar) < 3.0000f ) { // 0x40400000 same as edison
            setVehicleWheelCamber(pcar, getVehicleWheelCamber( pcar ) + 0.05f);
          }
        }

        /// always keep car level #OK
        // flip vehicle forward/backward + up/down with analog
        Write(float, GTA_ADDR(pcar, 0x80, 0x70), Read(float, pcar) * (-(Read(float, pcar+0x18)-(Control.LeftStick.y/2)) * 0.1) );
        Write(float, GTA_ADDR(pcar, 0x84, 0x74), Read(float, pcar+0x4) * (-(Read(float, pcar+0x18)-(Control.LeftStick.y/2)) * 0.1) );
        Write(float, GTA_ADDR(pcar, 0x88, 0x78), Read(float, pcar+0x8) * (-(Read(float, pcar+0x18)-(Control.LeftStick.y/2)) * 0.1) );

        // flip adjustments + ///roll vehicle left/right  + left/right leaning with analog
        Write(float, GTA_ADDR(pcar, 0x80, 0x70), Read(float, GTA_ADDR(pcar, 0x80, 0x70)) + Read(float, pcar+0x10) * ( (Read(float, pcar+0x8)+(Control.LeftStick.x/2)) * 0.1) );
        Write(float, GTA_ADDR(pcar, 0x84, 0x74), Read(float, GTA_ADDR(pcar, 0x84, 0x74)) + Read(float, pcar+0x14) * ( (Read(float, pcar+0x8)+(Control.LeftStick.x/2)) * 0.1) );
        Write(float, GTA_ADDR(pcar, 0x88, 0x78), Read(float, GTA_ADDR(pcar, 0x88, 0x78)) + Read(float, pcar+0x18) * ( (Read(float, pcar+0x8)+(Control.LeftStick.x/2)) * 0.1) );

        /// turning left/right #OK
        Write(float, GTA_ADDR(pcar, 0x88, 0x78), -0.04f * Control.LeftStick.x); // spin vehicle around Z world axis (slow turning -0.02 | -0.05 faster turning)

        ///manual hovering up/down
        if( (Control.BeingPressed(INPUT_UP)) && ((xyspeed < 0.1f) || Control.BeingPressed(Control.config.controlsOthers.AccelerateVehicle)) && !flag_menu_running )
          Write(float, GTA_ADDR(pcar, 0x98, 0x148), Read(float, GTA_ADDR(pcar, 0x98, 0x148)) + 0.02); // 0.015 for LCS?
        if( (Control.BeingPressed(INPUT_DOWN)) && ((xyspeed < 0.1f) || Control.BeingPressed(Control.config.controlsOthers.AccelerateVehicle)) && !flag_menu_running ) {
          Write(float, GTA_ADDR(pcar, 0x98, 0x148), Read(float, GTA_ADDR(pcar, 0x98, 0x148)) - 0.02);
        }

        /// hovering animation #could be smoother
        if( speed < 0.05 ) {
          if( hovermation == 1 ) { // animation up
            if( gametimer >= hovermation_time + tomsec(1) ) { // 1 sec
               hovermation_time = gametimer;
               hovermation = 2;
            } else Write(float, GTA_ADDR(pcar, 0x98, 0x148), Read(float, GTA_ADDR(pcar, 0x98, 0x148))+0.001);
          } else if( hovermation == 2 ) { // animation down
            if( gametimer >= hovermation_time + tomsec(1) ) { // 1 sec
               hovermation_time = gametimer;
               hovermation = 1;
            } else Write(float, GTA_ADDR(pcar, 0x98, 0x148), Read(float, GTA_ADDR(pcar, 0x98, 0x148))-0.001);
          }
        }

        ///////////////////////////////////////////////////////////

        if( Control.BeingPressed(Control.config.controlsOthers.AccelerateVehicle) ) { /// "handbrake" keeps momentum (old style)
          if( xyspeed > 0.1f ) { // to allow hover animation without force forward
            if( getVehicleCurrentGear(pcar) > 0 ) { // not in reverse
              /// keep the momentum in the direction the vehicle
              Write(float, GTA_ADDR(pcar, 0x70, 0x140), Read(float, pcar+0x10) * speed);
              Write(float, GTA_ADDR(pcar, 0x74, 0x144), Read(float, pcar+0x14) * speed);
              Write(float, GTA_ADDR(pcar, 0x78, 0x148), Read(float, pcar+0x18) * speed);
            } else {
              /// keep the momentum in the reverse direction the vehicle
              Write(float, GTA_ADDR(pcar, 0x70, 0x140), -Read(float, pcar+0x10) * speed);
              Write(float, GTA_ADDR(pcar, 0x74, 0x144), -Read(float, pcar+0x14) * speed);
              Write(float, GTA_ADDR(pcar, 0x78, 0x148), -Read(float, pcar+0x18) * speed);
            }
          }
        }

        /// thrust, reverse & automatically slowing down (could also be done by setting lower/higher speed but I'd like to keep the "handbrake feature")
        if( Control.BeingPressed(Control.config.controlsOthers.AccelerateVehicle) && !flag_menu_running ) {  /// forward
          Write(float, GTA_ADDR(pcar, 0x70, 0x140), Read(float, GTA_ADDR(pcar, 0x70, 0x140)) + Read(float, pcar+0x10) * 0.010);
          Write(float, GTA_ADDR(pcar, 0x74, 0x144), Read(float, GTA_ADDR(pcar, 0x74, 0x144)) + Read(float, pcar+0x14) * 0.010);
          Write(float, GTA_ADDR(pcar, 0x78, 0x148), Read(float, GTA_ADDR(pcar, 0x78, 0x148)) + Read(float, pcar+0x18) * 0.022);

        } else if( Control.BeingPressed(Control.config.controlsOthers.BrakeVehicle) && !flag_menu_running ) { /// break & reverse
          if( getVehicleCurrentGear(pcar) > 0 || speed < 0.5f ) { /// limit reverse speed
            Write(float, GTA_ADDR(pcar, 0x70, 0x140), Read(float, GTA_ADDR(pcar, 0x70, 0x140)) - Read(float, pcar+0x10) * 0.02);
            Write(float, GTA_ADDR(pcar, 0x74, 0x144), Read(float, GTA_ADDR(pcar, 0x74, 0x144)) - Read(float, pcar+0x14) * 0.02);
            Write(float, GTA_ADDR(pcar, 0x78, 0x148), Read(float, GTA_ADDR(pcar, 0x78, 0x148)) - Read(float, pcar+0x18) * 0.05);
          }
        } else { /// stopping in air (because there is no ground that would do that normally)
          if( speed > 0.01f ) { /// stopping depending on speed (the slower the faster)
            Write(float, GTA_ADDR(pcar, 0x70, 0x140), Read(float, GTA_ADDR(pcar, 0x70, 0x140)) - (Read(float, GTA_ADDR(pcar, 0x70, 0x140)) * (0.01/speed))); // 0.0003 the higher the faster
            Write(float, GTA_ADDR(pcar, 0x74, 0x144), Read(float, GTA_ADDR(pcar, 0x74, 0x144)) - (Read(float, GTA_ADDR(pcar, 0x74, 0x144)) * (0.01/speed)));
            Write(float, GTA_ADDR(pcar, 0x78, 0x148), Read(float, GTA_ADDR(pcar, 0x78, 0x148)) - (Read(float, GTA_ADDR(pcar, 0x78, 0x148)) * (0.01/speed)));
          }
        }

        ///////////////////////////////////////////////////////////////////////////////////////////////
   /*
        // LCS 0x70 moving currently
        // LCS 0x80 turning / leaning currently
        // LCS 0x90 moving to be applied
        // LCS 0xA0 turning / leaning to be applied

        drawStringNoT(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, 40.0f, 20.0f, RED, "magicval: %.3f", magicval);
        drawStringNoT(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, 20.0f, 40.0f, WHITE, "00:  %.2f, %.2f, %.2f", Read(float, pcar+0x0), Read(float, pcar+0x4), Read(float, pcar+0x8));
        drawStringNoT(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, 20.0f, 60.0f, WHITE, "10:  %.2f, %.2f, %.2f", Read(float, pcar+0x10), Read(float, pcar+0x14), Read(float, pcar+0x18));
        drawStringNoT(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, 20.0f, 80.0f, WHITE, "20:  %.2f, %.2f, %.2f", Read(float, pcar+0x20), Read(float, pcar+0x24), Read(float, pcar+0x28));

        drawStringNoT(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, 20.0f, 110.0f, WHITE, "70:  %.2f, %.2f, %.2f", Read(float, pcar+0x70), Read(float, pcar+0x74), Read(float, pcar+0x78));
        drawStringNoT(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, 20.0f, 130.0f, WHITE, "80:  %.2f, %.2f, %.2f", Read(float, pcar+0x80), Read(float, pcar+0x84), Read(float, pcar+0x88));
        drawStringNoT(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, 20.0f, 150.0f, WHITE, "90:  %.2f, %.2f, %.2f", Read(float, pcar+0x90), Read(float, pcar+0x94), Read(float, pcar+0x98));
        drawStringNoT(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, 20.0f, 170.0f, WHITE, "A0:  %.2f, %.2f, %.2f", Read(float, pcar+0xA0), Read(float, pcar+0xA4), Read(float, pcar+0xA8));

        drawStringNoT(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, 80.0f, 190.0f, RED, "speed (0x124): %.3f", speed);
        drawStringNoT(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, 80.0f, 210.0f, RED, "xyspeed (calced): %.3f", xyspeed);
        drawStringNoT(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, 80.0f, 230.0f, RED, "xyzspeed (calced): %.3f", xyzspeed);
   */
        ///////////////////////////////////////////////////////////////////////////////////////////////
      }
      break;

    case FUNC_READ_INPUT:
      if( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) ) {
        if( status ) {
          if( pcar && (pcar_type == VEHICLE_CAR || pcar_type == VEHICLE_BIKE) ) {
            setVehicleGravityApplies(pcar, true); // restore gravity for vehicle
            setVehicleWheelCamber(pcar, wheels); // restore wheels camber to default value
            wheels = 0;
            lastcar = 0;
          }
        }
        status = !status;
      }
      break;

    case FUNC_SET:
      status = defaultStatus;

      if( pplayer && lastcar && (pcar_type == VEHICLE_CAR || pcar_type == VEHICLE_BIKE) ) {
        setVehicleGravityApplies(lastcar, true); // restore gravity for vehicle
        setVehicleWheelCamber(lastcar, wheels);  // restore wheels camber to default value
        wheels = 0;
        lastcar = 0;
      }
      break;
    
    default:
      break;
  }

  return NULL;
}



/** aim of death ********************************************************************************************
 *
 * Completion:   99%
 *
 * TODO:  - make PEDs on Bikes fall off dramatically (not casually exit and die)
 *        -
 *
 * Notes:
 **************************************************************************************************************************************/
void *aim_of_death(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {
  static bool status;

  switch( callInfo.callType ) {
    case FUNC_GET_STATUS:
      return (int*)status;

    case FUNC_APPLY:
      uaddr ped = Read(uaddr, GTA_ADDR(pplayer, 0x6BC, 0x81C));

      if( ped > 0 ) { // addr of ped aimed at
        setPedHealthAndArmor(ped, 0, 0);
        setPedExitVehicleNow(ped); // peds on motorbikes don't die -> make them exit and die
      }
      break;

    case FUNC_READ_INPUT:
      if( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) ) // CROSS
        status = !status;
      break;

    case FUNC_SET:
      status = defaultStatus;
      break;
    
    default:
      break;
  }

  return NULL;
}


/** step through wall / teleport one step in players facing direction *******************************************************************
 *
 * Completion:   100% :D
 *
 * Notes:     z coordinate is ignored here
 **************************************************************************************************************************************/
void *stepthroughwall(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {

  switch (callInfo.callType)
  {
    case FUNC_READ_INPUT:
      if( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) && pplayer ) {
        Write(float, pobj+0x30, Read(float, pplayer+0x30) + ( cosf( Read(float, GTA_ADDR(pplayer, 0x4E0, 0x8D0)) + (M_PI/2) ) * 1.2f ) );
        Write(float, pobj+0x34, Read(float, pplayer+0x34) + ( sinf( Read(float, GTA_ADDR(pplayer, 0x4E0, 0x8D0)) + (M_PI/2) ) * 1.2f ) );
      }

    default:
      break;
  }

  return NULL;
}



/** gravity ************************************************************************************
 *
 * Completion:   95% :|
 *
 * TODO:     - understand value 0x3C10 ?!
 *
 * Notes:   LCS US v3.00   ->     0x0020A898: 0x3C053C03 '.<.<' - lui        $a1, 0x3C03
 *          VCS US v1.05   ->     0x00263690: 0x3C053C03 '.<.<' - lui        $a1, 0x3C03
 *
 * 0x3C03126F = 0.008f   = 1.0g

       ************************************************************
        0020a894 36 00 15 3c     lui        s5,0x36
        0020a898 03 3c 05 3c     lui        a1,0x3c03
        0020a89c 6f 12 a5 34     ori        a1,a1,0x126f
      ************************************************************
 *
 **************************************************************************************************************************************/
static bool gravity_reverse     = false;
bool alt_gravity_button_pressed = false;

void *world_gravity(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {
  static bool status;
  static float gravity = 1.0f; // 2.0g * 0.008f = 0.016f
  static Bit32Var val;
  int val2;

  switch( callInfo.callType ) {
    case FUNC_GET_STATUS:
      if( callInfo.getConfigValue ) return (int*)gravity_reverse; // for config
      else return (int*)status; // for cheat status

    case FUNC_GET_VALUE: // for config
      return (int*)(int)((gravity  * 10.0f) + 1000.0f);
      //-11.0g will be  890 for config
      // -4.2g will be  958 for config
      // -0.0g will be 1000 for config
      //  1.0g will be 1010 for config
      //  1.2g will be 1012 for config

    case FUNC_APPLY:
      /// whats tis fuckery (basically: 0.008f = 0x3C03126F >> 16 = 0x3C03)
      val.float32_ = (gravity * 0.008f);
      val2 = val.int32_ >> 16;

      if( (gravity_reverse && ( Control.BeingPressed(INPUT_UP) ) && !flag_menu_running) || alt_gravity_button_pressed) { // flag_menu_stop will prevent going up in menu trigger it
        val2 -= 0x8000; // make negative
      }
      Write(uint16, addr_worldgravity, val2);

      ClearICache(addr_worldgravity);
      alt_gravity_button_pressed = false;
      break;

    case FUNC_GET_STRING:
      snprintf(retbuf, sizeof(retbuf), "%.1fg   %s", gravity, gravity_reverse ? "up = reverse" : "");
      return retbuf;

    case FUNC_READ_INPUT:
      if( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) ) { // CROSS
        status = true;
        gravity_reverse = !gravity_reverse;

      } else if( Control.WasPressedThisFrame(Control.config.controlsMenu.DisableItem) ) {
        gravity = 1.0f;

      } else if( Control.MenuDirectionalBeingHeld(INPUT_LEFT) && gravity > -11.0f ) { // LEFT
        if( gravity >= -4.9f && gravity <= 5.9f )
          gravity -= 0.1f;
        else
          gravity -= 1.0f;

        status = true;

      } else if( Control.MenuDirectionalBeingHeld(INPUT_RIGHT) && gravity < 29.0f ) { // RIGHT
        if( gravity <= 4.9f && gravity >= -5.9f )
          gravity += 0.1f;
        else
          gravity += 1.0f;
        status = true;

      } else if( Control.WasPressedThisFrame(Control.config.controlsMenu.OpenWithHexEditor) ) {
        #ifdef HEXEDITOR
        hex_marker_clear();
        hex_marker_addx(addr_worldgravity, sizeof(short));
        hexeditor_create(addr_worldgravity, 0, pluginMemory.LowestMemoryAddr, pluginMemory.HighestMemoryAddr, "> world gravity");
        #endif
      }

      if( gravity == 1.0f && !alt_gravity_button_pressed ) {
        Write(uint16, addr_worldgravity, 0x3C03); // reset to default
        if( !gravity_reverse )
          status = false; // disable on default value
      }

      if( callInfo.getConfigValue ) // for buttonApply() alternate gravity reverse solution
        status = true;

      break;

    case FUNC_SET: // special: status is depending on value here
      /// set ReverseButton
      status = gravity_reverse = defaultStatus;

      /// set Gravity value
      if( defaultValue > 200 ) { // 200 can be set back to 0 at some point (fix for old configs)
        val.float32_ = ((float)defaultValue - 1000.0f) / 10.0f; // gravity value from config eg: 1.2f for 1.2g
        //DEBUG_LOG("defaultValue: '0x%X'", defaultValue);
        //DEBUG_LOG("val: '%f'", val);
      } else val.float32_ = 1.0f;

      if( FLOATEQL(val.float32_, 1.0f) && !gravity_reverse ) {
        status = false;

      } else if( val.float32_ >= -12.0f && val.float32_ <= 30.0f ) {
        gravity = val.float32_;
        status = true;

      } else { // complete reset
        gravity = 1.0f;
        Write(uint16, addr_worldgravity, 0x3C03); // reset to default
        gravity_reverse = false;
        status = false;
      }
      break;
    
    default:
      break;
  }

  return NULL;
}

/** driveonwalls ********************************************************************************************
 *
 * Completion:
 *
 * Notes:
 **************************************************************************************************************************************/
void *driveonwalls(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {
  static bool status;

  switch( callInfo.callType ) {
    case FUNC_GET_STATUS:
      return (int*)status;

    case FUNC_APPLY:
      if( pcar ) {
        setVehicleGravityApplies(pcar, true); // set gravity true

        if( Read(float, pcar+0x28) < 0.50 ) { // -0.00 would be on side of car | -1 completely on roof | 1 normal
          setVehicleGravityApplies(pcar, false); // set gravity false

          if( gravity_reverse && (Control.BeingPressed(INPUT_UP)) && !flag_menu_running ) { // reverse button from worldgravity cheat is pressed
            Write(float, GTA_ADDR(pcar, 0x70, 0x140),  Read(float, GTA_ADDR(pcar, 0x70, 0x140)) + Read(float, pcar + 0x20) * 0.01 );
            Write(float, GTA_ADDR(pcar, 0x74, 0x144),  Read(float, GTA_ADDR(pcar, 0x74, 0x144)) + Read(float, pcar + 0x24) * 0.01 );
            Write(float, GTA_ADDR(pcar, 0x78, 0x148),  Read(float, GTA_ADDR(pcar, 0x78, 0x148)) + Read(float, pcar + 0x28) * 0.01 );
          } else {
            Write(float, GTA_ADDR(pcar, 0x70, 0x140),  Read(float, GTA_ADDR(pcar, 0x70, 0x140)) - Read(float, pcar + 0x20) * 0.01 );
            Write(float, GTA_ADDR(pcar, 0x74, 0x144),  Read(float, GTA_ADDR(pcar, 0x74, 0x144)) - Read(float, pcar + 0x24) * 0.01 );
            Write(float, GTA_ADDR(pcar, 0x78, 0x148),  Read(float, GTA_ADDR(pcar, 0x78, 0x148)) - Read(float, pcar + 0x28) * 0.01 );
          }
        }
      }
      break;

    case FUNC_READ_INPUT:
      if( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) ) { // CROSS
        if( status ) {
          if( pcar ) setVehicleGravityApplies(pcar, true); // restore gravity for vehicle
        }
        status = !status;
      }
      break;

    case FUNC_SET:
      status = defaultStatus;
      break;
    
    default:
      break;
  }

  return NULL;
}

static const u8str vehicle_color_strings[sizeof(CRGBA) - 1] =
{
  "R: >%u< / G:  %u  / B:  %u",
  "R:  %u  / G: >%u< / B:  %u",
  "R:  %u  / G:  %u  / B: >%u<"
};

/** Current Vehicle Color ********************************************************************************************
 *
 * Completion:   99% :/
 *
 * TODO:  - make LCS cheat same as VCS. Copy real color value to color_channel: 127 and adjust there like in VCS
 *
 * Notes:     for VCS the full color value is in vehcile_object @ 0x224 & 0x228 while LCS uses presets
 ******************************************************************************************************************************************************/
void *vehicle_base_color(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {
  static uint8 lcs_color = 0; // LCS : 0 to 127          BASE         STRIPE
  static CRGBA vcs_color = COLOR32(0);  // VCS : 0xFFRRGGBB  -> in ram  -> BB GG RR FF   BB GG RR FF
  static array_uidx color_channel = 0;
  if( pcar ) {
    switch( callInfo.callType ) {
      case FUNC_GET_STRING:
        if( GameManager.game == GTA_LCS ) snprintf(retbuf, sizeof(retbuf), "%u", lcs_color);
        else if( GameManager.game == GTA_VCS ) snprintf(retbuf, sizeof(retbuf), vehicle_color_strings[color_channel], vcs_color.r, vcs_color.g, vcs_color.b);

        return (void *)retbuf;

      case FUNC_CHECK:
        if( GameManager.game == GTA_LCS ) lcs_color = lcs_getVehicleColorBase( pcar );
        else if( GameManager.game == GTA_VCS ) vcs_color = vcs_getVehicleColorBase( pcar );
        break;

      case FUNC_READ_INPUT:
        if( Control.WasPressedThisFrame(Control.config.controlsMenu.OpenWithHexEditor) ) {
          #ifdef HEXEDITOR
          uaddr temp = GTA_ADDR(pcar, 0x1F0, 0x224);
          hex_marker_clear();
          hex_marker_addx(temp, (GameManager.game == GTA_LCS ? sizeof(uint8) : sizeof(CRGBA)));
          hexeditor_create(temp, 0, pluginMemory.LowestMemoryAddr, pluginMemory.HighestMemoryAddr, "> Primary Color");
          #endif
          break;
        }

        if( GameManager.game == GTA_VCS ) {
          if( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) ) { // CROSS
            color_channel++; color_channel %= (sizeof(CRGBA) - 1);
            break;
          }

          if( Control.MenuDirectionalBeingHeld(INPUT_LEFT) && vcs_color.bytes[color_channel] > 0x00 )
            vcs_color.bytes[color_channel]--;
          else if( Control.MenuDirectionalBeingHeld(INPUT_RIGHT)  && vcs_color.bytes[color_channel] < 0xFF )
            vcs_color.bytes[color_channel]++;

          vcs_setVehicleColorBase(pcar, vcs_color);
        }
        else if( GameManager.game == GTA_LCS ) {
          if( Control.MenuDirectionalBeingHeld(INPUT_LEFT) && lcs_color > 0 )
            lcs_color--;
          else if( Control.MenuDirectionalBeingHeld(INPUT_RIGHT) && lcs_color < 127 )
            lcs_color++;

          lcs_setVehicleColorBase(pcar, lcs_color);
        }
        break;
      
    default:
      break;
    }

  } else {
    if( callInfo.callType == FUNC_GET_STRING )
      return "None"; // not in a car
  }
  return NULL;
}

void *vehicle_stripe_color(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {
  static uint8 lcs_color = 0; // LCS : 0 to 127          BASE         STRIPE
  static CRGBA vcs_color = COLOR32(0);  // VCS : 0xFFRRGGBB  -> in ram  -> BB GG RR FF   BB GG RR FF
  static array_uidx pos = 0;
  if( pcar ) {
    switch( callInfo.callType ) {
      case FUNC_GET_STRING:
        if( GameManager.game == GTA_LCS ) snprintf(retbuf, sizeof(retbuf), "%u", lcs_color);
        else if( GameManager.game == GTA_VCS ) snprintf(retbuf, sizeof(retbuf), vehicle_color_strings[pos], vcs_color.r, vcs_color.g, vcs_color.b);

        return (void *)retbuf;

      case FUNC_CHECK:
        if( GameManager.game == GTA_LCS ) lcs_color = lcs_getVehicleColorStripe( pcar );
        else if( GameManager.game == GTA_VCS ) vcs_color = vcs_getVehicleColorStripe( pcar );
        break;

      case FUNC_READ_INPUT:
        if( Control.WasPressedThisFrame(Control.config.controlsMenu.OpenWithHexEditor) ) {
          #ifdef HEXEDITOR
          uaddr temp = GTA_ADDR(pcar, 0x1F1, 0x228);
          hex_marker_clear();
          hex_marker_addx(temp, (GameManager.game == GTA_LCS ? sizeof(uint8) : sizeof(CRGBA)));
          hexeditor_create(temp, 0, pluginMemory.LowestMemoryAddr, pluginMemory.HighestMemoryAddr, "> Secondary Color");
          #endif
          break;
        }

        if( GameManager.game == GTA_VCS ) {
          if( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) ) { // CROSS
            pos++; pos %= (sizeof(CRGBA) - 1);
            break;
          }

          if( Control.MenuDirectionalBeingHeld(INPUT_LEFT) && vcs_color.bytes[pos] > 0x00 )
            vcs_color.bytes[pos]--;
          else if( Control.MenuDirectionalBeingHeld(INPUT_RIGHT) && vcs_color.bytes[pos] < 0xFF )
            vcs_color.bytes[pos]++;

          vcs_setVehicleColorStripe(pcar, vcs_color);
        }
        else if( GameManager.game == GTA_LCS ) {
          if( Control.MenuDirectionalBeingHeld(INPUT_LEFT) && lcs_color > 0 )
            lcs_color--;
          else if( Control.MenuDirectionalBeingHeld(INPUT_RIGHT) && lcs_color < 127 )
            lcs_color++;

          lcs_setVehicleColorStripe(pcar, lcs_color);
        }
        break;
      
    default:
      break;
    }

  } else {
    if( callInfo.callType == FUNC_GET_STRING )
      return "None"; // not in a car
  }
  return NULL;
}


/** Weather ************************************************************************************
 *
 * Completion:  99%
 *
 * TODO:     - Checking for weather only checks one (first) global -> it can be "sunny" but with rain effect for example
 *
 * Notes: There are 3 weather values:
          First: Sky Color, Clouds -> global_weather
          Second: Effekt (like rain, fog, snow)
          Third: next & force weather when set (otherwise 0xFFFF for random cycle, "CWeather_ReleaseWeather" sets 0xFFFF)
 **************************************************************************************************************************************/
void *world_weather(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {
  static bool status;
  static int16 i = 0;

  switch( callInfo.callType ) {
    case FUNC_GET_STATUS:
      return (int*)status;

    case FUNC_GET_VALUE: // for config
      return (int*)(int)i;

    case FUNC_APPLY:
      CWeather_ForceWeatherNow(i);
      break;

    case FUNC_CHECK:
      if( !status ) { // cheat is not enabled so we can check for the current weather
        i = getWeather(); //Read(int16, global_weather + gp_);
      }
      break;

    case FUNC_GET_STRING:
      return (void*)(GameManager.game == GTA_LCS ? weather_lcs[i] : weather_vcs[i]);

    case FUNC_READ_INPUT:
      if( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) ) { // CROSS
        status = !status; // switch status

        if( !status ) CWeather_ReleaseWeather();

      } else if( Control.MenuDirectionalBeingHeld(INPUT_LEFT) && i > 0 ) { // LEFT
        i--;
        status = true;
      } else if( Control.MenuDirectionalBeingHeld(INPUT_RIGHT) && i < 15 ) { // RIGHT
        i++;
        status = true;
      } break;

    case FUNC_SET:
      status = defaultStatus;
      if( defaultValue >= 0 )
        i = defaultValue;
      else i = 0;

      if( !status && pplayer ) // check pplayer so that inital FUNC_SET on boot doesn't call function
        CWeather_ReleaseWeather(); // otherwise crashes VCS US on boot! but US only????
      break;
    
    default:
      break;
  }

  return NULL;
}



/** traffic density multiplier ********************************************************************************************
 *
 * Completion:  100% :D
 *
 * Notes:     global_trafficdensity
 **************************************************************************************************************************************/
void *traffic_density(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {
  static bool status;

  switch( callInfo.callType ) {
    case FUNC_GET_STATUS:
      return (int*)status;

    case FUNC_APPLY:
      Write(float, global_trafficdensity + gp_, 0.0f);
      break;

    case FUNC_READ_INPUT:
      if( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) ) { // CROSS
        status = !status;
        trafficdensity_disable:
        Write(float, global_trafficdensity + gp_, 1.0f); // float = 1.0

      } else if( Control.WasPressedThisFrame(Control.config.controlsMenu.OpenWithHexEditor) ) {
        #ifdef HEXEDITOR
        hex_marker_clear();
        hex_marker_addx(global_trafficdensity + gp_, sizeof(float));
        hexeditor_create(global_trafficdensity+ gp_, 0, pluginMemory.LowestMemoryAddr, pluginMemory.HighestMemoryAddr, "> traffic density multiplier");
        #endif
      }
      break;

    case FUNC_SET:
      status = defaultStatus;
      if(!status && pplayer) // check if game in playable state
        goto trafficdensity_disable;
      break;
    
    default:
      break;
  }

  return NULL;

}
/** traffic freeze ********************************************************************************************
 *
 * Completion:
 *
 * Notes:
 **************************************************************************************************************************************/
void *traffic_freeze(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {
  static bool status;
  uaddr base;
  switch( callInfo.callType ) {
    case FUNC_GET_STATUS:
      return (int*)status;

    case FUNC_APPLY:
      base = vehicles_base;
      for( uint32 j = 0; j < vehicles_max; j++, base += var_vehobjsize ) {
        if( base != pcar ) { // ignore player's current vehicle
          setVehicleMakePhysical(base);
          setPedOrVehicleFreezePosition(base, true); // fully freeze (needs reset)

          // @ 0x44 -> make 44 82 19 to 44 8A 19 will disable / freeze in place until touched

          //Write(float, GTA_ADDR(base, 0x70, 0x140), 0.00f); // zero moving vectors -> results in slow-mo
          //Write(float, GTA_ADDR(base, 0x74, 0x144), 0.00f);
          //Write(float, GTA_ADDR(base, 0x78, 0x148), 0.00f);

        } else { // reset when player entered already frozen vehicle
          setPedOrVehicleFreezePosition(base, false); // reset
        }
      }
      break;

    case FUNC_READ_INPUT:
      if( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) ) { // CROSS
        status = !status;
        if( !status ) {
          base = vehicles_base;
          for( uint32 j = 0; j < vehicles_max; j++, base += var_vehobjsize ) {
            setPedOrVehicleFreezePosition(base, false); // reset
          }
        }
      }
      break;

    case FUNC_SET:
      status = defaultStatus;
      break;
    
    default:
      break;
  }

  return NULL;
}

/** ped density multiplier ********************************************************************************************
 *
 * Completion:  98% :D
 *
 * TODO:  - LCS: avenging angels still spawning
 *        -
 *
 * Notes:     global_peddensity
 **************************************************************************************************************************************/
void *peds_density(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {
  static bool status;

  switch( callInfo.callType ) {
    case FUNC_GET_STATUS:
      return (int*)status;

    case FUNC_APPLY:
      Write(float, global_peddensity+gp_, 0.0f);
      break;

    case FUNC_READ_INPUT:
      if( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) ) { // CROSS
        status = !status;
        peddensity_disable:
        Write(uaddr, global_peddensity + gp_, 1.0f);

      } else if( Control.WasPressedThisFrame(Control.config.controlsMenu.OpenWithHexEditor) ) {
        #ifdef HEXEDITOR
        hex_marker_clear();
        hex_marker_addx(global_peddensity + gp_, sizeof(float));
        hexeditor_create(global_peddensity + gp_, 0, pluginMemory.LowestMemoryAddr, pluginMemory.HighestMemoryAddr, "> ped density multiplier");
        #endif
      }
      break;

    case FUNC_SET:
      status = defaultStatus;
      if( !status && pplayer )
        goto peddensity_disable;
      break;
    
    default:
      break;
  }

  return NULL;

}

/** onmission ********************************************************************************************
 *
 * Completion:
 *
 * Notes:
  LCS see: int FUN_001541f0_CTheScripts_IsPlayerOnAMission
  VCS see: int FUN_0005f4f8_CTheScripts_IsPlayerOnAMission

  LCS: DAT_00334d7c_ScriptSpace + DAT_0035a48c_OnAMissionFlag

 **************************************************************************************************************************************/
void *onmission(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {
  static bool status;
  static bool option;
  static uaddr offsetinspace = 0; // Read(uaddr, global_OnAMissionFlag + gp_);
  static uaddr scriptspace = 0; // Read(uaddr, global_ScriptSpace + gp_);

  switch( callInfo.callType ) {
    case FUNC_GET_STATUS:
      //return IsPlayerOnAMission();
      return (int*)status;

    case FUNC_GET_STRING:
      return ( BOOLSTR(option) );

    case FUNC_CHECK:
      offsetinspace = Read(uaddr, global_OnAMissionFlag + gp_);
      scriptspace = Read(uaddr, global_ScriptSpace + gp_);
      if( !status && offsetinspace > 0 && ValidMemAddress(scriptspace) )
        option = Read(bool, scriptspace + offsetinspace);
      break;

    case FUNC_APPLY:
      if( offsetinspace > 0 && scriptspace > 0 ) {
        Write(bool, scriptspace + offsetinspace, option);
      }
      break;

    case FUNC_READ_INPUT:
      if( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) ) {
        status = !status; // CROSS

      } else if( Control.MenuDirectionalBeingHeld(INPUT_LEFT) ) { // LEFT
        if( status )
          option = !option;
      } else if( Control.MenuDirectionalBeingHeld(INPUT_RIGHT) ) { // RIGHT
        if( status )
          option = !option;

      } else if( Control.WasPressedThisFrame(Control.config.controlsMenu.OpenWithHexEditor) ) {
        #ifdef HEXEDITOR
        hex_marker_clear();
        if( offsetinspace == 0 ) {
          hex_marker_addx(offsetinspace, sizeof(uint8));
          hexeditor_create(offsetinspace, 0, pluginMemory.LowestMemoryAddr, pluginMemory.HighestMemoryAddr, "> OnAMissionFlag");
        } else if( offsetinspace > 0 && scriptspace > 0 ) {
          hex_marker_addx(scriptspace + offsetinspace, sizeof(uint8));
          hexeditor_create(scriptspace + offsetinspace, 0, pluginMemory.LowestMemoryAddr, pluginMemory.HighestMemoryAddr, "> OnAMissionFlag");
        }
        #endif
      }

      //if( status == 0 && offsetinspace > 0 ) {
      //  Write(bool, Read(uaddr, global_ScriptSpace + gp_) + offsetinspace, false); //we could be on a mission though
      //}
      break;

    case FUNC_SET:
      status = defaultStatus;
      option = defaultValue;
      break;
    
    default:
      break;
  }

  return NULL;

}


/** freeze_timers ********************************************************************************************
 *
 * Completion:
 *
 * Notes:
 **************************************************************************************************************************************/
void *freeze_timers(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {
  static bool status;

  switch( callInfo.callType ) {
    case FUNC_GET_STATUS:
      return (int*)status;

    case FUNC_APPLY:
      Write(bool, global_freezetimers, true); // stop timers
      break;

    case FUNC_READ_INPUT:
      if( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) ) { // CROSS
        status = !status;
        freezetimers_disable:
        Write(byte, global_freezetimers, false); // normal

      } else if( Control.WasPressedThisFrame(Control.config.controlsMenu.OpenWithHexEditor) ) {
        #ifdef HEXEDITOR
        hex_marker_clear();
        hex_marker_addx(global_freezetimers, sizeof(bool));
        hexeditor_create(global_freezetimers, 0, pluginMemory.LowestMemoryAddr, pluginMemory.HighestMemoryAddr, "> freeze timers");
        #endif
      }
      break;

    case FUNC_SET:
      status = defaultStatus;
      if( !status && global_freezetimers )
        goto freezetimers_disable;
      break;
    
    default:
      break;
  }

  return NULL;

}


/** kill peds aiming at player  ********************************************************************************************
 *
 * Completion:  90
 *
 * TODO:  - FIst fighters don't count?!
 *        -
 *
 * Notes:
 *
 * 0x10C  ped to ?
 * 0x258  ped to focus?
 * 0x25C  veh to focus?
 * 0x310  ped to ?
 *
 * 0x274
 * 0x530
 *
 * 0x6BC  ped aiming with gun
 * 0x6E0  last touched ped
 * 0x724  array of peds in range
 * 0x74C   (byte) number of peds 0xA max
 *
 **************************************************************************************************************************************/
void *peds_killaiming(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {
  static bool status;
  //static char buffer[64];

  switch( callInfo.callType ) {
    case FUNC_GET_STATUS:
      return (int*)status;

    case FUNC_APPLY:
      uaddr base = peds_base;
      //snprintf(buffer, sizeof(buffer), "Debug: %i, 0x%08X = 0x%08X", peds_max, base, pobj);
      //setTimedTextbox(buffer, 7.00f);
      for( uint32 j = 0; j < peds_max; j++, base += var_pedobjsize ) {
        if( Read(uaddr, GTA_ADDR(base, 0x6BC, 0x81C)) == pobj ) { // can be pplayer or pcar -> use pobj
          setPedHealthAndArmor(base, 0, 0);
        }
      }
      //status = 0;
      break;

    case FUNC_READ_INPUT:
      if( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) ) { // CROSS
        status = !status;

      }
      break;

    case FUNC_SET:
      status = defaultStatus;
      break;
    
    default:
      break;
  }

  return NULL;
}


/** peds_freeze  ********************************************************************************************
 *
 * Completion:
 *
 * TODO:  - disable all animation as well?
 *        -
 *
 * Notes:
 **************************************************************************************************************************************/
void *peds_freeze(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {
  static bool status;
  switch( callInfo.callType ) {
    case FUNC_GET_STATUS:
      return (int*)status;

    case FUNC_APPLY:
      /// freeze
      uaddr base = peds_base;
      for( uint32 j = 0; j < peds_max; j++, base += var_pedobjsize ) {
        if( base != pplayer ) {
          setPedOrVehicleFreezePosition(base, true);
        }
      }
      break;

    case FUNC_READ_INPUT:
      if( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) ) {
        if( status ) {
          /// unfreeze
          uaddr base = peds_base;
          for( uint32 j = 0; j < peds_max; j++, base += var_pedobjsize ) {
            if( base != pplayer ) {
              setPedOrVehicleFreezePosition(base, false);
            }
          }
        }
        status = !status;
      }
      break;

    case FUNC_SET:
      status = defaultStatus;
      break;
    
    default:
      break;
  }

  return NULL;

}


/** show PEDs Health and Armor when aimed at *******************************************************************************************
 *
 * Completion:
 *
 * TODO:  - make the text stick to the aiming indicator somehow and not fixed on screen center
 *        -
 *
 * Notes:
 **************************************************************************************************************************************/
/*void *peds_showstats(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {
  static bool status;
  static int j;

  int base = -1;
  int curped = -1;

  static char buffer1[16];
  static char buffer2[16];

  switch( callInfo.callType ) {
    case FUNC_GET_STATUS:
      return (int*)status;

    case FUNC_APPLY:
      base = peds_base;
      curped = Read(uaddr, GTA_ADDR(pplayer, 0x6BC, 0x81C));

      if( curped > 0 ) {
        for( j = 0; j < peds_max; j++, base += var_pedobjsize ) {
          if( curped == base ) {

            /// Health
            drawStringNoT(ALIGN_CENTER, FONT_DIALOG, SIZE_SMALL, SHADOW_OFF, 240.0f, 100.0f, (LCS?LCS_HEALTH:VCS_HEALTH), "%.2f", getPedHealth(base));

            /// Armor
            if( getPedArmor(base) > 0.00f ) {
              drawStringNoT(ALIGN_CENTER, FONT_DIALOG, SIZE_SMALL, SHADOW_OFF, 240.0f, 85.0f, (LCS?LCS_ARMOR:VCS_ARMOR), "%.2f", getPedArmor(base));
            }
          }
        }
      }
      break;

    case FUNC_READ_INPUT:
      if( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) ) { // CROSS
        status = !status;
      }
      break;

    case FUNC_SET:
      status = defaultStatus;
      break;
    
    default:
      break;
  }

  return NULL;

}*/



/** maximum health ********************************************************************************************************************
 *
 * Completion:  100%
 *
 * TODO:  - keep current health when changing multiplier
 *        -
 *
 * Notes:     global_maxhealthmult
 **************************************************************************************************************************************/
void *max_health(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {
  static uint8 healthval;
  static bool status;

  switch( callInfo.callType ) {
    case FUNC_GET_STATUS:
      status = healthval != 100;
      return (int*)status;

    case FUNC_GET_STRING:
      healthval = getMaxHealthMultiplier();
      snprintf(retbuf, sizeof(retbuf), "%i%%", healthval); // "0x%02X %%"
      return (void*)retbuf;

    case FUNC_READ_INPUT:
      if( Control.MenuDirectionalBeingHeld(INPUT_LEFT) && healthval > 2 ) {
        healthval--;
        setMaxHealthMultiplier(healthval);
        setPedHealthAndArmor(pplayer, (float)(healthval), -1);
      }
      else if( Control.MenuDirectionalBeingHeld(INPUT_RIGHT) && healthval < 255 ) {
        healthval++;
        setMaxHealthMultiplier(healthval);
        setPedHealthAndArmor(pplayer, (float)(healthval), -1);
      }
      else if( Control.WasPressedThisFrame(Control.config.controlsMenu.OpenWithHexEditor) ) {
        #ifdef HEXEDITOR
        hex_marker_clear();
        hex_marker_addx(global_maxhealthmult, sizeof(uint8));
        hexeditor_create(global_maxhealthmult, 0, pluginMemory.LowestMemoryAddr, pluginMemory.HighestMemoryAddr, "> max health multiplier");
        #endif
      }
      break;
    
    default:
      break;
  }
  return NULL;
}
/** maximum armour ********************************************************************************************************************
 *
 * Completion:  100%
 *
 * TODO:  -  keep current armor when changing multiplier
 *        -
 *
 * Notes:     global_maxarmormult
 **************************************************************************************************************************************/
void *max_armor(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {
  static uint8 armorval;
  static bool status;

  switch( callInfo.callType ) {

    case FUNC_GET_STATUS:
      status = armorval != 100;
      return (int*)status;

    case FUNC_GET_STRING:
      armorval = getMaxArmorMultiplier();
      snprintf(retbuf, sizeof(retbuf), "%i%%", armorval); // "0x%02X %%"
      return (void*)retbuf;

    case FUNC_READ_INPUT:
      if( Control.MenuDirectionalBeingHeld(INPUT_LEFT) && armorval > 2 ) {
        armorval--;
        setMaxArmorMultiplier(armorval);
        setPedHealthAndArmor(pplayer, -1, (float)armorval);
      }
      else if( Control.MenuDirectionalBeingHeld(INPUT_RIGHT) && armorval < 255 ) {
        armorval++;
        setMaxArmorMultiplier(armorval);
        setPedHealthAndArmor(pplayer, -1, (float)armorval);
      }
      else if( Control.WasPressedThisFrame(Control.config.controlsMenu.OpenWithHexEditor) ) {
        #ifdef HEXEDITOR
        hex_marker_clear();
        hex_marker_addx(global_maxhealthmult, sizeof(uint8));
        hexeditor_create(global_maxarmormult, 0, pluginMemory.LowestMemoryAddr, pluginMemory.HighestMemoryAddr, "> max armor multiplier");
        #endif
      }
      break;
    
    default:
      break;
  }
  return NULL;
}

/** unlimited_sprinting ********************************************************************************************
 *
 * Completion:
 *
 * TODO:  - Other way to do it: patch FUN_0013f37c_sprinting
 *        -
 *
 * Notes: This is a flag set by the game as reward at some point.
 **************************************************************************************************************************************/
void *unlimited_sprinting(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {
  static bool status;
  static bool locked_bool = false;

  switch( callInfo.callType ) {
    case FUNC_GET_STATUS:
      return (int*)(status || locked_bool);

    case FUNC_GET_STRING:
      snprintf(retbuf, sizeof(retbuf), BOOLSTRCUSTOM(locked_bool, " (Locked)", ""));
      return (void*)retbuf;

    case FUNC_CHECK:
      status = getUnlimitedSprintStatus();
      break;

    case FUNC_APPLY:
      if ( locked_bool ) setUnlimitedSprintStatus(true);
      break;

    case FUNC_READ_INPUT:
      if( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) ) { // CROSS
        if( status ) {
          unlimsprint_disable:
          locked_bool = false;
          status = false;
        } else status = true;

        setUnlimitedSprintStatus(status);
      }

      if( Control.WasPressedThisFrame(Control.config.controlsMenu.RunAlternativeItemFunction) && status ) { // CROSS
        locked_bool = !locked_bool;
      }

      if( Control.WasPressedThisFrame(Control.config.controlsMenu.OpenWithHexEditor) ) {
        #ifdef HEXEDITOR
        hex_marker_clear();
        hex_marker_addx(global_unlimtedsprint, sizeof(bool));
        hexeditor_create(global_unlimtedsprint, 0, pluginMemory.LowestMemoryAddr, pluginMemory.HighestMemoryAddr, "> unlimted sprinting bool");
        #endif
      }
      break;

    case FUNC_SET: // TODO: not used currently
      status = defaultStatus;
      if( pplayer && !status ) // check if game in playable state
        goto unlimsprint_disable;
      break;
    
    default:
      break;
  }

  return NULL;
}

void *unlimited_swimming(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {
  static bool status;
  static bool locked_bool = false;

  switch( callInfo.callType ) {
    case FUNC_GET_STATUS:
      return (int*)(status || locked_bool);

    case FUNC_GET_STRING:
      snprintf(retbuf, sizeof(retbuf), BOOLSTRCUSTOM(locked_bool, " (Locked)", ""));
      return (void*)retbuf;

    case FUNC_CHECK:
      status = getUnlimitedSwimStatus();
      break;

    case FUNC_APPLY:
      if ( locked_bool ) setUnlimitedSwimStatus(true);
      break;

    case FUNC_READ_INPUT:
      if( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) ) { // CROSS
        if( status ) {
          unlimswim_disable:
          locked_bool = false;
          status = false;
        } else status = true;

        setUnlimitedSwimStatus(status);
      }

      else if( Control.WasPressedThisFrame(Control.config.controlsMenu.RunAlternativeItemFunction) && status ) { // CROSS
        locked_bool = !locked_bool;
      }

      else if( Control.WasPressedThisFrame(Control.config.controlsMenu.OpenWithHexEditor) ) {
        #ifdef HEXEDITOR
        hex_marker_clear();
        hex_marker_addx(global_unlimtedswim, sizeof(bool));
        hexeditor_create(global_unlimtedswim, 0, pluginMemory.LowestMemoryAddr, pluginMemory.HighestMemoryAddr, "> unlimted swimming bool");
        #endif
      }
      break;

    case FUNC_SET: // TODO: not used currently
      status = defaultStatus;
      if( pplayer && !status )// check if game in playable state
        goto unlimswim_disable;
      break;
    
    default:
      break;
  }

  return NULL;
}

void *fireproof_cheat(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {
  static bool status;
  static bool locked_bool = false;

  switch( callInfo.callType ) {
    case FUNC_GET_STATUS:
      return (int*)(status || locked_bool);

    case FUNC_GET_STRING:
      snprintf(retbuf, sizeof(retbuf), BOOLSTRCUSTOM(locked_bool, " (Locked)", ""));
      return (void*)retbuf;

    case FUNC_CHECK:
      status = getFireproofStatus();
      break;

    case FUNC_APPLY:
      if ( locked_bool ) setFireproofStatus(true);
      break;

    case FUNC_READ_INPUT:
      if( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) ) { // CROSS
        if( status ) {
          fireproof_disable:
          locked_bool = false;
          status = false;
        } else status = true;

        setFireproofStatus(status);
      }

      else if( Control.WasPressedThisFrame(Control.config.controlsMenu.RunAlternativeItemFunction) && status ) { // CROSS
        locked_bool = !locked_bool;
      }

      else if( Control.WasPressedThisFrame(Control.config.controlsMenu.OpenWithHexEditor) ) {
        #ifdef HEXEDITOR
        hex_marker_clear();
        hex_marker_addx(global_fireproof, sizeof(bool));
        hexeditor_create(global_fireproof, 0, pluginMemory.LowestMemoryAddr, pluginMemory.HighestMemoryAddr, "> fireproof bool");
        #endif
      }
      break;

    case FUNC_SET: // TODO: not used currently
      status = defaultStatus;
      if( pplayer && !status )// check if game in playable state
        goto fireproof_disable;
      break;
    
    default:
      break;
  }

  return NULL;
}

/** Wanted level ************************************************************************************
 *
 * Completion:   99%
 *
 * Notes:
 **************************************************************************************************************************************/
void *wanted_level(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {
  static bool status = false;
  static uint8 stars = 0;
  static uint8 oldWantedLevel = 0;

  switch( callInfo.callType ) {
    case FUNC_GET_STATUS:
      return (int*)status;

    case FUNC_GET_VALUE: // for config
      return (int*)(int)stars;

    case FUNC_GET_STRING:
      snprintf(retbuf, sizeof(retbuf), _t("%u Stars (%u max)"), stars, Read(uint8, global_maxwantedlevel+gp_));
      return (void*)retbuf;

    case FUNC_APPLY:
      // TODO: VCS crashes when you force wanted level > 0 and die / get busted
      // why? my theory is, cops objective is set to the pplayer when wanted level > 0
      // but pplayer isn't spawned in yet, so the game dereferences a null ptr and boom, crash
      // this is not ideal but it doesn't crash now :)
      if ( oldWantedLevel > 0 && getWantedLevel(pplayer) == 0 && GameManager.game == GTA_VCS )
      {
        stars = 0;
        status = false;
        break;
      }
      
      SetWantedLevel(pplayer, stars);
      oldWantedLevel = stars;
      break;

    case FUNC_CHECK:
      if( !status && pplayer ) // check current level when cheat deactivated
        stars = getWantedLevel(pplayer);
      break;

    case FUNC_READ_INPUT:
      if( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) ) { // CROSS
        status = !status;

      } else if( Control.WasPressedThisFrame(Control.config.controlsMenu.RunAlternativeItemFunction) ) { // SQUARE
        SetMaxWantedLevel(stars);

      } else if( Control.MenuDirectionalBeingHeld(INPUT_LEFT) && stars > 0 ) { // LEFT
        stars--;
        status = true;
      } else if( Control.MenuDirectionalBeingHeld(INPUT_RIGHT) && stars < 6 ) { // RIGHT
        stars++;
        if( stars > Read(uint8, global_maxwantedlevel+gp_) )
          SetMaxWantedLevel(stars);
        status = true;

      } else if( Control.WasPressedThisFrame(Control.config.controlsMenu.OpenWithHexEditor) ) {
        #ifdef HEXEDITOR
        hex_marker_clear();
        hex_marker_addx(global_maxwantedlevel+gp_, sizeof(uint8));
        hexeditor_create(global_maxwantedlevel+gp_, 0, pluginMemory.LowestMemoryAddr, pluginMemory.HighestMemoryAddr, "> maximum wanted level possible");
        #endif
      } break;

    case FUNC_SET:
      /// set Cheat status
      status = defaultStatus;

      /// set Cheat's default value
      if( defaultValue >= 0 && defaultValue <= 6 )
        stars = defaultValue;
      else stars = 0;

      /// reset maximum level possible to 6
      if( !status && pplayer )
        SetMaxWantedLevel(6);

      break;
    
    default:
      break;
  }

  return NULL;
}



/** Wanted level ************************************************************************************
 *
 * Completion:   99%
 *
 * Notes:     LCS
        0x4E0 current direction in rad
        0x2F4 speed multiplier sort of

Walking Speed in:
CPed_ProcessControl
  CalculateNewVelocity  <-- calculated (writes value to ped handle)
  UpdatePosition      <-- applied (reads and removes from ped handle)


 I firstly hooked "CalculateNewVelocity" and adjusted the values there.
 On real hardware only for VCS and when aiming at a PED + fight button would instantly crash the game?! And I don't know why..

 **************************************************************************************************************************************/
float walkspd_mult = 1.00f;
float pedwalkspd_mult = 1.00f;

void (*UpdatePosition)(u32 handle);
void UpdatePosition_patched(u32 handle) {

  if( walking_speed(FUNC_CT(FUNC_GET_STATUS), false, -1) != 0 ) { // only if CHEAT status is ON
    //DEBUG_LOG("walking_speed is enabled");
    if( handle == pplayer && walkspd_mult != 1.00f ) { // only for Player
      Write(float, GTA_ADDR(handle, 0x4d8, 0x794), Read(float, GTA_ADDR(handle, 0x4d8, 0x794)) * walkspd_mult);
      Write(float, GTA_ADDR(handle, 0x4dc, 0x798), Read(float, GTA_ADDR(handle, 0x4dc, 0x798)) * walkspd_mult);
    }
  }

  if( pedwalking_speed(FUNC_CT(FUNC_GET_STATUS), false, -1) ) { // only if CHEAT status is ON
    //DEBUG_LOG("pedwalking_speed is enabled");
    if( handle != pplayer && pedwalkspd_mult != 1.00f ) { // only for non Player
      Write(float, GTA_ADDR(handle, 0x4d8, 0x794), Read(float, GTA_ADDR(handle, 0x4d8, 0x794)) * pedwalkspd_mult);
      Write(float, GTA_ADDR(handle, 0x4dc, 0x798), Read(float, GTA_ADDR(handle, 0x4dc, 0x798)) * pedwalkspd_mult);
    }
  }

  UpdatePosition(handle); // then reads the floats and removes from obj again
}

void *walking_speed(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {
  static bool status = 0;
  //static float boost = 1.00f; // now global
  static int tval;

  switch( callInfo.callType ) {
    case FUNC_GET_STATUS:
      return (int*)status;

    case FUNC_GET_VALUE: // for config
      //DEBUG_LOG("walkspd_mult: %.2f, Ergebnis = %.4f, int = %i", walkspd_mult, walkspd_mult * 100.0f, (int)(walkspd_mult * 100.0f)); //rounding tests
      tval = (int)(walkspd_mult*100.0f);
      if( (tval % 5) != 0 ) tval++; // fix floats rounding error
      return (int*) tval;

    case FUNC_GET_STRING:
      snprintf(retbuf, sizeof(retbuf), "%.02fx", walkspd_mult);
      return (void*)retbuf;

    case FUNC_READ_INPUT:
      if( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) ) { // CROSS
        status = !status;

      } else if( Control.WasPressedThisFrame(Control.config.controlsMenu.DisableItem) ) { // SQUARE
        walkspd_mult = 1.00f;
        status = false;

      } else if( Control.MenuDirectionalBeingHeld(INPUT_LEFT) && walkspd_mult > 0.10f ) { // LEFT
        walkspd_mult-=0.05f;
        status = true;

      } else if( Control.MenuDirectionalBeingHeld(INPUT_RIGHT) && walkspd_mult < 10.00f ) { // RIGHT
        walkspd_mult+=0.05f;
        status = true;
      } break;

    case FUNC_SET:
      /// set Cheat status
      status = defaultStatus;

      /// set Cheat's default value
      if( defaultValue > 0 && defaultValue <= 2000 ) { // 20.0f is max here
        walkspd_mult = (float)((float)(defaultValue)/100.0f);
      } else walkspd_mult = 1.0f;
      break;
    
    default:
      break;
  }

  return NULL;
}
void *pedwalking_speed(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {
  static bool status = 0;
  //static float boost = 1.00f; // now global
  static int tval;

  switch( callInfo.callType ) {
    case FUNC_GET_STATUS:
      return (int*)status;

    case FUNC_GET_VALUE: // for config
      tval = (int)(pedwalkspd_mult*100.0f);
      if( (tval % 5) != 0 ) tval++; // fix floats rounding error
      return (int*) tval;

    case FUNC_GET_STRING:
      snprintf(retbuf, sizeof(retbuf), "%.02fx", pedwalkspd_mult);
      return (void*)retbuf;

    case FUNC_READ_INPUT:
      if( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) ) { // CROSS
        status = !status;

      } else if( Control.WasPressedThisFrame(Control.config.controlsMenu.DisableItem) ) { // SQUARE
        pedwalkspd_mult = 1.00f;
        status = false;

      } else if( Control.MenuDirectionalBeingHeld(INPUT_LEFT) && pedwalkspd_mult > 0.10f ) { // LEFT
        pedwalkspd_mult-=0.05f;
        status = true;

      } else if( Control.MenuDirectionalBeingHeld(INPUT_RIGHT) && pedwalkspd_mult < 10.00f ) { // RIGHT
        pedwalkspd_mult+=0.05f;
        status = true;
      } break;

    case FUNC_SET:
      /// set Cheat status
      status = defaultStatus;

      /// set Cheat's default value
      if( defaultValue > 0 && defaultValue <= 2000) { // 20.0f is max here
        pedwalkspd_mult = (float)((float)(defaultValue)/100.0f);
      } else pedwalkspd_mult = 1.0f;
      break;
    
    default:
      break;
  }

  return NULL;
}


/** World Time ************************************************************************************
 *
 * Completion:   /
 *
 * TODO:  - it works but there must be a native freeze time like in E3 mode
 *        - still fucks up weather
 *
 * Notes:     /
 **************************************************************************************************************************************/
void *world_time(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {
  static bool status = 0;
  static uint8 current_hour = 0;
  static uint8 current_min  = 0;
  static uint8 current_sec  = 0;

  switch( callInfo.callType ) {
    case FUNC_GET_STATUS:
      return (int*)status;

    case FUNC_GET_STRING:
      snprintf(retbuf, sizeof(retbuf), "%02u:%02u:%02u", current_hour, current_min, current_sec);
      return (void*)retbuf;

    case FUNC_APPLY: // because load new game will wipe the high 0xFF -> so continously set AND..
      setClockFreeze(ON);
      break;

    case FUNC_CHECK:
      //if( !status ) { ..check here for new time if game loaded or started with cheat activated or changed by game in a mission or something
        current_hour = getClockHours();
        current_min = getClockMinutes();
        current_sec = getClockSeconds();
      //}
      break;

    case FUNC_READ_INPUT:
      if( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) ) { // CROSS
        if( status ) {
          worldtime_disable:
          setClockFreeze(OFF);
          status = false;
        } else {
          worldtime_enable:
          //setClockFreeze(ON); // FUNC_APPLY will take care now
          status = true;
        }

      } else if( Control.MenuDirectionalBeingHeld(INPUT_LEFT) ) { // LEFT
        if( current_hour <= 0 )
          current_hour = 23;
        else current_hour--;
        setClockTime(current_hour, current_min, current_sec);

      } else if( Control.MenuDirectionalBeingHeld(INPUT_RIGHT) ) { // RIGHT
        if( current_hour >= 23 )
          current_hour = 0;
        else current_hour++;
        setClockTime(current_hour, current_min, current_sec);

      } else if( Control.WasPressedThisFrame(Control.config.controlsMenu.RunAlternativeItemFunction) ) {
        setClockTime(current_hour, 0x00, 0x00);

      } else if( Control.WasPressedThisFrame(Control.config.controlsMenu.OpenWithHexEditor) ) {
        //int gp_tmp = gp_;
        #ifdef HEXEDITOR
        hex_marker_clear();
        switch (GameManager.gameEboot)
        {
          case GTA_LCS_ULJM05255_1_01:
            hex_marker_addx(global_clockmultiplier - 0x30, sizeof(uint8)); // hour value
            hex_marker_addx(global_clockmultiplier - 0x29, sizeof(uint8)); // minute value
            hex_marker_addx(global_clockmultiplier + 0x4, sizeof(uint8));  // second value
            hexeditor_create(global_clockmultiplier - 0x30, 0, pluginMemory.LowestMemoryAddr, pluginMemory.HighestMemoryAddr, "> game clock");
            break;

          case GTA_VCS_ULJM05297_1_01:
            hex_marker_addx(global_clockmultiplier + gp_ - 0x4F, sizeof(uint8)); // hour value
            hex_marker_addx(global_clockmultiplier + gp_ - 0x4E, sizeof(uint8)); // minute value
            hex_marker_addx(global_clockmultiplier + gp_ + 0x4, sizeof(uint8));  // second value
            hexeditor_create(global_clockmultiplier + gp_ - 0x4F, 0, pluginMemory.LowestMemoryAddr, pluginMemory.HighestMemoryAddr, "> game clock");
            break;

          default:
            hex_marker_addx(global_clockmultiplier + gp_ + 0x4, sizeof(uint8)); // hour value
            hex_marker_addx(global_clockmultiplier + gp_ + 0x5, sizeof(uint8)); // minute value
            hex_marker_addx(global_clockmultiplier + gp_ + 0x6, sizeof(uint8)); // second value
            hexeditor_create(global_clockmultiplier+ gp_ + 0x4, 0, pluginMemory.LowestMemoryAddr, pluginMemory.HighestMemoryAddr, "> game clock");
            break;
        }
        #endif
      } break;

    case FUNC_SET:
      status = defaultStatus;
      if( pplayer ) { // check if game in playable state
        if( status ) goto worldtime_enable; // TODO: change this
        else goto worldtime_disable; // TODO: change this
      } break;
    
    default:
      break;
  }

  return NULL;
}


/** world_liftcontrol ********************************************************************************************
 *
 * Completion:
 *
 * Notes:
 *   global_bridgeState:
 *   0 = is up permanent
 *   1 = is up (bell)
 *   2 = going down (bell)
 *   3 = is down
 *   4 = about to go up (bell)
 *   5 = going up
 *   6 = is down permanent
 **************************************************************************************************************************************/
void *world_liftcontrol(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {
  static bool status;
  static uint8 state = 1;
  //const char *list_statenames[] = { "up permanently", "up", "descending", "down", "about to ascend", "ascending", "down permanently" };

  switch( callInfo.callType ) {
    case FUNC_GET_STATUS:
      return (int*)status;

    case FUNC_GET_STRING:
      snprintf(retbuf, sizeof(retbuf), "%s", _t(state ? "down" : "up"));
      return retbuf;

    case FUNC_APPLY:
      //Write(int, global_bridgeState, state);
      SetBridgeState(state ? 6 : 0);
      break;

    case FUNC_CHECK:
      if( !status ) {
        uint8 temp = Read(uint8, global_bridgeState);
        if( temp == 6 || temp == 4 || temp == 3 ) {
          state = 1; // down
        } else state = 0; // up
      }
      break;

    case FUNC_READ_INPUT:
      if( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) ) { // CROSS
        if( status ) {
          Write(int, global_bridgeState, 3); // to get back into cycle
          SetBridgeState(2);
        }
        status = !status;

      } else if( Control.MenuDirectionalBeingHeld(INPUT_LEFT) ) {
        if( status )
          state = !state;

      } else if( Control.MenuDirectionalBeingHeld(INPUT_RIGHT) ) {
        if( status )
          state = !state;

      } else if( Control.WasPressedThisFrame(Control.config.controlsMenu.OpenWithHexEditor) ) {
        #ifdef HEXEDITOR
        hex_marker_clear();
        hex_marker_addx(global_bridgeState, sizeof(int));
        hexeditor_create(global_bridgeState, 0, pluginMemory.LowestMemoryAddr, pluginMemory.HighestMemoryAddr, "> bridge state");
        #endif
      }

      break;

    case FUNC_SET:
      status = defaultStatus;
      break;
    
    default:
      break;
  }

  return NULL;
}


/** world_realtimeclock ********************************************************************************************
 *
 * Completion:  99%
 *
 * Notes:   might break missions ?!
 **************************************************************************************************************************************/
void *world_realtimeclock(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {
  static bool status;
  static ScePspDateTime timetest;

  switch( callInfo.callType ) {
    case FUNC_GET_STATUS:
      return (int*)status;

    case FUNC_APPLY:
      setClockMultiplier(60000); //real time
      break;

    case FUNC_READ_INPUT:
      if( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) ) { // CROSS
        if( status ) {
          realtime_disable:
          setClockMultiplier(1000); // default
          setClockFreeze(OFF); // fix (copies back gametimer)
        } else {
          realtime_enable:
          setClockMultiplier(60000); // real time
        }
        status = !status;

      } else if( Control.WasPressedThisFrame(Control.config.controlsMenu.RunAlternativeItemFunction) ) { // SQUARE
        /// Set PSP SystemTime as Gametime
        sceRtcGetCurrentClockLocalTime(&timetest); // https://github.com/pspdev/pspsdk/blob/master/src/rtc/psprtc.h
        setClockTime((uint8)timetest.hour, (uint8)timetest.minute, (uint8)timetest.second);

      } else if( Control.WasPressedThisFrame(Control.config.controlsMenu.OpenWithHexEditor) ) {
        //int gp_tmp = gp_;
        #ifdef HEXEDITOR
        hex_marker_clear();
        hex_marker_addx(global_clockmultiplier + gp_, sizeof(int));
        hexeditor_create(global_clockmultiplier+ gp_, 0, pluginMemory.LowestMemoryAddr, pluginMemory.HighestMemoryAddr, "> game time multiplier");
        #endif
      }
      break;

    case FUNC_SET:
      status = defaultStatus;
      if( pplayer ) { // check if game in playable state
        if( status )
          goto realtime_enable;
        else goto realtime_disable;
      } break;
    
    default:
      break;
  }

  return NULL;

}

/** no_cheating_warning ********************************************************************************************
 *
 * Completion:  100 % :)
 *
 * Notes:   When CHeats are used two globals (bool & counter) are set and will be saved / loaded from savegame!
 **************************************************************************************************************************************/
void *no_cheating_warning(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {
  static bool status;
  //int gp_tmp = gp_; //to minimize code

  switch( callInfo.callType ) {
    case FUNC_GET_STATUS:
      return (int*)status;

    case FUNC_GET_STRING:
      if( status ) {
        snprintf(retbuf, sizeof(retbuf), " (%u used)", Read(usize, global_cheatusedcounter + gp_) / 1000);
        return retbuf;
      } else return "";

    case FUNC_CHECK:
      status = ( Read(bool, global_cheatusedboolean + gp_) || Read(usize, global_cheatusedcounter + gp_) > 0 );
      break;

    case FUNC_READ_INPUT:
      if( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) ) { // CROSS
        Write(bool, global_cheatusedboolean + gp_, false);
        Write(usize, global_cheatusedcounter + gp_, 0);
        status = false;

      } else if( Control.WasPressedThisFrame(Control.config.controlsMenu.OpenWithHexEditor) ) {
        #ifdef HEXEDITOR
        hex_marker_clear();
        hex_marker_addx(global_cheatusedboolean + gp_, sizeof(bool));
        hex_marker_addx(global_cheatusedcounter + gp_, sizeof(int));
        hexeditor_create(global_cheatusedboolean+ gp_, 0, pluginMemory.LowestMemoryAddr, pluginMemory.HighestMemoryAddr, "> cheatcode used boolean (IN THIS PLAY SESSION)");
        #endif
      } break;

    
    default:
      break;
  }

  return NULL;

}


/** Default Radio Station *****************************************************************************************************************************
 *
 * Completion:   100%
 *
 * Notes:
 ******************************************************************************************************************************************************/

void *traffic_radiostation(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {
  static bool status = 0;
  static uint32 i = 0; // default radio station

  switch( callInfo.callType ) {

    case FUNC_GET_STATUS:
      return (int*)status;

    case FUNC_GET_VALUE: // for config
      return (int*)i;

    case FUNC_GET_STRING:
      snprintf(retbuf, sizeof(retbuf), "%s", getRadioStationName(i));
      return (void *)retbuf;

    case FUNC_APPLY:
      uaddr base = vehicles_base;
      for( uint32 j = 0; j < vehicles_max; j++, base += var_vehobjsize ) {
        if( base != pcar ) { //ignore player's current vehicle
          setVehicleRadioStation(base, i);
        }
      }
      break;

    case FUNC_READ_INPUT:
      if( Control.MenuDirectionalBeingHeld(INPUT_LEFT) && i > 0 ) { // LEFT
        i--;

      } else if( Control.MenuDirectionalBeingHeld(INPUT_RIGHT) ) { // RIGHT
        if( i < var_radios ) i++;

      } else if( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) ) { // CROSS
        status = !status; // switch status
      }
      break;

    case FUNC_SET:
      status = defaultStatus;
      if( defaultValue >= 0 )
        i = defaultValue;
      else
        i = var_radios; // default
      if( i > var_radios )
        i = var_radios; // fix for bad config value
      break;
    
    default:
      break;
  }

  return NULL;
}


/** Water level *****************************************************************************************************************************
 *
 * Completion:   60%
 *
 * TODO:  - VCS: far water level
 *        - VCS: reset water areas (0x00 back to 0x80)
 *        - LCS: map border level
 *
 *        - onetimeapply solution: could be set a little earlier once water.dat is loaded and thus before spawing
 *
 * Notes:
 ******************************************************************************************************************************************************/
void *world_waterlevel(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {
  static bool status = false;
  static float level = 0.00f; // default
  static int onetimeapply = 0; // see FUNC_APPLY, FUNC_SET

  switch( callInfo.callType ) {
    case FUNC_GET_STATUS:
      return (int*)status;

    case FUNC_GET_VALUE: // for config
      return (int*) (int)((level*10)+1000.00f); // so that its positive and both .XX are saved in int (ugly) but whatever -> 1000 +- value

    case FUNC_GET_STRING:
      snprintf(retbuf, sizeof(retbuf), "%.2f", level);
      return (void *)retbuf;

    case FUNC_APPLY:
      if( onetimeapply ) {
        setWaterLevel(level);
        onetimeapply = 0;
      }
      break;

    case FUNC_READ_INPUT:
      if( Control.MenuDirectionalBeingHeld(INPUT_LEFT) && level > -100.00 ) { // LEFT
        level -= 0.1;
        setWaterLevel(level);
        status = true;

      } else if( Control.MenuDirectionalBeingHeld(INPUT_RIGHT) && level < 150.00 ) { // RIGHT
        level += 0.1;
        setWaterLevel(level);
        status = true;

      } else if( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) ) { // CROSS
        if( status ) resetWaterLevel();
        else setWaterLevel(level);

        status = !status;

      } else if( Control.WasPressedThisFrame(Control.config.controlsMenu.DisableItem) ) {
        status = false;
        level = GameManager.game == GTA_LCS ? 0.00f : 6.00f;
        resetWaterLevel();

      } else if( Control.WasPressedThisFrame(Control.config.controlsMenu.OpenWithHexEditor) ) {
        #ifdef HEXEDITOR
        hexeditor_create(global_ptr_water+gp_, 0, pluginMemory.LowestMemoryAddr, pluginMemory.HighestMemoryAddr, "> water level");
        #endif
      }

      break;

    case FUNC_SET:

      status = defaultStatus;

      if( defaultValue >= 500 && defaultValue <= 2000 ) {  // very rough values for bounds check
        level = (float)((float)(defaultValue-1000)/10.0f);
        //if(status && pplayer) // only set when game active and cheat on
        //  setWaterLevel(level);
        //else
          if( status ) onetimeapply = 1;

      } else {
        level = GameManager.game == GTA_LCS ? 0.00f : 6.00f; // set default height
        if( !status && pplayer ) // only reset when game active and cheat off
          resetWaterLevel();
      }
      break;
    
    default:
      break;
  }

  return NULL;
}


#ifdef PREVIEW
/** Wave height *****************************************************************************************************************************
 *
 * Completion:
 *
 * TODO:  - VCS small waves?! and no higher than 1.00f
 *
 * Notes: -0.50f == no waves LCS
 *
 * Sunny 0.25  00 00 80 3E
 * Cloud 0.70  33 33 33 3F
 * Rainy 1.00  00 00 80 3F
 ******************************************************************************************************************************************************/
void *world_waveheight(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {
  static bool status = false;
  static float level = 0.00f; // default

  switch( callInfo.callType ) {
    case FUNC_GET_STATUS:
      return (int*)status;

    case FUNC_GET_VALUE: // for config
      return (int*) (int)((level*100)+1000.00f); // so that its positive and both .XX are saved in int (ugly) but whatever -> 1000 +- value

    case FUNC_GET_STRING:
      snprintf(retbuf, sizeof(retbuf), "%.2f", level + (GameManager.game == GTA_LCS ? 0.50f : 0)); // so that no waves is at 0
      return (void *)retbuf;

    case FUNC_APPLY:
      setWindClipped(level); // necessary at all?
      break;

    case FUNC_CHECK:
      if( !status ) {
      ///// patched out before so taken care of here ///////// see 0x00130820 @ LCS US v3
        setWindClipped(1.0f);
        if( getWind() <= 1.0f )
          setWindClipped(getWind());
      ////////////////////////////////////////////////////////
        level = getWind();
      }
      break;

    case FUNC_READ_INPUT:
      if( Control.MenuDirectionalBeingHeld(INPUT_LEFT) && level > (GameManager.game == GTA_LCS ? -0.50f : 0.00f) ) { // LEFT
        level -= 0.05f;
        status = true;
        if( GameManager.game == GTA_LCS && level <= -0.50f ) level = -0.50f; // small fix
        else if( level <= 0.00f ) level = 0.00f; // small fix

      } else if( Control.MenuDirectionalBeingHeld(INPUT_RIGHT) && level < 50.00f ) { // RIGHT
        level += 0.05f;
        status = true;

      } else if( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) ) { // CROSS
        status = !status; // switch status

      } else if( Control.WasPressedThisFrame(Control.config.controlsMenu.DisableItem) ) {
        status = false;

      } else if( Control.WasPressedThisFrame(Control.config.controlsMenu.OpenWithHexEditor) ) {
        #ifdef HEXEDITOR
        hexeditor_create(global_WindClipped+gp_, 0, pluginMemory.LowestMemoryAddr, pluginMemory.HighestMemoryAddr, "> wave height");
        #endif
      }

      break;

    case FUNC_SET:
      status = defaultStatus;
      if( status ) {
        level = (float)((float)(defaultValue-1000)/100.0f);
      }
      break;
    
    default:
      break;
  }

  return NULL;
}
#endif

/******************************************************************************************************************************************************
 *
 * Completion:
 *
 * Notes:
 ******************************************************************************************************************************************************/
void *pickup_spawner(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {
  static int i = 0;
  static float x = 0, y = 0, z = 0;

  switch( callInfo.callType ) {

    case FUNC_GET_VALUE: // for config
      return (int*)i;

    case FUNC_GET_STRING:
      return (void *)(GameManager.game == GTA_LCS ? lcs_pickups[i].name : vcs_pickups[i].name);

    case FUNC_READ_INPUT:
      if( Control.MenuDirectionalBeingHeld(INPUT_LEFT) && i > 0 ) { // LEFT
        i--;

      } else if( Control.MenuDirectionalBeingHeld(INPUT_RIGHT) ) { // RIGHT
        if( GameManager.game == GTA_LCS && i < lcs_pickupsize ) i++;
        else if( i < vcs_pickupsize ) i++;

      } else if( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) || Control.WasPressedThisFrame(Control.config.controlsMenu.RunAlternativeItemFunction) ) {

        /// calculate coordinate in front of player
        x = Read(float, pplayer+0x30) + ( cosf( Read(float, GTA_ADDR(pplayer, 0x4E0, 0x8D0)) + (M_PI/2) ) * 2 );
        y = Read(float, pplayer+0x34) + ( sinf( Read(float, GTA_ADDR(pplayer, 0x4E0, 0x8D0)) + (M_PI/2) ) * 2 );
        z = Read(float, pplayer+0x38);

        char type = 0x3; // (GameManager.game == GTA_LCS ? lcs_pickups[i].type : vcs_pickups[i].type);
        if( Control.WasPressedThisFrame(Control.config.controlsMenu.RunAlternativeItemFunction) ) {
          type = GameManager.game == GTA_LCS ? 0xF : 0xB; /// to NOT make it re-appear / a permanent pickup
        }

        /// money needs to be type 0x8 to work though
        if( (GameManager.game == GTA_LCS && lcs_pickups[i].id == 0x20A) || (GameManager.game == GTA_VCS && vcs_pickups[i].id == 0x1B5) )
          type = 0x8;

        spawnPickup(GameManager.game == GTA_LCS ? lcs_pickups[i].id : vcs_pickups[i].id, type, GameManager.game == GTA_LCS ? lcs_pickups[i].amount : vcs_pickups[i].amount, x, y, z); //spawn it!

      }
      break;

    case FUNC_SET:
      if( defaultValue >= 0 )
        i = defaultValue;
      else i = 0; // default
      if( i > (GameManager.game == GTA_LCS ? lcs_pickupsize : vcs_pickupsize) )
        i = 0; // fix for bad config value
      break;
    
    default:
      break;
  }

  return NULL;
}


/*****************************************************************************************************************************************************
 *
 * Completion:
 *
 * Notes:
 ******************************************************************************************************************************************************/
static const u8str lcs_playerModels[] = {  // 8 chars max
  "plr",     //     "Leone Suit"
  "plr2",    // 128 "Lawyer"
  "plr3",    // 129 "Casual"
  "plr4",    // 130 "Chauffeur"
  "plr5",    // 131 "Overall"
  "plr6",    // 132 "Tuxedo"
  "plr7",    // 133 "Avengin Angels"
  "plr8",    // 134 "The King of Rockn Roll"
  "plr9",    // 135 "Cocks Mascot"
  "plr10",   // 136 "Boxer Shorts"
  "plr11",   // 137 "Super Hero"
  "plr12",   // 138 "Dragon"
  "plr13",   //
  "plr14",   //
  "plr15",   //
  "plr16",   //

  "sal_01",   // 65
  "ray_01",   // 66

  "vinc_01",  // 72
  "grdang1",  // 73
  "ned_01",   // 74
  "mastor",   // 75
  "tool_01",  // 76

  "grdang2",  // 78
  "m_hole",   // 79
//"franfor",  // 80 crash
  "kazuki",   // 81
  "paulie",   // 82
  "hopper",   // 83
  "avery",    // 84
  "casa",     // 85
  "baby",     // 86
  "mcaffry",  // 87

  "eight",    // 92
  "mar_01",   // 93
  "love_01",  // 94
  "mickeyh",  // 95
  "wayne",    // 96
  "biker1",   // 97
  "biker2",   // 98
  "donovan",  // 99
  "kas_01",   // 100
  "wkas_01",  // 101

  "jdmade",   // 104

  "thug_01",  // 106
  "thug_02",  // 107

//"camp_man", // 109 error
//"camp_wom", // 110 error
  "miguel",   // 111
  "deliass",  // 112
  "hobo_01",  // 113

//"cop",      // 114 error
//"swat",     // 115
//"fbi",      // 116
//...
//"hitman",   // 122
//"gang01",   // 123
//"gang02",   // 124

  "holejog",  // 125
  "chauff",   // 126

  "philc",    // 139
  "grease",   // 140
  "gun_ass",  // 141
  "jd_shot",  // --
  "bodybag",  // --
  "sal_con",  // 142

  "PLAYER",   // early "PLR" (beta naming)
  "TONI_C1",  // early "PLR3" (beta naming) "the dummy"
}; // VCS via IDE (can even load all peds this way)

/// only special chars for LCS and very experimental
void *player_model(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {
  static int i = 0;
  static array_size list_size = ARRAY_SIZE(lcs_playerModels) - 1;
  static char buf[16] = "";

  switch( callInfo.callType ) {
    case FUNC_GET_VALUE: // for config
      return (int*)i;

    case FUNC_GET_STRING:
      snprintf(buf, sizeof(buf), "%s", GameManager.game == GTA_LCS ? lcs_playerModels[i] : vcs_getNameForPedViaID(i));
      return (void *)(buf);


    case FUNC_READ_INPUT:
      if( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) ) {
        if( !pcar ) {
          /// either via functions
          SetActorSkinTo(pplayer, buf); // SetActorSkinTo
          LoadAllModelsNow(0); // LoadAllModelsNow
          RefreshActorSkin(pplayer); // RefreshActorSkin

          /// TODO: or via script (for ULUX)
          /* static byte script_loadmodel[] = {  // must be static for CustomScriptExecut()!
            /// load_and_launch_mission_internal
            0x1C, 0x04,
            0x07, // byte
            0x3F, // mission_number

            /// terminate_this_script
            0x4E, 0x00
          }; CustomScriptExecute((uaddr)&script_loadmodel); // make game execute it */
        }

      } else if( Control.MenuDirectionalBeingHeld(INPUT_LEFT) && i > 0) { // LEFT
        i--;
        if( GameManager.game == GTA_VCS )
          while( getAddressOfIdeSlotForID(i) <= 0 ) // no address means empty IDE slot
            i--;

      } else if( Control.MenuDirectionalBeingHeld(INPUT_RIGHT) && i < (GameManager.game == GTA_LCS ? list_size : 0xA7) ) { // RIGHT (using getLastIdeOfType(MODELINFO_PED) will make SetActorSkinTo crash the game ?!?!?!?!?)
        i++;
        if( GameManager.game == GTA_VCS )
          while( getAddressOfIdeSlotForID(i) <= 0 ) // no address means empty IDE slot
            i++;

      } break;

    case FUNC_SET:
      if( defaultValue >= 0 )
        i = defaultValue;
      else i = 0; // first ped is first IDE for both games
      if( i > (GameManager.game == GTA_LCS ? list_size : 0xA7) )
        i = 0; // fix for bad config value
      break;
    
    default:
      break;
  }

  return NULL;
}


/** Vehicle Spawner ***********************************************************************************************************************************
 *
 * Completion:   95 %
 *
 * Notes: https://gtaforums.com/topic/993259-the-reason-why-boats-spawn-scheme-works-for-helicopters-and-planes-in-gta-3-and-vc/
 ******************************************************************************************************************************************************/
void *vehicle_spawner(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {
  static uint16 id = 172; // default
  static float x = 0, y = 0, z = 0, deg = 0;

  //#ifndef DEBUG
  static uint32 i = 0;
  static const uint16 blacklist_lcs[] = { 0xC0, 0xC5, 0xC6, 0xC8, 0xC9 }; // FERRY, TRAIN, HELI ("escape"), AEROPL, DODO ("deaddodo")
  static const uint16 blacklist_vcs[] = { 0x118 }; // AEROPL  (TOPFUN 0xF2 already patched)
  static const array_size blacklist_lcs_size = ARRAY_SIZE(blacklist_lcs);
  static const array_size blacklist_vcs_size = ARRAY_SIZE(blacklist_vcs);

  //#endif
  static bool status = false;


  #ifdef SPECIAL_VEHICLES
  /// reset to original type after spawn - If not you can no longer enter trains in LCS for example
  static uint8 typebackup = 0;
  if( typebackup != 0 ) {
	  Write(int, GTA_ADDR(getAddressOfIdeSlotForID(id), 0x38, 0x54), typebackup); // set original type
	  typebackup = 0;
  }
  #endif

  switch( callInfo.callType ) {
    case FUNC_GET_STATUS:
      return (int*)status;

    case FUNC_GET_VALUE: // for config
      return (int*)(int)id;

    case FUNC_GET_STRING:
      snprintf(retbuf, sizeof(retbuf), "%s", getRealVehicleNameViaID(id));
      if( STR_EMPTY(retbuf) ) // some vehicles don't have translations..
        snprintf(retbuf, sizeof(retbuf), "%s", getGxtIdentifierForVehicleViaID(id)); // ..use the GXT identifier-name then
      return (void *)retbuf;

    case FUNC_READ_INPUT:
      if( Control.MenuDirectionalBeingHeld(INPUT_LEFT) && id > getFirstIdeOfType(MODELINFO_VEHICLE) ) { // LEFT
        id--;
        #ifndef SPECIAL_VEHICLES
        for( i = 0; i < (GameManager.game == GTA_LCS ? blacklist_lcs_size : blacklist_vcs_size); i++ ) { // skip blacklisted
          if( id == (GameManager.game == GTA_LCS ? blacklist_lcs[i] : blacklist_vcs[i]) ) {
            id--;
            i = 0;
          }
        } if( id < getFirstIdeOfType(MODELINFO_VEHICLE) ) id+=2; // first is blacklisted, go to second
        #endif

      } else if( Control.MenuDirectionalBeingHeld(INPUT_RIGHT) && id < getLastIdeOfType(MODELINFO_VEHICLE) ) {
        id++;
        #ifndef SPECIAL_VEHICLES
        for( i = 0; i < (GameManager.game == GTA_LCS ? blacklist_lcs_size : blacklist_vcs_size); i++ ) { // skip blacklisted
          if( id == (GameManager.game == GTA_LCS ? blacklist_lcs[i] : blacklist_vcs[i]) ) {
            id++;
            i = 0;
          }
        } if( id > getLastIdeOfType(MODELINFO_VEHICLE) ) id-=2; // last is blacklisted, go to pre-last
        #endif

      } else if( Control.WasPressedThisFrame(Control.config.controlsMenu.RunAlternativeItemFunction) ) { // "become vehicle"

        if( !pcar ) {
          /*** LCS ****************************************************
          024C: request_model 172
          0390: load_all_models_now
          0054: get_player_coordinates $PLAYER_CHAR store_to 0@ 1@ 2@
          0175: get_player_heading $PLAYER_CHAR store_to 3@
          02D3: get_ground_z_for_3d_coord 0@ 1@ 2@ store_to 4@
          00A5: create_car 172 at 0@ 1@ 4@ store_to 5@
          017A: set_car_heading 5@ to 3@
          036E: warp_char_into_car $PLAYER_CHAR to 5@
          > 01C8: mark_car_as_no_longer_needed 5@
          004E: terminate_this_script
          ************************************************************/
          /*
          4C 02 08 AC 00
          90 03
          54 00 CE 18 0C 0D 0E
          75 01 CE 18 0F
          D3 02 0C 0D 0E 10
          A5 00 08 AC 00 0C 0D 10 11
          7A 01 11 0F
          6E 03 CE 18 11
          > C8 01 11
          4E 00
          */

          /*** VCS ****************************************************
          0160: request_model 162
          0228: load_all_models_now
          0043: get_char_coordinates $PLAYER_CHAR store_to 0@ 1@ 2@
          00CE: get_char_heading $PLAYER_CHAR store_to 3@
          01BB: get_ground_z_for_3d_coord 0@ 1@ 2@ store_to 4@
          0048: create_car 162 at 0@ 1@ 4@ store_to 5@
          00D1: set_car_heading 5@ to 3@
          021C: warp_char_into_car $PLAYER_CHAR to 5@
          > 0113: mark_car_as_no_longer_needed 5@
          0023: end_thread
          ************************************************************/

          static byte script_becomevehicle[] = { // must be static for CustomScriptExecut()!
            /// request_model
            0x4C, 0x02,
            0x08, // type = short
            0xAC, 0x00, // vehicle_id

            /// load_all_models_now
            0x90, 0x03,  // Opcode: 0390

            /// get_player_coordinates
            0x54, 0x00,
            0xCE, 0x18,  // $PLAYER_CHAR 536
            0x0C, //0@
            0x0D, //1@
            0x0E, //2@

            /// get_player_heading
            0x75, 0x01,
            0xCE, 0x18, // $PLAYER_CHAR
            0x0F, // 3@ (store_to)

            /// get_ground_z_for_3d_coord
            0xD3, 0x02,
            0x0C, // 0@
            0x0D, // 1@
            0x0E, // 2@
            0x10, // 4@ (store_to)

            /// create_car
            0xA5, 0x00,
            0x08, // type =
            0xAC, 0x00, //vehicle_id
            0x0C, //0@
            0x0D, //1@
            0x10, //4@
            0x11, //5@ (store_to)

            /// set_car_heading
            0x7A, 0x01,
            0x11, // 5@
            0x0F, // 3@

            /// WARP_PLAYER_INTO_CAR
            0x6E, 0x03,
            0xCE, 0x18, // $PLAYER_CHAR 536
            0x11, // 5@

            /// mark_car_as_no_longer_needed
            0xC8, 0x01,
            0x11, // 5@

            /// terminate_this_script
            0x4E, 0x00 // Opcode: 004E
          };

          if( GameManager.game == GTA_VCS ) { // overwrite opcodes
            WriteUnaligned(uint16, (uaddr)&script_becomevehicle[0], 0x0160);
            WriteUnaligned(uint16, (uaddr)&script_becomevehicle[5], 0x0228);
            WriteUnaligned(uint16, (uaddr)&script_becomevehicle[7], 0x0043);
            WriteUnaligned(uint16, (uaddr)&script_becomevehicle[14], 0x00CE);
            WriteUnaligned(uint16, (uaddr)&script_becomevehicle[19], 0x01BB);
            WriteUnaligned(uint16, (uaddr)&script_becomevehicle[25], 0x0048);
            WriteUnaligned(uint16, (uaddr)&script_becomevehicle[34], 0x00D1);
            WriteUnaligned(uint16, (uaddr)&script_becomevehicle[38], 0x021C);
            WriteUnaligned(uint16, (uaddr)&script_becomevehicle[43], 0x0113);
            WriteUnaligned(uint16, (uaddr)&script_becomevehicle[46], 0x0023);

            /// update $PLAYER_CHAR
            WriteUnaligned(uint16, (uaddr)&script_becomevehicle[9], 0x0ED0);
            WriteUnaligned(uint16, (uaddr)&script_becomevehicle[16], 0x0ED0);
            WriteUnaligned(uint16, (uaddr)&script_becomevehicle[40], 0x0ED0);
          }

          if( GameManager.gameEboot == GTA_VCS_ULUS10160_1_01 ) { // fix for ULUS 1.01
            /// update $PLAYER_CHAR (is $759)
            WriteUnaligned(uint16, (uaddr)&script_becomevehicle[9], 0xF7CF);
            WriteUnaligned(uint16, (uaddr)&script_becomevehicle[16], 0xF7CF);
            WriteUnaligned(uint16, (uaddr)&script_becomevehicle[40], 0xF7CF);
          }

          if( GameManager.gameEboot == GTA_LCS_ULUS10041_1_02 ) { // fix for ULUS 1.02
            /// update $PLAYER_CHAR (is $534)
            WriteUnaligned(uint16, (uaddr)&script_becomevehicle[9], 0x16CE);
            WriteUnaligned(uint16, (uaddr)&script_becomevehicle[16], 0x16CE);
            WriteUnaligned(uint16, (uaddr)&script_becomevehicle[40], 0x16CE);
          }

          WriteUnaligned(uint16, (uaddr)&script_becomevehicle[3], id); // insert vehicle_id
          WriteUnaligned(uint16, (uaddr)&script_becomevehicle[28], id); // insert vehicle_id

          /// if special vehicles set the IDE type to "BOAT" to make them spawn without crashing
          #ifdef SPECIAL_VEHICLES
          for( i = 0; i < (GameManager.game == GTA_LCS ? blacklist_lcs_size : blacklist_vcs_size); i++ ) {
            if( id == (GameManager.game == GTA_LCS ? blacklist_lcs[i] : blacklist_vcs[i]) ) {
              typebackup = Read(uint8, GTA_ADDR(getAddressOfIdeSlotForID(id), 0x38, 0x54)); // backup type
              Write(int, GTA_ADDR(getAddressOfIdeSlotForID(id), 0x38, 0x54), 1); // set type boat
            }
          } // HAS to be reset after spawn
          #endif

          CustomScriptExecute((uaddr)&script_becomevehicle); // make game execute it

          closeMenu();
        }

      } else if( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) ) {

        /// if special vehicles set the IDE type to "BOAT" to make them spawn without crashing
        #ifdef SPECIAL_VEHICLES
        for( i = 0; i < (GameManager.game == GTA_LCS ? blacklist_lcs_size : blacklist_vcs_size); i++ ) {
          if( id == (GameManager.game == GTA_LCS ? blacklist_lcs[i] : blacklist_vcs[i]) ) {
            typebackup = Read(uint8, GTA_ADDR(getAddressOfIdeSlotForID(id), 0x38, 0x54)); // backup type
            Write(int, GTA_ADDR(getAddressOfIdeSlotForID(id), 0x38, 0x54), 1); // set type boat
          }
        } // HAS to be reset after spawn
        #endif

        /// calculate coordinate in front of player
        x = Read(float, pplayer+0x30) + ( cosf( Read(float, GTA_ADDR(pplayer, 0x4E0, 0x8D0)) + (M_PI/2) ) * (pcar ? 6 : 4) ); // 4 adjusts distance
        y = Read(float, pplayer+0x34) + ( sinf( Read(float, GTA_ADDR(pplayer, 0x4E0, 0x8D0)) + (M_PI/2) ) * (pcar ? 6 : 4) ); // more disctance when in vehicle
        z = Read(float, pplayer+0x38); // z will be calculated by game though (via find ground)

        /// calc degree (with driver door facing player!)
        deg = (180.0f / M_PI) * Read(float, GTA_ADDR(pplayer, 0x4E0, 0x8D0)) + ((Read(float, GTA_ADDR(pplayer, 0x4E0, 0x8D0)) < 0.00f) ?  360.0f : 0.0f);
        deg += 90.0f;
        if( deg > 360.0f )
          deg -= 360.0f;

        /*** LCS ****************************************************
        024C: request_model 162
        0390: load_all_models_now
        02D3: get_ground_z_for_3d_coord X Y Z store_to 0@
        00A5: create_car 162 at X Y 0@ store_to 1@
        017A: set_car_heading 1@ to DEG
        020F: lock_car_doors 1@ mode 1
        > 01C8: mark_car_as_no_longer_needed 1@
        024E: mark_model_as_no_longer_needed 162
        004E: terminate_this_script
        ************************************************************/

        /*** VCS ****************************************************
        0160: request_model 162
        0228: load_all_models_now
        01BB: get_ground_z_for_3d_coord X Y Z store_to 0@
        0048: create_car 162 at X Y 0@ store_to 1@
        00D1: set_car_heading 1@ to DEG
        013A: lock_car_doors 1@ mode 1
        > 0113: mark_car_as_no_longer_needed 1@
        0162: mark_model_as_no_longer_needed 162
        0023: terminate_this_script
        ************************************************************/

        static byte script_spawnvehicle[] = { // must be static for CustomScriptExecut()!
          /// request_model
          0x4C, 0x02,
          0x08,     // type = short
          0x00, 0x00, // vehicle_id

          /// load_all_models_now
          0x90, 0x03,  // Opcode: 0390


          /// get_ground_z_for_3d_coord
          0xD3, 0x02,
          0x09,
          0x00, 0x00, 0x00, 0x00, // for x
          0x09,
          0x00, 0x00, 0x00, 0x00, // for y
          0x09,
          0x00, 0x00, 0x00, 0x00, // for z
          0x0C, // 0@ (store_to)

          /// create_car
          0xA5, 0x00,
          0x08, // type =
          0x00, 0x00, // vehicle_id
          0x09,
          0x00, 0x00, 0x00, 0x00, // for x
          0x09,
          0x00, 0x00, 0x00, 0x00, // for y
          0x0C, // 0@
          0x0D, // 1@ (store_to)

          /// set_car_heading
          0x7A, 0x01,
          0x0D, // 1@
          0x09,
          0x00, 0x00, 0x00, 0x00, // deg

          /// lock_car_doors (mode 1)
          0x0F, 0x02,
          0x0D, // 1@
          0x07, 0x01, // mode 1

          /// mark_car_as_no_longer_needed
          0xC8, 0x01,
          0x0D, // 1@

          /// mark_model_as_no_longer_needed
          0x4E, 0x02,
          0x08, // type = short
          0x00, 0x00, // vehicle id

          /// terminate_this_script
          0x4E, 0x00 // Opcode: 004E
        };

        if( GameManager.game == GTA_VCS ) { // overwrite opcodes
          WriteUnaligned(uint16, (uaddr)&script_spawnvehicle[0], 0x0160);
          WriteUnaligned(uint16, (uaddr)&script_spawnvehicle[5], 0x0228);
          WriteUnaligned(uint16, (uaddr)&script_spawnvehicle[7], 0x01BB);
          WriteUnaligned(uint16, (uaddr)&script_spawnvehicle[25], 0x0048);
          WriteUnaligned(uint16, (uaddr)&script_spawnvehicle[42], 0x00D1);
          WriteUnaligned(uint16, (uaddr)&script_spawnvehicle[50], 0x013A);
          WriteUnaligned(uint16, (uaddr)&script_spawnvehicle[55], 0x0113);
          WriteUnaligned(uint16, (uaddr)&script_spawnvehicle[58], 0x0162);
          WriteUnaligned(uint16, (uaddr)&script_spawnvehicle[63], 0x0023);
        }

        WriteUnaligned(uint16, (uaddr)&script_spawnvehicle[3], id); // insert vehicle_id
        WriteUnaligned(uint16, (uaddr)&script_spawnvehicle[28], id); // insert vehicle_id
        WriteUnaligned(uint16, (uaddr)&script_spawnvehicle[61], id); // insert vehicle_id

        WriteUnaligned(float, (uaddr)&script_spawnvehicle[10], x);
        WriteUnaligned(float, (uaddr)&script_spawnvehicle[15], y);
        WriteUnaligned(float, (uaddr)&script_spawnvehicle[20], z);

        WriteUnaligned(float, (uaddr)&script_spawnvehicle[31], x);
        WriteUnaligned(float, (uaddr)&script_spawnvehicle[36], y);

        WriteUnaligned(float, (uaddr)&script_spawnvehicle[46], deg);

        CustomScriptExecute((uaddr)&script_spawnvehicle); // make game execute it

      }
      break;

    case FUNC_SET:
      status = defaultStatus;
      if( defaultValue >= getFirstIdeOfType(MODELINFO_VEHICLE) && defaultValue <= getLastIdeOfType(MODELINFO_VEHICLE))
        id = (uint16)defaultValue;
      else
        id = 172;

      break;
    
    default:
      break;
  }

  return NULL;
}


/*
Priority List:  teleport
--------------
LCS      VCS
yellow     pink  = Destination
blue     blue  = vehicle / ped
green    green  = Object / pickup
red      red    = Target to kill / destroy

if( no destination icons && pay'n'spray icon is global map visible bool )  ?

*/

/// in VCS icon might say ped although vehicle is mean where ped is passenger for example!
/// vcs races: blue arrows over other cars before destination sphere

void *teleport_next_sub(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {
  uint32 i;
  int type;
  uaddr objbase;
  uaddr base = GameManager.game == GTA_LCS ? global_radarblips : (Read(uaddr, global_radarblips+gp_)+var_radarblipspadding);
  array_uidx slot;

  for( i = 0; i < var_radarblipslots; base+=var_radarblipslotsize, i++ ) {
    if( getMapiconIsVisible(base) && getMapiconID(base) == 0x00 ) { // && getMapiconColor(base) != 0x00 aka red (exclude targets) good idea?
      type = getMapiconType(base);
      slot = getMapiconLinkedObjectSlotNumber(base); // -1 if no slot when type is not an obj

      switch( type ) {
        case 0: // VCS only (Business)
          // TODO:
          break;

        case 1: // Vehicle
          if( slot <= vehicles_max ) {
            objbase = vehicles_base + (var_vehobjsize * slot);
            if( getVehicleObjectIsActive(objbase) ) {
              if( getVehicleDriverHandle(objbase) == 0 ) { // no driver! teleport to driver seat
                TaskCharWith(pplayer, 0x12, objbase); // this one only works from apply-loop hooked function AND within another function!!
                WarpPedIntoVehicle(pplayer, objbase);
              } else { // teleport player on top of vehicle
                SetPlayerPosition(Read(float, objbase+0x30), Read(float, objbase+0x34), Read(float, objbase+0x38)+2.0f);
              }
              return NULL;
            } else continue;
          }
          break;

        case 2: // Pedestrian
          if( slot <= peds_max ) {
            objbase = peds_base + (var_pedobjsize * slot);
            if( getPedObjectIsActive(objbase) ) {
              SetPlayerPosition(Read(float, objbase+0x30), Read(float, objbase+0x34), Read(float, objbase+0x38));
              return NULL;
            } else continue;
          }
          break;

        case 3: // World Object  (can be pickup as well!)
          if( slot <= worldobjs_max ) {
            objbase = worldobjs_base + (var_wldobjsize * slot);
            if( getWorldObjectIsActive(objbase) ) {
              SetPlayerPosition(Read(float, objbase+0x30), Read(float, objbase+0x34), Read(float, objbase+0x38)+0.5f);
              return NULL;
            } else continue;
          }
          break;


        default: // use coordinates in blip slot
          if( Read(float, GTA_ADDR(base, 0x14, 0x18)) != 0.0f ) { // z coordinate must be != 0
            SetPlayerPosition(Read(float, GTA_ADDR(base, 0xC, 0x10)), Read(float, GTA_ADDR(base, 0x10, 0x14)), Read(float, GTA_ADDR(base, 0x14, 0x18)) + 1.00f);
            return NULL;
          }

      }

    }
  }

  return NULL;
}

void *teleport_next(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {
  static bool status = false;

  switch( callInfo.callType ) {
    case FUNC_GET_STATUS:
      return (int*)status;

    case FUNC_GET_STRING:
      return "";

    case FUNC_READ_INPUT:
      if( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) ) { // CROSS
        status = true;
      } break;

    case FUNC_APPLY:
      status = false; // apply once
      teleport_next_sub(FUNC_NONE, false, 0);
      break;

    
    default:
      break;
  }

  return NULL;
}

static void teleport_mission() { // gets next mission host location from mapicon
  uint32 i;
  uaddr base = GameManager.game == GTA_LCS ? global_radarblips : (Read(uaddr, global_radarblips+gp_)+var_radarblipspadding);

  for( i = 0; i < var_radarblipslots; base+=var_radarblipslotsize, i++ ) {
    if( getMapiconIsActive(base) && getMapiconType(base) == 0x05 ) {

      char icn = getMapiconID(base);

      if( (GameManager.game == GTA_LCS && icn >= 31 && icn <= 40) || (GameManager.game == GTA_VCS && icn >= 0x23 && icn <= 0x2E) ) {
        if( Read(float, GTA_ADDR(base, 0x14, 0x18)) != 0.0f ) { // z coordinate must be != 0
          SetPlayerPosition(Read(float, GTA_ADDR(base, 0xC, 0x10)), Read(float, GTA_ADDR(base, 0x10, 0x14)), Read(float, GTA_ADDR(base, 0x14, 0x18)) + 1.00f);
        }
      }
    }
  }
}

void *menu_teleport_mission(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue)
{
  switch (callInfo.callType)
  {
    case FUNC_READ_INPUT:
      if ( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) )
        teleport_mission();

    default:
      break;
  }

  return NULL;
}


/// TODO: get_ground_z_for_3d_coord (opcode: 02D3)
static void teleport_marker() {
  uint32 i;
  uaddr base = GameManager.game == GTA_LCS ? global_radarblips : (Read(uaddr, global_radarblips+gp_)+var_radarblipspadding);

  for( i = 0; i < var_radarblipslots; base+=var_radarblipslotsize, i++) {
    if( getMapiconIsActive(base) && getMapiconID(base) == (GameManager.game == GTA_LCS ? 49 : 0x10) ) {
      // TODO: find z coordinate like debug build
      SetPlayerPosition(Read(float, GTA_ADDR(base, 0xC, 0x10)), Read(float, GTA_ADDR(base, 0x10, 0x14)), (GameManager.game == GTA_LCS ? -150.0f : -250.0f)); // z is always 0 for marker sadly -> telep under map will reset player by game on street
    }
  }
}

void *menu_teleport_marker(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue)
{
  switch (callInfo.callType)
  {
    case FUNC_READ_INPUT:
      if ( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) )
        teleport_marker();

    default:
      break;
  }

  return NULL;
}

/*
Priority List:  kill / destroy
--------------
LCS      VCS
red      red    = Target to kill / destroy
green    green  = Object / !pickup

*/
static void kill_all_targets() {
  uint32 i;
  int type;
  uaddr objbase;
  uaddr base = GameManager.game == GTA_LCS ? global_radarblips : (Read(uaddr, global_radarblips+gp_)+var_radarblipspadding);
  array_uidx slot;

  for( i = 0; i < var_radarblipslots; base+=var_radarblipslotsize, i++ ) {
    if( getMapiconIsActive(base) && getMapiconID(base) == 0x00 && getMapiconColor(base) == 0x00 ) { // red == target
      type = getMapiconType(base);
      slot = getMapiconLinkedObjectSlotNumber(base); // -1 if no slot when type is not an obj

      switch( type ) {
        case 1: /// Vehicle
          if( slot <= vehicles_max ) {
            objbase = vehicles_base + (var_vehobjsize * slot);
            if( getVehicleObjectIsActive(objbase) ) {
              setVehicleHealth(objbase, 0.0f);  // to be sure
              makeVehicleExplode(objbase);
              // TODO: alternatively get PED base from seat position and kill
              //return;
            } //else continue;
          }
          break;

        case 2: /// Pedestrian
          if( slot <= peds_max ) {
            objbase = peds_base + (var_pedobjsize * slot);
            if( getPedObjectIsActive(objbase) ) {
              setPedHealthAndArmor(objbase, 0.0f, 0.0f);
              //return;
            } //else continue;
          }
          break;

        /* case 3: /// World Object
          if( slot <= worldobjs_max ) {
            objbase = worldobjs_base + (var_wldobjsize * slot);
            if( getWorldObjectIsActive(objbase) ) {

              return;
            } else continue;
          }
          break; */

      }
    }
  }
}

void *menu_kill_all_targets(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue)
{
  switch (callInfo.callType)
  {
    case FUNC_READ_INPUT:
      if ( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) )
        kill_all_targets();

    default:
      break;
  }

  return NULL;
}

static void freeze_all_targets() {
  uint32 i;
  int type;
  uaddr objbase, base = GameManager.game == GTA_LCS ? global_radarblips : (Read(uaddr, global_radarblips+gp_)+var_radarblipspadding);
  array_uidx slot;

  for( i = 0; i < var_radarblipslots; base+=var_radarblipslotsize, i++ ) {
    if( getMapiconIsActive(base) && getMapiconID(base) == 0x00 && getMapiconColor(base) == 0x00 ) { // red == target
      type = getMapiconType(base);
      slot = getMapiconLinkedObjectSlotNumber(base); // -1 if no slot when type is not an obj

      switch( type ) {
        case 1: /// Vehicle
          if( slot <= vehicles_max ) {
            objbase = vehicles_base + (var_vehobjsize * slot);
            if( getVehicleObjectIsActive(objbase) ) {
              setPedOrVehicleFreezePosition(objbase, true);
              //return;
            } //else continue;
          }
          break;

        case 2: /// Pedestrian
          if( slot <= peds_max ) {
            objbase = peds_base + (var_pedobjsize * slot);
            if( getPedObjectIsActive(objbase) ) {
              setPedOrVehicleFreezePosition(objbase, true);
              //return;
            } //else continue;
          }
          break;

      }
    }
  }
}

void *menu_freeze_all_targets(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue)
{
  switch (callInfo.callType)
  {
    case FUNC_READ_INPUT:
      if ( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) )
        freeze_all_targets();

    default:
      break;
  }

  return NULL;
}

static const u8str buttonCheatNames[] = {
  "Spawn selected Vehicle",
  "Toggle Hover Bike & Car",
  "Teleport Destination",
  "Kill / destroy all targets",
  "Switch Radio Off",
  "Switch Radio / Custom Tracks",
  "Toggle FPS",
  "Step through wall",
  "Toggle top down camera",
  "Crouch",
  "Reverse Gravity",
  "Toggle Gather Spell",
  "Toggle Slowmo",
  "Impulse",
  "Jump with Vehicle",
  "Lock Vehicle Doors",
  "Unlock Vehicle Doors",
  //Zoom out minimap
  //
  //
};

extern bool alt_gravity_button_pressed; // ugly solution for Reverse Gravity

void buttonApply(int i) { // apply when button hold
  if( i == 10 ) { // Reverse Gravity
    alt_gravity_button_pressed = true;
    world_gravity(FUNC_CI(FUNC_READ_INPUT, .getConfigValue = true), false, 0); // enable cheat
  }
}

void buttonApplyOnce(int i) { // apply once on button press
  if( i == 0 ) { // spawn selected vehicle
    vehicle_spawner(FUNC_CI(FUNC_READ_INPUT, .callTypeInput = Control.config.controlsMenu.InteractItem), false, 0);
    //testfunc(9);

  } else if( i == 1 ) { // toggle hover bike & car
    hover_vehicle(FUNC_CI(FUNC_READ_INPUT, .callTypeInput = Control.config.controlsMenu.InteractItem), false, 0);

  } else if( i == 2 ) { // teleport dest
    //teleport_next(FUNC_APPLY, 0);
    teleport_next_sub(FUNC_NONE, false, 0);

  } else if( i == 3 ) { // kill targets
    kill_all_targets();

  } else if( i == 4 ) { // switch radio off
    if( pcar )
      setRadioStationNow(var_radios); // last is OFF

  } else if( i == 5 ) { // toggle fps
    if( pcar ){
      if( Read(uint8, Read(uaddr, (global_custrackarea+gp_)) + 0x8) == (GameManager.game == GTA_LCS ? 0x1 : 0xB) ) { // custom tracks toggle is ON
        Write(byte, Read(uaddr, (GameManager.game == GTA_LCS ? global_custrackarea : global_custrackarea+gp_)) + 0x8, GameManager.game == GTA_LCS ? 0x0 : 0xA); // disable custom tracks toggle
        if( GameManager.game == GTA_VCS ) setRadioStationNow(0); // TODO: re-enable radio playback -> instead of 0 get last radio station played?
      } else {
        Write(byte, Read(uaddr, (GameManager.game == GTA_LCS ? global_custrackarea : global_custrackarea+gp_)) + 0x8, GameManager.game == GTA_LCS ? 0x1 : 0xB); // enable custom tracks toogle
        Write(byte, GTA_ADDR(global_radioarea, 0x350, 0x578), 0x0); // trigger playback
      }
    }

  } else if( i == 6 ) { // FPS toggle
    fps_toggle(FUNC_CI(FUNC_READ_INPUT, .callTypeInput = Control.config.controlsMenu.InteractItem), false, 0);

  } else if( i == 7 ) { // step through wall
    stepthroughwall(FUNC_NONE, false, 0);

  } else if( i == 8 ) { // camera topdown
    camera_topdown(FUNC_CI(FUNC_READ_INPUT, .callTypeInput = Control.config.controlsMenu.InteractItem), false, 0);

  } else if( i == 9 ) { // crouch
    if( !pcar && !isPedInAir(pplayer) && ((Control.BeingPressed(INPUT_R)) == 0) ) { // R-Trigger is fix for manual aiming
      if( isPedCrouching(pplayer) )
        TaskUnDuck(pplayer, 0x1);
      else TaskDuck();
    }

  } else if( i == 10 ) {
    ///handled in buttonApply() !!!

  } else if( i == 11 ) { // Toggle GatherSpell
    gather_spell(FUNC_CI(FUNC_READ_INPUT, .callTypeInput = Control.config.controlsMenu.InteractItem), false, 0);

  } else if( i == 12 ) {
    if( gamespeed(FUNC_CT(FUNC_GET_STATUS), false, 0) == 0 ) {
      gamespeed(FUNC_CI(FUNC_SET, .callTypeInput = Control.config.controlsMenu.InteractItem), true, 3);
    } else {
      gamespeed(FUNC_CI(FUNC_READ_INPUT, .callTypeInput = Control.config.controlsMenu.InteractItem), false, 0);
    }

  } else if( i == 13 ) { // Impulse
    uaddr base;
    float radius = 50.0f; // in which force should be applied
    float x1 = Read(float, pobj+0x30);
    float y1 = Read(float, pobj+0x34);
    float z1 = Read(float, pobj+0x38);

    /// Vehicles
    base = vehicles_base;
    for( uint32 j = 0; j < vehicles_max; j++, base += var_vehobjsize ) {
      if( getVehicleObjectIsActive(base) && base != pcar ) { // ignore player's current vehicle
      float x2 = Read(float, base+0x30);
      float y2 = Read(float, base+0x34);
      float z2 = Read(float, base+0x38);
      if( checkCoordinateInsideArea(x1, y1, z1, x2, y2, z2, radius) ) { // is in radius
        /// "wake vehicle up" aka turn AI controlled "floating" to "physical" vehicle
        setVehicleMakePhysical(base);
        /// set vectors
        float distance = distanceBetweenCoordinates3d(x1, y1, z1, x2, y2, z2);
        float forcemult = distance * 30.0f / radius; // the lower the faster
        float x_obj = (x2 - x1) / forcemult;
        float y_obj = (y2 - y1) / forcemult;
        //float z_obj = (z2 - z1) / forcemult;
        Write(float, GTA_ADDR(base, 0x70, 0x140), Read(float, GTA_ADDR(base, 0x70, 0x140)) + x_obj);
        Write(float, GTA_ADDR(base, 0x74, 0x144), Read(float, GTA_ADDR(base, 0x74, 0x144)) + y_obj);
        //Write(float, GTA_ADDR(base, 0x78, 0x148), Read(float, GTA_ADDR(base, 0x78, 0x148)) + z_obj);
        Write(float, GTA_ADDR(base, 0x78, 0x148), 0.2f);
      }
    }
  }

  /// Pedestrians (needs 2 loops currently, or double press) :/
    /*base = peds_base;
    for( j = 0; j < peds_max; j++, base += var_pedobjsize ) {
      if( getPedObjectIsActive(base) && base != pplayer ) { // ignore player
        float x2 = Read(float, base+0x30);
    float y2 = Read(float, base+0x34);
    float z2 = Read(float, base+0x38);
    if( checkCoordinateInsideArea(x1, y1, z1, x2, y2, z2, radius) ) { // is in radius
      float distance = distanceBetweenCoordinates3d(x1, y1, z1, x2, y2, z2);
      float forcemult = distance * 30.0f / radius; // the lower the faster
      float x_obj = (x2 - x1) / forcemult;
      float y_obj = (y2 - y1) / forcemult;
      //float z_obj = (z2 - z1) / forcemult;
      Write(float, GTA_ADDR(base, 0x70, 0x140), Read(float, GTA_ADDR(base, 0x70, 0x140)) + x_obj);
      Write(float, GTA_ADDR(base, 0x74, 0x144), Read(float, GTA_ADDR(base, 0x74, 0x144)) + y_obj);
      //Write(float, GTA_ADDR(base, 0x78, 0x148), Read(float, GTA_ADDR(base, 0x74, 0x144)) + 0.2f);
      Write(float, GTA_ADDR(base, 0x78, 0x148), 0.2f);
    }
    }
  }*/

  /// World Objects
    /*base = worldobjs_base;
    for( j = 0; j < worldobjs_max; j++, base += var_wldobjsize ) {
      if( getWorldObjectIsActive(base) ) { // ignore player
        float x2 = Read(float, base+0x30);
    float y2 = Read(float, base+0x34);
    float z2 = Read(float, base+0x38);
    if( checkCoordinateInsideArea(x1, y1, z1, x2, y2, z2, radius) ) { // is in radius
      // TODO: make physical!

      float distance = distanceBetweenCoordinates3d(x1, y1, z1, x2, y2, z2);
      float forcemult = distance * 30.0f / radius; // the lower the faster
      float x_obj = (x2 - x1) / forcemult;
      float y_obj = (y2 - y1) / forcemult;
      //float z_obj = (z2 - z1) / forcemult;
      Write(float, GTA_ADDR(base, 0x70, 0x140), Read(float, GTA_ADDR(base, 0x70, 0x140)) + x_obj);
      Write(float, GTA_ADDR(base, 0x74, 0x144), Read(float, GTA_ADDR(base, 0x74, 0x144)) + y_obj);
      //Write(float, GTA_ADDR(base, 0x78, 0x148), Read(float, GTA_ADDR(base, 0x74, 0x144)) + 0.2f);
      Write(float, GTA_ADDR(base, 0x78, 0x148), 0.2f);
    }
    }
  }*/

  } else if( i == 14 ) {
    if( pcar && !isVehicleInAir( pcar ) && !isVehicleUpsideDown( pcar ) )
      Write(float, GTA_ADDR(pcar, 0x78, 0x148), 0.3f);

  } else if( i == 15 ) { // lock vehicle doors
    if( pcar )
      setVehicleDoorsLocked(pcar, true);

  } else if( i == 16 ) { // unlock vehicle doors
    if( pcar )
      setVehicleDoorsLocked(pcar, false);

  } else if( i == 17 ) {
    setTimedTextbox("TODO", 3.0f); // TODO:
  }
}

void *up_button(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {
  static bool status;
  static array_uidx i = 10; // default position
  static array_size list_size = ARRAY_SIZE(buttonCheatNames) - 1;

  switch( callInfo.callType ) {
    case FUNC_GET_STATUS:
      return (int*)status;

    case FUNC_GET_VALUE: // for config
      return (int*)(int)i;

    case FUNC_GET_STRING:
      return (void *)_t(buttonCheatNames[i]);

    case FUNC_APPLY:
      if( (Control.WasPressedThisFrame(INPUT_UP)) && ((Control.BeingPressed(INPUT_L)) == 0) && !flag_menu_running && flag_menu_show == 1 ) { // flag_menu_stop will prevent going up in menu trigger it
        buttonApplyOnce(i); // pressed button (apply ONCE!)
      }
      if( (Control.BeingPressed(INPUT_UP)) && ((Control.BeingPressed(INPUT_L)) == 0) && !flag_menu_running && flag_menu_show == 1 ) { // flag_menu_stop will prevent going up in menu trigger it
        buttonApply(i); // pressed button
      }
      break;

    case FUNC_READ_INPUT:
      if( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) ) { // CROSS
        status = !status;

      } else if( Control.MenuDirectionalBeingHeld(INPUT_LEFT) && i > 0 ) { // LEFT
        i--;

      } else if( Control.MenuDirectionalBeingHeld(INPUT_RIGHT) && i < list_size ) { // RIGHT
        i++;

      }
      break;

    case FUNC_SET:
      status = defaultStatus;
      i = 10;
      if( defaultValue >= 0 && defaultValue <= list_size )
        i = defaultValue;
      break;
    
    default:
      break;
  }

  return NULL;
}

void *down_button(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {
  static bool status;
  static array_uidx i = 9; // default position
  static array_size list_size = ARRAY_SIZE(buttonCheatNames) - 1;

  switch( callInfo.callType ) {
    case FUNC_GET_STATUS:
      return (int*)status;

    case FUNC_GET_VALUE: // for config
      return (int*)(int)i;

    case FUNC_GET_STRING:
      return (void *)buttonCheatNames[i];

    case FUNC_APPLY:
      if( (Control.WasPressedThisFrame(INPUT_DOWN)) && ((Control.BeingPressed(INPUT_L)) == 0) && !flag_menu_running && flag_menu_show == 1 ) { // flag_menu_stop will prevent going up in menu trigger it
        buttonApplyOnce(i);
      }
      if( (Control.BeingPressed(INPUT_DOWN)) && ((Control.BeingPressed(INPUT_L)) == 0) && !flag_menu_running && flag_menu_show == 1 ) { // flag_menu_stop will prevent going up in menu trigger it
        buttonApply(i);
      }
      break;

    case FUNC_READ_INPUT:
      if( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) ) { // CROSS
        status = !status;

      } else if( Control.MenuDirectionalBeingHeld(INPUT_LEFT) && i > 0) { // LEFT
        i--;

      } else if( Control.MenuDirectionalBeingHeld(INPUT_RIGHT) && i < list_size) { // RIGHT
        i++;

      }
      break;

    case FUNC_SET:
      status = defaultStatus;
      i = 9;
      if( defaultValue >= 0 && defaultValue <= list_size )
        i = defaultValue;
      break;
    
    default:
      break;
  }

  return NULL;
}




void *touch_pedestrian(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {
  static bool status;
  static array_uidx i = 0; // default position
  static const u8str list_names[] = {"kill instantly",    // 0
                                        "replenish Health",  // 1
                                        "freeze position",   // 2
                                        "unfreeze position", // 3
                                        "unload now",        // 4
                                        #ifdef HEXEDITOR
                                        "open in HexEditor", // 5
                                        #endif
                                        };

  static array_size list_size = ARRAY_SIZE(list_names) - 1;
  static uaddr addr;

  switch( callInfo.callType ) {
    case FUNC_GET_STATUS:
      return (int*)status;

    case FUNC_GET_VALUE: // for config
      return (int*)(int)i;

    case FUNC_GET_STRING:
      return (void *)list_names[i];

    case FUNC_APPLY:
      addr = getObjectsTouchedObjectAddress(pobj);
      if( getTypeFromAddress(addr) == PEDESTRIAN ) {
        if( i == 0 ) { // 0
          setPedHealthAndArmor(addr, 0.0f, 0.0f);

        } else if( i == 1 ) { // 1
          setPedHealthAndArmor(addr, 100.0f, 100.0f);

        } else if( i == 2 ) { // 2
          setPedOrVehicleFreezePosition(addr, true);

        } else if( i == 3 ) { // 3
          setPedOrVehicleFreezePosition(addr, false);

        } else if( i == 4 ) { // 4
          if( GameManager.game == GTA_LCS ) setPedFlagToUnload(addr);
          if( GameManager.game == GTA_VCS ) {
            Write(float, addr+0x30, 2000.0f); // move far away
            Write(float, addr+0x34, 2000.0f); //
            Write(float, addr+0x38, -250.0f); // move map bottom limit to make game take care of it automatically
          }
        /* } else if( i == 4 ) { // 4
          if( pcar ) { //player has car
            //TaskCharWith(addr, 0x11, pcar); // crashes
        } */

        } else if( i == 5 ) { // 5
          #ifdef HEXEDITOR
          if( !flag_menu_running ) {
            hexeditor_create(addr, 1, addr, addr + var_pedobjsize, "> touched Pedestrian");
            flag_menu_start = 1;
          }
          #endif
        }
      }
      break;

    case FUNC_READ_INPUT:
      if( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) ) { // CROSS
        status = !status;

      } else if( Control.MenuDirectionalBeingHeld(INPUT_LEFT) && i > 0 ) { // LEFT
        i--;

      } else if( Control.MenuDirectionalBeingHeld(INPUT_RIGHT) && i < list_size ) { // RIGHT
        i++;

      }
      break;

    case FUNC_SET:
      status = defaultStatus;
      i = 0;
      if( defaultValue >= 0 && defaultValue <= list_size )
        i = defaultValue;
      break;
    
    default:
      break;
  }

  return NULL;
}

void *touch_vehicle(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {
  static bool status;
  static array_uidx i = 0; // default position
  static const u8str list_names[] = {"make it float away",     // 0
                                        "set it on fire",         // 1
                                        "make it explode",        // 2
                                        "unload it",              // 3
                                        "lock the doors",         // 4
                                        "unlock the doors",       // 5
                                        "freeze position",        // 6
                                        "unfreeze position",      // 7
                                        "enter as passenger",     // 8
                                        "make peds exit",         // 9
                                        "warp into as spectator", // 10
                                        "warp into as driver",    // 11
                                        #ifdef HEXEDITOR
                                        "open in HexEditor",      // 12
                                        #endif
                                        };
  static array_size list_size = ARRAY_SIZE(list_names) - 1;
  static uaddr addr;

  switch( callInfo.callType ) {
    case FUNC_GET_STATUS:
      return (int*)status;

    case FUNC_GET_VALUE: // for config
      return (int*)(int)i;

    case FUNC_GET_STRING:
      return (void *)_t(list_names[i]);

    case FUNC_APPLY:
      addr = getObjectsTouchedObjectAddress(pobj);
      if( getTypeFromAddress(addr) == VEHICLE ) {
        if( i == 0 ) { // make it float away
          setVehicleGravityApplies(addr, false); // gravity off

        } else if( i == 1 ) { // set it on fire
          setVehicleHealth(addr, 0.0f); // zero health

        } else if( i == 2 ) { // make it explode
          makeVehicleExplode(addr);

        } else if( i == 3 ) { // unload it
          if( GameManager.game == GTA_LCS ) setVehicleFlagToUnload(addr);
          if( GameManager.game == GTA_VCS ) {
            Write(float, addr+0x30, 2000.0f); // move far away
            Write(float, addr+0x34, 2000.0f); //
            Write(float, addr+0x38, -250.0f); // move map bottom limit to make game take care of it automatically
          }
        } else if( i == 4 ) { // lock the doors
          setVehicleDoorsLocked(addr, true);

        } else if( i == 5 ) { // unlock the doors
          setVehicleDoorsLocked(addr, false);

        } else if( i == 6 ) { // freeze position
          setPedOrVehicleFreezePosition(addr, true);

        } else if( i == 7 ) { // unfreeze position
          setPedOrVehicleFreezePosition(addr, false);

        } else if( i == 8 ) { // enter as passenger
          if( !pcar )
            TaskCharWith(pplayer, 0x11, addr);

        } else if( i == 9 ) { // make peds exit
          if( getVehicleDriverHandle(addr) )
            TaskCharWith(getVehicleDriverHandle(addr), 0x10, addr); // task exit vehicle

          if( getVehiclePassengerHandle(addr) )
            TaskCharWith(getVehiclePassengerHandle(addr), 0x10, addr); // task exit vehicle

          if( getVehicleBackseatLeftHandle(addr) )
            TaskCharWith(getVehicleBackseatLeftHandle(addr), 0x10, addr); // task exit vehicle

          if( getVehicleBackseatRightHandle(addr) )
            TaskCharWith(getVehicleBackseatRightHandle(addr), 0x10, addr); // task exit vehicle


        } else if( i == 10 ) { // warp into as spectator
          if( !pcar ) // OTHERWISE REMOTE CONTROLLED MULTIPLE VEHICLES
            WarpPedIntoVehicle(pplayer, addr); //hacky

        } else if( i == 11 ) { // warp into as driver
          if( !pcar ) { // OTHERWISE REMOTE CONTROLLED MULTIPLE VEHICLES
            TaskCharWith(pplayer, 0x12, addr);
            WarpPedIntoVehicle(pplayer, addr);
          }
        } else if( i == 12 ) { // open in HexEditor
          #ifdef HEXEDITOR
          if( !flag_menu_running ) {
            hexeditor_create(addr, 1, addr, addr + var_vehobjsize, "> touched Vehicle");
            flag_menu_start = 1;
          }
          #endif
        }
      }
      break;

    case FUNC_READ_INPUT:
      if( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) ) { // CROSS
        status = !status;

      } else if( Control.MenuDirectionalBeingHeld(INPUT_LEFT) && i > 0 ) { // LEFT
        i--;

      } else if( Control.MenuDirectionalBeingHeld(INPUT_RIGHT) && i < list_size ) { // RIGHT
        i++;

      }
      break;

    case FUNC_SET:
      status = defaultStatus;
      i = 0;
      if( defaultValue >= 0 && defaultValue <= list_size )
        i = defaultValue;
      break;
    
    default:
      break;
  }

  return NULL;
}

void *touch_object(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {
  static bool status;
  static array_uidx i = 0; // default position
  static const u8str list_names[] = {"unload it",
                                        #ifdef HEXEDITOR
                                        "open in HexEditor"
                                        #endif
                                        };

  static array_size list_size = ARRAY_SIZE(list_names);
  static uaddr addr;

  switch( callInfo.callType ) {
    case FUNC_GET_STATUS:
      return (int*)status;

    case FUNC_GET_VALUE: // for config
      return (int*)(int)i;

    case FUNC_GET_STRING:
      return (void *)list_names[i];

    case FUNC_APPLY:
      addr = getObjectsTouchedObjectAddress(pobj);
      if( getTypeFromAddress(addr) == WORLDOBJ ) {
        if( i == 0 ) { // 0
          Write(float, addr+0x38, -150.0f); // just move it under map

        } else if( i == 1 ) { // 1
          #ifdef HEXEDITOR
          if( !flag_menu_running ) {
            hexeditor_create(addr, 1, addr, addr + var_wldobjsize, "> touched World Object");
            flag_menu_start = 1;
          }
          #endif
        }
      }
      break;

    case FUNC_READ_INPUT:
      if( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) ) { // CROSS
        status = !status;

      } else if( Control.MenuDirectionalBeingHeld(INPUT_LEFT) && i > 0 ) { // LEFT
        i--;

      } else if( Control.MenuDirectionalBeingHeld(INPUT_RIGHT) && i < (list_size - 1) ) { // RIGHT
        i++;

      }
      break;

    case FUNC_SET:
      status = defaultStatus;
      i = 0;
      if( defaultValue >= 0 && defaultValue < (list_size - 1) )
        i = defaultValue;
      break;
    
    default:
      break;
  }

  return NULL;
}




/********************
mark OBJECTS on radar
 - pickups
 - weapons like in multiplayer`? (with radius?)
 - stunt jumps -> VCS use icon! or green / red for completed or not?!
 - baloons (VCS) -> use icon!
 - players vehicle(s)
 -
****/
void *markonmap(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {
  static bool status;
  static array_uidx j = 0, i = 0; // default position
  static int res = 0;

  switch( callInfo.callType ) {
    case FUNC_GET_STATUS:
      return (int*)status;

    case FUNC_GET_VALUE: // for config
      return (int*)(int)j;

    case FUNC_GET_STRING:
      if( j == 0 ) { // pickups
        snprintf(retbuf, sizeof(retbuf), _t("Pickups - %s (%i)"), _t((GameManager.game == GTA_LCS ? lcs_pickups[i].name : vcs_pickups[i].name)), getPickupsActiveObjectsWithID((GameManager.game == GTA_LCS ? lcs_pickups[i].id : vcs_pickups[i].id)) );

      } else if( j == 1 ) { // weapons in range
        if( status )
          snprintf(retbuf, sizeof(retbuf), _t("Weapons in range (%i)"), res);
        else snprintf(retbuf, sizeof(retbuf), _t("Weapons in range"));
        //res = 0; // if apply loop not updating

      } else if( j == 2 ) { // stunt jumps
        //snprintf(retbuf, sizeof(retbuf), "Unique Stunt Jumps");

      } else if( j == 3 ) { // baloons
        //snprintf(retbuf, sizeof(retbuf), "Baloons");

      } else if( j == 4 ) { // player's vehicles
        //snprintf(retbuf, sizeof(retbuf), "Player's Vehicle(s)");
      }
      else {
        strncpy(retbuf, "Error", sizeof(retbuf));
      }
      return (void *)retbuf;

    case FUNC_APPLY:
      removeAllCustomMapIcons(); // remove all custom created ones
      if( j == 0 ) { // pickups
        createCustomMapIconsForPickupsWithID((GameManager.game == GTA_LCS ? lcs_pickups[i].id : vcs_pickups[i].id), 0, COLOR32(4)); //3 is white, 4 is yellow

      } else if( j == 1 ) { // TODO: weapons in range
        //drawStringNoTvarg(ALIGN_CENTER, FONT_DIALOG, SIZE_SMALL, SHADOW_OFF, 240.0f, 10.0f, AZURE, "todo - weapons in range");
        res = createCustomMapIconsForWeaponsInRange(150.0f);

      } else if( j == 2 ) { // TODO: stunt jumps
        //drawStringNoTvarg(ALIGN_CENTER, FONT_DIALOG, SIZE_SMALL, SHADOW_OFF, 240.0f, 10.0f, AZURE, "todo - stunt jumps");
        //createCustomMapIconsForUSJs();

      } else if( j == 3 ) { // TODO: balloons
        //drawStringNoTvarg(ALIGN_CENTER, FONT_DIALOG, SIZE_SMALL, SHADOW_OFF, 240.0f, 10.0f, AZURE, "todo - balloons");
        //createCustomMapIconsForBaloons();

      } else if( j == 4 ) { // TODO: player's vehicles
        //drawStringNoTvarg(ALIGN_CENTER, FONT_DIALOG, SIZE_SMALL, SHADOW_OFF, 240.0f, 10.0f, AZURE, "todo - player's vehicles");
        //createCustomMapIconsForPlayersVehicles();

      }
      break;

    case FUNC_READ_INPUT:
      if( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) ) { // CROSS
        status = !status;
        removeAllCustomMapIcons();

      } else if( Control.WasPressedThisFrame(Control.config.controlsMenu.RunAlternativeItemFunction) ) { // SQUARE
        if( j < 1 )
          j++; // adjust max options here
        else j = 0;
        if( GameManager.game == GTA_LCS && j == 3 ) // skip VCS only stuff
          j++;
        removeAllCustomMapIcons();

      } else if( Control.MenuDirectionalBeingHeld(INPUT_LEFT) ) { // LEFT
        if( j == 0 && i > 0) // pickups
          i--;
        //removeAllCustomMapIcons();
      } else if( Control.MenuDirectionalBeingHeld(INPUT_RIGHT) /* && i < something */ ) { // TODO:
        if( j == 0 && i < (GameManager.game == GTA_LCS ? lcs_pickupsize : vcs_pickupsize) ) // pickups
          i++;
        //removeAllCustomMapIcons();
      }
      break;

    case FUNC_SET:
      status = defaultStatus;
      j = 0;
      if( defaultValue >= 0 && defaultValue <= 1 ) // TODO: something < value check
        j = defaultValue;
      break;
    
    default:
      break;
  }

  return NULL;
}



/** camera always centered  ********************************************************************************************
 *
 * Completion:
 *
 * Notes:   global_camera
 **************************************************************************************************************************************/
void *camera_centered(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {
  static bool status;

  switch( callInfo.callType ) {
    case FUNC_GET_STATUS:
      return (int*)status;

    case FUNC_APPLY:
      if( pcar )
        setCameraCenterBehindPlayer();
      break;

    case FUNC_READ_INPUT:
      if( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) ) {
        status = !status;

      } else if( Control.WasPressedThisFrame(Control.config.controlsMenu.OpenWithHexEditor) ) {
        #ifdef HEXEDITOR
        hex_marker_clear();
        hex_marker_addx(GTA_ADDR(global_camera, 0x1AA, 0x113), sizeof(float)); // not ulux
        hexeditor_create(GTA_ADDR(global_camera, 0x1AA, 0x113), 0, pluginMemory.LowestMemoryAddr, pluginMemory.HighestMemoryAddr, "> centered");
        #endif
      }
      break;

    case FUNC_SET:
      status = defaultStatus;
      break;
    
    default:
      break;
  }

  return NULL;
}


/** Field Of View *************************************************************************************************************************************
 *
 * Completion:
 *
 * Notes:
 ******************************************************************************************************************************************************/

void *fieldofview(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {
  static bool status = false;
  static float fov = 70.00f; // default

  switch( callInfo.callType ) {

    case FUNC_GET_STATUS:
      return (int*)status;

    case FUNC_GET_VALUE: // for config
      return (int*) (int)fov;

    case FUNC_GET_STRING:
      snprintf(retbuf, sizeof(retbuf), "%.2f", fov);
      return (void *)retbuf;

    case FUNC_CHECK:
      if( !status ) fov = getFieldOfView();
      break;

    case FUNC_APPLY:
      setFieldOfView(fov);
      break;

    case FUNC_READ_INPUT:
      if( Control.MenuDirectionalBeingHeld(INPUT_LEFT) && fov > 10.00 ) { // LEFT
        fov -= 1.0f;
        status = true;

      } else if( Control.MenuDirectionalBeingHeld(INPUT_RIGHT) && fov < 140.00 ) { // RIGHT
        fov += 1.0f;
        status = true;

      } else if( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) ) { // CROSS
        status = !status;

      } else if( Control.WasPressedThisFrame(Control.config.controlsMenu.DisableItem) ) { // CIRCLE
        status = false;
        setFieldOfView(70.0f);

      } else if( Control.WasPressedThisFrame(Control.config.controlsMenu.OpenWithHexEditor) ) {
        #ifdef HEXEDITOR
        hex_marker_clear();
        hex_marker_addx(GTA_ADDR(global_camera, 0x254, 0x198), sizeof(float));
        hexeditor_create(GTA_ADDR(global_camera, 0x254, 0x198), 0, pluginMemory.LowestMemoryAddr, pluginMemory.HighestMemoryAddr, "> FOV");
        #endif
      }
      break;

    case FUNC_SET:
      status = defaultStatus;
      if( defaultValue >= 10 && defaultValue <= 140 ) {
        fov = (float)defaultValue;
      } else fov = 70.0f;
      break;
    
    default:
      break;
  }

  return NULL;
}


void *camera_topdown(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {
  static bool status;

  switch( callInfo.callType ) {
    case FUNC_GET_STATUS:
      return (int*)status;

    case FUNC_APPLY:
      Write(float, GTA_ADDR(global_camera, 0x0D4, 0x854), 30.00f); // camera distance in Vehicle
      Write(float, GTA_ADDR(global_camera, 0x13C, 0x890), 30.00f); // camera distance on foot
      if( GameManager.gameEboot == GTA_LCS_ULUX80146_0_02 ) { // ULUX v0.02
        Write(float, global_camera + 0x23C, -2.00f); // keep camera highest point possible
        Write(float, global_camera + 0x240, -0.03f); // simulate camera move(necessary for vehicle)
      } else {
        Write(float, GTA_ADDR(global_camera, 0x24C, 0x0E8), -2.00f); // keep camera highest point possible
        Write(float, GTA_ADDR(global_camera, 0x250, 0x194), -0.03f); // simulate camera move(necessary for vehicle)
      } break;

    case FUNC_READ_INPUT:
      if( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) ) {
        status = !status;

      } else if( Control.WasPressedThisFrame(Control.config.controlsMenu.OpenWithHexEditor) ) {
        #ifdef HEXEDITOR
        hex_marker_clear();
        hex_marker_addx(GTA_ADDR(global_camera, 0x0D4, 0x854), sizeof(float));
        hex_marker_addx(GTA_ADDR(global_camera, 0x13C, 0x890), sizeof(float));
        hex_marker_addx(GTA_ADDR(global_camera, 0x24C, 0x0E8), sizeof(float)); // not ulux
        hex_marker_addx(GTA_ADDR(global_camera, 0x250, 0x194), sizeof(float)); // not ulux
        hexeditor_create( GTA_ADDR(global_camera, 0x24C, 0x194), 0, pluginMemory.LowestMemoryAddr, pluginMemory.HighestMemoryAddr, "> TopDown camera");
        #endif
      }
      break;

    case FUNC_SET:
      status = defaultStatus;
      break;
    
    default:
      break;
  }

  return NULL;

}



/**  ********************************************************************************************
 *
 * Completion:
 *
 * Notes:   developer flag -> spawns at debug area on "new game" & Multiplayer can be started without enough players
 **************************************************************************************************************************************/
void *dev_flag(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {
  static bool status;

  switch( callInfo.callType ) {
    case FUNC_GET_STATUS:
      return (int*)status;

    case FUNC_READ_INPUT:
      if( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) ) {
        if( status ) {
          devflag_disable:
          Write(bool, global_developerflag + gp_, false);
        } else {
          devflag_enable:
          Write(bool, global_developerflag + gp_, true);
        }
        status = !status;
      } else if( Control.WasPressedThisFrame(Control.config.controlsMenu.OpenWithHexEditor) ) {
        #ifdef HEXEDITOR
        hex_marker_clear();
        hex_marker_addx(global_developerflag+gp_, sizeof(char));
        hexeditor_create(global_developerflag+gp_, 0, pluginMemory.LowestMemoryAddr, pluginMemory.HighestMemoryAddr, "> developer flag");
        #endif
      }
      break;

    case FUNC_SET:
      status = defaultStatus;
      //if( global_developerflag > 0 ) {
        if( status )  //&& pplayer
          goto devflag_enable;
        else {
          if( pplayer ) // dev flag is off on game boot and doesn't need to be set! only when triggered by player while playing, right?!
            goto devflag_disable;
        }
      //}
      break;
    
    default:
      break;
  }

  return NULL;

}



/** Gather Spell *****************************************************************************************************************************
 *
 * Completion:
 *
 * Notes:
 ******************************************************************************************************************************************************/
void gather_helper(uaddr base, float x, float y, float z) {
  int speed = 30; // the lower the faster

  /// calculate vectors
  float x_obj = (Read(float, base+0x30) - x) / speed;
  float y_obj = (Read(float, base+0x34) - y) / speed;
  float z_obj = (Read(float, base+0x38) - z) / speed;

  /// set vectors
  Write(float, GTA_ADDR(base, 0x70, 0x140), -x_obj);
  Write(float, GTA_ADDR(base, 0x74, 0x144), -y_obj);
  Write(float, GTA_ADDR(base, 0x78, 0x148), -z_obj);
}

void *gather_spell(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {
  static bool status = false;

  float x, y, z;

  switch( callInfo.callType ) {

    case FUNC_GET_STATUS:
      return (int*)status;

    case FUNC_APPLY:
      /// calculate position to gather too
      x = Read(float, pobj+0x30) + ( cosf( Read(float, GTA_ADDR(pplayer, 0x4E0, 0x8D0)) + (M_PI/2) ) * 20);
      y = Read(float, pobj+0x34) + ( sinf( Read(float, GTA_ADDR(pplayer, 0x4E0, 0x8D0)) + (M_PI/2) ) * 20);
      z = Read(float, pobj+0x38) + 6.00f;

      /// Vehicles
      uaddr base = vehicles_base;
      for( uint32 j = 0; j < vehicles_max; j++, base += var_vehobjsize ) {
        if( getVehicleObjectIsActive(base) && base != pcar ) { // ignore player's current vehicle
          setVehicleMakePhysical(base);
          gather_helper(base, x, y, z);
        }
      }
      /// Pedestrians
      base = peds_base;
      for( uint32 j = 0; j < peds_max; j++, base += var_pedobjsize )
        if( getPedObjectIsActive(base) && base != pplayer ) // ignore player
          gather_helper(base, x, y, z);

      /// World Objects
      base = worldobjs_base;
      for( uint32 j = 0; j < worldobjs_max; j++, base += var_wldobjsize )
        if( getWorldObjectIsActive(base) )
          gather_helper(base, x, y, z);

      break;

    case FUNC_READ_INPUT:
      if( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) ) {
        status = !status;
      }
      break;

    case FUNC_SET:
      status = defaultStatus;
      break;
    
    default:
      break;
  }

  return NULL;
}


/** bmxjumpheight ************************************************************************************
 *
 * Completion:   100%
 *
 * TODO:
 *
 * Notes:
 **************************************************************************************************************************************/
void *bmxjumpheight(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {
  static bool status;
  static float mult = 1.0f;
  static float defval = 0.06f; // game default (EU v1.03 at least)

  switch( callInfo.callType ) {
    case FUNC_GET_STATUS:
      return (int*)status;

    case FUNC_GET_VALUE: // for config
      return (int*) (int)(mult*10.0f);

    case FUNC_GET_STRING:
      //snprintf(retbuf, sizeof(retbuf), "%0.1fx (%.02f)", mult, getBmxJumpMultiplier());
      snprintf(retbuf, sizeof(retbuf), "%0.1fx", mult);
      return (void *)retbuf;

    //case FUNC_CHECK:
      //break;

    case FUNC_APPLY:
      setBmxJumpMultiplier(defval * mult);
      break;

    case FUNC_READ_INPUT:
      if ( Control.MenuDirectionalBeingHeld(INPUT_LEFT) && mult > 1.0f ) { // LEFT
        mult -= 0.5f;
        status = true;

      } else if ( Control.MenuDirectionalBeingHeld(INPUT_RIGHT) && mult < 20.0f ) { // RIGHT
        mult += 0.5f;
        status = true;

      //} else if ( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) ) { // CROSS
        //status = !status;
        //if( !status ) mult = 1.0f;

      } else if ( Control.WasPressedThisFrame(Control.config.controlsMenu.DisableItem) ) { // CIRCLE
        status = false;
        mult = 1.0f;

      } else if( Control.WasPressedThisFrame(Control.config.controlsMenu.OpenWithHexEditor) ) {
        #ifdef HEXEDITOR
        hex_marker_clear();
        hex_marker_addx(global_bmxjumpmult + gp_, sizeof(float));
        hexeditor_create(global_bmxjumpmult + gp_, 0, pluginMemory.LowestMemoryAddr, pluginMemory.HighestMemoryAddr, "> global_bmxjumpmult");
        #endif
      }

      if( mult <= 1.0f ) {
        status = false;
        mult = 1.0f; // default
      }

      setBmxJumpMultiplier(defval * mult);
      break;

    case FUNC_SET:
      status = defaultStatus;
      mult = 1.0f; // default
      if( defaultValue >= 10 && defaultValue <= 200 ) {
        mult = (float)((float)(defaultValue)/10.0f);
      }
      if( mult == 1.0f )
        status = false;
      break;
    
    default:
      break;
  }

  return NULL;
}



/// PREVIEW /// /// /// /// /// /// /// /// /// /// /// /// /// /// /// /// /// /// /// /// /// /// /// /// /// /// /// /// /// /// /// /// /// /// /// /// /// /// /// /// /// /// /// /// /// /// /// /// /// /// /// /// /

#ifdef PREVIEW
/** policechaseheli ************************************************************************************
 *
 * Completion:   100%
 *
 * TODO:
 *
 * Notes:
 **************************************************************************************************************************************/
void *policechaseheli(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {
  static bool status;
  static array_uidx pos = 1;
                //  0 Dis  1 Def  2+ Customs....
  const uint16 list_value_lcs[] = { 0x00,  0xD7, 0xD3, 0xD5, 0xD6, 0xD7, 0xD8 };
  const uint16 list_value_vcs[] = { 0x00, 0x105, 0xAD, 0xBC, 0xBD, 0xD5, 0x104, 0x105, 0x106, 0x107, 0x113 };
  static array_size list_size_lcs = ARRAY_SIZE(list_value_lcs) - 1;
  static array_size list_size_vcs = ARRAY_SIZE(list_value_vcs) - 1;;

  switch( callInfo.callType ) {
    case FUNC_GET_STATUS:
      return (int*)status;

    case FUNC_GET_VALUE: // for config
      return (int*)(int)pos;

    case FUNC_APPLY:
      break;

    case FUNC_CHECK:
      break;

    case FUNC_GET_STRING:
      if( pos == 0 )
      {
        strcpy(retbuf, "Disabled");
        return (void*)retbuf;
      }
      strcpy(retbuf, GameManager.game == GTA_LCS ? getGxtIdentifierForVehicleViaID(list_value_lcs[pos]) : getRealVehicleNameViaID(list_value_vcs[pos])); // LCS doesn't have translations for all vehicles so we use the GXT name here
      if( pos == 1 ) strcat(retbuf, " (default)");

      return (void*)retbuf;

    case FUNC_READ_INPUT:
      if( Control.WasPressedThisFrame(Control.config.controlsMenu.DisableItem) ) { // CIRCLE
        status = false; // switch status
        pos = 1; // default id

      } else if( Control.MenuDirectionalBeingHeld(INPUT_LEFT) && pos > 0 ) { // LEFT
        pos--;
        status = true;

      } else if( Control.MenuDirectionalBeingHeld(INPUT_RIGHT) && pos < (GameManager.game == GTA_LCS ? list_size_lcs : list_size_vcs) ) { // RIGHT
        pos++;
        status = true;

      } else if( Control.WasPressedThisFrame(Control.config.controlsMenu.OpenWithHexEditor) ) { // RIGHT
        #ifdef HEXEDITOR
        hex_marker_clear();
        hex_marker_addx(addr_policechaseheli_2, sizeof(short));
        hexeditor_create(addr_policechaseheli_2, 0, pluginMemory.LowestMemoryAddr, pluginMemory.HighestMemoryAddr, "> addr_policechaseheli_2");
        #endif
      }

      if( pos == 1 )
        status = false;

      setPoliceChaseHeliModel(GameManager.game == GTA_LCS ? list_value_lcs[pos] : list_value_vcs[pos]);
      RequestModel(GameManager.game == GTA_LCS ? list_value_lcs[pos] : list_value_vcs[pos], 1);
      LoadAllModelsNow(1);
      break;

    case FUNC_SET:
      status = defaultStatus;
      //pos = defaultValue;
      if( pos == 1 )
        status = false;
      break;

    
    default:
      break;
  }

  return NULL;
}
#endif

#ifdef SWIM
/** fake_swimming ************************************************************************************
 *
 * Completion:
 *
 * TODO:
 *
 *
 * Notes: all logic is inside the hooked functions
 **************************************************************************************************************************************/
void *fake_swimming(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {
  static bool status = false;

  switch( callInfo.callType ) {
    case FUNC_GET_STATUS:
      return (int*)status;

    case FUNC_APPLY:
     if( pcar && (pcar_type != VEHICLE_BOAT) && isVehicleInWater(pcar) && isVehicleInAir(pcar) ) { // when vehicle in water and no ground contact
        if( Control.BeingPressed(INPUT_TRIANGLE) ) { // player wants to exit vehicle
          setPedExitVehicleNow(pplayer);
      }
     }
      break;

    case FUNC_CHECK:
      break;

    case FUNC_GET_STRING:
      break;

    case FUNC_READ_INPUT:
      if( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) ) {
        status = !status;
      }
      break;

    case FUNC_SET:
      status = defaultStatus;
      break;

    
    default:
      break;
  }

  return NULL;
}
#endif


/// TESTS /// /// /// /// /// /// /// /// /// /// /// /// /// /// /// /// /// /// /// /// /// /// /// /// /// /// /// /// /// /// /// /// /// /// /// /// /// /// /// /// /// /// /// /// /// /// /// /// /// /// /// /// /

/*char *teststring = "Hello WOrld!";
wchar_t wide[256];

void AsciiToUni(const char* in, wchar_t* out) {
  while ( *in != '\0' ) {
    *out++ = *in++;
  } *out = '\0';
}*/

//char buffer[256];

static void test_func() { //for testing only

  //runfunc = 1;

  /*** REMEMBER ************************************************************************
  Everything executed in here is run via hooked render function!
  Which means: Hooked functions might crash here but work fine from inside apply loop!!
  **************************************************************************************/

  closeMenu();

  ///  LCS: Trigger Function test (see patchonce)
  //setTimedTextbox("Trigger Cheat: Show Credits", 3);
  //FUN_0028a9b8_CHEAT_ShowCredits(0);

  ///  LCS: Trigger Function test (see patchonce)
  //setTimedTextbox("LCS test Open Trunk!", 3);
  //if(LCS && pcar)
    //FUN_00008bd0( pcar ); //open trunk

  ///  VCS: Backup water level areas
  /*DEBUG_LOG("Water: ");
  uaddr startofwater = Read(uaddr, GameManager.game == GTA_LCS ? global_ptr_water : global_ptr_water+gp_) + 0xC;
  for( uaddr i = startofwater, j = 0; i < startofwater+0x5000; i++, j++ ) //set water everywhere
    if( *(unsigned char*)i == 0x80 )
      DEBUG_LOG("0x%X, ", j);
  setTimedTextbox("done", 5);*/

  /// /// /// /// /// /// /// /// /// /// /// /// /// /// /// /// /// /// /// /// /// /// /// /// ///

  /*** LCS ************
  $PLAYER_CHAR = 0x18CE ($536)

  0@ = 0x0C
  1@ = 0x0D
  2@ = 0x0E
  ...

  ********************/

  /*** VCS ************
  $PLAYER_CHAR = 0x0ED0 ($782)

  0@ = 0x
  1@ = 0x
  2@ = 0x
  ...

  ********************/


  static byte script[] = {  // must be static for CustomScriptExecut()!

    /// PLAY_END_OF_GAME_TUNE
    //0x44, 0x04,


    /// 00DC: launch_mission @LEVSKIP
    //0xDC, 0x00, 0x06, 0x73, 0x9B, 0x03, 0x00,

    /// 00DC: launch_mission @CVIEW
    //0xDC, 0x00, 0x06, 0xDB, 0xC0, 0x03, 0x00,

    /// 00DC: launch_mission @BVIEW
    //0xDC, 0x00, 0x06, 0xC4, 0xE4, 0x03, 0x00,

    /// start_new_script @DEBMENU
    //0x4F, 0x00, 0x06, 0x7D, 0x26, 0x02, 0x00, 0x00,



    //0x01, 0x00, 0x06, 0x00, 0x00 , 0x00 , 0x00 ,

    //0xE6 , 0x00 , 0x06 , 0x00 , 0x00 , 0x00 , 0x00 , 0x06 , 0x0E , 0x00 , 0x00 , 0x00 ,

    //0x4D , 0x00 , 0x06 , 0xFF , 0xFF , 0xFF , 0xFF ,

    //0xEA, 0x03, 0x48, 0x45, 0x4C, 0x50, 0x42, 0x00, 0x00, 0x00,


    /// print_help 'TRAIN'
    0xEA, 0x03, 0x54, 0x52, 0x41, 0x49, 0x4E, 0x00, 0x00, 0x00,

    /// terminate_this_script
    0x4E, 0x00
  };

  /* WriteUnaligned(float, &script[3], Read(float, pplayer + 0x30));
  WriteUnaligned(float, &script[8], Read(float, pplayer + 0x34));
  WriteUnaligned(float, &script[13], Read(float, pplayer + 0x38)); */


  //short id = 130; //vehicle_id
  //*(short*)&script[3] = id; //insert vehicle_id
  //*(short*)&script[28] = id; //insert vehicle_id

  CustomScriptExecute((uaddr)&script); // make game execute it


  /// ALL VEHICLE
  /*int j, base;
  base = vehicles_base;
  for( j = 0; j < vehicles_max; j++, base += var_vehobjsize ) {
    if( base != pcar ) { // ignore player's current vehicle
      // Read(uaddr, editor_base_adr + 0x44) & 0x1f0) >> 4
    setVehicleMakePhysical(base);
    }
  }*/

}

void *menu_test_func(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue)
{
  switch ( callInfo.callType )
  {
    case FUNC_READ_INPUT:
      if ( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) )
        test_func();
      break;

    default:
      break;
  }

  return NULL;
}

/*struct node {
  //char *string;
  int time;
  struct node *next;
};

struct node *head = NULL;

void print_list() {
    struct node *current = head;

    while(current != NULL) {
      //printf("%d\n", current->val);
      drawStringNoT(ALIGN_CENTER, FONT_DIALOG, SIZE_SMALL, SHADOW_OFF, 240.0f, 40.0f, WHITE, "Gametime: %d", current->time);

      current = current->next;
    }
}

//insertion at the beginning
void insertatbegin(int time){

   //create a link
   struct node *lk = (struct node*) malloc(sizeof(struct node));
   lk->time = time;

   // point it to old first node
   lk->next = head;

   //point first to new first node
   head = lk;
}
void insertatend(int time){

   //create a link
   struct node *lk = (struct node*) malloc(sizeof(struct node));
   lk->time = time;
   struct node *linkedlist = head;

   // point it to old first node
   while(linkedlist->next != NULL)
      linkedlist = linkedlist->next;

   //point first to new first node
   linkedlist->next = lk;
}
void insertafternode(struct node *list, int time){
   struct node *lk = (struct node*) malloc(sizeof(struct node));
   lk->time = time;
   lk->next = list->next;
   list->next = lk;
}
void deleteatbegin(){
   head = head->next;
}
void deleteatend(){
   struct node *linkedlist = head;
   while (linkedlist->next->next != NULL)
      linkedlist = linkedlist->next;
   linkedlist->next = NULL;
}
void deletenode(int key){
   struct node *temp = head, *prev = NULL;
   if (temp != NULL && temp->time == key) {
      head = temp->next;
      return;
   }

   // Find the key to be deleted
   while (temp != NULL && temp->time != key) {
      prev = temp;
      temp = temp->next;
   }

   // If the key is not present
   if (temp == NULL) return;

   // Remove the node
   prev->next = temp->next;
}
int searchlist(int key){
   struct node *temp = head;
   while(temp != NULL) {
      if(temp->time == key) {
         return true;
      }
      temp=temp->next;
   }
   return false;
}
int getsize(){
   int counter = 0;
   struct node *temp = head;
   while(temp != NULL) {
      counter++;
      temp=temp->next;
   }
   return counter;
}
*/


void *test_switch(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {
  static bool status;

  /*static int ret;
  static float x;
  static float y;
  static float z;
  static char auStack48[32];
  static int iStack16;*/

  static int abc = 1;
  switch( callInfo.callType ) {
    case FUNC_GET_STATUS:
      return (int*)status;

    case FUNC_APPLY:
      drawStringNoVarg(ALIGN_CENTER, FONT_DIALOG, SIZE_SMALL, SHADOW_OFF, 240.0f, 10.0f, AZURE, "test_switch() is ON");

      // DAT_0037d768 & 2
      //drawStringNoT(ALIGN_LEFT, FONT_DIALOG, SIZE_SMALL, SHADOW_OFF, 5.0f, 45.0f, WHITE, "Test: 0x%08X & %d = 0x%08X", global_mp_parameters, 2, global_mp_parameters & 2);

      //memset(&stack[0], 0, sizeof(stack));

      /* x = Read(float, pplayer+0x30);
      y = Read(float, pplayer+0x34);
      z = Read(float, pplayer+0x38);
      ret = FUN_000bc6d4_checkForGround(&x,auStack48,&iStack16,'\x01','\0','\0',0,0,0,0,'\0');

      drawStringNoT(0, 1.0f, 1.0f, 0, 18.0f, 15.0f, 0xCCCCCCCC, "ret: %i, 0x%08X -> 0x%08X 0x%08X", ret, auStack48, &iStack16); */


      /*Write(uint32, addr_vehiclesworldspawn, 0xAC);  // vehicle id
      Write(float, addr_vehiclesworldspawn + 0x4, 1409.0f);
      Write(float, addr_vehiclesworldspawn + 0x8, -195.0f);
      Write(float, addr_vehiclesworldspawn + 0xC, 51.0f);

      Write(bool, addr_vehiclesworldspawn + 0x18, true); // force spawn

      Write(uint32, addr_vehiclesworldspawn + 0x20, 0x00000000);  // gametime
      Write(uint32, addr_vehiclesworldspawn + 0x24, 0xFFFFFFFF);  // >> 8 = vehicle slot no
      Write(uint16, addr_vehiclesworldspawn + 0x28, 0xFFFF);
      Write(byte, addr_vehiclesworldspawn + 0x2A, 0);  // not blocked
      */


      //Write(byte, global_buttoninput+0x0E, 0xFF);
      //Write(byte, global_buttoninput+0x40, 0xFF);

      //Write(byte, testoffs, 0x00);

      //if( pcar ) {
      //  testfunc2( pcar );
      //  testfunc3( pcar );
      //}

      /*if(key_to_pad) {
        testfunc(global_buttoninput, key_to_pad); // testfunc2(0)
        key_to_pad = 0;
      }*/


    //  Write(float, TEXTADDR(0x37F4DC), -0.75f);

    //drawGameLog();

    //FUN_123(pobj);

      if( abc ) { // quick apply once
        abc = 0;
      }

      break;

    case FUNC_READ_INPUT:
      if( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) ) {
        status = !status; // CROSS

      } else if( Control.WasPressedThisFrame(Control.config.controlsMenu.OpenWithHexEditor) ) {
        #ifdef HEXEDITOR
        //if( ValidMemAddress(savedatakey + gp_) ) {
          //hex_marker_clear();
          //hex_marker_addx(savedatakey + gp_, 0x10);
          hexeditor_create(Read(uaddr, global_ScriptSpace + gp_), 0, pluginMemory.LowestMemoryAddr, pluginMemory.HighestMemoryAddr, "> global_ScriptSpace");
        //}
        #endif
      } else if( Control.WasPressedThisFrame(Control.config.controlsMenu.RunAlternativeItemFunction) ) {
        #ifdef HEXEDITOR
        //if( ValidMemAddress(savedatakey + gp_) ) {
          //hex_marker_clear();
          //hex_marker_addx(savedatakey + gp_, 0x10);
          hexeditor_create(Read(uaddr, global_ScriptSpace + gp_) + Read(usize, global_MainScriptSize + gp_), 0, pluginMemory.LowestMemoryAddr, pluginMemory.HighestMemoryAddr, "> global_ScriptSpace + global_MainScriptSize");
        //}
        #endif
      }
      break;

    case FUNC_SET:
      status = defaultStatus;
      break;
    
    default:
      break;
  }

  return NULL;
}


void *mp_test(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {
  static bool status;
  float x, y;

  switch( callInfo.callType ) {
    case FUNC_GET_STATUS:
      return (int*)status;

    case FUNC_APPLY:

      x = 5.0f, y = 40.0f;

      drawString(ALIGN_LEFT, FONT_DIALOG, SIZE_SMALL, SHADOW_OFF, x, y+=15.0f, WHITE, "Game Type: %i", Read(int, global_mp_parameters+0x14));
      /* 0 = Liberty City Survivor
       * 1 = Street Rage
       * 2 = Protection Racket
       * 3 = Get Stretch
       * ....
       */

      drawString(ALIGN_LEFT, FONT_DIALOG, SIZE_SMALL, SHADOW_OFF, x, y+=15.0f, WHITE, "Location: %i", Read(int, global_mp_parameters+0x18));
      /* 0 = Portland
       * 1 = Staunton
       * 2 = Shoreside
       */

      drawString(ALIGN_LEFT, FONT_DIALOG, SIZE_SMALL, SHADOW_OFF, x, y+=15.0f, WHITE, "ScoreLimit: %i", Read(int, global_mp_parameters+0x1C));
      drawString(ALIGN_LEFT, FONT_DIALOG, SIZE_SMALL, SHADOW_OFF, x, y+=15.0f, WHITE, "TimeLimit: %i", Read(int, global_mp_parameters+0x20));
      //drawString(ALIGN_LEFT, FONT_DIALOG, SIZE_SMALL, SHADOW_OFF, x, y+=15.0f, WHITE, "Team Game: %d", Read(int8, global_mp_parameters + 2));
      //drawString(ALIGN_LEFT, FONT_DIALOG, SIZE_SMALL, SHADOW_OFF, x, y+=15.0f, WHITE, "Powerup On: %d", Read(int8, global_mp_parameters + 1));
      //drawString(ALIGN_LEFT, FONT_DIALOG, SIZE_SMALL, SHADOW_OFF, x, y+=15.0f, WHITE, "RacePowerup: %d", Read(int8, global_mp_parameters + 4));
      //drawString(ALIGN_LEFT, FONT_DIALOG, SIZE_SMALL, SHADOW_OFF, x, y+=15.0f, WHITE, "Race Revr: %d", Read(int8, global_mp_parameters + 0x10));

      drawString(ALIGN_LEFT, FONT_DIALOG, SIZE_SMALL, SHADOW_OFF, x, y+=15.0f, WHITE, "Skip Cut Scene: %i", Read(int, (global_mp_parameters + 0x38)));

      break;

    case FUNC_READ_INPUT:
      if( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) ) {
        status = !status; // CROSS
      } else if( Control.WasPressedThisFrame(Control.config.controlsMenu.OpenWithHexEditor) ) {
        #ifdef HEXEDITOR
        //if( ValidMemAddress(savedatakey + gp_) ) {
          //hex_marker_clear();
          //hex_marker_addx(savedatakey + gp_, 0x10);
          hexeditor_create(Read(uaddr, global_mp_parameters), 0, pluginMemory.LowestMemoryAddr, pluginMemory.HighestMemoryAddr, "> global_mp_parameters");
        //}
        #endif
      }
      break;

    case FUNC_SET:
      status = defaultStatus;
      break;
    
    default:
      break;
  }

  return NULL;
}
void (*FUN_000B0A18)(uaddr data);
void FUN_000B0A18_Patched(uaddr data)
{
  FUN_000B0A18(data);

  DEBUG_LOG("Data: 0x%08X", data);

  const uint32 CClock_ms_nMillisecondsPerGameMinute_default = 1000;

  // Overwriting saved ms_nMillisecondsPerGameMinute to the default value as some cheats (time freeze, realtime clock) can change it
  // and gta idiotically saves it, breaking the save for non-cheaters
  DEBUG_LOG("Overwriting CClock::ms_nMillisecondsPerGameMinute on save to %lu", CClock_ms_nMillisecondsPerGameMinute_default);
  Write(uint32, data + 0x14, CClock_ms_nMillisecondsPerGameMinute_default);
}

void (*CHud_DrawHealthBar_LCS)(int16 value);
void CHud_DrawHealthBar_LCS_Patched(int16 value)
{
  if ( getPedHealth(pplayer) > getMaxHealthMultiplier() ) // Using infinite health and armor cheat
  {
    value = getMaxHealthMultiplier(); // Clamp value to max health
  }

  CHud_DrawHealthBar_LCS(value);
}

void (*CHud_DrawArmourBar_LCS)(int16 value);
void CHud_DrawArmourBar_LCS_Patched(int16 value)
{
  if ( getPedArmor(pplayer) > getMaxArmorMultiplier() ) // Using infinite health and armor cheat
  {
    value = getMaxArmorMultiplier(); // Clamp value to max armor
  }

  CHud_DrawArmourBar_LCS(value);
}

void (*CHud_DrawHealthBar_VCS)(void *param_1, int16 value);
void CHud_DrawHealthBar_VCS_Patched(void *param_1, int16 value)
{
  if ( getPedHealth(pplayer) > getMaxHealthMultiplier() ) // Using infinite health and armor cheat
  {
    value = getMaxHealthMultiplier(); // Clamp value to max health
  }

  CHud_DrawHealthBar_VCS(param_1, value);
}

void (*CHud_DrawArmourBar_VCS)(void *param_1);
void CHud_DrawArmourBar_VCS_Patched(void *param_1)
{
  if ( getPedArmor(pplayer) > getMaxArmorMultiplier() ) // Using infinite health and armor cheat
  {
    // Stupid but CHud::DrawArmourBar reads the armor value directly in VCS???
    // So, we set player armor to max armor for a very short time while the func runs
    // Visually it'll remain the same, so no worries
    const float old_armor = getPedArmor(pplayer);
    setPedHealthAndArmor(pplayer, getPedHealth(pplayer), getMaxArmorMultiplier());
    CHud_DrawArmourBar_VCS(param_1);
    setPedHealthAndArmor(pplayer, getPedHealth(pplayer), old_armor);
    return;
  }

  CHud_DrawArmourBar_VCS(param_1);
}