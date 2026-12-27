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

#include <pspsdk.h>
#include <pspkernel.h>
#include <systemctrl.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
#include <stdlib.h>
#include <math.h>
#include <pspsysmem.h>
#include <pspiofilemgr.h>
#include <pspiofilemgr_dirent.h>
#include <pspiofilemgr_stat.h>
#include <controls.h>
#include <stdarg.h>

#include "main.h"
#include "putils.h"
#include "cheats.h"
#include "blitn.h"
#include "editor.h"
#include "config.h"
#include "functions.h"
#include "lang.h"
#include "versioning.h"
#include "logs.h"
#include "putils.h"
#include "minIni.h"
#include "mctypes.h"
#include "platform.h"
#include "game.h"
#include "memory.h"

PSP_MODULE_INFO(PLUGIN_NAME, PSP_MODULE_USER, PLUGIN_VERSION_MAJOR, PLUGIN_VERSION_MINOR);

/// settings
const uint32 menuopendelay        = tomsec(2);  // wait ~2 seconds before showing menu & applying after spawning
uint16 showoptions                = 12;    // the number of options / lines that should be displayed at once
static const float row_spacing    = 15.0f; // pixels between rows

/// flags (shouldn't be set here)
uint8 flag_menu_start       = 0;     // menu will be started automatically like the original (2 for don't-eat-keys mode)
bool  flag_menu_show        = false; // menu is allowed to be opened / shown boolean (don't set here)
bool  flag_menu_running     = false; // menu is currently running boolean (don't set here)
bool  flag_coll_cats        = false; // makes categories become collapseable
bool  flag_ui_blocking      = false; // block UI elements like map & hud for a cleaner look when menu is displayed
bool  flag_use_legend       = false; // display the legend box on the bottom of the screen
bool  flag_use_cataltfont   = false; // makes categories use a different font to make them stick out
bool  flag_use_liveconfig   = false; // config will be written to everytime the menu is closed (#if CONFIG)
bool  flag_draw_FPS         = false; // draw FPS counter bool
bool  flag_draw_MEM         = false; // draw memory usage (main free)
bool  flag_draw_DEBUG       = false; // draw Debug monitor bool
bool  flag_draw_DBGVALS     = false; // draw Debug values bool
bool  flag_draw_COORDS      = false; // draw player coordinates bool
bool  flag_draw_SPEEDO      = false; // draw speedometer and gear monitor bool
bool  flag_draw_welcomsg    = false; // lets the welcome message appear after spawning the first time
bool  flag_draw_memwarn     = false; // displays a low memory warning message when running low
uint8 flag_customusic       = 0;     // number of custom tracks found for custom music cheat
bool  flag_hudwashidden     = false; // keeps track of previously hidden HUD (for re-enabling if necessary)
bool  flag_mapwashidden     = false; // keeps track of previously hidden MAP (for re-enabling if necessary)
bool  flag_neverfalloffbike = false; // never fall of bike status


/// color definitions
CRGBA COLOR_TEMP;
static const CRGBA COLOR_TEXT         = WHITE;
static const CRGBA COLOR_CURSOR       = COLOR32(0xFF5C00A2 - 0x77000000); // add alpha
static const CRGBA COLOR_TITLE        = WHITE;
static const CRGBA COLOR_CATEGORY     = WHITE;

#if DEBUG
// static const CRGBA COLOR_DEBUG        = RED;
#endif

static const CRGBA COLOR_VALUE        = CHDVC_GREEN;
static const CRGBA COLOR_CHEAT_ON     = CHDVC_YELLOW;
static       CRGBA COLOR_CHEAT_OFF    = COLOR32(0); // set later because different for LCS/VCS
static const CRGBA COLOR_BACKGROUND   = ALPHABLACK;
static const CRGBA COLOR_SCROLLBAR    = COLOR32(0xFF5C00A2 - 0x33000000); // add alpha
static const CRGBA COLOR_FREECAM      = ORANGERED;
static const CRGBA COLOR_USERCHEATS   = DARKGREEN;

#if SAVEDITOR
// static const CRGBA COLOR_SAVEDITOR    = VIOLET;
#endif


#if HEXEDITOR
static const CRGBA COLOR_HEX          = CHDVC_AZURE;
static const CRGBA COLOR_HEX_MARKER   = COLOR_CURSOR; // add alpha
#endif

#if EDITORS
static const CRGBA COLOR_EDITOR       = GREEN;
#endif

static const CRGBA COLOR_FILES        = LIGHTBLUE;
static const CRGBA COLOR_UIBORDER     = BLACK;
static const CRGBA COLOR_UIBACKGROUND = ALPHABLACK;

extern uaddr gp_;


/// textscales (initial values)
float SIZE_SMALL  = 1.00f;
float SIZE_NORMAL = 1.00f;
float SIZE_BIG    = 1.00f;
float SIZE_HUGE   = 1.00f;
float SIZE_HEXEDIT= 1.00f;

static STMOD_HANDLER previous;

u8char buffer[256];

bool category_index[CAT_COUNTER] = {[0 ... CAT_COUNTER-1] = true}; // true = visible/expanded/enabled (init by module_start)

uaddr hex_adr = 0; // mem address for HexEditor

/// some externs
extern uaddr pplayer;
extern uaddr pcar;
extern uaddr pobj;
extern bool multiplayer;
extern u8char speed[];
extern u8char gear[];
extern u8str lcs_garagenames[];
extern u8str vcs_garagenames[];
extern uint16 pcar_id;
extern float fps;
extern float fps_deltaTime;
extern usize memory_main_free;
extern const u8str weather_lcs[];
extern const u8str weather_vcs[];

/// main menu //////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

const CDRMenuItem main_menu[] = {

  /// char *path                        cat           type               LC      VC      SP      MP     conf_id  def_stat  void *value        commands                                                desc

  // // DEBUG // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // //

  #if DEBUG
  {"Debug Monitor:"                    , CAT_DEBUG   , MENU_VALSWITCH   , true  , true  , true  , true  , 0x1F00 , OFF , debug_monitor         , NULL                                                                                                                                                                         , NULL },
  {"Display vars"                      , CAT_DEBUG   , MENU_SWITCH      , true  , true  , true  , true  , 0x1F01 , OFF , debug_vars            , NULL                                                                                                                                                                         , NULL },
  #if LANG
  {"Update Language Strings"           , CAT_DEBUG   , MENU_FUNCTION    , true  , true  , true  , true  , 0x1F02 , -1  , update_lang_strings   , ICMDS( ICMDCFG(InteractItem, "Reset") )                                                                                                                                      , "Update Menu Language" },
  #endif
  {"- - - - - - - - - - - - - - - - -" , CAT_DEBUG   , MENU_DUMMY       , true  , true  , true  , true  , 0      , -1  , NULL                  , NULL                                                                                                                                                                         , NULL },
  {""                                  , CAT_DEBUG   , MENU_DUMMY       , true  , true  , true  , true  , 0      , -1  , NULL                  , NULL                                                                                                                                                                         , NULL },
  #endif


  // // WORK IN PROGRESS // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // //

  #if PREVIEW
  {"Wave height:"                      , CAT_WIP     , MENU_VALSWITCH   , true  , true  , true  , true  , 0x1A4A , OFF , world_waveheight      , ICMDS( ICMDCFG(InteractItem, "Enable/Disable Cheat"), ICMD(INPUT_LEFT_RIGHT, "Adjust height") )                                                                              , "Adjust the oceans wave height." },
  {"Police Heli:"                      , CAT_WIP     , MENU_VALUE       , true  , true  , true  , true  , 0x1F63 , OFF , policechaseheli       , ICMDS( ICMDCFG(InteractItem, "Enable/Disable Cheat"), ICMD(INPUT_LEFT_RIGHT, "Adjust") )                                                                                     , NULL },
  {""                                  , CAT_WIP     , MENU_DUMMY       , true  , true  , true  , true  , 0      , -1  , NULL                  , NULL                                                                                                                                                                         , NULL },
  {"test_func()"                       , CAT_WIP     , MENU_FUNCTION    , true  , true  , true  , true  , 0      , -1  , menu_test_func        , ICMDS( ICMDCFG(InteractItem, "Execute") )                                                                                                                                    , NULL },
  {"test_switch()"                     , CAT_WIP     , MENU_SWITCH      , true  , true  , true  , true  , 0      , -1  , test_switch           , ICMDS( ICMDCFG(InteractItem, "Enable/Disable Cheat") )                                                                                                                       , NULL },
  {""                                  , CAT_WIP     , MENU_DUMMY       , true  , true  , true  , true  , 0      , -1  , NULL                  , NULL                                                                                                                                                                         , NULL },
  {"Hex Editor"                        , CAT_ALIAS   , MENU_CDR_HEX     , true  , true  , true  , true  , 0      , -1  , hexeditor             , ICMDS( ICMDCFG(InteractItem, "Open HexEditor") )                                                                                                                             , NULL },
  {"User Cheats"                       , CAT_WIP     , MENU_CDR_USER    , true  , true  , true  , true  , 0      , -1  , user_cheats           , NULL                                                                                                                                                                         , NULL },
  {"User Scripts"                      , CAT_WIP     , MENU_CDR_USCM    , true  , true  , true  , true  , 0      , -1  , user_scripts          , NULL                                                                                                                                                                         , NULL },
  {"Start Mission: "                   , CAT_WIP     , MENU_VALUE       , true  , true  , true  , false , 0x1EF4 , -1  , mission_select        , ICMDS( ICMDCFG(InteractItem, "Start Mission") )                                                                                                                              , NULL },
  {"- - - - - - - - - - - - - - - - -" , CAT_WIP     , MENU_DUMMY       , true  , true  , true  , true  , 0      , -1  , NULL                  , NULL                                                                                                                                                                         , NULL },
  {""                                  , CAT_WIP     , MENU_DUMMY       , true  , true  , true  , true  , 0      , -1  , NULL                  , NULL                                                                                                                                                                         , NULL },
  #endif

  // // ALIAS // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // //
  {"Infinite Health & Armor"           , CAT_ALIAS   , MENU_SWITCH      , true  , true  , true  , true  , 0      , -1  , godmode               , ICMDS( ICMDCFG(InteractItem, "Enable/Disable Cheat") )                                                                                                                       , "You are immune to explosions, gunshots, fall damage, fire etc.." },
  {"Wanted Level:"                     , CAT_ALIAS   , MENU_VALSWITCH   , true  , true  , true  , false , 0      , -1  , wanted_level          , ICMDS( ICMDCFG(InteractItem, "Enable/Disable Cheat"), ICMDCFG(RunAlternativeItemFunction, "Set current level as max") )                                                      , "Adjust your Wanted Level, lock it and set the Maximum Level possible." },
  {"Time:"                             , CAT_ALIAS   , MENU_VALSWITCH   , true  , true  , true  , true  , 0      , -1  , world_time            , ICMDS( ICMDCFG(InteractItem, "Freeze/Unfreeze time"), ICMD(INPUT_LEFT_RIGHT, "Adjust hour") )                                                                                , "Adjust the Worlds time and freeze it completely." },
  {"Weather:"                          , CAT_ALIAS   , MENU_VALSWITCH   , true  , true  , true  , true  , 0      , -1  , world_weather         , ICMDS( ICMDCFG(InteractItem, "Lock/Unlock weather"), ICMD(INPUT_LEFT_RIGHT, "Select weather") )                                                                              , "Adjust and lock the Weather so it won't ever change again." },
  {"Vehicle Spawner:"                  , CAT_ALIAS   , MENU_VALUE       , true  , true  , true  , false , 0      , -1  , vehicle_spawner       , ICMDS( ICMDCFG(InteractItem, "Spawn Vehicle"), ICMDCFG(RunAlternativeItemFunction, "Spawn and Enter Vehicle"), ICMD(INPUT_LEFT_RIGHT, "Adjust") )                            , "Spawns selected Vehicle in front of you." },
  {"Teleport:"                         , CAT_ALIAS   , MENU_VALUE       , true  , true  , true  , true  , 0      , -1  , teleporter            , ICMDS( ICMDCFG(InteractItem, "Teleport to location"), ICMD(INPUT_LEFT_RIGHT, "Select Location") )                                                                            , "Teleport yourself to a preset location on the map." },
  {"Hover Bike & Car"                  , CAT_ALIAS   , MENU_SWITCH      , true  , true  , true  , true  , 0      , -1  , hover_vehicle         , ICMDS( ICMDCFG(InteractItem, "Enable/Disable Cheat") )                                                                                                                       , "Your vehicle hovers and can fly like a hovercraft." },
  {"Button Up:"                        , CAT_ALIAS   , MENU_VALSWITCH   , true  , true  , true  , false , 0      , -1  , up_button             , ICMDS( ICMDCFG(InteractItem, "Enable/Disable Cheat"), ICMD(INPUT_LEFT_RIGHT, "Adjust option") )                                                                              , "Select a Cheat to quick toggle via button when in-game!" },
  {"Button Down:"                      , CAT_ALIAS   , MENU_VALSWITCH   , true  , true  , true  , false , 0      , -1  , down_button           , ICMDS( ICMDCFG(InteractItem, "Enable/Disable Cheat"), ICMD(INPUT_LEFT_RIGHT, "Adjust option") )                                                                              , "Select a Cheat to quick toggle via button when in-game!" },
  {""                                  , CAT_ALIAS   , MENU_DUMMY       , true  , true  , true  , true  , 0      , -1  , NULL                  , NULL                                                                                                                                                                         , NULL },

  // // CHEATS // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // //

  {"Player"                            , CAT_PLAYER  , MENU_CATEGORY    , true  , true  , true  , true  , 0x245F , OFF , category_toggle       , ICMDS( ICMDCFG(InteractItem, "Show/Hide Category") )                                                                                                                         , "" },
  {"Infinite Health & Armor"           , CAT_PLAYER  , MENU_SWITCH      , true  , true  , true  , true  , 0x1A93 , OFF , godmode               , ICMDS( ICMDCFG(InteractItem, "Enable/Disable Cheat") )                                                                                                                       , "You are immune to explosions, gunshots, fall damage, fire etc.." },
  {"Unlimited Ammo & No reloading"     , CAT_PLAYER  , MENU_SWITCH      , true  , true  , true  , true  , 0x18AB , OFF , unlimited_ammo        , ICMDS( ICMDCFG(InteractItem, "Enable/Disable Cheat") )                                                                                                                       , "All your Weapons have unlimited ammunition and no reloading needed." },
  {"Unlimited sprinting"               , CAT_PLAYER  , MENU_VALSWITCH   , true  , true  , true  , false , 0x11E0 , OFF , unlimited_sprinting   , ICMDS( ICMDCFG(InteractItem, "Enable/Disable Cheat"), ICMDCFG(RunAlternativeItemFunction, "Lock Setting") )                                                                  , "You are never getting tired from sprinting ever again." },
  {"Unlimited swimming"                , CAT_PLAYER  , MENU_VALSWITCH   , false , true  , true  , false , 0x11E1 , OFF , unlimited_swimming    , ICMDS( ICMDCFG(InteractItem, "Enable/Disable Cheat"), ICMDCFG(RunAlternativeItemFunction, "Lock Setting") )                                                                  , "You are never getting tired from swimming ever again." },
  {"Fireproof"                         , CAT_PLAYER  , MENU_VALSWITCH   , true  , true  , true  , false , 0x11E2 , OFF , fireproof_cheat       , ICMDS( ICMDCFG(InteractItem, "Enable/Disable Cheat"), ICMDCFG(RunAlternativeItemFunction, "Lock Setting") )                                                                  , "Be one with fire." },
  {"Walking Speed:"                    , CAT_PLAYER  , MENU_VALSWITCH   , true  , true  , true  , false , 0x192C , OFF , walking_speed         , ICMDS( ICMDCFG(InteractItem, "Enable/Disable Cheat"), ICMDCFG(DisableItem, "Disable and reset") )                                                                            , "Adjust your speed of walking, sprinting etc" },
  {"Invisible"                         , CAT_PLAYER  , MENU_SWITCH      , true  , true  , true  , false , 0x1D18 , OFF , invisible             , ICMDS( ICMDCFG(InteractItem, "Enable/Disable Cheat") )                                                                                                                       , "You are invisible but can still be attacked." },
  {"Ignored by everyone"               , CAT_PLAYER  , MENU_SWITCH      , true  , true  , true  , false , 0x155A , OFF , ignored               , ICMDS( ICMDCFG(InteractItem, "Enable/Disable Cheat") )                                                                                                                       , "Everyone including police and mission enemys will ignore you." },
  {"Wanted Level:"                     , CAT_PLAYER  , MENU_VALSWITCH   , true  , true  , true  , false , 0x19DF , OFF , wanted_level          , ICMDS( ICMDCFG(InteractItem, "Enable/Disable Cheat"), ICMDCFG(RunAlternativeItemFunction, "Set current level as max") )                                                      , "Adjust your Wanted Level, lock it and set the Maximum Level possible." },
  {"Heavy Player"                      , CAT_PLAYER  , MENU_SWITCH      , true  , true  , true  , false , 0x1F3B , OFF , heavy_player          , ICMDS( ICMDCFG(InteractItem, "Enable/Disable Cheat") )                                                                                                                       , "You can push cars by running against them but are to heavy to jump!" },
  {"Aim of Death"                      , CAT_PLAYER  , MENU_SWITCH      , true  , true  , true  , false , 0x1BBC , OFF , aim_of_death          , ICMDS( ICMDCFG(InteractItem, "Enable/Disable Cheat") )                                                                                                                       , "Aiming down at a target will instantly kill it." },
  {"Warp out of Water automatically"   , CAT_PLAYER  , MENU_SWITCH      , true  , true  , true  , true  , 0x1A48 , OFF , warp_out_water        , ICMDS( ICMDCFG(InteractItem, "Enable/Disable Cheat") )                                                                                                                       , "If you fall into the ocean you will be teleported out automatically." },
  {"Model:"                            , CAT_PLAYER  , MENU_VALUE       , true  , true  , true  , false , 0x1C87 , OFF , player_model          , ICMDS( ICMDCFG(InteractItem, "Change now"), ICMD(INPUT_LEFT_RIGHT, "Select model") )                                                                                         , "Change the actor skin / model. Beware: May break the game!" },
  {"Maximum Health:"                   , CAT_PLAYER  , MENU_VALUE       , true  , true  , true  , false , 0x1D7D , -1  , max_health            , ICMDS( ICMD(INPUT_LEFT_RIGHT, "Adjust multiplier") )                                                                                                                         , "Adjust the Multiplier value giving extra health! ('Health Plus')" },
  {"Maximum Armor:"                    , CAT_PLAYER  , MENU_VALUE       , true  , true  , true  , false , 0x178E , -1  , max_armor             , ICMDS( ICMD(INPUT_LEFT_RIGHT, "Adjust multiplier") )                                                                                                                         , "Adjust the Multiplier value giving extra armor! ('Armor Plus')" },
  {"Power Jump"                        , CAT_PLAYER  , MENU_SWITCH      , true  , true  , true  , true  , 0x1E4A , OFF , powerjump             , ICMDS( ICMDCFG(InteractItem, "Enable/Disable Cheat") )                                                                                                                       , "Hold the jumping key to jump as high as you want." }, // "Super Jump" in VCS
  {"Untouchable"                       , CAT_PLAYER  , MENU_SWITCH      , true  , true  , true  , true  , 0x15D3 , OFF , untouchable           , ICMDS( ICMDCFG(InteractItem, "Enable/Disable Cheat") )                                                                                                                       , "Vehicles and pedestrians wont be able to get near you and will be pushed back." },
  #if SWIM
  {"Swimming"                          , CAT_PLAYER  , MENU_SWITCH      , true  , false , true  , true  , 0x173E , OFF , fake_swimming         , ICMDS( ICMDCFG(InteractItem, "Enable/Disable Cheat") )                                                                                                                       , "You finally learned to swim! No more drowning. Experimental though!" },
  #endif
  {""                                  , CAT_PLAYER  , MENU_DUMMY       , true  , true  , true  , true  , 0      , -1  , NULL                  , NULL                                                                                                                                                                         , NULL },

  {"Current Vehicle"                   , CAT_VEHICL  , MENU_CATEGORY    , true  , true  , true  , true  , 0x258B , OFF , category_toggle       , ICMDS( ICMDCFG(InteractItem, "Show/Hide Category") )                                                                                                                         , "" },
  {"Hover Bike & Car"                  , CAT_VEHICL  , MENU_SWITCH      , true  , true  , true  , true  , 0x1A4C , OFF , hover_vehicle         , ICMDS( ICMDCFG(InteractItem, "Enable/Disable Cheat") )                                                                                                                       , "Your vehicle hovers and can fly like a hovercraft." },
  {"Indestructible Vehicle"            , CAT_VEHICL  , MENU_SWITCH      , true  , true  , true  , true  , 0x1F53 , OFF , indestr_vehicle       , ICMDS( ICMDCFG(InteractItem, "Enable/Disable Cheat") )                                                                                                                       , "Your vehicle is immune to explosions, gunshots, fire etc.." },
  {"Lock Doors when inside"            , CAT_VEHICL  , MENU_SWITCH      , true  , true  , true  , true  , 0x14AB , OFF , lockdoors             , ICMDS( ICMDCFG(InteractItem, "Enable/Disable Cheat") )                                                                                                                       , "As soon as you enter a vehicle with doors they will be locked." },
  {"Never fall off Bike"               , CAT_VEHICL  , MENU_SWITCH      , true  , true  , true  , true  , 0x188D , OFF , neverfalloffbike      , ICMDS( ICMDCFG(InteractItem, "Enable/Disable Cheat") )                                                                                                                       , "Never fall off your bike when rolling backwards or hitting objects." },
  {"Power Brake"                       , CAT_VEHICL  , MENU_SWITCH      , true  , true  , true  , true  , 0x1EBD , OFF , powerbrake            , ICMDS( ICMDCFG(InteractItem, "Enable/Disable Cheat") )                                                                                                                       , "Hitting the brakes will make your vehicle stop immediately." },
  {"Primary Color:"                    , CAT_VEHICL  , MENU_VALUE       , true  , true  , true  , false , 0x15D1 , -1  , vehicle_base_color    , ICMDS( ICMDCFG(InteractItem, "Select Red/Green/Blue"), ICMD(INPUT_LEFT_RIGHT, "Adjust color value") )                                                                        , "Adjust your current vehicles primary color!" },
  {"Secondary Color:"                  , CAT_VEHICL  , MENU_VALUE       , true  , true  , true  , false , 0x19AC , -1  , vehicle_stripe_color  , ICMDS( ICMDCFG(InteractItem, "Select Red/Green/Blue"), ICMD(INPUT_LEFT_RIGHT, "Adjust color value") )                                                                        , "Adjust your current vehicles secondary color!" },
  {"Heavy Vehicle"                     , CAT_VEHICL  , MENU_SWITCH      , true  , true  , true  , true  , 0x18D4 , OFF , heavy_vehicle         , ICMDS( ICMDCFG(InteractItem, "Enable/Disable Cheat") )                                                                                                                       , "You can easily push other cars and world objects." },
  {"Automatic Flip Over"               , CAT_VEHICL  , MENU_SWITCH      , true  , true  , true  , true  , 0x1E07 , OFF , automaticflipover     , ICMDS( ICMDCFG(InteractItem, "Enable/Disable Cheat") )                                                                                                                       , "Never end up stuck on your roof ever again." },
  {"Drive on walls"                    , CAT_VEHICL  , MENU_SWITCH      , true  , true  , true  , true  , 0x165A , OFF , driveonwalls          , ICMDS( ICMDCFG(InteractItem, "Enable/Disable Cheat") )                                                                                                                       , "Drive on walls! Good luck, its tricky ;)" },
  {"N.O.S boost"                       , CAT_VEHICL  , MENU_SWITCH      , true  , true  , true  , true  , 0x19A9 , OFF , nitro                 , ICMDS( ICMDCFG(InteractItem, "Enable/Disable Cheat") )                                                                                                                       , "Press O to activate a 2 sec Nitro Boost for your vehicle." },
  #if PREVIEW
  {"Rocket boost:"                     , CAT_VEHICL  , MENU_VALUE       , true  , true  , true  , true  , 0x19A8 , OFF , rocketboost           , ICMDS( ICMD(INPUT_LEFT_RIGHT, "Adjust multiplier"), ICMDCFG(DisableItem, "Disable and reset"), ICMDCFG(RunAlternativeItemFunction, "Disable Air Check (EXPERIMENTAL)") )     , "Continuous additional boost to your vehicle forward speed." },
  #else
  {"Rocket boost:"                     , CAT_VEHICL  , MENU_VALUE       , true  , true  , true  , true  , 0x19A8 , OFF , rocketboost           , ICMDS( ICMD(INPUT_LEFT_RIGHT, "Adjust multiplier"), ICMDCFG(DisableItem, "Disable and reset") )                                                                              , "Continuous additional boost to your vehicle forward speed." },
  #endif
  {"Behave like Tank"                  , CAT_VEHICL  , MENU_SWITCH      , true  , true  , true  , false , 0x1489 , OFF , tank                  , ICMDS( ICMDCFG(InteractItem, "Enable/Disable Cheat"), ICMDCFG(RunAlternativeItemFunction, "Toggle explode on touch") )                                                       , "Press O to fire cannon and make vehicles explode when run into!" },
  {"Warp out of Water automatically"   , CAT_VEHICL  , MENU_SWITCH      , true  , true  , true  , true  , 0x1A49 , OFF , warp_out_water_veh    , ICMDS( ICMDCFG(InteractItem, "Enable/Disable Cheat") )                                                                                                                       , "If you fall into the ocean you will be teleported out automatically." },
  {"Cars drive on Water"               , CAT_VEHICL  , MENU_SWITCH      , true  , true  , true  , false , 0x15F7 , OFF , driveonwater          , ICMDS( ICMDCFG(InteractItem, "Enable/Disable Cheat") )                                                                                                                       , "Your car can drive on water." },
  {""                                  , CAT_VEHICL  , MENU_DUMMY       , true  , true  , true  , true  , 0      , -1  , NULL                  , NULL                                                                                                                                                                         , NULL },

  {"Teleporting"                       , CAT_TELEP   , MENU_CATEGORY    , true  , true  , true  , true  , 0x2B73 , OFF , category_toggle       , ICMDS( ICMDCFG(InteractItem, "Show/Hide Category") )                                                                                                                         , "" },
  {"Teleport:"                         , CAT_TELEP   , MENU_VALUE       , true  , true  , true  , true  , 0x18FA , OFF , teleporter            , ICMDS( ICMDCFG(InteractItem, "Teleport to location"), ICMD(INPUT_LEFT_RIGHT, "Select Location") )                                                                            , "Teleport yourself to a preset location on the map." },
  {"Teleport near marker"              , CAT_TELEP   , MENU_FUNCTION    , true  , true  , true  , false , 0x1647 , -1  , menu_teleport_marker  , ICMDS( ICMDCFG(InteractItem, "Teleport") )                                                                                                                                   , "Teleport near the custom marker" },
  {"Step Through Wall"                 , CAT_TELEP   , MENU_FUNCTION    , true  , true  , true  , true  , 0x195A , -1  , stepthroughwall       , ICMDS( ICMDCFG(InteractItem, "Teleport one step forward") )                                                                                                                  , "With this you can easily step through walls get inside buildings etc" },
  {""                                  , CAT_TELEP   , MENU_DUMMY       , true  , true  , true  , true  , 0      , -1  , NULL                  , NULL                                                                                                                                                                         , NULL },

  {"Vehicles"                          , CAT_TRFFIC  , MENU_CATEGORY    , true  , true  , true  , true  , 0x215F , OFF , category_toggle       , ICMDS( ICMDCFG(InteractItem, "Show/Hide Category") )                                                                                                                         , "" },
  {"Disable Traffic"                   , CAT_TRFFIC  , MENU_SWITCH      , true  , true  , true  , false , 0x198C , OFF , traffic_density       , ICMDS( ICMDCFG(InteractItem, "Enable/Disable Cheat") )                                                                                                                       , "Completely disable the worlds traffic! (Parked vehicles still appear)" },
  {"Freeze Traffic"                    , CAT_TRFFIC  , MENU_SWITCH      , true  , true  , true  , false , 0x17EC , OFF , traffic_freeze        , ICMDS( ICMDCFG(InteractItem, "Enable/Disable Cheat") )                                                                                                                       , "Completely freeze the worlds vehicles except your own!" },
  {"Touch Vehicle to:"                 , CAT_TRFFIC  , MENU_VALSWITCH   , true  , true  , true  , true  , 0x1EC4 , OFF , touch_vehicle         , ICMDS( ICMDCFG(InteractItem, "Enable/Disable Cheat"), ICMD(INPUT_LEFT_RIGHT, "Adjust option") )                                                                              , "Decide what should happen with a vehicle as soon as you touch." },
  {"Default RadioStation:"             , CAT_TRFFIC  , MENU_VALSWITCH   , true  , true  , true  , true  , 0x1B98 , OFF , traffic_radiostation  , ICMDS( ICMDCFG(InteractItem, "Enable/Disable Cheat"), ICMD(INPUT_LEFT_RIGHT, "Select Station") )                                                                             , "Select a Radio Station that will be played when entering a vehicle." },
  {"BMX Jump Height:"                  , CAT_TRFFIC  , MENU_VALUE       , false , true  , true  , true  , 0x1BDE , OFF , bmxjumpheight         , ICMDS( ICMDCFG(InteractItem, "Enable/Disable Cheat"), ICMD(INPUT_LEFT_RIGHT, "Adjust multiplier") )                                                                          , "Adjust the BMXs jump height." },
  {""                                  , CAT_TRFFIC  , MENU_DUMMY       , true  , true  , true  , true  , 0      , -1  , NULL                  , NULL                                                                                                                                                                         , NULL },

  {"Pedestrians"                       , CAT_PEDS    , MENU_CATEGORY    , true  , true  , true  , true  , 0x28A4 , OFF , category_toggle       , ICMDS( ICMDCFG(InteractItem, "Show/Hide Category") )                                                                                                                         , "" },
  {"Disable Peds"                      , CAT_PEDS    , MENU_SWITCH      , true  , true  , true  , true  , 0x1770 , OFF , peds_density          , ICMDS( ICMDCFG(InteractItem, "Enable/Disable Cheat") )                                                                                                                       , "Completely disable Pedestrians! (special ones might still appear)" },
  {"Freeze Peds"                       , CAT_PEDS    , MENU_SWITCH      , true  , true  , true  , false , 0x191C , OFF , peds_freeze           , ICMDS( ICMDCFG(InteractItem, "Enable/Disable Cheat") )                                                                                                                       , "Freeze Pedestrians current positions in the world." },
  {"Touch Ped to:"                     , CAT_PEDS    , MENU_VALSWITCH   , true  , true  , true  , false , 0x14BA , OFF , touch_pedestrian      , ICMDS( ICMDCFG(InteractItem, "Enable/Disable Cheat"), ICMD(INPUT_LEFT_RIGHT, "Adjust option") )                                                                              , "Decide what should happen with a Ped as soon as you touch it." },
  {"Kill everyone aiming at you"       , CAT_PEDS    , MENU_SWITCH      , true  , true  , true  , true  , 0x1611 , OFF , peds_killaiming       , ICMDS( ICMDCFG(InteractItem, "Enable/Disable Cheat") )                                                                                                                       , "Everyone aiming at you will be killed instantly!" },
  {"Ped Walking Speed:"                , CAT_PEDS    , MENU_VALSWITCH   , true  , true  , true  , false , 0x191A , OFF , pedwalking_speed      , ICMDS( ICMDCFG(InteractItem, "Enable/Disable Cheat"), ICMDCFG(DisableItem, "Disable and reset") )                                                                            , "Adjust the Pedestrians walking and sprinting speed." },
  {""                                  , CAT_PEDS    , MENU_DUMMY       , true  , true  , true  , true  , 0      , -1  , NULL                  , NULL                                                                                                                                                                         , NULL },

  {"Missions"                          , CAT_MISSON  , MENU_CATEGORY    , true  , true  , true  , false , 0x235B , OFF , category_toggle       , ICMDS( ICMDCFG(InteractItem, "Show/Hide Category") )                                                                                                                         , "" },
  {"Mission Selector"                  , CAT_MISSON  , MENU_FUNCTION    , true  , true  , true  , false , 0x1F98 , -1  , menu_mission_selector , ICMDS( ICMDCFG(InteractItem, "Open Menu") )                                                                                                                                  , "Use the build-in level-skip menu to start missions." },
  {"Force OnMission bool:"             , CAT_MISSON  , MENU_VALSWITCH   , true  , true  , true  , false , 0x17B5 , OFF , onmission             , ICMDS( ICMDCFG(InteractItem, "Enable/Disable Cheat"), ICMD(INPUT_LEFT_RIGHT, "Adjust option") )                                                                              , "Control OnMission check. Handle with care!" },
  {"Freeze Mission Timers"             , CAT_MISSON  , MENU_SWITCH      , true  , true  , true  , false , 0x16EE , OFF , freeze_timers         , ICMDS( ICMDCFG(InteractItem, "Enable/Disable Cheat") )                                                                                                                       , "Freeze side missions on screen timers." },
  {"Kill / destroy all targets"        , CAT_MISSON  , MENU_FUNCTION    , true  , true  , true  , false , 0x18BC , -1  , menu_kill_all_targets , ICMDS( ICMDCFG(InteractItem, "Execute Order 66") )                                                                                                                           , "Kill all Targets marked red!" },
  {"Freeze all targets"                , CAT_MISSON  , MENU_FUNCTION    , true  , true  , true  , false , 0x1C56 , -1  , menu_freeze_all_targets,ICMDS( ICMDCFG(InteractItem, "Freeze Targets") )                                                                                                                            , "Freeze all Targets marked red!" },
  {"Teleport to next Objective"        , CAT_MISSON  , MENU_VALUE       , true  , true  , true  , false , 0x1762 , -1  , teleport_next         , ICMDS( ICMDCFG(InteractItem, "Teleport") )                                                                                                                                   , "Teleport to next marked destination, target or object" },
  {"Teleport to next Mission"          , CAT_MISSON  , MENU_FUNCTION    , true  , true  , true  , false , 0x1799 , -1  , menu_teleport_mission , ICMDS( ICMDCFG(InteractItem, "Teleport") )                                                                                                                                   , "Teleport to next Story-Mission marker." },
  {""                                  , CAT_MISSON  , MENU_DUMMY       , true  , true  , true  , true  , 0      , -1  , NULL                  , NULL                                                                                                                                                                         , NULL },

  {"Map"                               , CAT_MAP     , MENU_CATEGORY    , true  , true  , true  , false , 0x2A11 , OFF , category_toggle       , ICMDS( ICMDCFG(InteractItem, "Show/Hide Category") )                                                                                                                         , "" },
  {"Mark on Map:"                      , CAT_MAP     , MENU_VALSWITCH   , true  , true  , true  , false , 0x165F , OFF , markonmap             , ICMDS( ICMDCFG(InteractItem, "Enable/Disable Cheat"), ICMDCFG(RunAlternativeItemFunction, "Cycle options") )                                                                 , "Select what should be displayed on the map and radar." },
  {""                                  , CAT_MAP     , MENU_DUMMY       , true  , true  , true  , true  , 0      , -1  , NULL                  , NULL                                                                                                                                                                         , NULL },

  {"Camera"                            , CAT_CAMERA  , MENU_CATEGORY    , true  , true  , true  , true  , 0x254B , OFF , category_toggle       , ICMDS( ICMDCFG(InteractItem, "Show/Hide Category") )                                                                                                                         , "" },
  {"Classic TopDown view"              , CAT_CAMERA  , MENU_SWITCH      , true  , true  , true  , true  , 0x1458 , OFF , camera_topdown        , ICMDS( ICMDCFG(InteractItem, "Enable/Disable Cheat") )                                                                                                                       , "Experience the classic top-down camera angle!" },
  {"Always Centered behind Vehicle"    , CAT_CAMERA  , MENU_SWITCH      , true  , true  , true  , true  , 0x1A3C , OFF , camera_centered       , ICMDS( ICMDCFG(InteractItem, "Enable/Disable Cheat") )                                                                                                                       , "The camera will always be centered behind a vehicle." },
  {"FOV:"                              , CAT_CAMERA  , MENU_VALSWITCH   , true  , true  , true  , true  , 0x1DC7 , OFF , fieldofview           , ICMDS( ICMDCFG(InteractItem, "Enable/Disable Cheat"), ICMDCFG(DisableItem, "Disable and reset") )                                                                            , "Adjust the Field of View for a better viewing angle." },
  {""                                  , CAT_CAMERA  , MENU_DUMMY       , true  , true  , true  , true  , 0      , -1  , NULL                  , NULL                                                                                                                                                                         , NULL },

  {"Button Cheats"                     , CAT_STCKCHT , MENU_CATEGORY    , true  , true  , true  , false , 0x2E5F , OFF , category_toggle       , ICMDS( ICMDCFG(InteractItem, "Show/Hide Category") )                                                                                                                         , "" },
  {"Give Health"                       , CAT_STCKCHT , MENU_FUNCTION    , true  , true  , true  , false , 0x19CA , -1  , menu_bttncht_givehealth   , ICMDS( ICMDCFG(InteractItem, "Trigger Stock Cheat") )                                                                                                                    , "" },
  {"Give Armor"                        , CAT_STCKCHT , MENU_FUNCTION    , true  , true  , true  , false , 0x1874 , -1  , menu_bttncht_givearmor    , ICMDS( ICMDCFG(InteractItem, "Trigger Stock Cheat") )                                                                                                                    , "" },
  {"Give 250k Dollars"                 , CAT_STCKCHT , MENU_FUNCTION    , true  , true  , true  , false , 0x198F , -1  , menu_bttncht_givemoney    , ICMDS( ICMDCFG(InteractItem, "Trigger Stock Cheat") )                                                                                                                    , "" },
  {"Weaponset 1"                       , CAT_STCKCHT , MENU_FUNCTION    , true  , true  , true  , false , 0x1AC1 , -1  , menu_bttncht_weaponset1   , ICMDS( ICMDCFG(InteractItem, "Trigger Stock Cheat") )                                                                                                                    , "" },
  {"Weaponset 2"                       , CAT_STCKCHT , MENU_FUNCTION    , true  , true  , true  , false , 0x16AC , -1  , menu_bttncht_weaponset2   , ICMDS( ICMDCFG(InteractItem, "Trigger Stock Cheat") )                                                                                                                    , "" },
  {"Weaponset 3"                       , CAT_STCKCHT , MENU_FUNCTION    , true  , true  , true  , false , 0x17EB , -1  , menu_bttncht_weaponset3   , ICMDS( ICMDCFG(InteractItem, "Trigger Stock Cheat") )                                                                                                                    , "" },
  {"Spawn Rhino"                       , CAT_STCKCHT , MENU_FUNCTION    , true  , true  , true  , false , 0x122B , -1  , menu_bttncht_spawnrhino   , ICMDS( ICMDCFG(InteractItem, "Trigger Stock Cheat") )                                                                                                                    , "" },
  {"Cars drive on Water"               , CAT_STCKCHT , MENU_FUNCTION    , true  , false , true  , false , 0x187A , -1  , menu_bttncht_carsonwater  , ICMDS( ICMDCFG(InteractItem, "Trigger Stock Cheat") )                                                                                                                    , "" },
  {"Blow up all nearby Vehicles"       , CAT_STCKCHT , MENU_FUNCTION    , true  , true  , true  , false , 0x138D , -1  , menu_bttncht_blowupcars   , ICMDS( ICMDCFG(InteractItem, "Trigger Stock Cheat") )                                                                                                                    , "" },
  {"Change Player Model to:"           , CAT_STCKCHT , MENU_VALUE       , true  , false , true  , false , 0x1D45 , OFF , bttncht_randomplayer      , ICMDS( ICMDCFG(InteractItem, "Trigger Stock Cheat"), ICMD(INPUT_LEFT_RIGHT, "Adjust model") )                                                                            , "" },
  {"Perfect Traction & Jumping"        , CAT_STCKCHT , MENU_FUNCTION    , true  , true  , true  , false , 0x1654 , -1  , menu_bttncht_perftraction , ICMDS( ICMDCFG(InteractItem, "Trigger Stock Cheat") )                                                                                                                    , "" },
  {"Unlock 100% Multiplayer"           , CAT_STCKCHT , MENU_FUNCTION    , true  , true  , true  , false , 0x1D80 , -1  , menu_bttncht_unlockmult100, ICMDS( ICMDCFG(InteractItem, "Trigger Stock Cheat") )                                                                                                                    , "" },
  {"Bubble Heads"                      , CAT_STCKCHT , MENU_FUNCTION    , true  , false , true  , false , 0x146A , -1  , menu_bttncht_bubblehead   , ICMDS( ICMDCFG(InteractItem, "Trigger Stock Cheat") )                                                                                                                    , "" },
  {"Play Credits"                      , CAT_STCKCHT , MENU_FUNCTION    , true  , false , true  , false , 0x187C , -1  , menu_bttncht_playcredits  , ICMDS( ICMDCFG(InteractItem, "Trigger Stock Cheat") )                                                                                                                    , "" },
  {"Peds have Weapons"                 , CAT_STCKCHT , MENU_FUNCTION    , true  , true  , true  , false , 0x195C , -1  , menu_bttncht_pedsweapons  , ICMDS( ICMDCFG(InteractItem, "Trigger Stock Cheat") )                                                                                                                    , "" },
  {"Peds attack you"                   , CAT_STCKCHT , MENU_FUNCTION    , true  , true  , true  , false , 0x135C , -1  , menu_bttncht_pedsattack   , ICMDS( ICMDCFG(InteractItem, "Trigger Stock Cheat") )                                                                                                                    , "" },
  {"Peds Riot"                         , CAT_STCKCHT , MENU_FUNCTION    , true  , true  , true  , false , 0x1C71 , -1  , menu_bttncht_pedsriot     , ICMDS( ICMDCFG(InteractItem, "Trigger Stock Cheat") )                                                                                                                    , "" },
  {"Aggressive Drivers"                , CAT_STCKCHT , MENU_FUNCTION    , true  , true  , true  , false , 0x15F3 , -1  , menu_bttncht_agrodrivers  , ICMDS( ICMDCFG(InteractItem, "Trigger Stock Cheat") )                                                                                                                    , "" },
  {"Chrome Vehicles"                   , CAT_STCKCHT , MENU_FUNCTION    , true  , true  , true  , false , 0x1E4C , -1  , menu_bttncht_traffichrome , ICMDS( ICMDCFG(InteractItem, "Trigger Stock Cheat") )                                                                                                                    , "" },
  {""                                  , CAT_STCKCHT , MENU_DUMMY       , true  , true  , true  , true  , 0      , -1  , NULL                  , NULL                                                                                                                                                                         , NULL },

  {"World"                             , CAT_WORLD   , MENU_CATEGORY    , true  , true  , true  , true  , 0x280A , OFF , category_toggle       , ICMDS( ICMDCFG(InteractItem, "Show/Hide Category") )                                                                                                                         , "" },
  {"Time:"                             , CAT_WORLD   , MENU_VALSWITCH   , true  , true  , true  , true  , 0x18AC , OFF , world_time            , ICMDS( ICMDCFG(InteractItem, "Freeze/Unfreeze time"), ICMD(INPUT_LEFT_RIGHT, "Adjust hour") )                                                                                , "Adjust the Worlds time and freeze it completely." },
  {"Realtime Clock"                    , CAT_WORLD   , MENU_SWITCH      , true  , true  , true  , false , 0x19C1 , OFF , world_realtimeclock   , ICMDS( ICMDCFG(InteractItem, "Enable/Disable Cheat"), ICMDCFG(RunAlternativeItemFunction, "Sync with System time") )                                                         , "A day will last 24 real hours!" },
  {"Weather:"                          , CAT_WORLD   , MENU_VALSWITCH   , true  , true  , true  , true  , 0x1E2F , OFF , world_weather         , ICMDS( ICMDCFG(InteractItem, "Lock/Unlock weather"), ICMD(INPUT_LEFT_RIGHT, "Select weather") )                                                                              , "Adjust and lock the Weather so it won't ever change again." },
  {"Water Level:"                      , CAT_WORLD   , MENU_VALSWITCH   , true  , true  , true  , true  , 0x173A , OFF , world_waterlevel      , ICMDS( ICMDCFG(InteractItem, "Enable/Disable Cheat"), ICMD(INPUT_LEFT_RIGHT, "Adjust height") )                                                                              , "Adjust the oceans water level height." },
  {"Gravity:"                          , CAT_WORLD   , MENU_VALUE       , true  , true  , true  , true  , 0x115C , OFF , world_gravity         , ICMDS( ICMDCFG(InteractItem, "Reverse-button On/Off"), ICMD(INPUT_LEFT_RIGHT, "Adjust gravity") )                                                                            , "Adjust gravity intensity and hold 'UP' button in-game to reverse it!" },
  {"Touch Object to:"                  , CAT_WORLD   , MENU_VALSWITCH   , true  , true  , true  , false , 0x142B , OFF , touch_object          , ICMDS( ICMDCFG(InteractItem, "Enable/Disable Cheat"), ICMD(INPUT_LEFT_RIGHT, "Adjust option") )                                                                              , "Decide what should happen to a world object when touching it." },
  {"Staunton Bridge Lift is:"          , CAT_WORLD   , MENU_VALSWITCH   , true  , false , true  , true  , 0x18CA , OFF , world_liftcontrol     , ICMDS( ICMDCFG(InteractItem, "Force position"), ICMD(INPUT_LEFT_RIGHT, "Adjust option") )                                                                                    , "Change & force Staunton Bridge's Lift position to a selected position." },
  {""                                  , CAT_WORLD   , MENU_DUMMY       , true  , true  , true  , true  , 0      , -1  , NULL                  , NULL                                                                                                                                                                         , NULL },

  {"Miscellaneous"                     , CAT_MISC    , MENU_CATEGORY    , true  , true  , true  , true  , 0x2847 , OFF , category_toggle       , ICMDS( ICMDCFG(InteractItem, "Show/Hide Category") )                                                                                                                         , "" },
  {"Button Up:"                        , CAT_MISC    , MENU_VALSWITCH   , true  , true  , true  , false , 0x1620 , OFF , up_button             , ICMDS( ICMDCFG(InteractItem, "Enable/Disable Cheat"), ICMD(INPUT_LEFT_RIGHT, "Adjust option") )                                                                              , "Select a Cheat to quick toggle via button when in-game!" },
  {"Button Down:"                      , CAT_MISC    , MENU_VALSWITCH   , true  , true  , true  , false , 0x176A , OFF , down_button           , ICMDS( ICMDCFG(InteractItem, "Enable/Disable Cheat"), ICMD(INPUT_LEFT_RIGHT, "Adjust option") )                                                                              , "Select a Cheat to quick toggle via button when in-game!" },
  {"Pickup Spawner:"                   , CAT_MISC    , MENU_VALUE       , true  , true  , true  , false , 0x1501 , OFF , pickup_spawner        , ICMDS( ICMDCFG(InteractItem, "Create one-time pickup"), ICMDCFG(RunAlternativeItemFunction, "Create reappearing") )                                                          , "Spawns selected Pickup in front of you." },
  {"Vehicle Spawner:"                  , CAT_MISC    , MENU_VALUE       , true  , true  , true  , false , 0x18FF , OFF , vehicle_spawner       , ICMDS( ICMDCFG(InteractItem, "Spawn Vehicle"), ICMDCFG(RunAlternativeItemFunction, "Spawn and Enter Vehicle"), ICMD(INPUT_LEFT_RIGHT, "Adjust") )                            , "Spawns selected Vehicle in front of you." },
  {"Reset Button Cheats history"       , CAT_MISC    , MENU_VALUE       , true  , true  , true  , false , 0      , -1  , no_cheating_warning   , ICMDS( ICMDCFG(InteractItem, "Reset") )                                                                                                                                      , "Remove all evidence of stock Cheats ever being used. Safe saving!" },
  {"Vehicle Speedometer:"              , CAT_MISC    , MENU_VALSWITCH   , true  , true  , true  , true  , 0x1507 , OFF , speedometer_toggle    , ICMDS( ICMDCFG(InteractItem, "Toggle Speedometer"), ICMDCFG(RunAlternativeItemFunction, "Switch calculation") )                                                              , "Display a Speed'O'Meter when inside a Vehicle to monitor speed." },
  {"Display FPS"                       , CAT_MISC    , MENU_SWITCH      , true  , true  , true  , true  , 0x179A , OFF , fps_toggle            , ICMDS( ICMDCFG(InteractItem, "Toggle Display") )                                                                                                                             , "Display the game's Frames Per Second" },
  {"Display Memory Usage"              , CAT_MISC    , MENU_SWITCH      , true  , true  , true  , true  , 0x179B , OFF , mem_toggle            , ICMDS( ICMDCFG(InteractItem, "Toggle Display") )                                                                                                                             , "Display the game's free main memory" },
  {"Display Coordinates"               , CAT_MISC    , MENU_SWITCH      , true  , true  , true  , true  , 0x1814 , OFF , coords_toggle         , ICMDS( ICMDCFG(InteractItem, "Toggle Coordinates") )                                                                                                                         , "Display your current xyz coordinates in the world." },
  {"Gather Spell"                      , CAT_MISC    , MENU_SWITCH      , true  , true  , true  , true  , 0x1E35 , OFF , gather_spell          , ICMDS( ICMDCFG(InteractItem, "Enable/Disable Cheat") )                                                                                                                       , "Gather everything!! (There will be LAG.. but its worth it!)" },
  {""                                  , CAT_DUMMY   , MENU_DUMMY       , true  , true  , true  , true  , 0      , -1  , NULL                  , NULL                                                                                                                                                                         , NULL },

  {"Multiplayer"                       , CAT_MULTI   , MENU_CATEGORY    , true  , true  , false , true  , 0x2D2A , OFF , category_toggle       , ICMDS( ICMDCFG(InteractItem, "Show/Hide Category") )                                                                                                                         , "" },
  {"test"                              , CAT_MULTI   , MENU_SWITCH      , true  , true  , false , true  , 0x181C , OFF , mp_test               , ICMDS( ICMDCFG(InteractItem, "Enable/Disable Cheat") )                                                                                                                       , "" },
  {""                                  , CAT_DUMMY   , MENU_DUMMY       , true  , true  , false , true  , 0      , -1  , NULL                  , NULL                                                                                                                                                                         , NULL },

  {"Game Options"                      , CAT_GAME    , MENU_CATEGORY    , true  , true  , true  , true  , 0x2542 , OFF , category_toggle       , ICMDS( ICMDCFG(InteractItem, "Show/Hide Category") )                                                                                                                         , "" },
  {"Developer Flag"                    , CAT_GAME    , MENU_SWITCH      , true  , false , true  , true  , 0x14C0 , OFF , dev_flag              , ICMDS( ICMDCFG(InteractItem, "Enable/Disable Cheat") )                                                                                                                       , "Spawn at Debug area on New Game & Start Multiplayer alone" },
  {"Gamespeed:"                        , CAT_GAME    , MENU_VALSWITCH   , true  , true  , true  , true  , 0x1965 , OFF , gamespeed             , ICMDS( ICMDCFG(InteractItem, "Enable/Disable Cheat"), ICMDCFG(DisableItem, "Disable and reset") )                                                                              , "Adjust the games speed." },
  #if CONFIG
  {"Skip Intro Movies"                 , CAT_GAME    , MENU_SWITCH      , true  , true  , true  , true  , 0x1DD1 , OFF , skip_intros           , ICMDS( ICMDCFG(InteractItem, "Enable/Disable Cheat") )                                                                                                                       , "Skip Rockstar Logo and Intro Movie when starting the game." },
  #endif
  {"Debug Messages on Loadscreen"      , CAT_GAME    , MENU_SWITCH      , true  , true  , true  , true  , 0x184C , OFF , debug_loadscreens     , ICMDS( ICMDCFG(InteractItem, "Enable/Disable") )                                                                                                                             , "Re-enable some of Rockstars debug messages on the Loadscreen." },
  {"Random Loadscreens"                , CAT_GAME    , MENU_SWITCH      , true  , true  , true  , true  , 0x18D3 , OFF , random_loadscreens    , ICMDS( ICMDCFG(InteractItem, "Enable/Disable") )                                                                                                                             , "Real random Loadscreens including Multiplayer ones!" },
  {"Disable World Textures"            , CAT_GAME    , MENU_SWITCH      , true  , true  , true  , true  , 0x17CF , OFF , disable_textures      , ICMDS( ICMDCFG(InteractItem, "Enable/Disable") )                                                                                                                             , "Stop World Textures from being applied to models." },
  {"Limit FPS to:"                     , CAT_GAME    , MENU_VALSWITCH   , true  , true  , true  , true  , 0x16F0 , OFF , fps_cap               , ICMDS( ICMDCFG(InteractItem, "Toggle FPS Limit") )                                                                                                                           , "Limit the game's Frames Per Second and enable 60 FPS!" },
  {""                                  , CAT_GAME    , MENU_DUMMY       , true  , true  , true  , true  , 0      , -1  , NULL                  , NULL                                                                                                                                                                         , NULL },

  {"CheatDevice Options"               , CAT_CHDEV   , MENU_CATEGORY    , true  , true  , true  , true  , 0x285E , OFF , category_toggle       , ICMDS( ICMDCFG(InteractItem, "Show/Hide Category") )                                                                                                                         , "" },
  #if CONFIG
  {"Autostart CheatDevice Menu"        , CAT_CHDEV   , MENU_SWITCH      , true  , true  , true  , true  , 0x38F4 , OFF , cdr_autostartmenu     , ICMDS( ICMDCFG(InteractItem, "Enable/Disable") )                                                                                                                             , "Enabling will automatically start the CheatDevice after spawning." },
  {"Autosave Settings to Config"       , CAT_CHDEV   , MENU_SWITCH      , true  , true  , true  , true  , 0x3E81 , OFF , cdr_liveconfig        , ICMDS( ICMDCFG(InteractItem, "Enable/Disable") )                                                                                                                             , "All settings will be auto-saved to config when closing the menu." },
  #endif
  {"Collapsible Categories"            , CAT_CHDEV   , MENU_SWITCH      , true  , true  , true  , true  , 0x365A , ON  , cdr_collapsecats      , ICMDS( ICMDCFG(InteractItem, "Enable/Disable") )                                                                                                                             , "Choose between collapsible or always expanded categories." },
  {"Show popular cheats on top"        , CAT_CHDEV   , MENU_SWITCH      , true  , true  , true  , true  , 0x3C42 , ON  , cdr_showpopular       , ICMDS( ICMDCFG(InteractItem, "Enable/Disable") )                                                                                                                             , "Enabling will show a preset selection of popular Cheats on top." },
  {"Hide some UserInterfaces in Menu"  , CAT_CHDEV   , MENU_SWITCH      , true  , true  , true  , true  , 0x3881 , ON  , cdr_allowuiblocking   , ICMDS( ICMDCFG(InteractItem, "Enable/Disable") )                                                                                                                             , "Allow game's UserInterface elements to be blocked in some menus etc" },
  {"Freeze Game when in Menu"          , CAT_CHDEV   , MENU_SWITCH      , true  , true  , true  , false , 0x3F9E , OFF , cdr_freezegameinmenu  , ICMDS( ICMDCFG(InteractItem, "Enable/Disable") )                                                                                                                             , "Freeze the Game when the CheatDevice Menu is in use." },
  {"Hide Button Legend & Info"         , CAT_CHDEV   , MENU_SWITCH      , true  , true  , true  , true  , 0x365B , OFF , cdr_uselegend         , ICMDS( ICMDCFG(InteractItem, "Enable/Disable") )                                                                                                                             , "Hide the button legend allowing for more space and menu displayed!" },
  {"Alternative font for Categories"   , CAT_CHDEV   , MENU_SWITCH      , true  , true  , true  , true  , 0x3846 , OFF , cdr_alternativefont   , ICMDS( ICMDCFG(InteractItem, "Enable/Disable") )                                                                                                                             , "Use an alternative font for categories just like the main menu does." },
  {"Swap X with R for acceleration"    , CAT_CHDEV   , MENU_SWITCH      , true  , true  , true  , true  , 0x7F92 , OFF , cdr_swapacceleration  , ICMDS( ICMDCFG(InteractItem, "Enable/Disable") )                                                                                                                             , "Activate this if you use gta_remastered's X and R swapped controls." },
  {"Swap X with O for menu interaction", CAT_CHDEV   , MENU_SWITCH      , true  , true  , true  , true  , 0x7F93 , OFF , cdr_swapinteractbutton, ICMDS( ICMDCFG(InteractItem, "Enable/Disable") )                                                                                                                             , "Activated automatically when playing the Japanese release." },

  #if LANG
  {"Menu Language:"                    , CAT_CHDEV   , MENU_VALUE       , true  , true  , true  , true  , 0x1FB9 , OFF , cdr_changelang        , ICMDS( ICMDCFG(InteractItem, "Change Menu Language"), ICMD(INPUT_LEFT_RIGHT, "Select Language") )                                                                            , "Translate CDR to your native language!" }, // Description will be automatically generated when LANG is enabled
  #endif

  {""                                  , CAT_MAIN    , MENU_DUMMY       , true  , true  , true  , true  , 0      , -1  , NULL                  , NULL                                                                                                                                                                         , NULL },

  // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // //

  #if USERSCRIPTS
  {"User Scripts"                      , CAT_MAIN    , MENU_CDR_USCM    , true  , true  , true  , false , 0      , -1  , user_scripts          , ICMDS( ICMDCFG(InteractItem, "Open UserScripts"), ICMDCFG(OpenWithHexEditor, "Open Location") )                                                                              , "Basic GTA Scripting Language Interpreter. See Readme on how to use" },
  {""                                  , CAT_MAIN    , MENU_DUMMY       , true  , true  , true  , false , 0      , -1  , NULL                  , NULL                                                                                                                                                                         , NULL },
  #endif

  // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // //

  #if HEXEDITOR
  {"Hex Editor"                        , CAT_MAIN    , MENU_CDR_HEX     , true  , true  , true  , true  , 0      , -1  , hexeditor             , ICMDS( ICMDCFG(InteractItem, "Open HexEditor") )                                                                                                                             , "A fully fledged HexEditor to directly monitor and work in memory!" },
  {"Hex Edit 'pplayer'"                , CAT_MAIN    , MENU_CDR_HEX     , true  , true  , true  , true  , 0      , -1  , hexeditpplayer        , ICMDS( ICMDCFG(InteractItem, "Open HexEditor") )                                                                                                                             , "Open Object in Hex Editor" },
  {"Hex Edit 'pcar'"                   , CAT_MAIN    , MENU_CDR_HEX     , true  , true  , true  , true  , 0      , -1  , hexeditpcar           , ICMDS( ICMDCFG(InteractItem, "Open HexEditor") )                                                                                                                             , "Open Object in Hex Editor" },
  {""                                  , CAT_MAIN    , MENU_DUMMY       , true  , true  , true  , true  , 0      , -1  , NULL                  , NULL                                                                                                                                                                         , NULL },
  #endif

  // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // //

  #if FREECAM
  {"Free Camera"                       , CAT_MAIN    , MENU_CDR_FREECAM , true  , true  , true  , true  , 0      , -1  , freecam               , ICMDS( ICMDCFG(InteractItem, "Free Camera Mode"), ICMDCFG(OpenWithHexEditor, "Open in HexEditor") )                                                                          , "Unbind the camera to freely explore the world!" },
  {""                                  , CAT_MAIN    , MENU_DUMMY       , true  , true  , true  , true  , 0      , -1  , NULL                  , NULL                                                                                                                                                                         , NULL },
  #endif

  // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // //

  #if EDITORS
  {"People Objects Editor"             , CAT_MAIN    , MENU_CDR_EDITOR  , true  , true  , true  , true  , 0x4D7E , -1  , editor_pedobj         , ICMDS( ICMDCFG(InteractItem, "Open Editor") )                                                                                                                                , "Edit Pedestrian objects" },
  {"Vehicle Objects Editor"            , CAT_MAIN    , MENU_CDR_EDITOR  , true  , true  , true  , true  , 0x46AA , -1  , editor_vehicleobj     , ICMDS( ICMDCFG(InteractItem, "Open Editor") )                                                                                                                                , "Edit Vehicle objects" },
  {"World Objects Editor"              , CAT_MAIN    , MENU_CDR_EDITOR  , true  , true  , true  , true  , 0x48AB , -1  , editor_worldobj       , ICMDS( ICMDCFG(InteractItem, "Open Editor") )                                                                                                                                , "Edit World objects" },
//{"Business Objects Editor"           , CAT_MAIN    , MENU_CDR_EDITOR  , false , true  , true  , true  , 0x4EF2 , -1  , editor_businessobj   , "ICMDS( ICMDCFG(InteractItem, "Open Editor") )                                                                                                                                , "Edit Business objects" },
  {"Pickups Editor"                    , CAT_MAIN    , MENU_CDR_EDITOR  , true  , true  , true  , true  , 0x4DD7 , -1  , editor_pickups        , ICMDS( ICMDCFG(InteractItem, "Open Editor") )                                                                                                                                , "Edit Pickups objects" },
  {"Mapicons Editor"                   , CAT_MAIN    , MENU_CDR_EDITOR  , true  , true  , true  , true  , 0x4814 , -1  , editor_mapicons       , ICMDS( ICMDCFG(InteractItem, "Open Editor") )                                                                                                                                , "Edit Mapicon objects" },
  {"Parked Vehicles Editor"            , CAT_MAIN    , MENU_CDR_EDITOR  , true  , true  , true  , false , 0x47F1 , -1  , editor_vehspawns      , ICMDS( ICMDCFG(InteractItem, "Open Editor") )                                                                                                                                , "Edit the parked world vehicles values and create new spawns." },
  {"Garage Editor"                     , CAT_MAIN    , MENU_CDR_EDITOR  , true  , true  , true  , false , 0x4D66 , -1  , editor_garage         , ICMDS( ICMDCFG(InteractItem, "Open Editor") )                                                                                                                                , "Edit your stored Garage Vehicles. Garage must be closed!" },
  {"Empire Editor"                     , CAT_MAIN    , MENU_CDR_EDITOR  , false , true  , true  , false , 0x7B96 , -1  , editor_empire         , ICMDS( ICMDCFG(InteractItem, "Open Editor") )                                                                                                                                , "Edit your Empire Locations" },
  {""                                  , CAT_MAIN    , MENU_DUMMY       , true  , true  , true  , true  , 0      , -1  , NULL                  , NULL                                                                                                                                                                         , NULL },

  // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // //

  {"IDEs"                              , CAT_MAIN    , MENU_CDR_FILES   , true  , true  , true  , true  , 0x437E , -1  , editor_ide            , ICMDS( ICMDCFG(InteractItem, "Open Editor") )                                                                                                                                , "Edit 'ItemDefinitions' of Peds, Vehicles, Objects, etc..." },
  {""                                  , CAT_MAIN    , MENU_DUMMY       , true  , true  , true  , true  , 0      , -1  , NULL                  , NULL                                                                                                                                                                         , NULL },

  {"Buildings.ipl"                     , CAT_MAIN    , MENU_CDR_FILES   , true  , true  , true  , true  , 0x45AB , -1  , editor_buildingsipl   , ICMDS( ICMDCFG(InteractItem, "Open Editor") )                                                                                                                                , "Edit 'ItemPlacement' of Buildings" },
  {"Treadables.ipl"                    , CAT_MAIN    , MENU_CDR_FILES   , true  , false , true  , true  , 0x44D7 , -1  , editor_treadablesipl  , ICMDS( ICMDCFG(InteractItem, "Open Editor") )                                                                                                                                , "Edit 'ItemPlacement' of Roads, Grounds etc" },
  {"Dummys.ipl"                        , CAT_MAIN    , MENU_CDR_FILES   , true  , true  , true  , true  , 0x4D78 , -1  , editor_dummysipl      , ICMDS( ICMDCFG(InteractItem, "Open Editor") )                                                                                                                                , "Edit 'ItemPlacement' of Doors, Objects etc" },
  {"Carcols.dat"                       , CAT_MAIN    , MENU_CDR_FILES   , true  , true  , true  , true  , 0x411E , -1  , editor_carcolsdat     , ICMDS( ICMDCFG(InteractItem, "Open Editor") )                                                                                                                                , "Edit Vehicle color presets." },
  {"Pedcols.dat"                       , CAT_MAIN    , MENU_CDR_FILES   , false , true  , true  , true  , 0x465F , -1  , editor_pedcolsdat     , ICMDS( ICMDCFG(InteractItem, "Open Editor") )                                                                                                                                , "Edit Pedestrian color presets." },
  {"Handling.cfg"                      , CAT_MAIN    , MENU_CDR_FILES   , true  , true  , true  , true  , 0x4632 , -1  , editor_handlingcfg    , ICMDS( ICMDCFG(InteractItem, "Open Editor") )                                                                                                                                , "Adjust a Vehicles' handling behavior." },
  {"Particle.cfg"                      , CAT_MAIN    , MENU_CDR_FILES   , true  , true  , true  , true  , 0x4624 , -1  , editor_particlecfg    , ICMDS( ICMDCFG(InteractItem, "Open Editor") )                                                                                                                                , "Adjust particle color, behaviour, timings etc" },
  {"Pedstats.dat"                      , CAT_MAIN    , MENU_CDR_FILES   , true  , true  , true  , true  , 0x4DB4 , -1  , editor_pedstatsdat    , ICMDS( ICMDCFG(InteractItem, "Open Editor") )                                                                                                                                , "Edit Pedestrian's behaviour, abilities and statistics." },
  {"Weapon.dat"                        , CAT_MAIN    , MENU_CDR_FILES   , true  , true  , true  , true  , 0x41A2 , -1  , editor_weapondat      , ICMDS( ICMDCFG(InteractItem, "Open Editor") )                                                                                                                                , "Edit Weapon's behaviour, abilities and animations." },
  {"Timecyc.dat"                       , CAT_MAIN    , MENU_CDR_FILES   , true  , true  , true  , true  , 0x4143 , -1  , editor_timecycdat     , ICMDS( ICMDCFG(InteractItem, "Open Editor") )                                                                                                                                , "Edit World's colors per hour and weather" },
  {""                                  , CAT_MAIN    , MENU_DUMMY       , true  , true  , true  , true  , 0      , -1  , NULL                  , NULL                                                                                                                                                                         , NULL },
  #endif

  // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // // //

  #if CONFIG
  {"Save Settings to Config"           , CAT_MAIN    , MENU_CONFIG      , true  , true  , true  , true  , 0      , -1  , menu_save_config      , ICMDS( ICMDCFG(InteractItem, "Save settings to config") )                                                                                                                    , "Save your current preferences to the config file." },
  {"Load Settings from Config"         , CAT_MAIN    , MENU_CONFIG      , true  , true  , true  , true  , 0      , -1  , menu_load_config      , ICMDS( ICMDCFG(InteractItem, "Reload config") )                                                                                                                              , "Load custom saved settings from the config file." },
  #endif
  {"Restore default Settings"          , CAT_MAIN    , MENU_CONFIG      , true  , true  , true  , true  , 0      , -1  , menu_load_defaults    , ICMDS( ICMDCFG(InteractItem, "Reset cheats to default") )                                                                                                                    , "Reset all menu cheats to their default disabled values." },

  {""                                  , CAT_DUMMY   , MENU_DUMMY       , true  , true  , true  , true  , 0      , -1  , NULL                  , NULL                                                                                                                                                                         , NULL },
  {"Exit Game"                         , CAT_MAIN    , MENU_FUNCTION    , true  , true  , true  , true  , 0      , -1  , menu_exit_game        , ICMDS( ICMDCFG(InteractItem, "Exit game") )                                                                                                                                  , "Exit the game and return to the main menu." },

  {""                                  , 0           , 0                , -1    , -1    , -1    , -1    , -1     , -1  , NULL                  , NULL                                                                                                                                                                         , NULL }
}; const array_size main_menu_size = ARRAY_SIZE(main_menu) - 1;

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

void drawLegendBox(int rows, CRGBA color) {
  drawBox(15.0f, 266.0f - (rows * 12.0f), 450.0f, 4.0f + (rows * 12.0f), color);
}

void drawLegendMessageNoTVarg(int side, int pos, CRGBA color, u8str str) { // side: 0 = LEFT, 1 = RIGHT & pos: 0 = bottom, 1 = second last, 2 = "first text when three rows" etc
  drawStringNoTVarg(ALIGN_FREE, FONT_DIALOG, SIZE_SMALL, SHADOW_OFF, side ? 240.0f : 20.0f, 256.0f - (pos * 12.0f), color, str);
}

// side: 0 = LEFT, 1 = RIGHT & pos: 0 = bottom, 1 = second last, 2 = "first text when three rows" etc
void drawLegendMessageNoT(int side, int pos, CRGBA color, u8str str, ...) {

  u8char finalstr[MAX_TEXT_SIZE];
  va_list args;
  va_start(args, str);
  vsnprintf(finalstr, MAX_TEXT_SIZE, str, args);
  va_end(args);

  drawLegendMessageNoTVarg(side, pos, color, finalstr);
}

// side: 0 = LEFT, 1 = RIGHT & pos: 0 = bottom, 1 = second last, 2 = "first text when three rows" etc
void drawLegendMessageNoVarg(int side, int pos, CRGBA color, u8str str)
{
  drawLegendMessageNoTVarg(side, pos, color, _t(str));
}

// side: 0 = LEFT, 1 = RIGHT & pos: 0 = bottom, 1 = second last, 2 = "first text when three rows" etc
void drawLegendMessage(int side, int pos, CRGBA color, u8str str, ...)
{
  str = _t(str);

  u8char finalstr[MAX_TEXT_SIZE];
  va_list args;
  va_start(args, str);
  vsnprintf(finalstr, MAX_TEXT_SIZE, str, args);
  va_end(args);

  drawLegendMessageNoTVarg(side, pos, color, finalstr);
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////


#if defined(PREVIEW) || defined(USERSCRIPTS)
#define META_DESC_SIZE 90  // max length
#define META_DATE_SIZE 48  // max length
#define META_CATG_SIZE 48  // max length
#define META_VERS_SIZE 48  // max length
#define META_AUTH_SIZE 48  // max length

u8char meta_author[META_AUTH_SIZE];
u8char meta_version[META_VERS_SIZE];
u8char meta_category[META_CATG_SIZE];
u8char meta_date[META_DATE_SIZE];
u8char meta_description[META_DESC_SIZE];

void resetMeta() {  // clear
  CLEAR_STR(meta_author);
  CLEAR_STR(meta_version);
  CLEAR_STR(meta_category);
  CLEAR_STR(meta_date);
  CLEAR_STR(meta_description);
}
#endif


/********************************************************************************************************
*
* User Cheats
*
*********************************************************************************************************/

#if PREVIEW
short flag_usercheats = 0;

float usercheat_row_spacing = 15.f;  // pixels between rows

int usercheat_toptions;     // top menu lines
int usercheat_options;      // available cheats in txt (set later)
int usercheat_showoptions;  // the number of value rows that should be displayed at once (0 to 2 possible)
int usercheat_selector;     // cursor in top menu bool
int usercheat_selected_val; // selected option in values number
int usercheat_top;          // the values option on top when there are more options than usercheat_showoptions
int usercheat_draw_lower;   // some have no data in slots -> those can be disabled here

uint32 usercheat_waittime = 0;    // for faster scrolling (delay until meta data will be read)
int usercheat_waitdelay = 400; // 1000 is about 1 sec

int readtxtneeded = 1;    // if 1 force txt read
int readfolderneeded = 1; // if 1 filename of current txt will be read + total files
int cur_dirno = 0;        // no of txt files in folder
int usercheat_dirno = 0;  // current no of txt file in folder


#define CHEATSPERTXT 128  // max cheats per txt possible
#define CHEATNAMELGT 60   // max name length of cheat
#define CHEATLINELGT 256  // max line length in txt

u8char cheatnames[CHEATSPERTXT][CHEATNAMELGT]; // cheat names in current txt


void usercheats_create() {
  DEBUG_LOG("%lu: usercheats_create()", getGametime());

  resetMeta(); // because used for other scripts too

  usercheat_toptions = 1;   // always 1 for now
  usercheat_selector = 1;   // cursor in txt selector (top menu) by default
  usercheat_draw_lower = 0; // disable drawing of lower menu by default
  usercheat_options = 0;
  usercheat_showoptions = (flag_use_legend ? 12 : 14) - usercheat_toptions;
  usercheat_selected_val = 0;
  usercheat_top = 0;

  readtxtneeded = 1;    // now
  readfolderneeded = 1; // now

  flag_usercheats = 1;  // only set here!
}

void usercheats_draw() {
  float x, y;
  char local_buff[512];
  u8char filename[64];

  snprintf(buffer, sizeof(buffer), PLUGIN_USERCHEATS_GAME_PATH, BOOLGTA_NAME);

  /// draw title
  drawStringNoVarg(ALIGN_FREE, FONT_DIALOG, SIZE_BIG, SHADOW_OFF, 8.0f, 5.0f, COLOR_USERCHEATS, "User Cheats");

  /// read in filename, extension & total files
  if( readfolderneeded ) {
    SceUID fd;
    SceIoDirent d_dir;
    memset(&d_dir,0,sizeof(SceIoDirent));
    fd = sceIoDopen(buffer); // cheats folder
    cur_dirno = 0;
    if( fd >= 0 ) {
      while( (sceIoDread(fd, &d_dir) > 0) )  {
        if( FIO_SO_ISDIR(d_dir.d_stat.st_attr) || FIO_S_ISDIR(d_dir.d_stat.st_mode) ) { // handle sub dirs
          if( STR_STARTSWITH_CHAR(d_dir.d_name, '.') )
            continue;
        } else {
          if( STR_STARTSWITH_CHAR(d_dir.d_name, '.') )
            continue;
          if( cur_dirno == usercheat_dirno ) { // this is the selected file
            strcpy(filename, d_dir.d_name); // save filename
          }
        }
        cur_dirno++; // count all files in folder for later
      }
      sceIoDclose(fd);

    } else { // no cheats folder
      drawStringNoVarg(ALIGN_CENTER, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, SCREEN_WIDTH/2, SCREEN_HEIGHT/2 - usercheat_row_spacing, COLOR_TEXT, "No user cheats folder found!");
      drawString(ALIGN_CENTER, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, SCREEN_WIDTH/2, SCREEN_HEIGHT/2 + usercheat_row_spacing, COLOR_TEXT, "Create '%s' and place usercheat there", buffer);
      return;
    }

    if( cur_dirno <= 0 ) { // folder found but empty
      drawStringNoVarg(ALIGN_CENTER, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, SCREEN_WIDTH/2, SCREEN_HEIGHT/2 - usercheat_row_spacing, COLOR_TEXT, "No user cheat files found!");
      drawString(ALIGN_CENTER, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, SCREEN_WIDTH/2, SCREEN_HEIGHT/2 + usercheat_row_spacing, COLOR_TEXT, "Place usercheat files to '%s'", buffer);
      return;
    }
    readfolderneeded = 0;
  }

  x = 40.0f; // horizontal menu start
  y = 35.0f; // vertical menu start

  /// draw UI
  if( usercheat_toptions > 0 ) {
    float topmenuheight = 20.0f;
    drawUiBox(x-5.0f, y-2.0f, 410.0f, topmenuheight, 2.0f, COLOR_UIBORDER, COLOR_UIBACKGROUND); // x, y, width, height, border, color, color
  }
  drawUiBox(x-5.0f, y-2.0f, 410.0f, flag_use_legend ? 194.0f : 224.0f, 2.0f, COLOR_UIBORDER, COLOR_UIBACKGROUND); // main

  /// draw the top menu
  drawString(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, x, y, usercheat_selector ? COLOR_CHEAT_ON : COLOR_CATEGORY, "File: %s", filename);
  drawString(ALIGN_RIGHT, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, x+400.0f, y, usercheat_selector ? COLOR_CHEAT_ON : COLOR_CATEGORY, "%d of %d", usercheat_dirno+1, cur_dirno);

  /// error checks of selected file
  if( stringEndsWith(filename, ".txt") ) { // check for txt

    /// read in ALL cheat names and CURRENT selected cheat's meta data
    if( readtxtneeded || (usercheat_waittime > 0 && getGametime() > usercheat_waittime) ) {

      resetMeta();
      usercheat_waittime = 0;

      snprintf(local_buff, sizeof(local_buff), "%s%s", buffer, filename);
      SceUID file = sceIoOpen(local_buff, PSP_O_RDONLY, 0777);
      if( file >= 0 ) {

        int found_cheats_counter = 0;
        char readbuf[CHEATLINELGT]; // CHEATLINELGT is max line length

        /// read in line by line /////////////////////////////////////////////////////////////
        while( _fgets(readbuf, CHEATLINELGT, file) && found_cheats_counter < CHEATSPERTXT ) { // read txt line by line

          char *linehandle = readbuf; // create ptr to work with

          /// remove preceding whitespaces and tabs
          while( (*linehandle == ' ') || (*linehandle == '\t') )
            ++linehandle;

          /// check #
          if( STR_STARTSWITH_CHAR(linehandle, '#') ) { // check first char is #

            /// check "#cheat"
            linehandle = strstr(linehandle, "#cheat");
            if( linehandle != NULL ) { // "#cheat" found
              linehandle += 6; // skip "#cheat" (this is where name begins

              /// remove preceding whitespaces and tabs
              while( (*linehandle == ' ') || (*linehandle == '\t') )
                ++linehandle;

              /// save cheat names to array
              memset(cheatnames[found_cheats_counter], 0, sizeof(cheatnames[found_cheats_counter])); // clear
              strncpy(cheatnames[found_cheats_counter], linehandle, CHEATNAMELGT);

                /// if name too long add dots
                cheatnames[found_cheats_counter][CHEATNAMELGT-3] = '.';
                cheatnames[found_cheats_counter][CHEATNAMELGT-2] = '.';
                cheatnames[found_cheats_counter][CHEATNAMELGT-1] = '\0';

                /// exclude possible comments in title
                linehandle = strstr(cheatnames[found_cheats_counter], "//");
                if( linehandle != NULL )
                  linehandle[0] = '\0';

              found_cheats_counter++;
              continue;
            }
            continue;
          }


          /// check comment
          if( (usercheat_selected_val+1 == found_cheats_counter) && linehandle[0] == '/' && linehandle[1] == '/' ) { // check first char is #

            /// skip all comment slashes
            while( (*linehandle == '/') )
              ++linehandle;

            char *temphandle = linehandle;

            /// check "Author:" comment
            temphandle = strstr(linehandle, "Author:");
            if( temphandle != NULL ) {
              strncpy(meta_author, temphandle+=7, META_AUTH_SIZE);
              meta_category[META_AUTH_SIZE-1] = '\0';
              continue;
            }

            /// check "Version:" comment
            temphandle = strstr(linehandle, "Version:");
            if( temphandle != NULL ) {
              strncpy(meta_version, temphandle+=8, META_VERS_SIZE);
              meta_category[META_VERS_SIZE-1] = '\0';
              continue;
            }

            /// check "Category:" comment
            temphandle = strstr(linehandle, "Category:");
            if( temphandle != NULL ) {
              strncpy(meta_category, temphandle+=9, META_CATG_SIZE);
              meta_category[META_CATG_SIZE-1] = '\0';
              continue;
            }

            /// check "Date:" comment
            temphandle = strstr(linehandle, "Date:");
            if( temphandle != NULL ) {
              strncpy(meta_date, temphandle+=5, META_DATE_SIZE);
              meta_date[META_DATE_SIZE-1] = '\0';
              continue;
            }
            temphandle = strstr(linehandle, "Time:");
            if( temphandle != NULL ) {
              strncpy(meta_date, temphandle+=5, META_DATE_SIZE);
              meta_date[META_DATE_SIZE-1] = '\0';
              continue;
            }

            /// check "Description:" comment
            temphandle = strstr(linehandle, "Description:");
            if( temphandle != NULL ) {
              strncpy(meta_description, temphandle+=12, META_DESC_SIZE);
              meta_description[META_DESC_SIZE-3] = '.';
              meta_description[META_DESC_SIZE-2] = '.';
              meta_description[META_DESC_SIZE-1] = '\0';
              continue;
            }

          }


        }
        /// /// /// /// /// /// /// /// /// /// /// /// /// /// /// /// ///

        usercheat_options = found_cheats_counter; // read in no of cheats in txt
        if( found_cheats_counter > 0)
          usercheat_draw_lower = 1; // allow lower menu to be accessed

        usercheat_showoptions = (flag_use_legend ? 12 : 14) - usercheat_toptions; // reset

        if ( usercheat_showoptions > usercheat_options )
          usercheat_showoptions = usercheat_options; // adjust showoptions (there can't be more showoptions than options itself)


        ////////////////////////////////////////////////////////////////////

        sceIoClose(file);
        readtxtneeded = 0;

      } else {
        usercheat_selector = 1; // jump cursor back to top menu
        usercheat_draw_lower = 0;
        drawStringNoVarg(ALIGN_CENTER, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, SCREEN_WIDTH/2, SCREEN_HEIGHT/2, COLOR_TEXT, "Could not open file!");
        readfolderneeded = 1; // re-trigger folder read
        //usercheat_dirno = 0; // reset to first found
      }

    }

    if( usercheat_waittime > 0 && usercheat_options <= 0) { // in delay window
      usercheat_draw_lower = 0;
      drawStringNoVarg(ALIGN_CENTER, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, SCREEN_WIDTH/2, SCREEN_HEIGHT/2, COLOR_TEXT, "Loading...");

    } else if( usercheat_options <= 0 ) {
      usercheat_draw_lower = 0;
      drawStringNoVarg(ALIGN_CENTER, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, SCREEN_WIDTH/2, SCREEN_HEIGHT/2, COLOR_TEXT, "No cheats found in this file");
    }

  } else {
    usercheat_selector = 1; // jump cursor back to top menu
    usercheat_draw_lower = 0;
    drawStringNoVarg(ALIGN_CENTER, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, SCREEN_WIDTH/2, SCREEN_HEIGHT/2, COLOR_TEXT, "Not a usercheat file!");
  }


  /// draw Scrollbar
  if( (usercheat_options > usercheat_showoptions) && usercheat_draw_lower ) { // draw only if there are more options than can be displayed
    float scrollbar_x = 455.0f;
    float scrollbar_y = 33.0f + ( usercheat_toptions ? ((usercheat_row_spacing * usercheat_toptions) + 8.0f) : 0.0f);
    float scrollbar_bg_width = 5.0f;
    float scrollbar_bg_height = (flag_use_legend ? 194.0f : 224.0f) - ( usercheat_toptions ? ((usercheat_row_spacing * usercheat_toptions) + 8.0f) : 0.0f);
    float scrollbar_cursor_height = scrollbar_bg_height * ((float)usercheat_showoptions/(float)(usercheat_options-1));  // 1.0 all visible and 0.2 when 20% visible
    float scrollbar_cursor_y = scrollbar_y + ((scrollbar_bg_height - scrollbar_cursor_height) / 100.0f * (((float)usercheat_top) * 100.0f / ((float)(usercheat_options-usercheat_showoptions))) ); // scroll only when entries move (like it should be)

    if( usercheat_top + usercheat_showoptions >= usercheat_options-1 ) // when last item is visible -> cursor must be at bottom
      scrollbar_bg_height -= 0.01f; // fix because for blit bug when two rectangles on same position

    drawBox(scrollbar_x, scrollbar_y, scrollbar_bg_width, scrollbar_bg_height, COLOR_BACKGROUND); // background
    drawBox(scrollbar_x, scrollbar_cursor_y, scrollbar_bg_width, scrollbar_cursor_height, COLOR_SCROLLBAR); // cursor
  }


  /// draw the lower Menu
  if( usercheat_toptions )
    y += (usercheat_row_spacing * usercheat_toptions) + 8.0f; // vertical menu start

  if( usercheat_draw_lower ) {

    if ( usercheat_selected_val < usercheat_top ) // for scrolling up with selection
      usercheat_top = usercheat_selected_val;

    for( int i = usercheat_top; i < usercheat_showoptions + usercheat_top; i++, y += usercheat_row_spacing ) {

      ///draw number
      #if DEBUG
      if( flag_draw_DBGVALS ) {
        drawStringNoT(ALIGN_RIGHT, FONT_DIALOG, SIZE_SMALL, SHADOW_OFF, x-10.0f, y+2.0f, RED, "%d", i+1);
      }
      #endif

      /// draw cursor
      if ( i == usercheat_selected_val && usercheat_selector == 0) {
        drawBox(x-5.0f, y, 410.0f, 16.0f, COLOR_CURSOR); // float x, float y, float width, float height, CRGBA color
      }

      /// draw cheat name
      if( false ) { // TODO: detect if cheat "ON" or "OFF"
        COLOR_TEMP = COLOR_CHEAT_ON;
        drawStringNoVarg(ALIGN_RIGHT, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, x+24.0f, y, COLOR_TEMP, "ON");
      } else {
        COLOR_TEMP = COLOR_CHEAT_OFF;
        drawStringNoVarg(ALIGN_RIGHT, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, x+24.0f, y, COLOR_TEMP, "OFF");
      }
      drawStringNoVarg(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, x+30.0f, y, COLOR_TEMP, cheatnames[i]);
    }

  }


  #if DEBUG
  if( flag_draw_DBGVALS ) {
    drawStringNoT(ALIGN_RIGHT, FONT_DIALOG, SIZE_SMALL, SHADOW_OFF, 440.0f, 60.0f, RED, "usercheat_dirno = %d", usercheat_dirno);
    drawStringNoT(ALIGN_RIGHT, FONT_DIALOG, SIZE_SMALL, SHADOW_OFF, 440.0f, 80.0f, RED, "cur_dirno = %d", cur_dirno);

    drawStringNoT(ALIGN_RIGHT, FONT_DIALOG, SIZE_SMALL, SHADOW_OFF, 440.0f, 120.0f, RED, "usercheat_selector = %d", usercheat_selector);
    drawStringNoT(ALIGN_RIGHT, FONT_DIALOG, SIZE_SMALL, SHADOW_OFF, 440.0f, 140.0f, RED, "usercheat_top = %d", usercheat_top);
    drawStringNoT(ALIGN_RIGHT, FONT_DIALOG, SIZE_SMALL, SHADOW_OFF, 440.0f, 160.0f, RED, "usercheat_selected_val = %i", usercheat_selected_val);
    drawStringNoT(ALIGN_RIGHT, FONT_DIALOG, SIZE_SMALL, SHADOW_OFF, 440.0f, 180.0f, RED, "usercheat_options = %i", usercheat_options);
    drawStringNoT(ALIGN_RIGHT, FONT_DIALOG, SIZE_SMALL, SHADOW_OFF, 440.0f, 200.0f, RED, "usercheat_showoptions = %i", usercheat_showoptions);
    drawStringNoT(ALIGN_RIGHT, FONT_DIALOG, SIZE_SMALL, SHADOW_OFF, 440.0f, 220.0f, RED, "usercheat_draw_lower = %i", usercheat_draw_lower);
  }
  #endif


  /// draw Legend box
  if( flag_use_legend ) {
    drawLegendBox(3, COLOR_BACKGROUND);

    if( usercheat_selector == 1 ) { // cursor in top menu (txt select)
      drawLegendMessageNoVarg(0, 2, COLOR_TEXT, "L+UP/DOWN: Toggle Menu"); // left side, first row
      drawLegendMessageNoVarg(1, 2, COLOR_TEXT, "UP/DOWN: Navigate Menu"); // right side, first row
      drawLegendMessageNoVarg(0, 1, COLOR_TEXT, "LEFT/RIGHT: Navigate files"); // left side, second row
      drawLegendMessageNoVarg(1, 1, COLOR_TEXT, "TRIANGLE: Open in Editor"); // right side, second row
      drawLegendMessageNoVarg(0, 0, COLOR_TEXT, "CROSS: Enable/Disable Cheat"); // left side, third row
      drawLegendMessageNoVarg(1, 0, COLOR_TEXT, "CIRCLE: Exit to Menu"); // right side, third row

    } else { /// draw Cheat data instead
      drawLegendMessage(0, 2, COLOR_TEXT, "Author: %s", meta_author); // left side, first row
      drawLegendMessage(1, 2, COLOR_TEXT, "Version: %s", meta_version); // right side, first row
      drawLegendMessage(0, 1, COLOR_TEXT, "Category: %s", meta_category); // left side, second row
      drawLegendMessage(1, 1, COLOR_TEXT, "Date: %s", meta_date); // right side, second row
      drawLegendMessage(0, 0, COLOR_TEXT, "Description: %s", meta_description); // left side, third row
    }

  }
}

void usercheats_ctrl() {
  if( usercheat_selector ) { // cursor in top menu (txt select)

    if( Control.MenuDirectionalBeingHeld(INPUT_DOWN) ) {
      if( usercheat_draw_lower ) {
        usercheat_selector = 0; // switch to values
        //readtxtneeded = 1;
        usercheat_waittime = getGametime() + usercheat_waitdelay;
        resetMeta();
      }
    }

    if(  Control.MenuDirectionalBeingHeld(INPUT_LEFT) ) { // previous txt
      if( usercheat_dirno > 0 ) {
        usercheat_dirno--;
        usercheat_options = 0;
        readfolderneeded = 1; // trigger read folder again
        //readtxtneeded = 1;
        usercheat_waittime = getGametime() + usercheat_waitdelay;
        resetMeta();
      }
    }

    if( Control.MenuDirectionalBeingHeld(INPUT_RIGHT) ) { // next txt
      if( usercheat_dirno < cur_dirno-1 ) {
        usercheat_dirno++;
        usercheat_options = 0;
        readfolderneeded = 1; // trigger read folder again
        //readtxtneeded = 1;
        usercheat_waittime = getGametime() + usercheat_waitdelay;
        resetMeta();
      }
    }

  } else { // cursor in lower menu (cheat select)

    if( Control.MenuDirectionalBeingHeld(INPUT_UP) ) {
      if( usercheat_selected_val <= 0 ) {
        if( usercheat_toptions )
          usercheat_selector = 1; // switch to top menu
      } else usercheat_selected_val--;

      if( usercheat_top > 1 ) { // scroll
        if( usercheat_selected_val == 1 )
          usercheat_top--;
      }

      //readtxtneeded = 1;
      usercheat_waittime = getGametime() + usercheat_waitdelay;
      resetMeta();
    }

    if( Control.MenuDirectionalBeingHeld(INPUT_DOWN) ) {
      if( usercheat_showoptions == 1 ) { // handling 1 option only
        if( usercheat_selected_val >= usercheat_options-1 )
          usercheat_selected_val = usercheat_options-1; // selection = 0;
        else
          usercheat_selected_val++;

        usercheat_top = usercheat_selected_val;

      } else {
        if( usercheat_selected_val >= usercheat_options-1 )
          usercheat_selected_val = usercheat_options-1; // selection = 0;

        else {
          usercheat_selected_val++;

          if( usercheat_top + usercheat_showoptions < usercheat_options ) { // scroll
            if( usercheat_selected_val >= usercheat_top + usercheat_showoptions-1 )
              usercheat_top++;
          }
        }
        if( usercheat_top + usercheat_showoptions < usercheat_options ) { // scroll
          if( usercheat_selected_val == usercheat_top + usercheat_showoptions-1 )
            usercheat_top++;
        }
      }

      //readtxtneeded = 1;
      usercheat_waittime = getGametime() + usercheat_waitdelay; // about 0.5 sec
      resetMeta();

    }


    if( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) ) { // toggle cheat

      ////////////////////////////////////////////////////////////

      /// read in txt (cheat x)

      //if on / off

        /// get code and add to executor

      //else

        /// remove code from executor

        /// exec #off section


      ////////////////////////////////////////////////////////////
    }

  }

  if( Control.WasPressedThisFrame(Control.config.controlsMenu.ExitEditor) ) // exit
    flag_usercheats = 0;
}
#endif

/********************************************************************************************************
*
* User Scripts
*
*********************************************************************************************************/
#if USERSCRIPTS
static bool flag_userscripts = false;

static const float userscript_row_spacing = 15.0f; // pixels between rows

int userscript_toptions;        // top menu lines
int userscript_options;         // available cheats in txt (set later)
usize userscript_showoptions;   // the number of value rows that should be displayed at once (0 to 2 possible)
int userscript_selector;        // cursor in top menu bool
usize userscript_selected_val;  // selected option in values number
usize userscript_top;           // the values option on top when there are more options than usercheat_showoptions
bool userscript_draw_lower;     // some have no data in slots -> those can be disabled here
uint32 userscript_waittime = 0; // for faster scrolling (delay until meta data will be read)
uint32 userscript_waitdelay = tomsec(0.250f);
bool userscript_readtxtneeded = true;

char currentfile[64]; // current txt

char script_subfldrs[128]; // contains additional path eg "/WIP/vehicles/" and will be merged to with script_folder
char script_workfldr[512]; // into this one

#define SCRIPTNAMELGT 60  // max name length of cheat
#define SCRIPTLINELGT 256 // max line length in txt

DataPool CustomGXTPool =
{
  .data = &(wchar[CUSTOM_GXT_POOL_SIZE]){ 0 },
  .size = CUSTOM_GXT_POOL_SIZE,
}; wstr CustomGXTPoolText[MAX_CUSTOM_GXTS] = { NULL };

#define SCRIPT_SIZE 16384   // maximum script size

#define SUPPORT_LABEL 256   // maximum supported Labels
#define MAX_LABEL_LENGTH 32 // max length of a Label

static userscript_entry* userscript_currentdir_scripts = NULL; // Array where scripts / folders file info is stored
static usize userscript_cd_scripts_count = 0;     // Number of scripts / folder in array
static usize currentdir_files_folders_count = 0;  // Files & Folders count on current dir

static const u8str userscript_valid_extensions[] = { ".txt", ".sc" }; // Valid extensions for userscripts
static const array_size userscript_valid_extensions_num = ARRAY_SIZE(userscript_valid_extensions);

static void userscripts_setreadtxtneeded()
{
  userscript_readtxtneeded = true;
  userscript_waittime = getGametime() + userscript_waitdelay;
}

// Checks file extension to see if it is a valid userscript file
static bool is_file_userscript(const u8str path)
{
  if ( STR_NULL(path) || STR_EMPTY(path) ) return false;

  for (array_uidx i = 0; i < userscript_valid_extensions_num; i++)
  {
    if ( stringEndsWith(path, userscript_valid_extensions[i]) ) return true;
  }

  return false;
}

void free_userscripts_array()
{
  if ( !userscript_currentdir_scripts ) return;

  for (array_uidx i = 0; i < userscript_cd_scripts_count; i++)
  {
    userscript_entry* uscript = &userscript_currentdir_scripts[i];
    if ( !uscript ) continue;

    // If name was allocated, free it
    if ( uscript->path ) free(uscript->path);
  }

  // Free allocated array
  free(userscript_currentdir_scripts);
  userscript_currentdir_scripts = NULL;
}

static void userscripts_update_array()
{
  // If there's mem allocated, free it before allocating again
  if (userscript_currentdir_scripts) free_userscripts_array();

  userscript_cd_scripts_count = countFilesInFolder(script_workfldr) + countFoldersInFolder(script_workfldr);

  // Check if there are files & folders to store
  if ( userscript_cd_scripts_count == 0 )
    return;

  userscript_currentdir_scripts = (userscript_entry *)calloc(userscript_cd_scripts_count, sizeof(userscript_entry));
  if ( !userscript_currentdir_scripts ) return;

  // Open current dir
  SceUID dir = sceIoDopen(script_workfldr);
  if (dir < 0)
  {
    free(userscript_currentdir_scripts);
    userscript_currentdir_scripts = NULL;
    return;
  }

  SceIoDirent dirent;
  memset(&dirent, 0, sizeof(SceIoDirent));

  array_uidx i = 0;

  u8char pathBuf[PATH_MAX] = { 0 };

  // While we can read from dir
  while ( i < userscript_cd_scripts_count && sceIoDread(dir, &dirent) > 0 ) {

    if ( STR_STARTSWITH_CHAR(dirent.d_name, '.') ) continue; // Skip "." entries

    userscript_entry* uscript = &userscript_currentdir_scripts[i];

    uscript->path = strdup(dirent.d_name);
    if ( !uscript->path ) break;

    // Copy attr
    uscript->attr = dirent.d_stat.st_attr;

    // Check if is folder
    if ( FIO_SO_ISDIR(dirent.d_stat.st_attr) )
    {
      memset(pathBuf, 0, sizeof(pathBuf));
      StrAppend(pathBuf, sizeof(pathBuf), script_workfldr);
      StrAppend(pathBuf, sizeof(pathBuf), dirent.d_name);

      // Calc files and folders count
      uscript->files_folders_count = countFilesInFolder(pathBuf) + countFoldersInFolder(pathBuf);
    }

    // Clear dirent
    memset(&dirent, 0, sizeof(SceIoDirent));
    i++;
  }

  sceIoDclose(dir);

  userscripts_setreadtxtneeded();
  resetMeta();
}

extern int isdigit(int x);

/***************************************************************
The following function was more of a PoC and just continued on..
It really is very work in progress and contains bugs most probably.

Yes, it somehow works but please do not take it as an example as
this is not how it should be done! :D

TODO: rewrite this
****************************************************************/
static void userscript_run(u8str currentfile)
{
  USERSCRIPT_LOG("UserScript: %s", currentfile);

  // // // // // // // SETTINGS // // // // // // // // // // // // //
  extern usize global_MainScriptSize;
  extern uaddr global_ScriptSpace;
  extern usize global_LargestMissionScriptSize;

  uint32 placeholder = 0xDEADB000; // base (+1 for each)
  usize customtextcounter = 0;


  /************
  - inside script space
  - at the very end minus SCRIPT_SIZE !
  -
  ***************/

  extern uaddr gp_;

  /// relative offset where script will be placed to MAIN = 0 (important for calculating label jumps!)
  uaddr roff = Read(uaddr, global_MainScriptSize + gp_) + Read(uaddr, global_LargestMissionScriptSize + gp_) - SCRIPT_SIZE;
  //DEBUG_LOG("roff: 0x%08X", roff);

  /// physical address where script will be placed
  uaddr addr = Read(uaddr, global_ScriptSpace + gp_) + roff;
  //DEBUG_LOG("addr: 0x%08X", addr);


  // // // // // // // // // // // // // // // // // // // // // // //
  u8char file_path[PATH_MAX];
  snprintf(file_path, sizeof(file_path), "%s%s", script_workfldr, currentfile);
  SceUID file = sceIoOpen(file_path, PSP_O_RDONLY, 0777);
  if ( file < 0 )
  {
    ERROR_LOG("Opening Userscript '%s' returned 0x%08X", currentfile, file);
    snprintf(buffer, sizeof(buffer), _t("~r~Error: Script can't be opened!?"));
    setTimedTextbox(buffer, 7.00f);
    return;
  }

  CustomScriptClear(addr, SCRIPT_SIZE); // zero script area in ScriptSpace

  // Clear gxt text pool
  DataPool_ResetPtr(&CustomGXTPool);
  memset(&CustomGXTPoolText, 0x00, sizeof(CustomGXTPoolText));

  int opcode = -1;
  byte script[SCRIPT_SIZE] = {0}; // TODO: size
  usize pos = 0, line = 0;
  int tempint;
  float tempflt;
  u8char tempbuf[16];
  u8char readbuf[SCRIPTLINELGT]; // SCRIPTLINELGT is max line length

  u8char label_ch_arr[SUPPORT_LABEL][MAX_LABEL_LENGTH] = {0};
  usize label_pos_arr[SUPPORT_LABEL] = {0};
  usize label_pos_cur = 0;
  u8char unk_label[SUPPORT_LABEL][MAX_LABEL_LENGTH] = {0}; // save unknown labels (placeholder = placeholderbase + array offset)
  usize unk_label_pos_cur = 0;
  int lastif = -1, opcodessinceif = -1;
  //int blockcomment = 0;

  /// read in line by line /////////////////////////////////////////////////////////////////
  while( _fgets(readbuf, SCRIPTLINELGT, file) ) // read txt line by line
  {
    line++;
    u8char *linehandle = readbuf; // create ptr to work with

    /// remove preceding whitespaces and tabs
    while( (*linehandle == ' ') || (*linehandle == '\t') ) linehandle++;

    /// skip comment lines
    if( linehandle[0] == '/' && linehandle[1] == '/' ) continue;

    /// block comments (needs more checks.. maybe later)
    /*if( linehandle[0] == '/' && linehandle[1] == '*' ) { // start
      blockcomment = 1;
      continue;
    }
    if( linehandle[0] == '*' && linehandle[1] == '/' ) { // end
      blockcomment = 0;
      linehandle+=2; // continue after
    }
    if( blockcomment ) // we are inside a commented out block
      continue;
    */

    /// error exit - script too big
    if( pos >= SCRIPT_SIZE ) {
      snprintf(buffer, sizeof(buffer), _t("~r~Error: Script exceeds currently supported size! Sorry"));
      setTimedTextbox(buffer, 7.00f);
      sceIoClose(file);
      return;
    }

    /// clean string
    for( array_uidx i = 0; i < SCRIPTLINELGT-1 && readbuf[i] != '\0'; i++ )
    {
      if( readbuf[i] == '\t' ) readbuf[i] = ' '; // replace tabs
      else if( readbuf[i] == '/' && readbuf[i+1] == '/' ) readbuf[i] = '\0'; // skip comments
      else if( readbuf[i] == '\r' || readbuf[i] == '\n' ) readbuf[i] = '\0'; // remove newlines
    }

    usize len = strlen(linehandle);
    if( len == 0 ) continue; // skip empty line

    /// check type of row
    if( len > 5 && linehandle[4] == ':' && linehandle[5] == ' ' ) // operation (eg: "024C: request_model 172")
    {
      opcodessinceif++;
      usize counter = 0;
      int8 isfuncall = -1;
      u8char *saveptr;
      u8str token = strtok_r(linehandle, " ", &saveptr); // get the first token
      while( token != NULL ) // walk through other tokens
      {
        // // // // // // // // // // // // // // //
        /// opcode
        if( counter == 0 )
        {
          token[4] = 0; // zero out ":"
          snprintf(tempbuf, sizeof(tempbuf), "0x%s", token);
          opcode = strtol(tempbuf, NULL, 0);

          USERSCRIPT_LOG("opcode: 0x%04X", opcode);

          script[pos++] = opcode % 0x100;
          script[pos++] = opcode >> 8;

          /// special case (for later)
          if( opcode == 0x05AE || opcode == 0x05AF || // LCS
            opcode == 0x037A || opcode == 0x037B ) { // VCS
            isfuncall = 3; // first 3 vals without identifier (like 06 for int XX XX XX XX)
          } else isfuncall = 0;
        }

        /// rest are args or text
        else
        {
          if( !STR_EMPTY(token) )
          {
            USERSCRIPT_LOG("arg_%u: '%s'", counter, token);

            if( STR_ENDSWITH_CHAR(token, ')') ) // "x(y,z)" eg.: $3922(38@,10)
            {
              /******
              0@    -> 6C
              14@   -> 7A
              $400  -> E7 90
              $1414 -> EB 86
              $1446 -> EB A6
              $4147 -> F6 33

              inner
              0@ -> 00
              1@ -> 01
              ...

              0 -> 00
              5 -> 05
              ...
              ********/

              for( array_uidx i = 0; i < strlen(token); i++ )
              {
                if( token[i] == '(' ) token[i] = ' ';
                if( token[i] == ')' ) token[i] = '\0';
                if( token[i] == ',' ) token[i] = ' ';
              } //DEBUG_LOG("token '%s' found ", token);

              u8char *saveptrsub = NULL;
              usize subcounter = 0;
              int tempint = 0;
              u8str utoken = strtok_r(token, " ", &saveptrsub); // get the first sub token
              while( utoken ) // walk through other sub tokens
              {
                //DEBUG_LOG("utoken '%s'", utoken);

                if( STR_ENDSWITH_CHAR(utoken, '@') ) // "..@" local variable (eg: 0@ 1@ 2@)
                {
                  utoken[strlen(utoken)-1] = '\0'; // remove the @
                  tempint = strtol(utoken, NULL, 0); // convert

                  if( subcounter == 0 ) { // OUTSIDE  X@( , )
                    script[pos++] = (byte)GTA_ADDR(tempint, 0x6C, 0x6D); // because 0@ is 0xC (for LCS)
                  } else { // INSIDE  (X@, )
                    script[pos++] = (byte)tempint;
                  }

                } else if( STR_STARTSWITH_CHAR(utoken, '$') ) // "$..." global variables (eg: $4028)
                {
                  utoken++; // remove the $
                  tempint = strtol(utoken, NULL, 0); // convert

                  uaddr addr_tempint = (uaddr)&tempint;

                  //eg LCS: $1414  -> 0x0586 -> EB 86 in script
                  script[pos++] = (*(byte*)(addr_tempint+1)) + 0xE6; // TODO: vcs
                  script[pos++] = *(byte*)addr_tempint;

                } else { //must be simple int then
                  tempint = strtol(utoken, NULL, 0); // convert
                  script[pos++] = (byte)tempint;
                }

                subcounter++;
                utoken = strtok_r(NULL, " ", &saveptrsub);
              }

              //snprintf(buffer, sizeof(buffer), "~r~Error: '%s' in line %i not yet supported!", token, line);
              //setTimedTextbox(buffer, 7.00f);
              //sceIoClose(file);
              //return;

            } else if( STR_STARTSWITH_CHAR(token, '$') ) // "$...." global variables (eg: $4028, $PLAYER_CHAR)
            {
              /** LCS *** (PSP) *******************
              533=PLAYER_SKIN    0x215  -> 0x15CE
              536=PLAYER_CHAR    0x218  -> 0x18CE
              540=PLAYER_ACTOR   0x21C  -> 0x1CCE
              560=ONMISSION      0x230  -> 0x30CE

              500          0x1F4  -> 0xF4CD
              512          0x200  -> 0x00CE
              4028         0xFBC  -> 0xBCDB
              ************************************/

              /** VCS *** (PSP) *******************
              782=PLAYER_CHAR   0x30E  -> 0x0ED0
              789=ONMISSION     0x315  -> 0x15D0  D0 15

              500          0x1F4  -> 0xF4CE  CE F4
              ************************************/
              token++; //remove the $
              if( STR_STARTSWITH_CHAR(token, '_') ) token++;

              if( !strcmp(token, "PLAYER_SKIN") ) { // LCS only
                tempint = 533;
              } else if( !strcmp(token, "PLAYER_CHAR") ) {
                tempint = (GameManager.game == GTA_LCS ? 536 : 782);
                if( GameManager.gameEboot == GTA_VCS_ULUS10160_1_01 ) tempint = 759;
                else if( GameManager.gameEboot == GTA_LCS_ULUS10041_1_02 ) tempint = 534;
              } else if( !strcmp(token, "PLAYER_ACTOR") ) { // LCS only
                tempint = 540;
              } else if( !strcmp(token, "ONMISSION") ) {
                tempint = (GameManager.game == GTA_LCS ? 560 : 789);
                if( GameManager.gameEboot == GTA_VCS_ULUS10160_1_01 ) tempint = 766; // for ULUS v1.01
                else if( GameManager.gameEboot == GTA_LCS_ULUS10041_1_02 ) tempint = 558; // for ULUS v1.02
              } else {
                tempint = strtol(token, NULL, 0); // convert
              }
              //DEBUG_LOG("-> %i", tempint);

              uaddr addr_tempint = (uaddr)&tempint;

              //eg LCS: $500  -> 0x01F4  -> 0xF4CD in script
              script[pos++] = GTA_ADDR((*(byte*)(addr_tempint+1)), 0xCC, 0xCD);  // 0x01 + 0xCD = 0xCE
              script[pos++] = *(byte*)addr_tempint; // 0xF4

            } else if ( STR_STARTSWITH_CHAR(token, '#') ) //"#...."  alias
            {
              /// TODO:
              //eg: " 024C: request_model #SCRIPT_SALCHAIR "

              snprintf(buffer, sizeof(buffer), _t("~r~Error: '%s' in line %i not yet supported!"), token, line);
              setTimedTextbox(buffer, 7.00f);
              sceIoClose(file);
              return;
            } else if ( STR_STARTSWITH_CHAR(token, '@') ) // "@....." (eg: @RAYS4_15305 )
            {
              token++; // remove the @
              //DEBUG_LOG("Label = '%s'", token);

              /// error
              if ( GameManager.game == GTA_VCS && strlen(token) < 3 ) { // labels with less than 3 chars sometimes crash the game
                snprintf(buffer, sizeof(buffer), _t("~r~Error: Label '%s' in line %i needs to be 3 or more chars!"), token, line);
                setTimedTextbox(buffer, 7.00f);
                sceIoClose(file);
                return;
              }

              int tempint = 0;

              /// if already in saved label array
              for(array_uidx i = 0; i < SUPPORT_LABEL; i++) { // loop saved labels
                if ( !strcmp(label_ch_arr[i], token) ) {
                  //tempint = 0 - label_pos_arr[i];   // write saved address from array (old.. negative offset like mission script works)
                  tempint = roff + label_pos_arr[i];   // write saved address from array
                  //DEBUG_LOG("%s found in array at position %i", token, i);
                }
              }

              if( tempint == 0 ) { // not found
                /// check if this is a script name in MAIN maybe //////////////////// experimental ////////////////
                uaddr address = 0;
                usize main_size = Read(usize, global_MainScriptSize + gp_);
                uaddr script_space = Read(uaddr, global_ScriptSpace + gp_);
                for( address = script_space; address < script_space + main_size; address++ )
                {
                  u8str curr_string = (u8str)address;
                  if( curr_string[0] == token[0] && curr_string[1] == token[1] ) // first because faster
                  {
                    //DEBUG_LOG("'%s' vs '%s'", token, getString(address, 0));
                    if( !strcmp(token, (u8str)address) )
                    {
                      USERSCRIPT_LOG("string '%s' found @ 0x%08X in mainscript", token, address - script_space);

                      tempint = address - script_space - 2; // 2 is opcode length
                      if( GameManager.game == GTA_VCS ) tempint--; // vcs has additional 0xA as string identifier

                      goto skip_found;
                    }
                  }
                }
                /////////////////////////////////////////////////////////////////////////////////////////////////

                tempint = placeholder + unk_label_pos_cur; // write incremented placeholder

                /// check if label already in unknown array maybe
                bool in_unk_arr = false;
                for( array_uidx i = 0; i < SUPPORT_LABEL; i++ ) // loop unknown labels
                {
                  if ( !strcmp(unk_label[i], token) )
                  {
                    in_unk_arr = true;
                    tempint = placeholder + i; // overwrite placeholder position
                    //DEBUG_LOG("%s found in array at position %i", token, i);
                    break;
                  }
                }

                /// save label in unknown array (if not in already)
                if( !in_unk_arr && (unk_label_pos_cur < SUPPORT_LABEL) )
                {
                  strncpy(unk_label[unk_label_pos_cur], token, sizeof(unk_label[unk_label_pos_cur]));
                  unk_label_pos_cur++;
                }
              }
              //DEBUG_LOG("write 0x%08X", tempint);

              skip_found:

              /// write to script
              script[pos++] = 0x06; // integer (4 Bytes)
              memcpy(&script[pos], (void*)&tempint, sizeof(int));
              pos += 4;
            } else if( STR_ENDSWITH_CHAR(token, '@') ) // "....@" local variable (eg: 0@ 1@ 2@ ... decimal!)
            {
              /** LCS ***
              0x0C = 0@
              0x0D = 1@
              0x0E = 2@
              ...
              ***********/
              token[strlen(token)-1] = '\0'; // remove the @
              tempint = strtol(token, NULL, 0); // convert
              script[pos++] = GTA_ADDR(tempint, 0xC, 0xD); // because 0@ is 0xC (for LCS)
            } else if( STR_STARTSWITH_CHAR(token, '\'') ) // "'xyz'" string
            {
              token++; // remove ' at the beginning
              u8char identifier[MAX_GXT_STRING_SIZE] = {0}; // the games GXT String OR full Custom Text
              if( !STR_ENDSWITH_CHAR(token, '\'') ) // custom text can span multiple tokens
              {
                snprintf(identifier, sizeof(identifier), "%s ", token);
                token = strtok_r(saveptr, "\'", &saveptr); // custom text can have whitespaces.
                strncat(identifier, token, strlen(token));
              } else {
                memcpy(identifier, token, strlen(token)-1);
              }

              USERSCRIPT_LOG("String found: '%s'", identifier);

              extern uaddr ptr_gxtloadadr;

              // not found in GXT
              if( strlen(identifier) > 7 || (Read(wchar, (uaddr)CText_Get((void*)Read(uaddr, ptr_gxtloadadr + gp_), identifier)) == '\0') )
              {
                USERSCRIPT_LOG("not found in GXT.."); // could be custom string or special string at this point

                /// ignore special strings in the following opcodes (like special models eg "MAR_01") that are not in GXT
                if( // LCS
                  opcode == 0x0161 ||  // set_zone_ped_info
                  opcode == 0x0241 ||  // load_special_character
                  opcode == 0x02E9 ||  // load_cutscene
                  opcode == 0x02EB ||  // set_cutscene_anim
                  opcode == 0x02F8 ||  // load_special_model
                  opcode == 0x0357 ||  // undress_char
                  opcode == 0x03A9 ||  // script_name
                  opcode == 0x03D4 ||  // load_mission_audio
                  opcode == 0x0505 ||  // is_player_wearing
                  opcode == 0x0663 ||  // store_player_outfit

                  // VCS
                  opcode == 0x0159 ||  // load_special_character
                  opcode == 0x01D1 ||  // load_special_model
                  opcode == 0x020F ||  // undress_char
                  opcode == 0x0238 ||  // script_name
                  opcode == 0x0257 ||  // load_mission_audio
                  opcode == 0x0318 ||  // is_player_wearing
                  opcode == 0x035B     // is_player_in_info_zone

                  //opcode == 0x0006

                ) {
                  USERSCRIPT_LOG("-> special game string! don't touch");
                  // do nothing
                } else { // custom string!
                  if ( customtextcounter >= MAX_CUSTOM_GXTS )
                  {
                    snprintf(buffer, sizeof(buffer), _t("~r~Error: Custom strings limit of %u reached."), MAX_CUSTOM_GXTS);
                    setTimedTextbox(buffer, 7.00f);
                    sceIoClose(file);
                    return;
                  }

                  wchar identifierW[MAX_GXT_STRING_SIZE];
                  Utf8ToGameEncoding(identifier, identifierW);

                  /// save string as wchar in array
                  CustomGXTPoolText[customtextcounter] = (wstr)DataPool_InsertData(&CustomGXTPool, identifierW, (sized2_wcslen(identifierW) + 1) * sizeof(wchar));
                  if (CustomGXTPoolText[customtextcounter])
                  {
                    USERSCRIPT_LOG("-> custom string! %u (location 0x%08X)", customtextcounter, (uaddr)&CustomGXTPoolText[customtextcounter]);

                    /// replace token with CUSTOM GXT LABEL
                    snprintf(identifier, sizeof(identifier), "CUST_%02u", customtextcounter); // see cheats.c (name has to match obviously)

                    customtextcounter++;
                  } else
                  {
                    snprintf(buffer, sizeof(buffer), _t("~r~Error: Custom GXTs Pool limit of %u wchars reached."), (CUSTOM_GXT_POOL_SIZE / sizeof(wchar)));
                    setTimedTextbox(buffer, 7.00f);
                    sceIoClose(file);
                    return;
                  }
                }
              }

              /// write GXT name to script
              if( GameManager.game == GTA_VCS ) script[pos++] = 0x0A;

              usize ctr = 0;
              while( identifier[ctr] != '\0' )
              {
                script[pos++] = identifier[ctr];
                ctr++;

                if( ctr > 7 ) { // a gxt id string can't be longer than 7 chars!!
                  snprintf(buffer, sizeof(buffer), _t("~r~Error: String '%s' in line %u too long!"), identifier, line);
                  setTimedTextbox(buffer, 7.00f);
                  sceIoClose(file);
                  return;
                }
              }
              if( GameManager.game == GTA_LCS ) {
                while( ctr < 8 ) {
                  script[pos++] = '\0'; // odd? + 00
                  ctr++;
                }
              } else {
                script[pos++] = '\0';
              }
            } else if( isdigit((uchar)token[0]) || isdigit((uchar)token[1]) ) { /// "number"
              /****************************************
              01  0             int
              02  0.0           float
              03  XX            float (uppest byte)    2.0   = 03 40        0x40000000
              04  XX XX         float (upper half)    1.0    = 04 80 3F     0x3F800000
              05  XX XX XX      float               1337.5   = 05 30 A7 44  0x44A73000
              06  XX XX XX XX   int
              07  XX            int  -128 to 127
              08  XX XX         int 128 to ___
              09  XX XX XX XX   float               3.14152  = 09 AA 0E 49 40  0x40490EAA

              0A  String VCS only?!?
              ****************************************/

              /// contains "." then FLOAT
              if( strstr(token, ".") )
              {
                tempflt = (float)atof(token); // convert

                uaddr addr_tempflt = (uaddr)&tempflt;

                if( *(byte*)(addr_tempflt) != 0 ) { // 4 Bytes needed
                  script[pos++] = 0x09;
                  memcpy(&script[pos], (void*)addr_tempflt, 4);
                  pos+=4;
                }
                else if( *(byte*)(addr_tempflt+1) != 0 ) { // 3 Bytes needed
                  script[pos++] = 0x05;
                  memcpy(&script[pos], (void*)(addr_tempflt + 1), 3);
                  pos+=3;
                }
                else if( *(byte*)(addr_tempflt+2) != 0 ) { // 2 Bytes needed
                  script[pos++] = 0x04;
                  memcpy(&script[pos], (void*)(addr_tempflt + 2), 2);
                  pos+=2;
                }
                else if( *(byte*)(addr_tempflt+3) != 0 ) { // 1 Byte needed
                  script[pos++] = 0x03;
                  script[pos++] = *(byte*)(addr_tempflt+3);
                }
                else {  //0 Byte needed because value is 0.0
                  script[pos++] = 0x02;
                }
                /// else INTEGER
              } else {
                tempint = strtol(token, NULL, 0); // convert
                //DEBUG_LOG("tempint: '%i' 0x%08X", tempint, tempint);

                /// special case
                if( isfuncall > 0 ) { // no identifier (like 08 for int XX XX) for 3 first args in function call opcodes
                  script[pos++] = (byte)tempint;
                  isfuncall--;
                }

                /// normal
                else {
                  /// TODO: most common hardcoded for now
                  if( tempint == 0 ) {
                    script[pos++] = 0x01;
                  } else if( tempint == 1 ) {
                    script[pos++] = 0x07;
                    script[pos++] = 0x01;
                  } else if( tempint == -1 ) {
                    script[pos++] = 0x07;
                    script[pos++] = 0xFF;
                  } else
                  {
                    /******************************************************************
                    Examples                              Sanny:
                    0319: set_total_unique_jumps_to 0     // 19 03 01
                    0319: set_total_unique_jumps_to 1     // 19 03 07 01
                    0319: set_total_unique_jumps_to 2     // 19 03 07 02
                    0319: set_total_unique_jumps_to 126   // 19 03 07 7E
                    0319: set_total_unique_jumps_to 127   // 19 03 07 7F
                    0319: set_total_unique_jumps_to 128   // 19 03 08 80 00
                    0319: set_total_unique_jumps_to 129   // 19 03 08 81 00
                    0319: set_total_unique_jumps_to 254   // 19 03 08 FE 00
                    0319: set_total_unique_jumps_to 255   // 19 03 08 FF 00          !
                    0319: set_total_unique_jumps_to 256   // 19 03 08 00 01
                    0319: set_total_unique_jumps_to 80000 // 19 03 06 80 38 01 00
                    0319: set_total_unique_jumps_to -1    // 19 03 07 FF             !
                    0319: set_total_unique_jumps_to -1000 // 19 03 08 18 FC
                    ******************************************************************/

                    /// TODO: !!!
                    //if( *(byte*)(adr+2) != 0 ) { //4 Bytes needed
                      script[pos++] = 0x06; //
                      memcpy((void*)&script[pos], (void*)&tempint, 4);
                      pos+=4;

                    /*} else if( *(byte*)(adr+1) != 0 ) { //2 Bytes needed
                      script[pos++] = 0x08; //
                      script[pos++] = *(byte*)adr;
                      script[pos++] = *(byte*)(adr+1);

                    } else if( *(byte*)adr != 0 ) { //1 Byte needed        eg 172 = 0xAC but sanny uses 08 ?
                      script[pos++] = 0x07; //
                      script[pos++] = *(byte*)adr;

                    } else { //1 Byte needed
                      script[pos++] = 0x01; //0 Byte needed because value is 0
                    }*/
                  }
                }
              }


            } else /// "keyword" (eg: and, or, radius, from, to, model, visibility.. etc)
            {
              // most are to be ignored

              /// constants though
              if( !strcmp(token, "TIMERA") ) {
                script[pos++] = 0x0A; //
              } else if( !strcmp(token, "TIMERB") ) {
                script[pos++] = 0x0B; //
              }

              /// "if and" & "if or"
              if( opcode == 0x00DB || opcode == 0x0078 ) { // LCS & VCS
                opcodessinceif = -1;
                if( !strcmp(token, "and") ) {
                  script[pos++] = 0x07; // int  -128 to 127
                  script[pos++] = 0x00; // 0x00 + number of and conditions (eg 0x4 = 4)
                  USERSCRIPT_LOG("Number of conditions will be adjusted later!");
                } else if( !strcmp(token, "or") ) {
                  script[pos++] = 0x07; // int  -128 to 127
                  script[pos++] = 0x14; // 0x14 + number of or conditions (eg 0x16 = 2, 0x17 = 3 ..)
                  USERSCRIPT_LOG("Number of conditions will be adjusted later!");
                }
                lastif = pos-1;
              }

              if( lastif != -1 ) { // if "lastif" is not -1 then previously there was an "if and" or "if or" opcode which still needs its conditions parameter set!
                if( opcode == 0x004C || opcode == 0x004D || opcode == 0x0021 || opcode == 0x0022 ) { // set it once we reached "goto_if_false" or "goto_if_true"
                  script[lastif] = script[lastif] + opcodessinceif; // add
                  USERSCRIPT_LOG("Last 'if' has %d conditions and is now set!", opcodessinceif);
                  lastif = -1; // reset
                }
              }

              if( GameManager.game == GTA_VCS && opcode == 0x0482 ) { // VCS "building_swap_for_model"
                if( strcmp(token, "enable") == 0 ) {
                  break; // ignore "enable 1"
                }
              }

              // TODO: more?

            }
          } else {
            //DEBUG_LOG("empty arg string");
          }
        }

        // // // // // // // // // // // // // // //
        token = strtok_r(NULL, " ", &saveptr);
        counter++;
      }


      /**************
      C0 04   07 02
      BB 03   09 8B D4 8C 44   09 0C 96 8C C4   09 B4 C8 64 41   04 48 42   07 FD   07 FF
      68 03   09 8B D4 8C 44   09 0C 96 8C C4   09 B4 C8 64 41   04 48 42   07 FE   01
      D0 03   09 8B D4 8C 44   09 0C 96 8C C4   09 B4 C8 64 41
      4E 00

      04C0: set_area_visible 2
      03BB: swap_nearest_building_model 1126.642 -1124.689 14.299 radius 50.0 from #WAREHOUSE3Z to #IZ_VIN
      0368: set_visibility_of_closest_object_of_type 1126.642 -1124.689 14.299 radius 50.0 model #LODEHOUSE3Z visibility 0
      03D0: load_scene 1126.642 -1124.689 14.299
      004E: terminate_this_script


      4C 02   08 AC 00
      90 03
      54 00   CE 18   0C   0D   0E
      75 01   CE 18   0F
      D3 02   0C 0D 0E 10
      A5 00   08 AC 00   0C 0D 10 11
      7A 01   11 0F
      6E 03   CE 18   11
      4E 00

      024C: request_model 172
      0390: load_all_models_now
      0054: get_player_coordinates $PLAYER_CHAR store_to 0@ 1@ 2@
      0175: get_player_heading $PLAYER_CHAR store_to 3@
      02D3: get_ground_z_for_3d_coord 0@ 1@ 2@ store_to 4@
      00A5: create_car 172 at 0@ 1@ 4@ store_to 5@
      017A: set_car_heading 5@ to 3@
      036E: put_player $PLAYER_CHAR in_car 5@
      004E: terminate_this_script

      **************/

      USERSCRIPT_LOG("--------------------------------------");

    } else if( STR_STARTSWITH_CHAR(linehandle, ':') ) { // label (eg ":DONS4_12258")
      linehandle++; // skip the ":"

      u8str token = strtok(strtok(linehandle, "  "), " "); // get rid of whitespace and tabs

      /// error check: SUPPORT_LABEL count
      if( label_pos_cur >= SUPPORT_LABEL ) { //label matches
        snprintf(buffer, sizeof(buffer), _t("~r~Error: Too many labels. (%i is max)"), SUPPORT_LABEL);
        setTimedTextbox(buffer, 7.00f);
        sceIoClose(file);
        return;
      }


      /// error check: label-name already in array
      for( array_uidx k = 0; k < label_pos_cur; k++ ) { // loop found labels array
        USERSCRIPT_LOG("comparing for doubles: '%s' with '%s'", token, label_ch_arr[k]);

        if( !strcmp(token, label_ch_arr[k]) ) { // label matches
          snprintf(buffer, sizeof(buffer), _t("~r~Error: Found already used label '%s' in line %i?"), token, line);
          setTimedTextbox(buffer, 7.00f);
          sceIoClose(file);
          return;
        }

      }

      /// save label-name in array and corresponding placeholder in second array
      if( label_pos_cur < SUPPORT_LABEL ) {
        snprintf(label_ch_arr[label_pos_cur], sizeof(label_ch_arr[label_pos_cur]), "%s", token);

        if( pos == 0 ) { // itsafix! mission script can't start with a :label -> write a NOP so label is at position 2 (- FE FF FF FF)
          script[pos++] = 0x00; //
          script[pos++] = 0x00; //
        }

        label_pos_arr[label_pos_cur] = pos; // save offset in array
        label_pos_cur++;
      }

    /// the following can only happen when opcode is missing (write Opcodes in Sanny is disabled)
    } else if( STR_STARTSWITH_CHAR(linehandle, '$') ) // variable assign opcode (eg "$544 = -144.4412")
    {
      // enable Write Opcodes in Sanny
      // 04 00   DB E7   07 01   //$4071 = 1

      snprintf(buffer, sizeof(buffer), _t("~r~Error: Missing opcode in line %u? (%s)"), line, linehandle); // $...
      setTimedTextbox(buffer, 7.00f);
      sceIoClose(file);
      return;
    } else if( linehandle[strlen(linehandle)-1] == '@' ) { // calculation opcode (eg "78@ == 1")

      // enable Write Opcodes in Sanny
      // 39 00   2F     07 02    //35@ == 2

      snprintf(buffer, sizeof(buffer), _t("~r~Error: Missing opcode in line %i? (%s)"), line, linehandle); // $...
      setTimedTextbox(buffer, 7.00f);
      sceIoClose(file);
      return;
    } else
    {
      // TODO:
      //can be empty row!
      //can be a comment row!
      //can be (eg: 33@ = 1)
      /*snprintf(buffer, sizeof(buffer), "~r~Error: Missing opcode in line %i? (%s)", line, linehandle); //$...
      setTimedTextbox(buffer, 7.00f);
      sceIoClose(file);
      return;*/

      /// but also custom calls.. (this was a test, works for PS2 scm but not PSP)
      /*if( STR_STARTSWITH_CHAR(linehandle, '!') ) {
        linehandle++;

        ///patch the debug menu scroll for LCS
        if( LCS && strcmp(linehandle, "patchDBGMENU") == 0 ) {
          uaddr address = 0;
          usize main_size = Read(usize, global_MainScriptSize + gp_);
          uaddr script_space = Read(uaddr, global_ScriptSpace + gp_);
          for(address = script_space; address < script_space + main_size; address++) {
            if( *(byte*)(address) == 0x4D &&
              *(byte*)(address+15) == 0x0F &&
              *(byte*)(address+31) == 0x07 &&
              *(byte*)(address+52) == 0x0F ) {

              // *(byte*)(address+10) = 0x08;
              // *(byte*)(address+0x24) = 0x08;


              DEBUG_LOG("found @ 0x%08X in mainscript", address - script_space);
              //snprintf(buffer, sizeof(buffer), "found @ 0x%08X in mainscript", address - script_space);
              //setTimedTextbox(buffer, 7.00f);
              //break;
            }
          }


        }

        //setTimedTextbox("custom call found", 7.00f); //
      }*/

    }
  }

  sceIoClose(file);


  USERSCRIPT_LOG("LABELs: %u/%u", label_pos_cur, SUPPORT_LABEL);
  for( array_uidx i = 0; i < SUPPORT_LABEL; i++ )
  {
    if( STR_EMPTY(label_ch_arr[i]) ) break;

    ///USERSCRIPT_LOG("label_ch_arr[%i]: '%s' (pos: %i -> 0x%08X)", i, label_ch_arr[i], label_pos_arr[i], 0 - label_pos_arr[i]); // negative offsets in mission script
    USERSCRIPT_LOG("label_ch_arr[%i]: '%s' (pos: %i -> 0x%08X)", i, label_ch_arr[i], label_pos_arr[i], roff + label_pos_arr[i]); // now positive jump offest
  }

  USERSCRIPT_LOG("UNKNOWN LABELs: %u/%u", unk_label_pos_cur, SUPPORT_LABEL);

  for( array_uidx i = 0; i < SUPPORT_LABEL; i++ )
  {
    if( STR_EMPTY(unk_label[i]) ) break;
    USERSCRIPT_LOG("unk_label[%i]: '%s' (0x%08lX)", i, unk_label[i], placeholder + i);
  }


  /// now fix placeholder for jumps
  for( array_uidx i = 0; i < pos - 4; i++ ) // loop script
  {
    if( script[i] == 0x06 ) // int with 4 Bytes
    {
      for( array_uidx j = 0; j < unk_label_pos_cur; j++) // loop unknown labels array
      {
        int tempint = placeholder + j;

        if( ReadUnaligned(int, (uaddr)(&script[i+1])) == tempint )
        {
          USERSCRIPT_LOG("found placeholder at script position %u", i);

          /// replace placeholder
          for( array_uidx k = 0; k < label_pos_cur; k++ ) { // loop found labels array
            USERSCRIPT_LOG("comparing: '%s' with '%s'", unk_label[j], label_ch_arr[k]);

            if( strcmp(unk_label[j], label_ch_arr[k]) == 0 ) { // label matches
              //USERSCRIPT_LOG("labels match: '%s' (to be replaced with; 0x%08X)", unk_label[j], 0 - label_pos_arr[k]);
              USERSCRIPT_LOG("labels match: '%s' (to be replaced with; 0x%08X)", unk_label[j], roff + label_pos_arr[k]);

              //tempint = 0 - label_pos_arr[k]; // (old.. negative offset like mission script works)
              tempint = roff + label_pos_arr[k];

              WriteUnaligned(iaddr, (uaddr)(&script[i+1]), tempint);
              break;
            }
          }

          /// error goto label not found in Labels
          if( (uint32)tempint == placeholder + j ) { // if tempint not overwriten (ugly)
            snprintf(buffer, sizeof(buffer), _t("~r~Error: Label '%s' not found?!!"), unk_label[j]);
            setTimedTextbox(buffer, 7.00f);
            return;
          }
          i += 4;
          break;
        }
      }
    }
  }

  USERSCRIPT_LOG("script size: %u/%u", pos, SCRIPT_SIZE);

  CustomScriptPlace(script, addr, pos); // "addr" physical address (must be in script space though), "pos" is the length/size

  // char tempbuffffff[2048]; // quick temp printout
  // memset(&tempbuffffff, 0, sizeof(tempbuffffff));
  // for( i = 0; i < (pos < 2048 ? pos : 2048); i++ )
  //   snprintf(tempbuffffff, sizeof(tempbuffffff), "%s %02X", tempbuffffff, script[i]);
  // USERSCRIPT_LOG("SCRIPT: %s", tempbuffffff);

  CustomScriptExecute(addr);
}

void userscripts_create() {
  DEBUG_LOG("%lu: userscript_create()", getGametime());

  resetMeta(); // because used for other cheats too

  userscript_toptions = 0;   // always 0 for now
  userscript_selector = 0;   // cursor in txt selector (top menu) by default
  userscript_draw_lower = false; // disable drawing of lower menu by default
  userscript_options = 0;
  userscript_showoptions = (flag_use_legend ? 12 : 14) - userscript_toptions;
  userscript_selected_val = 0;
  userscript_top = 0;

  userscripts_setreadtxtneeded();

  snprintf(script_workfldr, sizeof(script_workfldr), PLUGIN_USERSCRIPTS_GAME_PATH "%s%s", BOOLGTA_NAME, script_subfldrs, BOOLSTRCUSTOM(!STR_EMPTY(script_subfldrs), "/", ""));
  userscripts_update_array();

  flag_userscripts = true; // only set here!
}

static void userscripts_draw() { // this is the worst code and I'm not proud of it
  float x, y;
  u8char buffer[1024];
  u8char filename[64];

  /// draw title
  drawStringNoVarg(ALIGN_FREE, FONT_DIALOG, SIZE_BIG, SHADOW_OFF, 8.0f, 5.0f, COLOR_USERCHEATS, "User Scripts");

  x = 40.0f; // horizontal menu start
  y = 35.0f; // vertical menu start

  /// draw folder
  if( !STR_EMPTY(script_subfldrs) ) {
    drawStringNoT(ALIGN_RIGHT, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, 410.0f+x-5.0f, 7.0f, COLOR_TEXT, "%s/", script_subfldrs);
  }

    // no longer needed as we auto-create the path and folder
    /* if( userscript_options == 0x80010002 ) { // no folder (doesn't work like this anymore since + countFolder... anyways)
      drawStringNoVarg(ALIGN_CENTER, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, SCREEN_WIDTH/2, SCREEN_HEIGHT/2, COLOR_TEXT, "No user scripts folder found!");
      drawString(ALIGN_CENTER, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, SCREEN_WIDTH/2, SCREEN_HEIGHT/2 + userscript_row_spacing, COLOR_TEXT, "Create '%s%s%s/' and place .txt there", basefolder, folder_scripts, BOOLGTA_NAME);
      return FUNC_ERROR; // no cheats folder
    } */

    if( userscript_cd_scripts_count == 0 ) { // folder found but empty
      drawStringNoVarg(ALIGN_CENTER, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, SCREEN_WIDTH/2, SCREEN_HEIGHT/2 - userscript_row_spacing, COLOR_TEXT, "No UserScript files found!");
      drawString(ALIGN_CENTER, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, SCREEN_WIDTH/2, SCREEN_HEIGHT/2 + userscript_row_spacing, COLOR_TEXT, "Place User Scripts to '" PLUGIN_USERSCRIPTS_GAME_PATH "'", BOOLGTA_NAME);
      return; // no cheats folder
    }
    else if ( !userscript_currentdir_scripts ) { // No memory???
      drawStringNoVarg(ALIGN_CENTER, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, SCREEN_WIDTH/2, SCREEN_HEIGHT/2 - userscript_row_spacing, COLOR_TEXT, "Well... this shouldn't have happened (the PSP has ran out of memory)");
      drawString(ALIGN_CENTER, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, SCREEN_WIDTH/2, SCREEN_HEIGHT/2 + userscript_row_spacing, COLOR_TEXT, "Report this screen to the developers (please)");
      return;
    }

  /// draw UI
  drawUiBox(x-5.0f, y-2.0f, 410.0f, flag_use_legend ? 190.0f : 224.0f, 2.0f, COLOR_UIBORDER, COLOR_UIBACKGROUND); // main


  /// /// /// /// /// /// /// /// /// /// /// /// /// /// /// /// ///

  if( userscript_cd_scripts_count > 0 )
    userscript_draw_lower = true;

  userscript_showoptions = (flag_use_legend ? 12 : 14) - userscript_toptions; // reset

  if ( userscript_showoptions > userscript_cd_scripts_count )
    userscript_showoptions = userscript_cd_scripts_count; // adjust showoptions (there can't be more showoptions than options itself)


  /// draw Scrollbar
  if( (userscript_cd_scripts_count > userscript_showoptions) && userscript_draw_lower ) { // draw only if there are more options than can be displayed
    const float scrollbar_x = 455.0f;
    const float scrollbar_y = 33.0f + ( userscript_toptions ? ((userscript_row_spacing * userscript_toptions) + 8.0f) : 0.0f);
    const float scrollbar_bg_width = 5.0f;
    float scrollbar_bg_height = (flag_use_legend ? 190.0f : 224.0f) - ( userscript_toptions ? ((userscript_row_spacing * userscript_toptions) + 8.0f) : 0.0f);
    const float scrollbar_cursor_height = scrollbar_bg_height * ((float)userscript_showoptions/(float)(userscript_cd_scripts_count-1)); // 1.0 wenn alles sichtbar  0.2 bei 20% sichtbar
    const float scrollbar_cursor_y = scrollbar_y + ((scrollbar_bg_height - scrollbar_cursor_height) / 100.0f * (((float)userscript_top) * 100.0f / ((float)(userscript_cd_scripts_count-userscript_showoptions))) ); /// scroll only when entries move (like it should be)

    if( userscript_top + userscript_showoptions >= userscript_cd_scripts_count-1 ) // when last item is visible -> cursor must be at bottom
      scrollbar_bg_height -= 0.01f; // fix because of blit bug when two rectangles on same position

    drawBox(scrollbar_x, scrollbar_y, scrollbar_bg_width, scrollbar_bg_height, COLOR_BACKGROUND); // background
    drawBox(scrollbar_x, scrollbar_cursor_y, scrollbar_bg_width, scrollbar_cursor_height, COLOR_SCROLLBAR); // cursor
  }

  /// draw the lower Menu
  if(userscript_draw_lower) {

    if ( userscript_selected_val < userscript_top )
      userscript_top = userscript_selected_val;  // for scrolling up with selection

    for(array_uidx i = userscript_top; i < userscript_showoptions + userscript_top; i++, y += userscript_row_spacing)
    {
      // Don't do anything if nothing was allocated
      if ( !userscript_currentdir_scripts || !userscript_currentdir_scripts[i].path ) break;

      // Get info from allocated array
      usize files_folders_count = userscript_currentdir_scripts[i].files_folders_count;

      strcpy(filename, userscript_currentdir_scripts[i].path); // save filename

      #if DEBUG
      if( flag_draw_DBGVALS ) {
        ///draw number
        drawStringNoT(ALIGN_RIGHT, FONT_DIALOG, SIZE_SMALL, SHADOW_OFF, x-10.0f, y+2.0f, RED, "%d", i+1);
      }
      #endif

      if ( i == userscript_selected_val && userscript_selector == 0 ) {
        /// save stuff
        strcpy(currentfile, filename);
        currentdir_files_folders_count = files_folders_count;

        /// draw cursor
        drawBox(x-5.0f, y, 410.0f, 16.0f, COLOR_CURSOR); // float x, float y, float width, float height, CRGBA color
      }

      /// draw name
      COLOR_TEMP = COLOR_CHEAT_OFF;
      if( !is_file_userscript(filename) ) {

        if( FIO_SO_ISDIR(userscript_currentdir_scripts[i].attr) ) { // check folder

          snprintf(buffer, sizeof(buffer), "%s%s", script_workfldr, filename);
          if( files_folders_count > 0 )
            COLOR_TEMP = WHITE;

          else // folder is empty
            COLOR_TEMP = GREY;

          strcat(filename, "/"); // add slash because looks nicer

        } else
          COLOR_TEMP = GREY; // not a valid txt file (grey out)

      } else
        filename[strlen(filename)-getExtensionLength(filename)] = '\0'; // remove extension from displayed name

      drawStringNoTVarg(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, x, y, COLOR_TEMP, filename);
    }
  }

  /// error checks of selected file
  if( is_file_userscript(currentfile) ) { // check for userscript

    /// read in meta data
    if( userscript_readtxtneeded && (userscript_waittime > 0 && getGametime() > userscript_waittime) ) {

      resetMeta();
      userscript_waittime = 0;

      snprintf(buffer, sizeof(buffer), "%s%s", script_workfldr, currentfile);
      SceUID file = sceIoOpen(buffer, PSP_O_RDONLY, 0777);
      if(file >= 0) {

        char readbuf[SCRIPTLINELGT]; // SCRIPTLINELGT is max line length
        int linelimiter = 10; // only search for tags in these first lines (to minimize lag)

        /// read in line by line /////////////////////////////////////////////////////////////////
        while( _fgets(readbuf, SCRIPTLINELGT, file) && linelimiter-- > 0 ) { // read txt line by line

          char *linehandle = readbuf; // create ptr to work with

          /// remove preceding whitespaces and tabs
          while( (*linehandle == ' ') || (*linehandle == '\t') )
            ++linehandle;

          /// check comment
          if( (linehandle[0] == '/' && linehandle[1] == '/') || STR_STARTSWITH_CHAR(linehandle, '#') ) { // check first char is #

            /// skip all comment slashes
            while( (*linehandle == '/') || (*linehandle == '#') )
              ++linehandle;

            char *temphandle = linehandle;

            /// check "Author:" comment
            temphandle = strstr(linehandle, "Author:");
            if( removeNewLineFromString(temphandle) != NULL ) {
              strncpy(meta_author, temphandle+=7, META_AUTH_SIZE);
              meta_author[META_AUTH_SIZE-1] = '\0';
              continue;
            }

            /// check "Version:" comment
            temphandle = strstr(linehandle, "Version:");
            if( removeNewLineFromString(temphandle) != NULL ) {
              strncpy(meta_version, temphandle+=8, META_VERS_SIZE);
              meta_version[META_VERS_SIZE-1] = '\0';
              continue;
            }

            /// check "Category:" comment
            temphandle = strstr(linehandle, "Category:");
            if( removeNewLineFromString(temphandle) != NULL ) {
              strncpy(meta_category, temphandle+=9, META_CATG_SIZE);
              meta_category[META_CATG_SIZE-1] = '\0';
              continue;
            }

            /// check "Date:" comment
            temphandle = strstr(linehandle, "Date:");
            if( removeNewLineFromString(temphandle) != NULL ) {
              strncpy(meta_date, temphandle+=5, META_DATE_SIZE);
              meta_date[META_DATE_SIZE-1] = '\0';
              continue;
            }

            /// check "Time:" comment
            temphandle = strstr(linehandle, "Time:");
            if( removeNewLineFromString(temphandle) != NULL ) {
              strncpy(meta_date, temphandle+=5, META_DATE_SIZE);
              meta_date[META_DATE_SIZE-1] = '\0';
              continue;
            }

            /// check "Description:" comment
            temphandle = strstr(linehandle, "Description:");
            if( removeNewLineFromString(temphandle) != NULL ) {
              strncpy(meta_description, temphandle+=12, META_DESC_SIZE);
              meta_description[META_DESC_SIZE-3] = '.';
              meta_description[META_DESC_SIZE-2] = '.';
              meta_description[META_DESC_SIZE-1] = '\0';
              continue;
            }
          }
        }

        //snprintf(meta_description, sizeof(meta_description), "time = %i", getGametime());

        sceIoClose(file);
        userscript_readtxtneeded = false;

      } else { //could not open file
        //userscript_readfolderneeded = 1; // re-trigger folder read
      }

    }

  }


  #if DEBUG
  if( flag_draw_DBGVALS ) {
    drawStringNoT(ALIGN_RIGHT, FONT_DIALOG, SIZE_SMALL, SHADOW_OFF, 440.0f, 30.0f, RED, "countFilesInFolder = %d", countFilesInFolder(script_workfldr));
    drawStringNoT(ALIGN_RIGHT, FONT_DIALOG, SIZE_SMALL, SHADOW_OFF, 440.0f, 40.0f, RED, "countFoldersInFolder = %d", countFoldersInFolder(script_workfldr));

    drawStringNoT(ALIGN_RIGHT, FONT_DIALOG, SIZE_SMALL, SHADOW_OFF, 440.0f, 55.0f, RED, "userscript_waittime = %d", userscript_waittime);
    drawStringNoT(ALIGN_RIGHT, FONT_DIALOG, SIZE_SMALL, SHADOW_OFF, 440.0f, 70.0f, RED, "gametime = %d", getGametime());

    // drawStringNoT(ALIGN_RIGHT, FONT_DIALOG, SIZE_SMALL, SHADOW_OFF, 440.0f, 120.0f, RED, "counter = %d", counter);
    drawStringNoT(ALIGN_RIGHT, FONT_DIALOG, SIZE_SMALL, SHADOW_OFF, 440.0f, 140.0f, RED, "userscript_top = %d", userscript_top);
    drawStringNoT(ALIGN_RIGHT, FONT_DIALOG, SIZE_SMALL, SHADOW_OFF, 440.0f, 160.0f, RED, "userscript_selected_val = %i", userscript_selected_val);
    drawStringNoT(ALIGN_RIGHT, FONT_DIALOG, SIZE_SMALL, SHADOW_OFF, 440.0f, 180.0f, RED, "userscript_cd_scripts_count = %i", userscript_cd_scripts_count);
    drawStringNoT(ALIGN_RIGHT, FONT_DIALOG, SIZE_SMALL, SHADOW_OFF, 440.0f, 200.0f, RED, "userscript_showoptions = %i", userscript_showoptions);

    // drawStringNoT(ALIGN_RIGHT, FONT_DIALOG, SIZE_SMALL, SHADOW_OFF, 440.0f, 220.0f, RED, "userscript_draw_lower = %i", userscript_draw_lower);
    drawStringNoT(ALIGN_RIGHT, FONT_DIALOG, SIZE_SMALL, SHADOW_OFF, 440.0f, 220.0f, RED, "scripts_folder = " PLUGIN_USERSCRIPTS_GAME_PATH, BOOLGTA_NAME);
    drawStringNoT(ALIGN_RIGHT, FONT_DIALOG, SIZE_SMALL, SHADOW_OFF, 440.0f, 235.0f, RED, "script_workfldr = %s", script_workfldr);
    drawStringNoT(ALIGN_RIGHT, FONT_DIALOG, SIZE_SMALL, SHADOW_OFF, 440.0f, 250.0f, RED, "currentfile = %s", currentfile);
  }
  #endif


  /// draw Legend box
  if( flag_use_legend ) {
    drawLegendBox(3, COLOR_BACKGROUND);

    /// draw button legend
    //drawLegendMessageNoVarg(0, 2, COLOR_TEXT, "L+UP/DOWN: Toggle Menu"); // left side, first row
    //drawLegendMessageNoVarg(1, 2, COLOR_TEXT, "UP/DOWN: Navigate Menu"); // right side, first row
    //drawLegendMessageNoVarg(0, 1, COLOR_TEXT, "LEFT/RIGHT: Navigate files"); // left side, second row
    //drawLegendMessageNoVarg(1, 1, COLOR_TEXT, "TRIANGLE: Open in Editor"); // right side, second row
    //drawLegendMessageNoVarg(0, 0, COLOR_TEXT, ICMDS( ICMDCFG(InteractItem, "Enable/Disable Cheat") )); // left side, third row
    //drawLegendMessageNoVarg(1, 0, COLOR_TEXT, "CIRCLE: Exit to Menu"); // right side, third row


    /// draw data instead
    //drawStringNoTVarg(ALIGN_RIGHT, FONT_DIALOG, SIZE_SMALL, SHADOW_OFF, 440.0f, 10.0f, RED, buffer);
    if( FIO_SO_ISREG(userscript_currentdir_scripts[userscript_selected_val].attr) ) { // its a file
      if( is_file_userscript(currentfile) ) { // and its a txt
        if ( !userscript_readtxtneeded )
        {
          drawLegendMessage(0, 2, COLOR_TEXT, "Author: %s", meta_author); // left side, first row
          drawLegendMessage(1, 2, COLOR_TEXT, "Version: %s", meta_version); // right side, first row
          drawLegendMessage(0, 1, COLOR_TEXT, "Category: %s", meta_category); // left side, second row
          drawLegendMessage(1, 1, COLOR_TEXT, "Date: %s", meta_date); // right side, second row
          drawLegendMessage(0, 0, COLOR_TEXT, "Description: %s", meta_description); // left side, third row
        } else
        {
          drawLegendMessage(0, 2, COLOR_TEXT, "Loading metadata...");
        }
      } else
        drawLegendMessageNoVarg(0, 2, COLOR_TEXT, "This is not a valid UserScript file!"); // left side, first row

    } else { //its a folder
      if( currentdir_files_folders_count > 0 ) {
        drawLegendMessage(1, 2, COLOR_TEXT, "%s Enter Folder", INPUTSTR(Control.config.controlsMenu.InteractItem)); // right side, first row
        drawLegendMessage(1, 1, COLOR_TEXT, "%s Leave Folder", INPUTSTR(Control.config.controlsUserScripts.ExitCurrentDirectory)); // right side, second row
        drawLegendMessage(1, 0, COLOR_TEXT, "%s Exit to Menu", INPUTSTR(Control.config.controlsMenu.ExitEditor)); // right side, third row

      } else {
        drawLegendMessageNoVarg(0, 2, COLOR_TEXT, "This folder is empty!"); // left side, first row
      }
    }
  }
}

static void userscripts_ctrl() {
  if( Control.MenuDirectionalBeingHeld(INPUT_UP) ) {
    if( userscript_selected_val > 0 ) {
      userscript_selected_val--;
      userscripts_setreadtxtneeded();
      resetMeta();
    }

    if( userscript_top > 1 ) { // scroll
      if( userscript_selected_val == 1 )
        userscript_top--;
    }
  }

  else if( Control.MenuDirectionalBeingHeld(INPUT_DOWN) ) {
    if( userscript_showoptions == 1 ) { // handling 1 option only
      if( userscript_selected_val >= userscript_cd_scripts_count-1 )
        userscript_selected_val = userscript_cd_scripts_count-1; // selection = 0;
      else
      {
        userscript_selected_val++;
        userscripts_setreadtxtneeded();
        resetMeta();
      }

      userscript_top = userscript_selected_val;

    } else {
      if ( userscript_selected_val >= userscript_cd_scripts_count-1 )
        userscript_selected_val = userscript_cd_scripts_count-1; // selection = 0;

      else {
        userscript_selected_val++;
        userscripts_setreadtxtneeded();
        resetMeta();

        if( userscript_top + userscript_showoptions < userscript_cd_scripts_count ) { // scroll
          if( userscript_selected_val >= userscript_top + userscript_showoptions-1 )
            userscript_top++;
        }
      }
      if( userscript_top + userscript_showoptions < userscript_cd_scripts_count ) { // scroll
        if( userscript_selected_val == userscript_top + userscript_showoptions-1 )
          userscript_top++;
      }
    }
  }

  if( Control.WasPressedThisFrame(Control.config.controlsUserScripts.ExitCurrentDirectory) ) {
    snprintf(buffer, sizeof(buffer), PLUGIN_USERSCRIPTS_GAME_PATH, BOOLGTA_NAME); // "../userscripts/xCS/"
    if( strcmp(buffer, script_workfldr) != 0 || script_subfldrs[0] != 0x00) { // we are not yet back in root..

      /// remove last folder from working path string
      for(int i = (int)strlen(script_subfldrs); i >= 0; i--) {
        if( script_subfldrs[i] == '/' ) {
          script_subfldrs[i] = 0x00;
          break;
        } else script_subfldrs[i] = 0x00;
      }
      snprintf(script_workfldr, sizeof(script_workfldr), "%s%s%s", buffer, script_subfldrs, (!script_subfldrs[0]) ? "" : "/");

      // Only update HUD if we actually went to parent folder
      userscripts_update_array();
      userscript_selected_val = 0;
      userscript_top = 0;

    } else { // reset to be save
      memset(script_subfldrs, 0, sizeof(script_subfldrs)); // clear
      snprintf(script_workfldr, sizeof(script_workfldr), "%s", buffer);
    }
  }


  if( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) ) { // toggle cheat
    char curr_us_entry[1024];
    snprintf(curr_us_entry, sizeof(curr_us_entry), "%s%s", script_workfldr, currentfile);

    if( doesDirExist(curr_us_entry) && (countFilesInFolder(curr_us_entry) > 0 || (countFoldersInFolder(curr_us_entry) > 0)) ) {  // check folder + not empty
      if ( script_subfldrs[0] ) strcat(script_subfldrs, "/");
      strncat(script_subfldrs, currentfile, strlen(currentfile));

      snprintf(script_workfldr, sizeof(script_workfldr), PLUGIN_USERSCRIPTS_GAME_PATH "%s/", BOOLGTA_NAME, script_subfldrs);
      userscripts_update_array();

      userscript_selected_val = 0;
      userscript_top = 0;

      return;
    }

    if( is_file_userscript(currentfile) ) {
      closeMenu();
      userscript_run(currentfile);

      // // // // // // // // // // // // // // // // // // // //
      //snprintf(buffer, sizeof(buffer), "Success: '%s' executed!", currentfile);
      //setTimedTextbox(buffer, 7.00f);
    }

      ////////////////////////////////////////////////////////////
  }

  if( Control.WasPressedThisFrame(Control.config.controlsMenu.ExitEditor) ) { // exit
    free_userscripts_array();
    flag_userscripts = false;
  }
}
#endif

/********************************************************************************************************
*
* Editor(s)
*
*********************************************************************************************************/
#if EDITORS

static bool flag_editor = false;
static u8char editor_titlebuffer[64];
static const EditorItem *editor_curmenu;

static uint8 editor_menumode      = 0;
static array_size editor_toptions = 0;
static uaddr editor_firstobj      = 0; // first object
static uaddr editor_lastobj       = 0; // last object
static usize editor_blocksize     = 0; // size of object
static array_size editor_blocks   = 0; // blocks available

/// editor position(s) saved globally (init with 0)
array_uidx editor_pedobj_current        = 0;
array_uidx editor_vehicleobj_current    = 0;
array_uidx editor_worldobj_current      = 0;
array_uidx editor_businessobj_current   = 0;
array_uidx editor_pickup_current        = 0;
array_uidx editor_mapicon_current       = 0;
array_uidx editor_vehiclespawn_current  = 0;
array_uidx editor_garage_current        = 0;
array_uidx editor_empire_current        = 0;
array_uidx editor_garageslot_current    = 0;
array_uidx editor_vehicle_current       = 0; // used for multiple
array_uidx editor_buildingsIPL_current  = 0;
array_uidx editor_treadablesIPL_current = 0;
array_uidx editor_dummysIPL_current     = 0;
array_uidx editor_carcolsDAT_current    = 0;
array_uidx editor_pedcolsDAT_current    = 0;
array_uidx editor_particleCFG_current   = 0;
array_uidx editor_pedstatsDAT_current   = 0;
array_uidx editor_weaponDAT_current     = 0;
array_uidx editor_timecycDAT_current    = 0;
array_uidx editor_ide_current           = 0; // 453 = LCS: "plnt_pipepart01" aka ocean-pipe
static usize editor_temp_blocksize      = 0; // special

static uint32 editor_wasused = 0; // if > 0 at least one value was changed

static const float editor_row_spacing = 15.f; // pixels between rows

static array_uidx editor_block_current;
static uaddr editor_base_adr;
static usize editor_options;       // available options (set later)
static usize editor_showoptions;   // the number of value rows that should be displayed at once (0 to 2 possible)
static bool editor_draw_lower;    // some have no data in slots -> those can be disabled here
static bool editor_selector;      // is 1 if cursor in topmenu --- 0 when in values
static uint32 editor_selection_top; // selected topmenu option
static uint32 editor_selection_val; // selected option in values number
static usize editor_top;           // the values option on top when there are more options than editor_showoptions
static int editor_cur_type;      // value type
static bool editor_trigger;       // triggers something like teleporting for pickups / set current car for vehicle editors etc

static uint32 waittime = 0;

static void optionAdjust() {
  editor_options = 0;
  editor_showoptions = (flag_use_legend ? 12 : 14) - editor_toptions; // the number of value rows that should be displayed at once (0 to 2 possible)

  while( editor_curmenu[editor_options].name != NULL )
    editor_options++; // calculate number of editor_options

  if ( editor_showoptions > editor_options )
    editor_showoptions = editor_options; // adjust editor_showoptions (there can't be more "editor_showoptions" than "editor_options" itself)
}

void editor_create(uint8 mode, array_size toptions, const u8str editortitle, const EditorItem *editor_menu, uaddr first_obj, usize block_size, usize blocks) {
  DEBUG_LOG("%lu: editor_create() ..'%s'", getGametime(), editortitle);

  snprintf(editor_titlebuffer, sizeof(editor_titlebuffer), "Editor - %s", _t(editortitle));

  editor_menumode = mode;
  editor_toptions = toptions;
  editor_curmenu = editor_menu;
  editor_blocksize = block_size;
  editor_blocks = blocks;
  editor_firstobj = first_obj;
  editor_lastobj = editor_firstobj + (editor_blocks * editor_blocksize);
  editor_base_adr = 0;
  editor_draw_lower = false;
  editor_selector = true;
  editor_selection_top = editor_toptions-1;
  editor_selection_val = 0;
  editor_top = 0;
  editor_cur_type = 0;
  editor_trigger = false;
  editor_wasused = 0;

  optionAdjust();

  flag_editor = true; // only set here!
}

static void editor_draw() {
  char buffer[128];
  char buffer_top0[128]; // top option
  char buffer_top1[128]; // top option 2

  const char *val;

  /// color sample box
  float box_w = 200.0f;
  float box_h = 40.0f;
  CRGBA cur_color = COLOR32(0);


  /// draw title
  drawStringNoTVarg(ALIGN_FREE, FONT_DIALOG, SIZE_BIG, SHADOW_OFF, 8.0f, 5.0f, COLOR_EDITOR, editor_titlebuffer);

  /// draw the upper Menu
  float x = 40.0f; // horizontal menu start
  float y = 35.0f; // vertical menu start

  /// draw UI
  if( editor_toptions > 0 ) {
    float topmenuheight = 20.0f;
    if( editor_menumode == EDITOR_GARAGE)
      topmenuheight = 35.0f;
    drawUiBox(x-5.0f, y-2.0f, 410.0f, topmenuheight, 2.0f, COLOR_UIBORDER, COLOR_UIBACKGROUND); // x, y, width, height, border, color, color
  } drawUiBox(x-5.0f, y-2.0f, 410.0f, flag_use_legend ? 194.0f : 224.0f, 2.0f, COLOR_UIBORDER, COLOR_UIBACKGROUND); // main

  //+//+//+//+//+/+//+//+//+//+//+//+//+//+//+//+//+//+//+//+//+//+//+//+////+//+//+//+//+/+//+//+//+//+//+//+//+//

  switch(editor_menumode) {
    case EDITOR_PEDOBJ:
      editor_block_current = editor_pedobj_current;
      editor_base_adr = editor_firstobj + (editor_block_current * editor_blocksize); // calc base address
      if( getPedObjectIsActive(editor_base_adr) ) {
        snprintf(buffer_top0, sizeof(buffer_top0), "%s: %u/%u      %s: %i    %s: %s", _t("Slot"), editor_block_current+1, editor_blocks, _t("ID"), getPedID(editor_base_adr), _t("Name"), getModelNameViaID(getPedID(editor_base_adr), waittime)); // block menu(getPedModelByID was replaced)
        editor_draw_lower = true; // there is a PED here
      } else {
        snprintf(buffer_top0, sizeof(buffer_top0), "%s: %u/%u", _t("Slot"), editor_block_current+1, editor_blocks); // block menu
        editor_draw_lower = false;  // no active PED -> not allowed to draw lower menu
        editor_selector = true; // don't allow going to down_menu
      }
      break;

    case EDITOR_VEHICLEOBJ:
      editor_block_current = editor_vehicleobj_current;
      editor_base_adr = editor_firstobj + (editor_block_current * editor_blocksize); // calc base address
      if( getVehicleObjectIsActive(editor_base_adr) ){
        // snprintf(buffer_top1, sizeof(buffer_top1), "%s", getRealVehicleNameViaID(getVehicleID(editor_base_adr))); // buffer_top1 kurz zweckentfremden!
        // if( STR_EMPTY(buffer_top1) ) // some vehicles don't have translations..
        //   snprintf(buffer_top1, sizeof(buffer_top1), "%s", getGxtIdentifierForVehicleViaID(getVehicleID(editor_base_adr))); // ..use the GXT identifier-name then

        u8str vehicle_name = getRealVehicleNameViaID(getVehicleID(editor_base_adr));
        if ( !vehicle_name || !(*vehicle_name) ) vehicle_name = getGxtIdentifierForVehicleViaID(getVehicleID(editor_base_adr));

        snprintf(buffer_top0, sizeof(buffer_top0), "%s: %u/%u      %s: %i    %s: %s", _t("Slot"), editor_block_current+1, editor_blocks, _t("ID"), getVehicleID(editor_base_adr), _t("Name"), vehicle_name); // block menu

        editor_draw_lower = true; // there is a Vehicle here
      } else {
        snprintf(buffer_top0, sizeof(buffer_top0), "%s: %u/%u", _t("Slot"), editor_block_current+1, editor_blocks ); // block menu
        editor_draw_lower = false; // no active Vehicle here -> not allowed to draw lower menu
        editor_selector = true; // don't allow going to down_menu
      }
      break;

    case EDITOR_WORLDOBJ:
      editor_block_current = editor_worldobj_current;
      editor_base_adr = editor_firstobj + (editor_block_current * editor_blocksize); // calc base address
      if( getWorldObjectIsActive(editor_base_adr) ){
        snprintf(buffer_top0, sizeof(buffer_top0), "%s: %u/%u      %s: %i    %s: %s", _t("Slot"), editor_block_current+1, editor_blocks, _t("ID"), Read(uint16, editor_base_adr+0x58), _t("Name"), getModelNameViaID(Read(uint16, editor_base_adr+0x58), waittime)); // block menu
        editor_draw_lower = true; // there is a obj here
      } else {
        snprintf(buffer_top0, sizeof(buffer_top0), "%s: %u/%u", _t("Slot"), editor_block_current+1, editor_blocks ); // block menu
        editor_draw_lower = false; // no active obj here -> not allowed to draw lower menu
        editor_selector = true; // don't allow going to down_menu
      }
      break;

  /*case EDITOR_BUSINESSOBJ:
      editor_block_current = editor_businessobj_current;
      editor_base_adr = editor_firstobj + (editor_block_current * editor_blocksize); // calc base address
      if( getWorldObjectIsActive(editor_base_adr) ){
        snprintf(buffer_top0, sizeof(buffer_top0), "%s: %u/%u      %s: %i    %s: %s", _t("Slot"), editor_block_current+1, editor_blocks, _t("ID"), Read(uint16, editor_base_adr+0x58), _t("Name"), getModelNameViaID(Read(uint16, editor_base_adr+0x58), waittime) ); // block menu
        editor_draw_lower = true; // there is a obj here
      } else {
        snprintf(buffer_top0, sizeof(buffer_top0), "%s: %u/%u", _t("Slot"), editor_block_current+1, editor_blocks ); // block menu
        editor_draw_lower = false; // no active obj here -> not allowed to draw lower menu
        editor_selector = true; // don't allow going to down_menu
      }
      break;*/

    case EDITOR_PICKUPS:
      editor_block_current = editor_pickup_current;
      editor_base_adr = editor_firstobj + (editor_block_current * editor_blocksize); // calc base address
      if( getPickupIsActive(editor_base_adr) ){ // getPickupIsCollectable() alternative
        snprintf(buffer_top0, sizeof(buffer_top0), "%s: %u/%u      %s: %i    %s: %s", _t("Slot"), editor_block_current+1, editor_blocks, _t("ID"), getPickupID(editor_base_adr), _t("Name"), getPickupNameByID(getPickupID(editor_base_adr))); // block menu
        editor_draw_lower = true;
      } else {
        snprintf(buffer_top0, sizeof(buffer_top0), "%s: %u/%u", _t("Slot"), editor_block_current+1, editor_blocks ); // block menu
        editor_draw_lower = false; // not allowed to draw lower menu
        editor_selector = true; // don't allow going to down_menu
      }
      break;

    case EDITOR_MAPICONS:
      editor_block_current = editor_mapicon_current;
      editor_base_adr = editor_firstobj + (editor_block_current * editor_blocksize); // calc base address
      if( getMapiconIsActive(editor_base_adr) ){
        if( getMapiconID(editor_base_adr) == 0 ) // objective (destination, enemy, etc)
        {
          snprintf(buffer_top0, sizeof(buffer_top0), "%s: %u/%u      %s: %s   %s: %s", _t("Slot"), editor_block_current+1, editor_blocks, _t("Icon"), getMapiconNameByID(getMapiconID(editor_base_adr)), _t("Type"), getMapiconTypeName(editor_base_adr) ); //block menu
        }
        else
          snprintf(buffer_top0, sizeof(buffer_top0), "%s: %u/%u      %s: %s", _t("Slot"), editor_block_current+1, editor_blocks, _t("Icon"), getMapiconNameByID(getMapiconID(editor_base_adr)) ); // block menu
        editor_draw_lower = true;
      } else {
        snprintf(buffer_top0, sizeof(buffer_top0), "%s: %u/%u", _t("Slot"), editor_block_current+1, editor_blocks ); // block menu
        editor_draw_lower = false; // not allowed to draw lower menu
        editor_selector = true; // don't allow going to down_menu
      }
      break;

    case EDITOR_STATS:
      editor_block_current = 0; // not used
      break;

    case EDITOR_GARAGE:
      // garage doesn't use editor_block_current but 2 globals directly
      editor_base_adr = editor_firstobj + (editor_garage_current * editor_blocksize * 4) + (editor_garageslot_current * editor_blocksize); // calc base address

      snprintf(buffer_top0, sizeof(buffer_top0), "%s: %i", _t("Slot"), editor_garageslot_current+1 );
      if( getGarageVehicleSlotIsActive(editor_base_adr) ){ // vehicle id for detecting if slot is used
        ///print vehicle name
        /*snprintf(buffer_top1, sizeof(buffer_top1), "%s", getRealVehicleNameViaID(Read(uint16, editor_base_adr))); // buffer_top1 kurz zweckentfremden!
        if( STR_EMPTY(buffer_top1) ) // some vehicles don't have translations..
          snprintf(buffer_top1, sizeof(buffer_top1), "%s", getGxtIdentifierForVehicleViaID(Read(uint16, editor_base_adr))); // ..use the GXT identifier-name then
        snprintf(buffer_top0, sizeof(buffer_top0), "%s     '%s'", buffer_top0, buffer_top1);*/
        editor_draw_lower = true; // allowed

      } else {
        editor_draw_lower = false; // no active -> not allowed to draw lower menu
        editor_selector = true; // don't allow going to down_menu
      }

      snprintf(buffer_top1, sizeof(buffer_top1), "%s: %s", _t("Garage"), GameManager.game == GTA_LCS ? lcs_garagenames[editor_garage_current] : vcs_garagenames[editor_garage_current]);
      break;

    case EDITOR_VEHWORLDSPAWNS:
      editor_block_current = editor_vehiclespawn_current;
      editor_base_adr = editor_firstobj + (editor_block_current * editor_blocksize); // calc base address
      if( getVehicleWorldSpawnSlotIsActive(editor_base_adr) ){ // getPickupIsCollectable() alternative
        u8str vehicle_name = getRealVehicleNameViaID(Read(uint16, editor_base_adr));
        if ( STR_EMPTY(vehicle_name) ) vehicle_name = getGxtIdentifierForVehicleViaID(Read(uint16, editor_base_adr)); // some vehicles don't have translations ..use the GXT identifier-name then

        snprintf(buffer_top0, sizeof(buffer_top0), "%s: %u/%u      %s: %i    %s: %s", _t("Slot"), editor_block_current+1, editor_blocks, _t("ID"), Read(uint16, editor_base_adr), _t("Name"), vehicle_name);

        ///add custom created indicator
        if( isCustomParkedVehicleSpawnViaSlot(editor_block_current) )
          strcat(buffer_top0, " (custom)");

        editor_draw_lower = true;
      } else {
        snprintf(buffer_top0, sizeof(buffer_top0), "%s: %u/%u", _t("Slot"), editor_block_current+1, editor_blocks ); // block menu
        editor_draw_lower = false; // not allowed to draw lower menu
        editor_selector = true; // don't allow going to down_menu
      }
      break;

    case EDITOR_EMPIRE:
      editor_block_current = editor_empire_current;
      editor_base_adr = editor_firstobj + (editor_block_current * 4); // calc base address //
      snprintf(buffer_top0, sizeof(buffer_top0), "%s: %u/%u", _t("Business"), editor_block_current+1, editor_blocks); // block menu
      editor_draw_lower = true;
      break;


    //********//********//********//********//********//********//********//********//********//********//********//********//********//

    case EDITOR_IDE:
      editor_block_current = editor_ide_current;
      editor_base_adr = editor_firstobj + (editor_block_current * editor_blocksize); // calc base address

      if( ValidMemAddress(Read(uaddr, editor_base_adr)) ){ // there is a pointer here
        snprintf(buffer_top0, sizeof(buffer_top0), "%s: %u/%u      %s: '%s'   %s: %s", _t("No."), editor_block_current, editor_blocks-1, _t("Type"), getIdeTypeName(Read(uint8, Read(uaddr, editor_base_adr)+0x10)), _t("Name"), getModelNameViaHash(Read(uint32, Read(uaddr, editor_base_adr)+0x8), waittime)); //block menu
        editor_draw_lower = true;

        editor_base_adr = Read(uaddr, editor_base_adr);
        uint8 ide_type = Read(uint8, editor_base_adr+0x10);
        editor_temp_blocksize = getIdeSlotSizeByType(ide_type); // hardcoded though
        if( ide_type == 0x01 ) // obj
          editor_curmenu = GameManager.game == GTA_LCS ? lcs_ide_obj_menu : vcs_ide_obj_menu;
        else if( ide_type == 0x03 ) // tobj
          editor_curmenu = GameManager.game == GTA_LCS ? lcs_ide_tobj_menu : vcs_ide_tobj_menu;
        else if( ide_type == 0x04 ) // weap
          editor_curmenu = GameManager.game == GTA_LCS ? lcs_ide_weap_menu : vcs_ide_weap_menu;
        else if( ide_type == 0x05 ) { // hier
          //editor_curmenu = GameManager.game == GTA_LCS ? lcs_ide_hier_menu : vcs_ide_hier_menu; // empty
          editor_curmenu = GameManager.game == GTA_LCS ? lcs_ide_menu : vcs_ide_menu; //don't replace - use base
        } else if( ide_type == 0x06 ) // cars
          editor_curmenu = GameManager.game == GTA_LCS ? lcs_ide_cars_menu : vcs_ide_cars_menu;
        else if( ide_type == 0x07 ) // ped
          editor_curmenu = GameManager.game == GTA_LCS ? lcs_ide_ped_menu : vcs_ide_ped_menu;

        optionAdjust(); // "re-adjust"

      } else {
        snprintf(buffer_top0, sizeof(buffer_top0), "%s: %u/%u", _t("No."), editor_block_current, editor_blocks-1 ); // block menu
        editor_draw_lower = false; // not allowed to draw lower menu
        editor_selector = true; // don't allow going to down_menu
        editor_temp_blocksize = 0x4; // size of pointer
      }
      break;


    case EDITOR_HANDLINGCFG: // multiple vehicles share the same handling slot!
        editor_block_current = editor_vehicle_current;

        if( editor_block_current < (uint32)getFirstIdeOfType(MODELINFO_VEHICLE) )
          editor_block_current = (uint32)getFirstIdeOfType(MODELINFO_VEHICLE);

        if( editor_block_current > (uint32)getLastIdeOfType(MODELINFO_VEHICLE) )
          editor_block_current = (uint32)getLastIdeOfType(MODELINFO_VEHICLE);

        editor_base_adr = editor_firstobj + (editor_block_current * editor_blocksize); // calc base address

        if( Read(uaddr, editor_base_adr) && Read(uint8, Read(uaddr, editor_base_adr) + 0x10 ) == MODELINFO_VEHICLE ) { // there is a pointer here AND its vehicle type
          snprintf(buffer_top0, sizeof(buffer_top0), "%s: %u    %s: %s    %s: %s", _t("ID"), editor_block_current, _t("GXT"), getGxtIdentifierForVehicleViaID(editor_block_current), _t("Name"), getRealVehicleNameViaID(editor_block_current));
          editor_temp_blocksize = GameManager.game == GTA_LCS ? 0xF0 : 0xE0; // TODO: (var_handlingcfgslotsize)
          editor_base_adr = getAddressOfHandlingSlotForID(editor_block_current);
          editor_draw_lower = true;
        } else {
          snprintf(buffer_top0, sizeof(buffer_top0), "%s: %u/%u", _t("No."), editor_block_current, editor_blocks ); // block menu
          editor_draw_lower = false; // not allowed to draw lower menu
          editor_selector = true; // don't allow going to down_menu
          editor_temp_blocksize = 0x4; // back to size of pointer
          editor_block_current++;
        }
      break;

    case EDITOR_BUILDINGSIPL:
      editor_block_current = editor_buildingsIPL_current;
      editor_base_adr = editor_firstobj + (editor_block_current * editor_blocksize); // calc base address
      if( Read(uint16, editor_base_adr+0x58) ){
        snprintf(buffer_top0, sizeof(buffer_top0), "%s: %u/%u      %s: %i   %s: %s", _t("No."), editor_block_current, editor_blocks-1, _t("ID"), Read(uint16, editor_base_adr+0x58), _t("Name"), getModelNameViaID(Read(uint16, editor_base_adr+0x58), waittime)); //block menu
        editor_draw_lower = true;
      } else {
        snprintf(buffer_top0, sizeof(buffer_top0), "%s: %u/%u", _t("No."), editor_block_current, editor_blocks-1 ); // block menu
        editor_draw_lower = false; // not allowed to draw lower menu
        editor_selector = true; // don't allow going to down_menu
      }
      break;

    case EDITOR_TREADABLESIPL:
      editor_block_current = editor_treadablesIPL_current;
      editor_base_adr = editor_firstobj + (editor_block_current * editor_blocksize); // calc base address
      if( Read(uint16, editor_base_adr+0x58) ){
        snprintf(buffer_top0, sizeof(buffer_top0), "%s: %u/%u      %s: %i   %s: %s", _t("No."), editor_block_current, editor_blocks-1, _t("ID"), Read(uint16, editor_base_adr+0x58), _t("Name"), getModelNameViaID(Read(uint16, editor_base_adr+0x58), waittime)); //block menu
        editor_draw_lower = true;
      } else {
        snprintf(buffer_top0, sizeof(buffer_top0), "%s: %u/%u", _t("No."), editor_block_current, editor_blocks-1 ); // block menu
        editor_draw_lower = false; // not allowed to draw lower menu
        editor_selector = true; // don't allow going to down_menu
      }
      break;

    case EDITOR_DUMMYSIPL:
      editor_block_current = editor_dummysIPL_current;
      editor_base_adr = editor_firstobj + (editor_block_current * editor_blocksize); // calc base address
      if( Read(uint16, editor_base_adr+0x58) ){
        snprintf(buffer_top0, sizeof(buffer_top0), "%s: %u/%u      %s: %i   %s: %s", _t("No."), editor_block_current, editor_blocks-1, _t("ID"), Read(uint16, editor_base_adr+0x58), _t("Name"), getModelNameViaID(Read(uint16, editor_base_adr+0x58), waittime)); //block menu
        editor_draw_lower = true;
      } else {
        snprintf(buffer_top0, sizeof(buffer_top0), "%s: %u/%u", _t("No."), editor_block_current, editor_blocks-1 ); // block menu
        editor_draw_lower = false; // not allowed to draw lower menu
        editor_selector = true; // don't allow going to down_menu
      }
      break;

    case EDITOR_CARCOLSDAT:
      editor_block_current = editor_carcolsDAT_current;
      editor_base_adr = editor_firstobj + (editor_block_current * editor_blocksize); // calc base address
      snprintf(buffer_top0, sizeof(buffer_top0), "%s: %u/%u", _t("Color"), editor_block_current, editor_blocks-1); // block menu
      editor_draw_lower = true;

      /// draw color box
      if( GameManager.game == GTA_LCS ) cur_color = COLOR32(Read(uint32, editor_base_adr));
      else {
        cur_color = COLOR32(Read(uint32, editor_base_adr));
        cur_color.a = 255;
      }
      drawBox((SCREEN_WIDTH/2) - (box_w/2), 200.0f-box_h, box_w, box_h, cur_color); // x, y, width, height, color
      break;

    case EDITOR_PEDCOLSDAT: //VCS only
      editor_block_current = editor_pedcolsDAT_current;
      editor_base_adr = editor_firstobj + (editor_block_current * editor_blocksize); // calc base address
      snprintf(buffer_top0, sizeof(buffer_top0), "%s: %u/%u", _t("Color"), editor_block_current, editor_blocks-1); // block menu
      editor_draw_lower = true;

      /// draw color box
      cur_color = COLOR32(Read(uint32, editor_base_adr));
      cur_color.a = 255;
      drawBox((SCREEN_WIDTH/2) - (box_w/2), 200.0f-box_h, box_w, box_h, cur_color); // x, y, width, height, color
      break;

    case EDITOR_PARTICLECFG:
      editor_block_current = editor_particleCFG_current;
      editor_base_adr = editor_firstobj + (editor_block_current * editor_blocksize); // calc base address
      snprintf(buffer_top0, sizeof(buffer_top0), "%s: %u/%u", _t("No."), editor_block_current, editor_blocks-1); // block menu
      editor_draw_lower = true;
      break;

    case EDITOR_PEDSTATSDAT:
      editor_block_current = editor_pedstatsDAT_current;
      editor_base_adr = editor_firstobj + (editor_block_current * editor_blocksize); // calc base address
      snprintf(buffer_top0, sizeof(buffer_top0), "%s: %u/%u", _t("No."), editor_block_current, editor_blocks-1); // block menu
      editor_draw_lower = true;
      break;

    case EDITOR_WEAPONDAT:
      editor_block_current = editor_weaponDAT_current;
      editor_base_adr = editor_firstobj + (editor_block_current * editor_blocksize); // calc base address
      snprintf(buffer_top0, sizeof(buffer_top0), "%s: %u/%u      %s: %i   %s: %s", _t("No."), editor_block_current, editor_blocks-1, _t("ID"), Read(uint16, editor_base_adr+0x60), _t("Name"), (Read(uint16, editor_base_adr+0x60) > 0) ? getModelNameViaID(Read(uint16, editor_base_adr+0x60), waittime) : "Unarmed"); //block menu
      editor_draw_lower = true;
      break;

  case EDITOR_TIMECYCDAT:
      editor_block_current = editor_timecycDAT_current;
      int weather = editor_block_current / 24;
      int time = editor_block_current % 24;
      editor_base_adr = editor_firstobj + (8 * time) + weather;
      snprintf(buffer_top0, sizeof(buffer_top0), "%s: %s   %s: %02i:00", _t("Weather"), _t( GameManager.game == GTA_LCS ? weather_lcs[weather] : weather_vcs[weather] ), _t("Time"), time); //block menu
      editor_draw_lower = true;

      // LCS & VCS!
      editor_temp_blocksize = 0x2bf0; // TODO: ???
      break;


    default:
      break;
  }
  //+//+//+//+//+/+//+//+//+//+//+//+//+//+//+//+//+//+//+//+//+//+//+//+////+//+//+//+//+/+//+//+//+//+//+//+//+//


  /// draw block/object selection menu line(s) #ugly
  if( editor_selector == 1 ) { // in topmenu
    if ( editor_selection_top == 0 ) {
      if( editor_toptions == 1 ) {
        drawStringNoTVarg(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, x, y, COLOR_CHEAT_ON, buffer_top0);
      }
      if( editor_toptions == 2 ) {
        drawStringNoTVarg(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, x, y, COLOR_CHEAT_OFF, buffer_top1);
        drawStringNoTVarg(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, x, y+editor_row_spacing, COLOR_CHEAT_ON, buffer_top0);
      }

    } else {
      if( editor_toptions == 1 ) {
        drawStringNoTVarg(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, x, y, COLOR_CHEAT_OFF, buffer_top0);
      }
      if( editor_toptions == 2 ) {
        drawStringNoTVarg(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, x, y, COLOR_CHEAT_ON, buffer_top1);
        drawStringNoTVarg(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, x, y+editor_row_spacing, COLOR_CHEAT_OFF, buffer_top0);
      }
    }
  } else {
    if( editor_toptions == 1 )
      drawStringNoTVarg(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, x, y, COLOR_CHEAT_OFF, buffer_top0);
    if( editor_toptions == 2 ) {
      drawStringNoTVarg(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, x, y, COLOR_CHEAT_OFF, buffer_top1);
      drawStringNoTVarg(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, x, y+editor_row_spacing, COLOR_CHEAT_OFF, buffer_top0);
    }
  }

  /// draw Scrollbar
  if( (editor_options > editor_showoptions) && editor_draw_lower ) { // draw only if there are more options than can be displayed
    float scrollbar_x = 455.0f;
    float scrollbar_y = 33.0f + ( editor_toptions ? ((editor_row_spacing * editor_toptions) + 8.0f) : 0.0f);
    float scrollbar_bg_width = 5.0f;
    float scrollbar_bg_height = (flag_use_legend ? 194.0f : 224.0f) - ( editor_toptions ? ((editor_row_spacing * editor_toptions) + 8.0f) : 0.0f);
    float scrollbar_cursor_height = scrollbar_bg_height * ((float)editor_showoptions/(float)(editor_options-1));  //1.0 wenn alles sichtbar   0.2 bei 20% sichtbar
    float scrollbar_cursor_y = scrollbar_y + ((scrollbar_bg_height - scrollbar_cursor_height) / 100.0f * (((float)editor_top) * 100.0f / ((float)(editor_options-editor_showoptions))) ); // scroll only when entries move (like it should be)

    if( editor_top+editor_showoptions >= editor_options-1 ) // when last item is visible -> cursor must be at bottom
      scrollbar_bg_height -= 0.01f; // fix because of blit bug when two rectangles on same position

    drawBox(scrollbar_x, scrollbar_y, scrollbar_bg_width, scrollbar_bg_height, COLOR_BACKGROUND); //background
    drawBox(scrollbar_x, scrollbar_cursor_y, scrollbar_bg_width, scrollbar_cursor_height, COLOR_SCROLLBAR); //cursor
  }

  /// draw the lower Menu
  if(editor_toptions)
    y += (editor_row_spacing*editor_toptions) + 8; // adjusted y for start of values here (depending on topmenu items)

  if(editor_draw_lower) {

    if ( editor_selection_val < editor_top )
      editor_top = editor_selection_val;  // for scrolling up with selection

    /// work
    for(uint32 i=editor_top; i < editor_showoptions+editor_top; i++, y += editor_row_spacing) {
      if ( i == editor_selection_val && editor_selector == 0) {
        COLOR_TEMP = COLOR_CHEAT_ON;
        editor_cur_type = editor_curmenu[editor_selection_val].type;
      } else {
        COLOR_TEMP = COLOR_CHEAT_OFF;
        if( !editor_curmenu[i].edit_bool )
          COLOR_TEMP = LGREY; // COLOR_TEXT;
        if( editor_curmenu[i].type == TYPE_DUMMY )
          COLOR_TEMP = COLOR_TEXT;

        if( i == editor_top && editor_curmenu[i-1].name != NULL ) // lower alpha for first row if not first menu entry
          COLOR_TEMP.a -= 0x55;

        if( i == editor_showoptions+editor_top-1 && editor_curmenu[i+1].name != NULL ) // lower alpha for last row if not last menu entry
          COLOR_TEMP.a -= 0x55;
      }

      #if DEBUG
      if( flag_draw_DBGVALS ) {
        ///draw offset
        if( editor_curmenu[i].type != TYPE_DUMMY ) {
          drawStringNoT(ALIGN_RIGHT, FONT_DIALOG, SIZE_SMALL, SHADOW_OFF, x-5.0f, y+2.0f, RED, "0x%X", editor_curmenu[i].addr_offset);
        }
      }
      #endif

      ///Name selected
      drawStringNoTVarg(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, x, y, COLOR_TEMP, (u8str)editor_curmenu[i].name);

      if( editor_curmenu[i].function ) { // use the function to take care of everything
        val = editor_curmenu[i].function(FUNC_CT(FUNC_GET_STRING), editor_base_adr, editor_curmenu[i].addr_offset+editor_base_adr, EDITMARGS( .steps = (usize)editor_curmenu[i].step ));
        snprintf(buffer, sizeof(buffer), "%s%s", val, editor_curmenu[i].postfix );

      } else { // plain value editing
        uaddr adr = editor_curmenu[i].addr_offset+editor_base_adr;
        char pre = editor_curmenu[i].precision;
        const u8str fix = editor_curmenu[i].postfix;
        switch( editor_curmenu[i].type ) {
          case TYPE_BYTE:
            snprintf(buffer, sizeof(buffer), pre ? "%i%s" : "0x%02X%s", *(byte*)(adr), fix);
            break;

          case TYPE_BYTE_AS_FLT:
            snprintf(buffer, sizeof(buffer), "%.*f%s", pre, (float)(*(byte*)(adr)) / 10, fix); // used in timecycle for example
            break;

          case TYPE_SHORT:
            snprintf(buffer, sizeof(buffer), pre ? "%i%s" : "0x%X%s", *(short*)(adr), fix);
            break;

          case TYPE_INTEGER:
            snprintf(buffer, sizeof(buffer), pre ? "%i%s" : "0x%X%s", *(int*)(adr), fix);
            break;

          case TYPE_FLOAT:
            snprintf(buffer, sizeof(buffer), "%.*f%s", pre, *(float*)(adr), fix); // argument-supplied precision
            break;

          case TYPE_BOOL:
            /*if( *(bool*)(adr) == editor_curmenu[i].max ) { // max must be the true value
              snprintf(buffer, sizeof(buffer), "true");
            } else if(*(bool*)(adr) == editor_curmenu[i].min ) { // min must be the false value
              snprintf(buffer, sizeof(buffer), "false");
            } else snprintf(buffer, sizeof(buffer), "ERROR");*/
            if( *(bool*)(adr) ) {
              snprintf(buffer, sizeof(buffer), _t("true"));
            } else {
              snprintf(buffer, sizeof(buffer), _t("false"));
            }
            break;

          case TYPE_BIT:
            if( *(uint8*)(adr) & (1 << pre) ) {
              snprintf(buffer, sizeof(buffer), _t("true")); // bit is set
            } else snprintf(buffer, sizeof(buffer), _t("false"));
            break;

          case TYPE_NIBBLE_LOW:  // eg: 0xE6  -> 6  0110
            snprintf(buffer, sizeof(buffer), pre ? "%i%s" : "0x%X%s", *(uint8*)(adr) & 0xF, fix);
            break;

          case TYPE_NIBBLE_HIGH: // eg: 0xE6  -> E  1110
            snprintf(buffer, sizeof(buffer), pre ? "%i%s" : "0x%X%s", *(uint8*)(adr) >> 4, fix);
            break;

          case TYPE_STRING:
            buffer[0] = '\'';
            array_uidx str_pos = 0;
            for ( ; str_pos < pre && Read(u8char, adr+str_pos) != '\0'; str_pos++ )
            {
              buffer[str_pos+1] = *(u8char*)(adr+str_pos);
            } buffer[str_pos+1] = '\''; buffer[str_pos+2] = '\0';
            break;

          case TYPE_DUMMY:
            strcpy(buffer, fix);
            break;
        }
      }

      drawStringNoTVarg(ALIGN_RIGHT, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, 440.0f, y, COLOR_TEMP, buffer); // align right!!

      if(!editor_toptions) // no top menu so this is a small fix to fill the ui box nicer
        y += 1.0f;

    }

  } else { // not allowed to draw

    //+//+//+//+//+/+//+//+//+//+//+//+//+//+//+//+//+//+//+//+//+//+//+//+////+//+//+//+//+/+//+//+//+//+//+//+//+//
    switch( editor_menumode ) {
      case EDITOR_GARAGE:
        // on VCS the vehicles are loaded into the garage on spawn!!!!!
        // TODO: can this be checked elsewhere?
        drawStringNoVarg(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, x, y, COLOR_TEXT, "No vehicle found or garage open!");
        if( GameManager.game == GTA_VCS ) drawStringNoVarg(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, x, y+30, COLOR_TEXT, "Info: Vehicles are loaded on spawn! Open & close garage once.");
        break;

      case EDITOR_PEDOBJ:
      case EDITOR_VEHICLEOBJ:
      case EDITOR_WORLDOBJ:
      //case EDITOR_BUSINESSOBJ:
      case EDITOR_PICKUPS:
      case EDITOR_VEHWORLDSPAWNS:
      case EDITOR_BUILDINGSIPL:
      case EDITOR_TREADABLESIPL:
      case EDITOR_DUMMYSIPL:
      case EDITOR_MAPICONS:
      case EDITOR_HANDLINGCFG:
        drawStringNoVarg(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, x, y, COLOR_TEXT, "No active object in this slot!");
        break;

      case EDITOR_IDE:
        drawStringNoVarg(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, x, y, COLOR_TEXT, "No IDE here!");
        break;


    default:
      break;
    }
    //+//+//+//+//+/+//+//+//+//+//+//+//+//+//+//+//+//+//+//+//+//+//+//+////+//+//+//+//+/+//+//+//+//+//+//+//+//

    editor_selection_val = 0; // to be sure
  }


  #if DEBUG
  if( flag_draw_DBGVALS ) {
    drawStringNoT(ALIGN_RIGHT, FONT_DIALOG, SIZE_SMALL, SHADOW_OFF, 460.0f, 60.0f, RED, "editor_block_current = %d", editor_block_current);
    drawStringNoT(ALIGN_RIGHT, FONT_DIALOG, SIZE_SMALL, SHADOW_OFF, 460.0f, 80.0f, RED, "editor_selector = %d", editor_selector);
    drawStringNoT(ALIGN_RIGHT, FONT_DIALOG, SIZE_SMALL, SHADOW_OFF, 460.0f, 100.0f, RED, "editor_top = %d", editor_top);
    drawStringNoT(ALIGN_RIGHT, FONT_DIALOG, SIZE_SMALL, SHADOW_OFF, 460.0f, 120.0f, RED, "editor_selection_top = %d", editor_selection_top);
    drawStringNoT(ALIGN_RIGHT, FONT_DIALOG, SIZE_SMALL, SHADOW_OFF, 460.0f, 140.0f, RED, "editor_base_adr = 0x%08lX", editor_base_adr);
    drawStringNoT(ALIGN_RIGHT, FONT_DIALOG, SIZE_SMALL, SHADOW_OFF, 460.0f, 160.0f, RED, "editor_wasused = %i", editor_wasused);
    drawStringNoT(ALIGN_RIGHT, FONT_DIALOG, SIZE_SMALL, SHADOW_OFF, 460.0f, 180.0f, RED, "editor_selection_val = %i", editor_selection_val);
    drawStringNoT(ALIGN_RIGHT, FONT_DIALOG, SIZE_SMALL, SHADOW_OFF, 460.0f, 200.0f, RED, "editor_options = %i", editor_options);
    drawStringNoT(ALIGN_RIGHT, FONT_DIALOG, SIZE_SMALL, SHADOW_OFF, 460.0f, 220.0f, RED, "editor_toptions = %i", editor_toptions);
  }
  #endif


  /// draw Legend
  if( flag_use_legend ) {
    drawLegendBox(2, COLOR_BACKGROUND); // only 2 lines in small legend mode

    /* if( !flag_small_legend) {
      drawLegendMessage(0, 2, COLOR_TEXT, "UP/DOWN: Select Entry"); // left side, first row
      drawLegendMessage(1, 2, COLOR_TEXT, "LEFT/RIGHT: Change Value"); // right side, first row
    } */

    //+//+// OPTION //+//+//+/+//+//+//+//+//+//+//+//+//+//+//+//+//+//+//+//+//+//+////+//+//+//+//+/+//+//+//+//+//
    if( editor_menumode == EDITOR_VEHICLEOBJ ) {
      if( editor_selector && pcar && editor_base_adr != pcar ) {
        drawLegendMessage(0, 0, COLOR_TEXT, "%s Current Vehicle", INPUTSTR(Control.config.controlsEditors.RunFunction)); // left side, third row
      }
      if(editor_selector && !pcar && editor_base_adr != getObjectsTouchedObjectAddress(pobj) && getObjectsTouchedObjectAddress(pobj) >= editor_firstobj && getObjectsTouchedObjectAddress(pobj) <= editor_lastobj ) {
        drawLegendMessage(0, 0, COLOR_TEXT, "%s Touched Vehicle", INPUTSTR(Control.config.controlsEditors.RunFunction)); // left side, third row
      }

      if( editor_selector
        && Read(float, editor_base_adr) != 0.0f    // coordinate is set
        && Read(int16, editor_base_adr+0x62) != -1 //
        && Read(int, editor_base_adr+0x1C) == 0 //
        && editor_base_adr != pcar ) {          // no need to teleport to own coordinates
        drawLegendMessage(0, 1, COLOR_TEXT, "%s Teleport there", INPUTSTR(Control.config.controlsEditors.TeleportToXYZ)); // left side, second row
      }

    }
    if( editor_menumode == EDITOR_PEDOBJ  ) {
      if( editor_selector && pplayer && editor_base_adr != pplayer ) {
        drawLegendMessage(0, 0, COLOR_TEXT, "%s Player Object", INPUTSTR(Control.config.controlsEditors.RunFunction)); // left side, third row
      }

      if( editor_selector
        && Read(float, editor_base_adr+0x30) != 0.0f // coordinate is set
        && Read(int, editor_base_adr+0x40) != 0   //
        && Read(uint8, editor_base_adr+0x43) == 0x09  //
        && editor_base_adr != pplayer ) {         // no need to teleport to own coordinates
        drawLegendMessage(0, 1, COLOR_TEXT, "%s Teleport there", INPUTSTR(Control.config.controlsEditors.TeleportToXYZ)); // left side, second row
      }
    }
    if( editor_menumode == EDITOR_GARAGE  ) {
      if(editor_selector && Read(uint16, editor_base_adr) != 0 && Read(float, editor_base_adr+0x4) != 0.0f) { // detect saved vehicle
        drawLegendMessage(0, 1, COLOR_TEXT, "%s Teleport there", INPUTSTR(Control.config.controlsEditors.TeleportToXYZ)); // left side, second row
      }
      if( editor_selector && Read(uint16, editor_base_adr) == 0 && editor_garageslot_current == 0 ) {
        drawLegendMessage(0, 0, COLOR_TEXT, "%s Generate Vehicle", INPUTSTR(Control.config.controlsEditors.RunFunction)); // left side, third row
      }
    }
    if( editor_menumode == EDITOR_WORLDOBJ  ) {
      if( editor_selector && Read(float, editor_base_adr+0x30) != 0.0f && getWorldObjectIsActive(editor_base_adr) ) {
        drawLegendMessage(0, 1, COLOR_TEXT, "%s Teleport there", INPUTSTR(Control.config.controlsEditors.TeleportToXYZ)); // left side, second row
      }
      if( editor_selector && editor_base_adr != getObjectsTouchedObjectAddress(pobj) && getObjectsTouchedObjectAddress(pobj) >= editor_firstobj && getObjectsTouchedObjectAddress(pobj) <= editor_lastobj ) {
        drawLegendMessage(0, 0, COLOR_TEXT, "%s Touched Object", INPUTSTR(Control.config.controlsEditors.RunFunction)); // left side, third row
      }
    }
  /*if( editor_menumode == EDITOR_BUSINESSOBJ  ) {
      if( editor_selector && Read(float, editor_base_adr+0x30) != 0.0f ) {
        drawLegendMessageNoVarg(0, 1, COLOR_TEXT, "SQUARE: Teleport there"); // left side, second row
      }
    }*/
  if( editor_menumode == EDITOR_EMPIRE  ) {
      if( editor_selector ) {
        drawLegendMessage(0, 0, COLOR_TEXT, "%s Toggle Visible Damage", INPUTSTR(Control.config.controlsEditors.RunFunction)); // left side, first row
        drawLegendMessage(0, 1, COLOR_TEXT, "%s Teleport there", INPUTSTR(Control.config.controlsEditors.TeleportToXYZ)); // left side, second row
      }
    }
    if( editor_menumode == EDITOR_PICKUPS  ) {
      if( editor_selector && Read(float, editor_base_adr) != 0 && getPickupIsActive(editor_base_adr) ) {
        drawLegendMessage(0, 1, COLOR_TEXT, "%s Teleport there", INPUTSTR(Control.config.controlsEditors.TeleportToXYZ)); // left side, second row
      }
    }
    if( editor_menumode == EDITOR_MAPICONS  ) {
      if( editor_selector && getMapiconIsActive(editor_base_adr) && (Read(float, GTA_ADDR(editor_base_adr, 0x14, 0x18)) != 0.0f || getMapiconType(editor_base_adr) < 4) ) {
        drawLegendMessage(0, 1, COLOR_TEXT, "%s Teleport there", INPUTSTR(Control.config.controlsEditors.TeleportToXYZ)); // left side, second row
      }
    }
    if( editor_menumode == EDITOR_HANDLINGCFG  ) {
      if( editor_selector && pcar && pcar_id != editor_vehicle_current) {
        drawLegendMessage(0, 1, COLOR_TEXT, "%s Set current vehicle", INPUTSTR(Control.config.controlsEditors.RunFunction)); // left side, second row
      }
    }
    if( editor_menumode == EDITOR_VEHWORLDSPAWNS  ) {
      if( editor_selector && Read(float, editor_base_adr+(0xC)) != 0 ) {
        drawLegendMessage(0, 1, COLOR_TEXT, "%s Teleport there", INPUTSTR(Control.config.controlsEditors.TeleportToXYZ)); // left side, second row
      }
      if( editor_selector && pcar) {
        drawLegendMessage(0, 0, COLOR_TEXT, "%s Overwrite Vehicle", INPUTSTR(Control.config.controlsEditors.RunFunction)); // left side, third row
      }
    }
    if( editor_menumode == EDITOR_BUILDINGSIPL || editor_menumode == EDITOR_TREADABLESIPL || editor_menumode == EDITOR_DUMMYSIPL ) {
      if( editor_selector && Read(float, editor_base_adr+(0x38)) != 0 ) {
        drawLegendMessage(0, 1, COLOR_TEXT, "%s Teleport there", INPUTSTR(Control.config.controlsEditors.TeleportToXYZ)); // left side, second row
      }

      if( editor_selector && editor_base_adr != getObjectsTouchedObjectAddress(pobj) && getObjectsTouchedObjectAddress(pobj) >= editor_firstobj && getObjectsTouchedObjectAddress(pobj) <= editor_lastobj ) {
        drawLegendMessage(0, 0, COLOR_TEXT, "%s Touched Entity", INPUTSTR(Control.config.controlsEditors.RunFunction)); // left side, third row
      }
    }
    if( editor_menumode == EDITOR_WEAPONDAT  ) {
      if( editor_selector ) {
        drawLegendMessage(0, 0, COLOR_TEXT, "%s Current Weapon", INPUTSTR(Control.config.controlsEditors.RunFunction)); // left side, third row
      }
    }
    if( editor_menumode == EDITOR_TIMECYCDAT  ) {
      if( editor_selector ) {
        drawLegendMessage(0, 0, COLOR_TEXT, "%s Current Cycle", INPUTSTR(Control.config.controlsEditors.RunFunction)); // left side, third row
      }
    }
    //+//+//+//+//+/+//+//+//+//+//+//+//+//+//+//+//+//+//+//+//+//+//+//+////+//+//+//+//+/+//+//+//+//+//+//+//+//
    #if HEXEDITOR
    drawLegendMessage(1, 1, COLOR_TEXT, "%s Open in HexEditor", INPUTSTR(Control.config.controlsMenu.OpenWithHexEditor)); // right side, second row
    #endif
    drawLegendMessage(1, 0, COLOR_TEXT, "%s Exit to Menu", INPUTSTR(Control.config.controlsMenu.ExitEditor)); // right side, third row
  }
}

static void editor_ctrl() {
  #if HEXEDITOR
  bool editor_mode = false; // default
  #endif

  if( editor_selector ) { // top menu

    if( Control.MenuDirectionalBeingHeld(INPUT_DOWN) ) {
      if( editor_selection_top <= 0 ) {
        if(editor_draw_lower) editor_selector = false; // switch to values
        editor_selection_top = 0; // to be sure
      } else editor_selection_top--;
    }

    if( Control.MenuDirectionalBeingHeld(INPUT_UP) ) {
      if( editor_toptions > 1 ) {
        if ( editor_selection_top >= 1 ) {
          editor_selection_top = 1;
        } else editor_selection_top++;
      }
    }

    if( Control.WasPressedThisFrame(Control.config.controlsEditors.TeleportToXYZ) ) {
      //+//+//+//+//+/+//+//+//+//+//+//+//+//+//+//+//+//+//+//+//+//+//+//+//
      if( (editor_menumode == EDITOR_PEDOBJ) && Read(float, editor_base_adr+0x30) != 0 && getPedObjectIsActive(editor_base_adr) && editor_base_adr != pplayer ) {
        editor_trigger = true; // trigger teleport
      }
      if( (editor_menumode == EDITOR_VEHICLEOBJ) && Read(float, editor_base_adr+0x30) != 0 && getVehicleObjectIsActive(editor_base_adr) && editor_base_adr != pcar ) {
        editor_trigger = true; // trigger teleport
      }
      if( (editor_menumode == EDITOR_WORLDOBJ) && Read(float, editor_base_adr+0x30) != 0 && getWorldObjectIsActive(editor_base_adr) ) {
        editor_trigger = true; // trigger teleport
      }
    /*if( (editor_menumode == EDITOR_BUSINESSOBJ) && Read(float, editor_base_adr+0x30) != 0 ) {
        editor_trigger = true; // trigger teleport
      }*/
      if( (editor_menumode == EDITOR_PICKUPS) && Read(float, editor_base_adr) != 0 && getPickupIsActive(editor_base_adr) ) {
        editor_trigger = true; // trigger teleport
      }
      if( (editor_menumode == EDITOR_MAPICONS) && getMapiconIsActive(editor_base_adr) && (Read(float, GTA_ADDR(editor_base_adr, 0x14, 0x18)) != 0 || getMapiconType(editor_base_adr) < 4) ) {
        editor_trigger = true; // trigger teleport
      }
      if( editor_menumode == EDITOR_GARAGE && Read(float, editor_base_adr+0x4) != 0 ) {
        editor_trigger = true; // trigger teleport
      }
      if( editor_menumode == EDITOR_VEHWORLDSPAWNS && Read(float, editor_base_adr+0x4) != 0 ) { // z coordinate is 0.00f for boats so we check x
        editor_trigger = true; // trigger teleport
      }
      if( (editor_menumode == EDITOR_BUILDINGSIPL || editor_menumode == EDITOR_TREADABLESIPL || editor_menumode == EDITOR_DUMMYSIPL) && Read(float, editor_base_adr+0x30) != 0 ) {
        editor_trigger = true; // trigger teleport
      }
      if( editor_menumode == EDITOR_EMPIRE  ) {
        editor_trigger = true; // trigger teleport
      }

      //+//+//+//+//+/+//+//+//+//+//+//+//+//+//+//+//+//+//+//+//+//+//+//+//
    }

    if( Control.WasPressedThisFrame(Control.config.controlsEditors.RunFunction) ) {
      //+//+//+//+//+/+//+//+//+//+//+//+//+//+//+//+//+//+//+//+//+//+//+//+//
      if( (editor_menumode == EDITOR_PEDOBJ) && pplayer && editor_base_adr != pplayer ) {
        uaddr tadr;
        int pos = 0;
        for( tadr = editor_firstobj; tadr <= editor_lastobj; pos++, tadr += editor_blocksize ) {
          if( tadr == pplayer )
            editor_block_current = pos;
        }
      }

      if( editor_menumode == EDITOR_VEHICLEOBJ ) {
        if( pcar && editor_base_adr != pcar ) { // inside car & its not yet selected
          uaddr tadr;
          int pos = 0;
          for( tadr = editor_firstobj; tadr <= editor_lastobj; pos++, tadr += editor_blocksize) {
            if( tadr == pcar )
              editor_block_current = pos;
          }
        }
        if( !pcar && editor_base_adr != getObjectsTouchedObjectAddress(pobj) && getObjectsTouchedObjectAddress(pobj) >= editor_firstobj && getObjectsTouchedObjectAddress(pobj) <= editor_lastobj) { //
          uaddr tadr;
          int pos = 0;
          for( tadr = editor_firstobj; tadr <= editor_lastobj; pos++, tadr += editor_blocksize) {
            if( tadr == getObjectsTouchedObjectAddress(pobj) )
              editor_block_current = pos;
          }
        }
      }

      if( ((editor_menumode == EDITOR_WORLDOBJ) || (editor_menumode == EDITOR_BUILDINGSIPL)) && getObjectsTouchedObjectAddress(pobj) != 0 ) {
        uaddr tadr;
        int pos = 0;
        for( tadr = editor_firstobj; tadr <= editor_lastobj; pos++, tadr += editor_blocksize ) {
          if( tadr == getObjectsTouchedObjectAddress(pobj) )
            editor_block_current = pos;
        }
      }


      if( editor_menumode == EDITOR_HANDLINGCFG ) {
        if( pcar ) editor_trigger = true; // trigger teleport
      }

      if( editor_menumode == EDITOR_WEAPONDAT ) {
        editor_block_current = getPedsCurrentWeapon(pplayer);
      }

      if( editor_menumode == EDITOR_TIMECYCDAT ) {
        editor_block_current = getWeather() * 24 + getClockHours();
      }

      if( editor_menumode == EDITOR_EMPIRE ) {
        static byte empire_script_damage[] = { // must be static for CustomScriptExecut()!
          0x63, 0x04, 0x07, 0x00, 0x07, 0x00, // 0463: set_empire_visual_damage 0@ flag 0
          0x23, 0x00 // 0023: terminate_this_script
        };
        empire_script_damage[3] = editor_empire_current;
        empire_script_damage[5] = !empire_script_damage[5];
        CustomScriptExecute((uaddr)&empire_script_damage); // make game execute it
      }

      if( editor_menumode == EDITOR_GARAGE && Read(uint16, editor_base_adr) == 0 && editor_garageslot_current == 0 ) {
        if( GameManager.game == GTA_LCS && editor_garage_current == 0 ) // Portland
          createGarageVehicle(editor_base_adr, 0xAC, 1158.56f, -270.16f, 17.10f, 0.01f, 0.99f, 0.002f, 0x00, 0x00, 0xA, 0xFF, 0xFF);

        else if( GameManager.game == GTA_LCS && editor_garage_current == 1 ) // Staunton
          createGarageVehicle(editor_base_adr, 0xAC, 297.59f, -427.37f, 26.20f, -0.01f, -0.99f, -0.002f, 0x00, 0x00, 0xA, 0xFF, 0xFF);

        else if( GameManager.game == GTA_LCS && editor_garage_current == 2 ) // SSV
          createGarageVehicle(editor_base_adr, 0xAC, -789.25f, 289.82f, 48.60f, 0.32f, 0.94f, -0.001f, 0x00, 0x00, 0xA, 0xFF, 0xFF);

        else if( GameManager.game == GTA_VCS && editor_garage_current == 0 ) // 101 Bayshore Ave
          createGarageVehicle(editor_base_adr, 0xBB, -835.40f, -1196.73f, 11.30f, 0.94f, 0.31f, -0.04f, 0x00, 0x00, 0x9, 0xFF, 0xFF);

        else if( GameManager.game == GTA_VCS && editor_garage_current == 1 ) // The Compound
          createGarageVehicle(editor_base_adr, 0xBB, -1104.85f, 361.10f, 10.90f, 0.99f, -0.007f, -0.001f, 0x00, 0x00, 0x9, 0xFF, 0xFF);

        else if( GameManager.game == GTA_VCS && editor_garage_current == 2 ) // Clymenus Suite
          createGarageVehicle(editor_base_adr, 0xBB, 262.48f, -142.74f, 11.40f, 0.90f, -0.42f, 0.01f, 0x00, 0x00, 0x9, 0xFF, 0xFF);
      }

      if( editor_menumode == EDITOR_VEHWORLDSPAWNS ) {
        if( pcar )
          createParkedVehicleSpawnViaSlot( editor_block_current, pcar_id, Read(float, pcar+0x30), Read(float, pcar+0x34), Read(float, pcar+0x38), getPedHeadingDeg(pplayer), lcs_getVehicleColorBase(pcar), lcs_getVehicleColorStripe(pcar), 0, 0);
      }
      //+//+//+//+//+/+//+//+//+//+//+//+//+//+//+//+//+//+//+//+//+//+//+//+//
    }

    if( !Control.BeingPressed(Control.config.controlsMenu.FastScroll) ) { // fast scroll button not presssed

      if( Control.MenuDirectionalBeingHeld(INPUT_LEFT) ) {
        //+//+//+//+//+/+//+//+//+//+//+//+//+//+//+//+//+//+//+//+//+//
        if( editor_menumode == EDITOR_GARAGE ) {
          if( editor_selection_top == 1 ) { // garage select
            if( editor_garage_current > 0 )
              editor_garage_current--;
          }
          if( editor_selection_top == 0 ) { // slot select
            if( editor_garageslot_current > 0 )
              editor_garageslot_current--;
          }
        } else {
        //+//+//+//+//+/+//+//+//+//+//+//+//+//+//+//+//+//+//+//+//+//
          if(editor_block_current > 0)
            editor_block_current--; // default for editor_blocks
        }
        waittime = getGametime() + 500; // about 0.5 sec
      }

      if( Control.MenuDirectionalBeingHeld(INPUT_RIGHT) ) {
        //+//+//+//+//+/+//+//+//+//+//+//+//+//+//+//+//+//+//+//+//+//
        if( editor_menumode == EDITOR_GARAGE ) {
          if( editor_selection_top == 1 ) { //garage select
            if( editor_garage_current < 2 )
              editor_garage_current++;
          }
          if( editor_selection_top == 0 ) { //slot select
            if( editor_garageslot_current < 3 )
              editor_garageslot_current++;
          }
        } else {
        //+//+//+//+//+/+//+//+//+//+//+//+//+//+//+//+//+//+//+//+//+//
          if( editor_block_current+1 < editor_blocks )
            editor_block_current++; //default for editor_blocks
        }
        waittime = getGametime() + 500; //about 0.5 sec
      }
    }

  } else {

      /// Navigation UP ////////////////////////////
      if( Control.MenuDirectionalBeingHeld(INPUT_UP) ) {
        if( editor_selection_val <= 0 ) {
          if( editor_toptions ) editor_selector = true; // switch to top menu
        } else editor_selection_val--;

        if ( editor_top > 1 ) { // scroll
          if ( editor_selection_val == 1 ) editor_top--;
        }
      }

      /// Navigation DOWN ////////////////////////////
      if( Control.MenuDirectionalBeingHeld(INPUT_DOWN) ) {
        if( editor_showoptions == 1 ) { // handling 1 option only
          if( editor_selection_val >= editor_options-1 )
            editor_selection_val = editor_options-1; // selection = 0;
          else
            editor_selection_val++;

          editor_top = editor_selection_val;

        } else {
          if ( editor_selection_val >= editor_options-1 )
            editor_selection_val = editor_options-1; // selection = 0;

          else {
            editor_selection_val++;

            if ( editor_top + editor_showoptions < editor_options ) { // scroll
              if ( editor_selection_val >= editor_top+editor_showoptions-1 )
                editor_top++;
            }
          }
          if ( editor_top + editor_showoptions < editor_options ) { // scroll
            if ( editor_selection_val == editor_top + editor_showoptions-1 )
              editor_top++;
          }
        }
      }


      /// left right depending on value editing or function (if allowed)
      if( editor_curmenu[editor_selection_val].edit_bool ) {

        if( editor_curmenu[editor_selection_val].function ) {
          editor_curmenu[editor_selection_val].function(FUNC_CT(FUNC_READ_INPUT), editor_base_adr, editor_curmenu[editor_selection_val].addr_offset+editor_base_adr, EDITMARGS( .steps = editor_curmenu[editor_selection_val].step, .slot = editor_block_current ));
          editor_wasused++;

        } else {
          char c, c_new;
          uaddr adr = editor_curmenu[editor_selection_val].addr_offset+editor_base_adr;
          uint8 pre = editor_curmenu[editor_selection_val].precision;

          if( !Control.BeingPressed(Control.config.controlsMenu.FastScroll) ) { // not R Trigger
            if( Control.MenuDirectionalBeingHeld(INPUT_LEFT) ) {
              switch( editor_cur_type ) {
                case TYPE_BYTE: case TYPE_BYTE_AS_FLT:
                  *(byte*)(adr)-=editor_curmenu[editor_selection_val].step;
                  break;

                case TYPE_SHORT:
                  *(short*)(adr)-=editor_curmenu[editor_selection_val].step;
                  break;

                case TYPE_INTEGER:
                  *(int*)(adr)-=editor_curmenu[editor_selection_val].step;
                  break;

                case TYPE_FLOAT:
                  *(float*)(adr)-=editor_curmenu[editor_selection_val].step;
                  break;

                case TYPE_BIT:
                  if( *(uint8*)(adr) & (1 << pre) ) { // BIT true
                    *(uint8*)(adr) &= ~(1 << pre); // flip bit OFF at index .precision
                  } else { // BIT false
                    *(uint8*)(adr) |= (1 << pre); // flip bit ON at index .precision
                  }
                  break;

                case TYPE_BOOL:
                  *(bool*)(adr) = !(*(bool*)(adr));
                  break;

                case TYPE_NIBBLE_LOW: // eg: 0xE6 & 0xF    -> 0x6    = 0x 0000 0110
                  c = Read(uint8, adr);
                  if( (c & 0xF) > 0 ) { //0x6 > 0x0
                    c_new = (c & 0xF) - editor_curmenu[editor_selection_val].step;
                    *(uint8*)(adr) = (c & 0xF0) | (c_new & 0xF); // write low quartet
                  }
                  break;

                case TYPE_NIBBLE_HIGH: // eg: 0xE6 >> 4    -> 0xE    = 0x 0000 1110
                  c = Read(uint8, editor_curmenu[editor_selection_val].addr_offset+editor_base_adr);
                  if( ((c >> 4) & 0xF) > 0 ) { //0xE6 -> 0x?E -> 0x0E    >     0x0
                     c_new = (c >> 4) - editor_curmenu[editor_selection_val].step;
                     *(uint8*)(adr) = (c & 0x0F) | ((c_new & 0xF) << 4); // write high quartet
                  }
                  break;
              }
              editor_wasused++;
            }

            if( Control.MenuDirectionalBeingHeld(INPUT_RIGHT) ) {
              switch( editor_cur_type ) {
                case TYPE_BYTE: case TYPE_BYTE_AS_FLT:
                  *(byte*)(adr)+=editor_curmenu[editor_selection_val].step;
                  break;

                case TYPE_SHORT:
                  *(short*)(adr)+=editor_curmenu[editor_selection_val].step;
                  break;

                case TYPE_INTEGER:
                  *(int*)(adr)+=editor_curmenu[editor_selection_val].step;
                  break;

                case TYPE_FLOAT:
                  *(float*)(adr)+=editor_curmenu[editor_selection_val].step;
                  break;

                case TYPE_BIT:
                  if( *(uint8*)(adr) & (1 << pre) ) { // BIT true
                    *(uint8*)(adr) &= ~(1 << pre); // flip bit OFF at index .precision
                  } else { //BIT false
                    *(uint8*)(adr) |= (1 << pre); // flip bit ON at index .precision
                  }
                  break;

                case TYPE_BOOL:
                  *(bool*)(adr) = !(*(bool*)(adr));
                  break;

                case TYPE_NIBBLE_LOW: // eg: 0xE6 & 0xF    -> 0x6    = 0x 0000 0110
                  c = Read(uint8, adr);
                  if( (c & 0xF) < 0xF ) { //0x6 < 0xF
                    c_new = (c & 0xF) + editor_curmenu[editor_selection_val].step;
                    *(uint8*)(adr) = (c & 0xF0) | (c_new & 0xF); // write low quartet
                  }
                  break;

                case TYPE_NIBBLE_HIGH: // eg: 0xE6 >> 4    -> 0xE    = 0x 0000 1110
                  c = Read(uint8, adr);
                  if( ((c >> 4) & 0xF) < 0xF ) { // 0xE6 -> 0x?E -> 0x0E    <     0xF
                     c_new = (c >> 4) + editor_curmenu[editor_selection_val].step;
                     *(uint8*)(adr) = (c & 0x0F) | ((c_new & 0xF) << 4); // write high quartet
                  }
                  break;
              }
              editor_wasused++;
            }

          }

          if( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) ) {
            switch( editor_cur_type ) {
              case TYPE_BOOL:
                *(bool*)(adr) = !(*(bool*)(adr));
                editor_wasused++;
                break;

              case TYPE_BIT:
                if( *(uint8*)(adr) & (1 << pre) ) { // BIT true
                  *(uint8*)(adr) &= ~(1 << pre); // flip bit OFF at index .precision
                } else { // BIT false
                  *(uint8*)(adr) |= (1 << pre); // flip bit ON at index .precision
                }
                editor_wasused++;
                break;
            }
          }
        }
      }

  }


  if( Control.BeingHeld(Control.config.controlsMenu.FastScroll) ) { // fast scrolling

    if( Control.MenuDirectionalBeingHeld(INPUT_LEFT) ) {
      //+//+//+//+//+/+//+//+//+//+//+//+//+//+//+//+//+//+//+//+//+//+//+//+//
      switch( editor_menumode ) {
        case EDITOR_GARAGE:
          if( editor_selection_top == 1 ) { // garage
            if( editor_garage_current > 0 )
              editor_garage_current--;

          } else if( editor_selection_top == 0 ) { // slot
            if( editor_garageslot_current > 0 )
              editor_garageslot_current--;
          } break;

        default:
          if( editor_selector ) { // fast scroll when in top menu
            if( editor_block_current >= 10 )
              editor_block_current-=10;
            else
              editor_block_current = 0;

          } else {
            if( editor_block_current > 0 ) // trigger in lower menu
              editor_block_current--;
          }

          break;
      }
      //+//+//+//+//+/+//+//+//+//+//+//+//+//+//+//+//+//+//+//+//+//+//+//+//
      waittime = getGametime() + 500; // about 0.5 sec
    }

    if( Control.MenuDirectionalBeingHeld(INPUT_RIGHT) ) {
      //+//+//+//+//+/+//+//+//+//+//+//+//+//+//+//+//+//+//+//+//+//+//+//+//
      switch( editor_menumode ) {
        case EDITOR_GARAGE:
          if( editor_selection_top == 1 ) { // garage
            if( editor_garage_current < 2 )
              editor_garage_current++;

          } else if( editor_selection_top == 0 ) { // slot
            if( editor_garageslot_current < 3 )
              editor_garageslot_current++;
          } break;

        default:
          if( editor_selector ) { // fast scroll when in top menu
            if( editor_block_current+1 < editor_blocks-9 )
              editor_block_current+=10;
            else
              editor_block_current = editor_blocks-1;

          } else {
            if( editor_block_current+1 < editor_blocks )
              editor_block_current++;
          }
          break;
      }
      //+//+//+//+//+/+//+//+//+//+//+//+//+//+//+//+//+//+//+//+//+//+//+//+//
      waittime = getGametime() + 500; // about 0.5 sec
    }
  }

  #if HEXEDITOR
  if( Control.WasPressedThisFrame(Control.config.controlsMenu.OpenWithHexEditor) ) {
    //+//+//+//+//+/+//+//+//+//+//+//+//+//+//+//+//+//+//+//+//+//+//+//+//
    switch( editor_menumode ) {
      case EDITOR_GARAGE:
        snprintf(buffer, sizeof(buffer), "Garage Data (%s - Slot: %i)", GameManager.game == GTA_LCS ? lcs_garagenames[editor_garage_current] : vcs_garagenames[editor_garage_current], editor_garageslot_current+1);
        break;

      case EDITOR_PEDOBJ:
        snprintf(buffer, sizeof(buffer), "Pedestrian Object %u/%u", editor_block_current+1, editor_blocks);
        break;

      case EDITOR_VEHICLEOBJ:
        snprintf(buffer, sizeof(buffer), "Vehicle Object %u/%u", editor_block_current+1, editor_blocks);
        break;

      case EDITOR_WORLDOBJ:
        snprintf(buffer, sizeof(buffer), "World Object %u/%u", editor_block_current+1, editor_blocks);
        break;

    /*case EDITOR_BUSINESSOBJ:
        snprintf(buffer, sizeof(buffer), "Business Object %u/%u", editor_block_current+1, editor_blocks);
        break;**/

      case EDITOR_PICKUPS:
        snprintf(buffer, sizeof(buffer), "Pickup %u/%u", editor_block_current+1, editor_blocks);
        break;

      case EDITOR_MAPICONS:
        snprintf(buffer, sizeof(buffer), "Mapicon %u/%u", editor_block_current+1, editor_blocks);
        break;

      case EDITOR_VEHWORLDSPAWNS:
        snprintf(buffer, sizeof(buffer), "Parked Vehicle Spawn %u/%u", editor_block_current+1, editor_blocks);
        break;

      case EDITOR_EMPIRE:
        snprintf(buffer, sizeof(buffer), "Empire %u/%u", editor_block_current+1, editor_blocks);
        break;

      /// /// /// /// ///

      case EDITOR_HANDLINGCFG:
        //snprintf(buffer, sizeof(buffer), "handling.cfg (ID: %i  Name: %s)", lcs_vehicles[editor_block_current].id, lcs_vehicles[editor_block_current].name); //editor_block_current, editor_blocks
        // if( GameManager.game == GTA_LCS )
          // snprintf(buffer, sizeof(buffer), "handling.cfg (Slot %i)", lcs_vehicles[editor_block_current].hndlng_no); //alternative
        snprintf(buffer, sizeof(buffer), "Handling.cfg");
        break;

      case EDITOR_BUILDINGSIPL:
        snprintf(buffer, sizeof(buffer), "Buildings.ipl %u/%u", editor_block_current+1, editor_blocks);
        break;

      case EDITOR_TREADABLESIPL:
        snprintf(buffer, sizeof(buffer), "Treadables.ipl %u/%u", editor_block_current+1, editor_blocks);
        break;

      case EDITOR_DUMMYSIPL:
        snprintf(buffer, sizeof(buffer), "Dummys.ipl %u/%u", editor_block_current+1, editor_blocks);
        break;

      case EDITOR_CARCOLSDAT:
        snprintf(buffer, sizeof(buffer), "Carcols.dat %u/%u", editor_block_current+1, editor_blocks);
        break;

      case EDITOR_PEDCOLSDAT:
        snprintf(buffer, sizeof(buffer), "Pedcols.dat %u/%u", editor_block_current+1, editor_blocks);
        break;

      case EDITOR_IDE:
        //editor_base_adr = editor_firstobj + (editor_block_current * editor_blocksize); //hex to ptr instead
        //editor_temp_blocksize = 0x4;
        snprintf(buffer, sizeof(buffer), "IDEs %u/%u", editor_block_current, editor_blocks-1);
        break;

      case EDITOR_PARTICLECFG:
        snprintf(buffer, sizeof(buffer), "Particle.cfg %u/%u", editor_block_current+1, editor_blocks);
        break;

      case EDITOR_PEDSTATSDAT:
        snprintf(buffer, sizeof(buffer), "Pedstats.dat %u/%u", editor_block_current+1, editor_blocks);
        break;

      case EDITOR_WEAPONDAT:
        snprintf(buffer, sizeof(buffer), "Weapon.dat %u/%u", editor_block_current+1, editor_blocks);
        break;

      case EDITOR_TIMECYCDAT:
        snprintf(buffer, sizeof(buffer), "Timecyc.dat - %s / %02u:00 - %s", GameManager.game == GTA_LCS ? weather_lcs[editor_block_current / 24] : weather_vcs[editor_block_current / 24], editor_block_current % 24, editor_curmenu[editor_selection_val].name);
        break;

      default:
        memset(&buffer[0], 0, sizeof(buffer));
        break;
    }
    //+//+//+//+//+/+//+//+//+//+//+//+//+//+//+//+//+//+//+//+//+//+//+//+//

    editor_mode = true;
    editor_wasused++; // we can't really know but..

    hex_marker_clear();

    if( !editor_selector ) { // we are in lower menu - add marker to hex location
      int markerlength = 1; // default
      switch( editor_cur_type ) {
        case TYPE_SHORT:
          markerlength = 2;
          break;

        case TYPE_INTEGER: case TYPE_FLOAT:
          markerlength = 4;
          break;
      }
      hex_marker_addx(editor_base_adr + (editor_selector ? 0 : editor_curmenu[editor_selection_val].addr_offset), markerlength);
    }

    if( editor_menumode == EDITOR_IDE || editor_menumode == EDITOR_HANDLINGCFG || editor_menumode == EDITOR_TIMECYCDAT ) {
      hexeditor_create(editor_base_adr + (editor_selector ? 0 : editor_curmenu[editor_selection_val].addr_offset), editor_mode, editor_base_adr, editor_base_adr + editor_temp_blocksize, buffer);
    } else {
      hexeditor_create(editor_base_adr + (editor_selector ? 0 : editor_curmenu[editor_selection_val].addr_offset), editor_mode, editor_base_adr, editor_base_adr + editor_blocksize, buffer);
    }
  }
  #endif

  //+//+// SAVE BACK LAST VIEWED OBJECT //+//+/+//+//+//+//+//+//+//+//+//+//+//+//+//+//+//+//+//+//+////+//+//+//+//+/+//+//+//+//+//+//+//+//
  switch( editor_menumode ) { // write back editor_block_current to its global value

    case EDITOR_PEDOBJ:
      editor_pedobj_current = editor_block_current;
      if( editor_trigger ) {
        SetPlayerPosition(Read(float, editor_base_adr+0x30), Read(float, editor_base_adr+0x34), Read(float, editor_base_adr+0x38)+0.5f);
        //closeMenu(); // close menu
        editor_trigger = false;
      }
      break;


    case EDITOR_VEHICLEOBJ:
      editor_vehicleobj_current = editor_block_current;
      if( editor_trigger ) {
        SetPlayerPosition(Read(float, editor_base_adr+0x30), Read(float, editor_base_adr+0x34), Read(float, editor_base_adr+0x38)+2.00f);
        //closeMenu(); // close menu
        editor_trigger = false;
      }
      break;

    case EDITOR_WORLDOBJ:
      editor_worldobj_current = editor_block_current;
      if( editor_trigger ) {
        SetPlayerPosition(Read(float, editor_base_adr+0x30), Read(float, editor_base_adr+0x34), Read(float, editor_base_adr+0x38)+2.00f);
        //closeMenu(); // close menu
        editor_trigger = false;
      }
      break;

  /*case EDITOR_BUSINESSOBJ:
      editor_businessobj_current = editor_block_current;
      if( editor_trigger ) {
        teleport(Read(float, editor_base_adr+0x30), Read(float, editor_base_adr+0x34), Read(float, editor_base_adr+0x38)+2.00f);
        //closeMenu(); // close menu
        editor_trigger = false;
      }
      break;*/

    case EDITOR_PICKUPS:
      editor_pickup_current = editor_block_current;
      if( editor_trigger ) {
        SetPlayerPosition(Read(float, editor_base_adr), Read(float, editor_base_adr+0x4), Read(float, editor_base_adr+0x8) + 1.00f);
        //closeMenu(); // close menu
        editor_trigger = false;
      }
      break;

    case EDITOR_MAPICONS:
      editor_mapicon_current = editor_block_current;
      if( editor_trigger ) {
        array_uidx slot = getMapiconLinkedObjectSlotNumber(editor_base_adr);

        extern uaddr vehicles_base;
        extern usize vehicles_max;
        extern uaddr peds_base;
        extern usize peds_max;
        extern uaddr worldobjs_base;
        extern usize worldobjs_max;
        extern usize var_pedobjsize;
        extern usize var_vehobjsize;
        extern usize var_wldobjsize;

        if( getMapiconType(editor_base_adr) == 1 ) { // use coordinates from VEHICLE object via slot number
          if( slot <= vehicles_max ) {
            uaddr base = vehicles_base + (var_vehobjsize * slot);
            if( getVehicleObjectIsActive(base) )
              SetPlayerPosition(Read(float, base+0x30), Read(float, base+0x34), Read(float, base+0x38)+2.0f);
          }

        } else if( getMapiconType(editor_base_adr) == 2 ) { // use coordinates from PEDESTRIAN object via slot number
          if( slot <= peds_max ) {
            uaddr base = peds_base + (var_pedobjsize * slot);
            if( getPedObjectIsActive(base) )
              SetPlayerPosition(Read(float, base+0x30), Read(float, base+0x34), Read(float, base+0x38)+0.5f);
          }

        } else if( getMapiconType(editor_base_adr) == 3 ) { // use coordinates from WORLD object via slot number
          if( slot <= worldobjs_max ) {
            uaddr base = worldobjs_base + (var_wldobjsize * slot);
            if( getWorldObjectIsActive(base) )
              SetPlayerPosition(Read(float, base+0x30), Read(float, base+0x34), Read(float, base+0x38)+0.5f);
          }

        } else { // use coordinates in blip slot
          SetPlayerPosition(Read(float, GTA_ADDR(editor_base_adr, 0xC, 0x10)), Read(float, GTA_ADDR(editor_base_adr, 0x10, 0x14)), Read(float, GTA_ADDR(editor_base_adr, 0x14, 0x18)) + 2.00f);
        }
        //closeMenu(); // close menuRead(float, editor_base_adr+)
        editor_trigger = false;
      }
      break;

    case EDITOR_GARAGE:
      //editor_garageslot_current = editor_block_current;
      if( editor_trigger ) {
        SetPlayerPosition(Read(float, editor_base_adr+0x4), Read(float, editor_base_adr+0x8), Read(float, editor_base_adr+0xC)+2.00f);
        //closeMenu(); // close menu
        editor_trigger = false;
      }
      break;

    case EDITOR_HANDLINGCFG:
      //if( GameManager.game == GTA_LCS )
      //  editor_vehicle_current = lcs_vehicles[editor_block_current].id;
      //if( GameManager.game == GTA_VCS )
        editor_vehicle_current = editor_block_current;

      if( editor_trigger ) {
        if( pcar )
          editor_vehicle_current = pcar_id;

        editor_trigger = false;
      }
      break;


    case EDITOR_VEHWORLDSPAWNS:
      editor_vehiclespawn_current = editor_block_current;
      if( editor_trigger ) {
        SetPlayerPosition(Read(float, editor_base_adr+0x4), Read(float, editor_base_adr+0x8), Read(float, editor_base_adr+0xC)+2.00f);
        //closeMenu(); // close menu
        editor_trigger = false;
      }
      break;

    case EDITOR_EMPIRE:
      editor_empire_current = editor_block_current;
      if( editor_trigger ) {
        static byte empire_script_teleport[] = { // must be static for CustomScriptExecut()!
          0x04, 0x00, 0x0D, 0x07, 0x0C,  // 0004: 0@ = 12 // (int)
          0x65, 0x04, 0x0D, 0x0E, 0x0F, 0x10, // 0465: get_empire_coords 0@ store_to 1@ 2@ 3@
          0x6C, 0x04, 0x0D, 0x11, // 046C: get_empire_heading 0@ store_to 4@
          0x44, 0x00, 0xD0, 0x0E, 0x0E, 0x0F, 0x10, // 0044: set_char_coordinates $PLAYER_CHAR to 1@ 2@ 3@
          0xCF, 0x00, 0xD0, 0x0E, 0x11, // 00CF: set_char_heading $PLAYER_CHAR to 4@
          0xEE, 0x02, 0xD0, 0x0E, 0x01, 0x04, 0x90, 0xC1, 0x01, 0x0E, 0x0F, 0x10,  // 02EE: get_offset_from_char_in_world_coords $PLAYER_CHAR offset 0 -18.0 0 store_to 1@ 2@ 3@ // 18 meters behind player
          0x44, 0x00, 0xD0, 0x0E, 0x0E, 0x0F, 0x10, //0044: set_char_coordinates $PLAYER_CHAR to 1@ 2@ 3@ // adjust
          0xCF, 0x00, 0xD0, 0x0E, 0x11, // 00CF: set_char_heading $PLAYER_CHAR to 4@
          0x21, 0x02, // 0221: set_camera_behind_player
          0x23, 0x00 // 0023: terminate_this_script
        };
        empire_script_teleport[4] = editor_empire_current;
        CustomScriptExecute((uaddr)&empire_script_teleport); // make game execute it
        //closeMenu(); // close menu
        editor_trigger = false;
      }
      break;

    case EDITOR_BUILDINGSIPL:
      editor_buildingsIPL_current = editor_block_current;
      if( editor_trigger ) {
        SetPlayerPosition(Read(float, editor_base_adr+0x30), Read(float, editor_base_adr+0x34), Read(float, editor_base_adr+0x38)+2.00f);
        //closeMenu(); // close menu
        editor_trigger = false;
      }
      break;
    case EDITOR_TREADABLESIPL:
      editor_treadablesIPL_current = editor_block_current;
      if( editor_trigger ) {
        SetPlayerPosition(Read(float, editor_base_adr+0x30), Read(float, editor_base_adr+0x34), Read(float, editor_base_adr+0x38)+2.00f);
        //closeMenu(); // close menu
        editor_trigger = false;
      }
      break;
    case EDITOR_DUMMYSIPL:
      editor_dummysIPL_current = editor_block_current;
      if( editor_trigger ) {
        SetPlayerPosition(Read(float, editor_base_adr+0x30), Read(float, editor_base_adr+0x34), Read(float, editor_base_adr+0x38)+2.00f);
        //closeMenu(); // close menu
        editor_trigger = false;
      }
      break;

    case EDITOR_CARCOLSDAT:
      editor_carcolsDAT_current = editor_block_current;
      break;

    case EDITOR_PEDCOLSDAT:
      editor_pedcolsDAT_current = editor_block_current;
      break;

    case EDITOR_IDE:
      editor_ide_current = editor_block_current;
      break;


    case EDITOR_PARTICLECFG:
      editor_particleCFG_current = editor_block_current;
      break;

    case EDITOR_PEDSTATSDAT:
      editor_pedstatsDAT_current = editor_block_current;
      break;

    case EDITOR_WEAPONDAT:
      editor_weaponDAT_current = editor_block_current;
      break;

    case EDITOR_TIMECYCDAT:
      editor_timecycDAT_current = editor_block_current;
      break;


    default:
      flag_editor = false; // just to be sure
      break;
  }
  //+//+//+//+//+/+//+//+//+//+//+//+//+//+//+//+//+//+//+//+//+//+//+//+////+//+//+//+//+/+//+//+//+//+//+//+//+//

  if( Control.WasPressedThisFrame(Control.config.controlsMenu.ExitEditor) )
    flag_editor = false;
}
#endif

/********************************************************************************************************
*
* Free Camera
*
*********************************************************************************************************/
#if FREECAM
bool flag_freecam = false;

static float camera_x, camera_y, camera_z; // camera xyz position in world
static float fov;
static float cam_coord_x1, cam_coord_y1, cam_coord_z1;
static float cam_coord_x2, cam_coord_y2, cam_coord_z2;
static float radius, inclination, azimuth;
static float movespeed = 0.40, turnspeed = 0.05;
static bool printinfo = true;
static int protofix = 0, protofix2 = 0; // TODO: make dynamic?!
extern uaddr global_camera;
static void freecam_ctrl(void);

void freecam_create() {
  DEBUG_LOG("%lu: freecam_create()", getGametime());

  if( GameManager.gameEboot == GTA_LCS_ULUX80146_0_02 || GameManager.gameEboot == GTA_LCS_ULUS10041_1_02 ) // ULUX v0.02 & ULUS v1.02
    protofix = -0x10;

  if( GameManager.gameEboot == GTA_VCS_ULUS10160_1_01 ) // ULUS v1.01
    protofix2 = 0x4;

  flag_freecam = true; // only set here!
  printinfo = true;
  Write(bool, GTA_ADDR(pplayer, 0x560, 0x550) + protofix2, true); // unbind camera from player
  Write(float, GTA_ADDR(global_camera, 0xCC, 0x798), 4.0f); // unbind camera from vehicle (by setting camera mode to "4")
}

static void freecam_draw() {
  float player_x = Read(float, pplayer+0x30);
  float player_y = Read(float, pplayer+0x34);
  float player_z = Read(float, pplayer+0x38);

  /// get camera values
  if( Read(uint8, GTA_ADDR(global_camera, 0x6B+protofix, 0x81A)) == 0x1 ) { // cutscene
    camera_x = Read(float, GTA_ADDR(global_camera, 0x9C0+protofix, 0x7F0));
    camera_y = Read(float, GTA_ADDR(global_camera, 0x9C4+protofix, 0x7F4));
    camera_z = Read(float, GTA_ADDR(global_camera, 0x9C8+protofix, 0x7F8));
  } else {
    camera_x = Read(float, GTA_ADDR(global_camera, 0x340+protofix, 0x90));
    camera_y = Read(float, GTA_ADDR(global_camera, 0x344+protofix, 0x94));
    camera_z = Read(float, GTA_ADDR(global_camera, 0x348+protofix, 0x98));
  }
  fov =          Read(float, GTA_ADDR(global_camera, 0x254+protofix, 0x198));
  cam_coord_x1 = Read(float, GTA_ADDR(global_camera, 0x330+protofix, 0x80));
  cam_coord_y1 = Read(float, GTA_ADDR(global_camera, 0x334+protofix, 0x84));
  cam_coord_z1 = Read(float, GTA_ADDR(global_camera, 0x338+protofix, 0x88));

  /// calculate
  radius = 1.00f; // root( a^2 + b^2 + c^2 )
  inclination = acosf(cam_coord_z1 / radius); // theta
  azimuth = atanf(cam_coord_y1 / cam_coord_x1); // phi
  freecam_ctrl(); // TODO: not a good place for this to be

  if( inclination < 0.20f ) inclination = 0.20f; // set bound
  else if( inclination > 3.00f ) inclination = 3.00f; // set bound

  /// calc new values
  float back_x1 = cam_coord_x1; // for ulgy fix
  float back_y1 = cam_coord_y1;

  cam_coord_x1 = radius * sinf(inclination) * cosf(azimuth); // x  needs fix
  cam_coord_y1 = radius * sinf(inclination) * sinf(azimuth); // y  needs fix
  cam_coord_z1 = radius * cosf(inclination);                // z  OK
  cam_coord_x2 = radius * cosf(inclination) * cosf(azimuth); // x2  needs fix
  cam_coord_y2 = radius * cosf(inclination) * sinf(azimuth); // y2  needs fix
  cam_coord_z2 = radius * sinf(inclination);                // z2  OK

  /// TODO: ugly quick fix
  if( back_x1 > 0.00f && back_y1 > 0.00f ) { // direction 1
    cam_coord_x2 = -cam_coord_x2;
    cam_coord_y2 = -cam_coord_y2;
  } else if( back_x1 < 0.00f && back_y1 > 0.00f ) { // direction 2
    cam_coord_x1 = -cam_coord_x1;
    cam_coord_y1 = -cam_coord_y1;
  } else if( back_x1 < 0.00f && back_y1 < 0.00f ) { // direction 3
    cam_coord_x1 = -cam_coord_x1;
    cam_coord_y1 = -cam_coord_y1;
  } else if( back_x1 > 0.00f && back_y1 < 0.00f ) { // direction 4
    cam_coord_x2 = -cam_coord_x2;
    cam_coord_y2 = -cam_coord_y2;
  }

  /////////////////////////////////////////////////////////////////////////////////////

  /// write back new values
  if( Read(uint8, GTA_ADDR(global_camera, 0x6B+protofix, 0x81A)) == 0x1 ) { // cutscene
    Write(float, GTA_ADDR(global_camera, 0x9C0+protofix, 0x7F0), camera_x);
    Write(float, GTA_ADDR(global_camera, 0x9C4+protofix, 0x7F4), camera_y);
    Write(float, GTA_ADDR(global_camera, 0x9C8+protofix, 0x7F8), camera_z);
  } else {
    Write(float, GTA_ADDR(global_camera, 0x340+protofix,  0x90), camera_x);
    Write(float, GTA_ADDR(global_camera, 0x344+protofix,  0x94), camera_y);
    Write(float, GTA_ADDR(global_camera, 0x348+protofix,  0x98), camera_z);
  }

  Write(float, GTA_ADDR(global_camera, 0x254+protofix, 0x198), fov);

  Write(float, GTA_ADDR(global_camera, 0x330+protofix, 0x80), cam_coord_x1);
  Write(float, GTA_ADDR(global_camera, 0x334+protofix, 0x84), cam_coord_y1);
  Write(float, GTA_ADDR(global_camera, 0x338+protofix, 0x88), cam_coord_z1);

  Write(float, GTA_ADDR(global_camera, 0x360+protofix, 0xD0), cam_coord_x2);
  Write(float, GTA_ADDR(global_camera, 0x364+protofix, 0xD4), cam_coord_y2);
  Write(float, GTA_ADDR(global_camera, 0x368+protofix, 0xD8), cam_coord_z2);

  /////////////////////////////////////////////////////////////////////////////////////

  if( printinfo ) {

    drawStringNoVarg(ALIGN_FREE, FONT_DIALOG, SIZE_BIG, SHADOW_OFF, 8.0f, 5.0f, COLOR_FREECAM, "Free Camera");

    drawStringNoVarg(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, 10.0f, 40.0f, COLOR_TEXT, "Player position:");
    drawStringNoT(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, 20.0f, 55.0f, COLOR_VALUE, "x: %.2f", player_x);
    drawStringNoT(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, 20.0f, 70.0f, COLOR_VALUE, "y: %.2f", player_y);
    drawStringNoT(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, 20.0f, 85.0f, COLOR_VALUE, "z: %.2f", player_z);


    drawStringNoVarg(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, 10.0f, 120.0f, COLOR_TEXT, "Camera position:");
    drawStringNoT(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, 20.0f, 135.0f, COLOR_VALUE, "x: %.2f", camera_x);
    drawStringNoT(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, 20.0f, 150.0f, COLOR_VALUE, "y: %.2f", camera_y);
    drawStringNoT(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, 20.0f, 165.0f, COLOR_VALUE, "z: %.2f", camera_z);


    /*
    drawStringNoT(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, 160.0f, 20.0f, COLOR_VALUE, "cam_coord_x1 = %.2f", cam_coord_x1);
    drawStringNoT(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, 160.0f, 40.0f, COLOR_VALUE, "cam_coord_y1 = %.2f", cam_coord_y1);
    drawStringNoT(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, 160.0f, 60.0f, COLOR_VALUE, "cam_coord_z1 = %.2f", cam_coord_z1);

    drawStringNoT(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, 160.0f, 90.0f, COLOR_VALUE, "cam_coord_x2 = %.2f", cam_coord_x2);
    drawStringNoT(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, 160.0f, 110.0f, COLOR_VALUE, "cam_coord_y2 = %.2f", cam_coord_y2);
    drawStringNoT(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, 160.0f, 130.0f, COLOR_VALUE, "cam_coord_z2 = %.2f", cam_coord_z2);
    */

    drawString(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, 350.0f, 30.0f, GREY, "cutscene: %X", Read(uint8, GTA_ADDR(global_camera, 0x6B+protofix, 0x81A)));
    drawString(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, 350.0f, 50.0f, GREY, "camera: %X", Read(uint8, GTA_ADDR(global_camera, 0x64+protofix, 0x816)));

    drawString(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, 350.0f, 100.0f, GREY, "FOV: %.2f", fov);

    drawString(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, 350.0f, 125.0f, GREY, "movespeed: %.2f", movespeed);
    drawString(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, 350.0f, 140.0f, GREY, "turnspeed: %.3f", turnspeed);

    drawString(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, 350.0f, 170.0f, GREY, "radius: %.2f", radius);
    drawString(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, 350.0f, 185.0f, GREY, "inclination: %.2f", inclination);
    drawString(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, 350.0f, 200.0f, GREY, "azimuth: %.2f", azimuth);


    if( flag_use_legend ) {
      drawLegendBox(3, COLOR_BACKGROUND);
      drawLegendMessage(0, 2, COLOR_TEXT, "%s Move Camera position", INPUTSTR(INPUT_DIRECTIONAL)); // left side, first row
      drawLegendMessage(1, 2, COLOR_TEXT, "%s Show/Hide text", INPUTSTR(Control.config.controlsFreeCamera.ToggleHUD)); // right side, first row
      drawLegendMessage(0, 1, COLOR_TEXT, "%s + %s / %s Turn Camera", INPUTSTR(Control.config.controlsFreeCamera.ActivateTurningMode), INPUTSTR(INPUT_DIRECTIONAL), INPUTSTR(INPUT_RSTICK)); // left side, second row
      drawLegendMessage(1, 1, COLOR_TEXT, "%s (+ %s): Adjust Speed(s)", INPUTSTR(Control.config.controlsFreeCamera.DecreaseCameraSpeed | Control.config.controlsFreeCamera.IncreaseCameraSpeed), INPUTSTR(Control.config.controlsFreeCamera.ChangeCameraTurnSpeedMode)); // right side, second row
      drawLegendMessage(0, 0, COLOR_TEXT, "%s + %s Height & FOV", INPUTSTR(Control.config.controlsFreeCamera.ActivateHeightFOVMode), INPUTSTR(INPUT_DIRECTIONAL)); // left side, third row
      drawLegendMessage(1, 0, COLOR_TEXT, "%s Teleport player to camera", INPUTSTR(Control.config.controlsFreeCamera.TeleportPlayerToCamera)); // right side, third row
    }
  }
}

static void freecam_ctrl()
{
  /// camera turning via keys combo
  if( Control.BeingPressed(Control.config.controlsFreeCamera.ActivateTurningMode) ) {
    if( Control.BeingPressed(INPUT_UP) ) inclination -= turnspeed;   // cam up
    else if( Control.BeingPressed(INPUT_DOWN) ) inclination += turnspeed; // cam down
    else if( Control.BeingPressed(INPUT_LEFT) ) azimuth += turnspeed;     // cam left
    else if( Control.BeingPressed(INPUT_RIGHT) ) azimuth -= turnspeed;    // cam right
  }

  else if ( !Control.BeingPressed(Control.config.controlsFreeCamera.ActivateHeightFOVMode) )
  {
    if( Control.BeingPressed(INPUT_UP) ) { // forward
      camera_x = camera_x + (cam_coord_x1 * movespeed);
      camera_y = camera_y + (cam_coord_y1 * movespeed);
      camera_z = camera_z + (cam_coord_z1 * movespeed);
    }

    else if( Control.BeingPressed(INPUT_DOWN) ) { // backwards
      camera_x = camera_x - (cam_coord_x1  * movespeed);
      camera_y = camera_y - (cam_coord_y1  * movespeed);
      camera_z = camera_z - (cam_coord_z1  * movespeed);
    }

    else if( Control.BeingPressed(INPUT_LEFT) ) { // to left
      camera_x = camera_x - (cam_coord_y1  * movespeed);
      camera_y = camera_y + (cam_coord_x1  * movespeed);
    }

    else if( Control.BeingPressed(INPUT_RIGHT) ) { // to right
      camera_x = camera_x + (cam_coord_y1  * movespeed);
      camera_y = camera_y - (cam_coord_x1  * movespeed);
    }
  }

  else {
    if( Control.BeingPressed(INPUT_UP) )
    {
      camera_z = camera_z + movespeed; // camera up
    }

    else if( Control.BeingPressed(INPUT_DOWN) )
    {
      camera_z = camera_z - movespeed; // camera down
    }

    else if( Control.BeingPressed(INPUT_LEFT) )
    {
      if( fov <= 149.5f ) fov += 0.5f; // zoom out
    }

    else if( Control.BeingPressed(INPUT_RIGHT) )
    {
      if( fov >= 0.5f ) fov -= 0.5f; // zoom in
    }
  }

  // Check Right Sitck as well
  azimuth     -= Control.RightStick.x * turnspeed;
  inclination += Control.RightStick.y * turnspeed;

  if( Control.BeingPressed(Control.config.controlsFreeCamera.DecreaseCameraSpeed) ) { // adjust movement speed
    if( Control.BeingPressed(Control.config.controlsFreeCamera.ChangeCameraTurnSpeedMode) ) {
      if( turnspeed > 0.001f ) turnspeed -= 0.001f;
    } else {
      if( movespeed > 0.01f ) movespeed -= 0.01f;
    }
  }

  else if( Control.BeingPressed(Control.config.controlsFreeCamera.IncreaseCameraSpeed) ) { // adjust movement speed
    if( Control.BeingPressed(Control.config.controlsFreeCamera.ChangeCameraTurnSpeedMode) ) {
      if( turnspeed < 0.3f ) turnspeed += 0.001f;
    } else {
      if( movespeed < 5.00f ) movespeed += 0.01f;
    }
  }

  if( Control.WasPressedThisFrame(Control.config.controlsFreeCamera.TeleportPlayerToCamera) ) {
    SetPlayerPosition(camera_x, camera_y, camera_z);
  }

  if( Control.WasPressedThisFrame(Control.config.controlsMenu.ExitEditor) ) {
    flag_freecam = false;
    Write(uint8, GTA_ADDR(pplayer, 0x560, 0x550) + protofix2, false); // rebind camera to player
    Write(float, GTA_ADDR(global_camera, 0xCC, 0x798), 2.0f); // rebind camera to vehicle
  }

  else if( Control.WasPressedThisFrame(Control.config.controlsFreeCamera.ToggleHUD) ) {
    printinfo = !printinfo;
  }
}
#endif

/********************************************************************************************************
*
* Enter Address for HexEditor
*
*********************************************************************************************************/
#if HEXEDITOR
static bool flag_address = false;
static uaddr tempaddress = 0; // stores the temp address which may or may not be hex_addr later
static array_uidx addresspos = 0;  // position of cursor to digit to be adjusted

#define ADR_HISTORY_SIZE 32
static uaddr adr_history[ADR_HISTORY_SIZE];
static array_uidx history_position = 0;

static void add_adr_to_history(uaddr address) { // new addresses added to beginning.. rest shifted
  if( address != adr_history[0] ) { // only add address if its not the first already
    for( array_uidx i = ADR_HISTORY_SIZE-1; i > 0; i-- ) {
      adr_history[i] = adr_history[i-1];
    } adr_history[0] = address;
  }
  // TODO: remove duplicates when shifting ?
}

void address_create() {
  DEBUG_LOG("%lu", getGametime());

  flag_address = true; // only set here!
  addresspos = 0;
  tempaddress = hex_adr;
}

static void address_draw() {
  drawUiBox(120.0f, 82.0f, 240.0f,  22.0f, 2.0f, COLOR_UIBORDER, COLOR_UIBACKGROUND); // header (x, y, width, height, border, color, color)

  float boxYScale;

  boxYScale = 85.0f;
  if (tempaddress > GameManager.modInfo.TextAddr)
  {
    boxYScale += 45.0f;
    if (GameManager.game == GTA_VCS && tempaddress > gp_)
      boxYScale += 45.0f;
  }

  drawUiBox(120.0f, 82.0f, 240.0f, boxYScale, 2.0f, COLOR_UIBORDER, COLOR_UIBACKGROUND); // main

  drawStringNoVarg(ALIGN_CENTER, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, SCREEN_WIDTH/2, 85.0f, COLOR_TITLE, "Enter Address");
  //drawBox(197.0f, 100.0f, 100.0f, 1.0f, COLOR_TITLE); // x, y, width, height, color

  /// draw physical address
  uint32 i = 0, x = 320, y = 130;
  uaddr temp = tempaddress; // x = 290
  drawStringNoVarg(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, (float)(x-155), (float)y, COLOR_TEXT, "Physical:");
  while( i < 7 ) {
    drawStringNoT(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, (float)(x-=10), (float)y, i == addresspos ? RED : COLOR_TEXT, "%X", temp % 0x10);
    temp /= 0x10; i++;
  } drawStringNoTVarg(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, GameManager.game == GTA_LCS ? (float)(x-=27) : (float)(x-=23), (float)y, COLOR_TEXT, "0x0");


  /// draw text_addr depending address
  if( tempaddress > GameManager.modInfo.TextAddr ) {
    i = 0, x = 320, y += 45, temp = FROMTEXTADDR(tempaddress);
    drawStringNoTVarg(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, (float)(x-170), (float)y, YELLOW, "text_addr:");
    while( i < 7 ) {
      drawStringNoT(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, (float)(x-=10), (float)y, i == addresspos ? RED : YELLOW, "%X", temp % 0x10);
      temp /= 0x10; i++;
    } drawStringNoTVarg(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, GameManager.game == GTA_LCS ? (float)(x-=27) : (float)(x-=23), (float)y, YELLOW, "0x0");
  }


  /// draw $gp depending address
  if( GameManager.game == GTA_VCS ) {
    i = 0, x = 320, y += 45, temp = tempaddress - gp_;
    if (tempaddress > gp_)
    {
      drawStringNoTVarg(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, (float)(x-153), (float)y, ORANGE, "To $gp:");
      while( i < 7 ) {
        drawStringNoT(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, (float)(x-=10), (float)y, i == addresspos ? RED : ORANGE, "%X", temp % 0x10);
        temp /= 0x10; i++;
      } drawStringNoTVarg(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, GameManager.game == GTA_LCS ? (float)(x-=27) : (float)(x-=23), (float)y, ORANGE, "0x0");
    }
  }


  #if DEBUG
  if( flag_draw_DBGVALS ) {
    /// draw info
    drawStringNoT(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, 350.0f, 100.0f, RED, "addresspos = %lu", addresspos);
    drawStringNoT(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, 350.0f, 140.0f, RED, "phy: 0x%08lX", tempaddress);
    drawStringNoT(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, 350.0f, 160.0f, RED, "mod: 0x%08lX", FROMTEXTADDR(tempaddress));
    drawStringNoT(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, 350.0f, 180.0f, RED, "$gp: 0x%08lX", tempaddress - gp_);


    /// draw history
    y = 20.0f;
    drawStringNoT(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, 20.0f, y+=15, RED, "ADR_HISTORY_SIZE = %i", ADR_HISTORY_SIZE);
    drawStringNoT(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, 20.0f, y+=15, RED, "history_position = %i", history_position);
    for( i = 0; i < ADR_HISTORY_SIZE && i < 12 && adr_history[i] != 0; i++ ) { // max of about 12
      drawStringNoT(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, 30.0f, y+=15, RED, "%i - 0x%08X", i, adr_history[i]);
    }
  }
  #endif

  //drawStringNoVarg(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, 100.0f, 200.0f, COLOR_TEXT, "CROSS: Open Address");
  //drawStringNoVarg(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, 300.0f, 200.0f, COLOR_TEXT, "CIRCLE: Abort");
}

static void address_ctrl() {
  if( Control.MenuDirectionalBeingHeld(INPUT_LEFT) ) {
    if( addresspos < 6 )
      addresspos++;
  }

  if( Control.MenuDirectionalBeingHeld(INPUT_RIGHT) ) {
    if( addresspos > 0 )
      addresspos--;
  }

  if( Control.MenuDirectionalBeingHeld(INPUT_DOWN) ) {
    tempaddress -= 1 << (addresspos * 4); // addresspos 0: -= 0x1, 1: -= 0x10, 2: -= 0x100, ....
    if( tempaddress < pluginMemory.LowestMemoryAddr )
      tempaddress = pluginMemory.LowestMemoryAddr;
    history_position = 0;
  }

  if( Control.MenuDirectionalBeingHeld(INPUT_UP) ) {
    tempaddress += 1 << (addresspos * 4); // addresspos 0: += 0x1, 1: += 0x10, 2: += 0x100, ....
  if ( tempaddress > pluginMemory.HighestMemoryAddr )
      tempaddress = pluginMemory.HighestMemoryAddr;
    history_position = 0;
  }

  if( Control.WasPressedThisFrame(INPUT_SQUARE) ) {
    tempaddress = TEXTADDR(GameManager.modInfo.TextSize + GameManager.modInfo.DataSize);
    history_position = 0;
  }

  if( Control.WasPressedThisFrame(INPUT_SELECT) ) { // ultra secret backdoor lul
    //category_index[CAT_DEBUG] = DEBUG = !DEBUG; // outdated - but works for 1.0e and below ;)
  }

  if( Control.WasPressedThisFrame(INPUT_L) ) {
    if( history_position == 0 && adr_history[0] != 0 ) // make tempaddr histroy[0]
      add_adr_to_history(tempaddress);
    if( history_position < ADR_HISTORY_SIZE-1 && adr_history[history_position+1] != 0 )
      tempaddress = adr_history[++history_position];
  }

  if( Control.WasPressedThisFrame(INPUT_R) ) {
    if( history_position > 0 )
      tempaddress = adr_history[--history_position];
  }

  if( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) ) {
    flag_address = false;
    history_position = 0;
    add_adr_to_history(tempaddress);
    hex_adr = tempaddress;
    hexeditor_create(hex_adr, 0, pluginMemory.LowestMemoryAddr, pluginMemory.HighestMemoryAddr, "");
  }
  if( Control.WasPressedThisFrame(Control.config.controlsMenu.ExitEditor) ) {
    history_position = 0;
    flag_address = false;
  }
}




/********************************************************************************************************
*
* Edit Byte for HexEditor
*
*********************************************************************************************************/
static bool flag_editbyte     = false;
static byte editbyte_current  = 0;
static uint8 editbyte_pos     = 0;

static void editbyte_create() {
  flag_editbyte = true; // only set here!
  editbyte_current = Read(byte, hex_adr);
  editbyte_pos = 1;
}

static void editbyte_draw() {
  drawUiBox(180.0f, 97.0f, 120.0f, 22.0f, 2.0f, COLOR_UIBORDER, COLOR_UIBACKGROUND); // header (x, y, width, height, border, color, color)
  drawUiBox(180.0f, 97.0f, 120.0f, 75.0f, 2.0f, COLOR_UIBORDER, COLOR_UIBACKGROUND); // main

  drawStringNoVarg(ALIGN_CENTER, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, SCREEN_WIDTH/2, 100.0f, COLOR_TITLE, "Edit Byte");

  uint32 x = (SCREEN_WIDTH_I / 2) + 19, y = 140;

  uint32 i = 0;
  uaddr temp = editbyte_current; // x = 290

  while( i < 2 ) {
    drawStringNoT(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, (float)(x-=10), (float)y, i == !editbyte_pos ? RED : COLOR_TEXT, "%X", temp % 0x10);
    temp /= 0x10; i++;
  } drawStringNoTVarg(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, (float)(x-=17), (float)y, COLOR_TEXT, "0x");
}

static void editbyte_ctrl() {
  if( Control.MenuDirectionalBeingHeld(INPUT_LEFT) ) editbyte_pos = 0;
  if( Control.MenuDirectionalBeingHeld(INPUT_RIGHT) ) editbyte_pos = 1;

  if( Control.MenuDirectionalBeingHeld(INPUT_DOWN) ) {
    if( editbyte_pos == 0 ) {
      if( editbyte_current < 0x10 )
        editbyte_current = 0x00;
      else editbyte_current -= 0x10;
    } else {
      if( editbyte_current > 0x00 )
        editbyte_current -= 0x1;
    }
  }
  if( Control.MenuDirectionalBeingHeld(INPUT_UP) ) {
    if( editbyte_pos == 0 ) {
      if( editbyte_current >= 0xF0 )
        editbyte_current = 0xFF;
      else editbyte_current += 0x10;
    } else {
      if( editbyte_current < 0xFF )
        editbyte_current += 0x1;
    }
  }
  if( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) ) {
    Write(uint8, hex_adr, editbyte_current);
    ClearICache(hex_adr); // for PPSSPP
    flag_editbyte = false;
  }
  if( Control.WasPressedThisFrame(Control.config.controlsMenu.ExitEditor) ) {
    flag_editbyte = false;
  }
}


/********************************************************************************************************
*
* Hex Editor
*
* (uses around 500 strings drawn!)
*
* TODO: mode 1 with address higher than low bound and not ending with 0x....0
*
*********************************************************************************************************/
static bool flag_hexeditor = false;

/// settings
static const usize hexeditor_maxlines   = 14;      // the maximum number of lines that can be displayed - considering max text possible by the game is 512 we are pretty maxed out already
static const usize hexeditor_colordelay = tousec(3); // delay for changed value color (3 seconds)

/// set & used by functions
static uint8 hexeditor_mode;      // 0 = use full memory location, 1 = start from 0x00000000 ( = lower bound)
static uaddr hexeditor_lowbound;  // lowest memory address allowed to be displayed
static uaddr hexeditor_highbound; // highest memory address allowed to be displayed
static u8char hexeditor_infobuffer[64];            // holds the additional string info of location displayed next to Headline
static byte hexeditor_memory[14][0x10]; // copy of displayed hex memory for comparison [lines][colums]
static uint32 hexeditor_memtime[14][0x10];          // holds the time of hex value for color stuff [lines][colums]
static usize hexeditor_lines;   // current number of lines that are displayed
static uaddr hexeditor_address; // the addresses displayed on the left on mode 0 (actual memory address)
static uaddr hexeditor_showadr; // the addresses displayed on the left on mode 1 (0x0000000 = starting address)
static uint8 hexeditor_browse_x; // cursor x
static uint8 hexeditor_browse_y; // cursor y

//"hex_adr" is physical address cursor is at

static int hex_addressmode = 0; // 0 = physical address, module load address, global pointer register

#define MARKERS 128

static uaddr hex_markers[MARKERS];

static void hex_marker_add(uaddr address) {
  for( array_uidx i = 0; i < MARKERS; i++ ) {
    if( hex_markers[i] == address )
      return;

    if( hex_markers[i] == 0 ) { // found free spot
      hex_markers[i] = address;
      return;
    }
  }

  for( array_uidx i = MARKERS-1; i > 0; i-- ) { // array full -> move by 1
    hex_markers[i] = hex_markers[i-1];
  } hex_markers[0] = address;
}

void hex_marker_addx(uaddr address, usize size) {
  for( uaddr i = 0; i < size; i++ )
    hex_marker_add(address+i);
}

static bool hex_marker_check(uaddr address) {
  for( array_idx i = 0; i < MARKERS; i++ ) {
    if( hex_markers[i] == address ) {
      return true;
    }
  }
  return false;
}

static void hex_marker_remove(uaddr address) {
  for( array_idx i = 0; i < MARKERS; i++ ) {
    if( hex_markers[i] == address ) {
      hex_markers[i] = 0;
      return;
    }
  }
}

void hex_marker_clear() {
  for( array_idx i = 0; i < MARKERS; i++ )
    hex_markers[i] = 0;
}

void hexeditor_create(uaddr address, int mode, uaddr low, uaddr high, const u8str infostring) { // init HexEditor
  DEBUG_LOG("%lu: hexeditor_create(%s)", getGametime(), infostring);

  if( ValidMemAddress(address) )
    hex_adr = address;
  else return;

  hexeditor_mode = mode;
  hexeditor_lowbound = low;
  hexeditor_highbound = high;
  snprintf(hexeditor_infobuffer, sizeof(hexeditor_infobuffer), "%s", _t(infostring));

  hexeditor_lines = (hexeditor_highbound - hexeditor_lowbound) / 0x10;
  if( ((hexeditor_highbound - hexeditor_lowbound) % 0x10) > 0 )
    hexeditor_lines++;
  if( hexeditor_lines > hexeditor_maxlines )
    hexeditor_lines = hexeditor_maxlines;

  /** hexeditor_mode **********************************************

  = 0 shows normal physical address

  = 1 sets "low" = 0x00000000 and scrolls to address

    if low != 0x0*****0 (eg: 0x0****C or even ODD like 0x0****3)
    everything is shifted. (Potentially dangerous when ODD though)

    if the block (low to high) fits to one page and address is not
    0x000000 no scrolling. Sets cursor x/y instead!

  *****************************************************************/

  if( hexeditor_mode == 0 ) { // address mode
    hexeditor_address = (hex_adr/0x10)*0x10; // get rid of last hex 0xX
    hexeditor_browse_x = hex_adr - hexeditor_address;
    hexeditor_browse_y = 0;
  }

  if( hexeditor_mode == 1 ) { // block mode
    hexeditor_showadr = 0x00000000;

    if( hexeditor_lines < hexeditor_maxlines ) { // whole block fits to page! -> set cursor
      hexeditor_address = hexeditor_lowbound;
      hexeditor_browse_x = (hex_adr - hexeditor_lowbound) % 0x10;
      hexeditor_browse_y = (hex_adr - hexeditor_lowbound) / 0x10;

    } else { // block is bigger than what can be displayed at once
      if( (((hex_adr - hexeditor_lowbound) / 0x10) + 2) < hexeditor_maxlines ) { // value's offset "can be seen" without scrolling (with buffer though, it ignores the last 2 lines) -> set cursor
        hexeditor_address = hexeditor_lowbound;
        hexeditor_browse_x = (hex_adr - hexeditor_lowbound) % 0x10;
        hexeditor_browse_y = (hex_adr - hexeditor_lowbound) / 0x10;

      } else { // value's offset is further down in the block -> "scroll"
        hexeditor_address = (hex_adr/0x10)*0x10; // get rid of last hex 0xX
        hexeditor_showadr = ((address-low)/0x10)*0x10;
        hexeditor_browse_x = hex_adr - hexeditor_address;
        hexeditor_browse_y = 0;
      }
    }
  }

  memset(hexeditor_memory, 0, sizeof(hexeditor_memory[0][0]) * hexeditor_lines * 0x10);
  memset(hexeditor_memtime, 0, sizeof(hexeditor_memtime[0][0]) * hexeditor_lines * 0x10);

  /// high bound handling
  if( hexeditor_address >= hexeditor_highbound-(hexeditor_lines*0x10) ) {
    if( hexeditor_mode == 0 )
      hexeditor_address = hexeditor_highbound-(hexeditor_lines*0x10);
  }

  flag_hexeditor = 1; // only set here!
}

static void hexeditor_draw() {

  /// settings
  int hex_spaceing   = 18;
  int ascii_spaceing = 6;
  int line_spaceing  = (flag_use_legend) ? 12 : 14;
  int vstart      = 50;  // vertical start of first line
  int hstarthex   = 80;  // horizontal start of hex values
  int hstartascii = 375;  // horizontal start of ascii

  int y, x1, x2;
  usize counter, scounter; // lines & bytes per line
  CRGBA SOMECOLOR;
  unsigned char current = 0x00;
  uint32 current2 = 0;


    hex_adr = (hexeditor_address+(hexeditor_browse_y*0x10)+(hexeditor_browse_x*0x01)); // update address depending on cursor position

    /// draw Title
    drawStringNoVarg(ALIGN_FREE, FONT_DIALOG, SIZE_BIG, SHADOW_OFF, 8.0f, 5.0f, COLOR_HEX, "HexEditor");


    /// draw "infostring"
    drawStringNoTVarg(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, 100.0f, 8.0f, COLOR_TEXT, hexeditor_infobuffer);


    /// if arrays are empty (cleared via navigating for example) fill them with the new values once
    if( hexeditor_memtime[0][0] == 0 ) {
      counter=0;
      while( counter < hexeditor_lines ){
        scounter=0;
        while( scounter < 0x10 ) {
          hexeditor_memory[counter][scounter] = *((unsigned char*)((hexeditor_address+(counter*0x10))+scounter));
          hexeditor_memtime[counter][scounter] = sceKernelGetSystemTimeLow() - hexeditor_colordelay * 2;
          scounter++;
        } counter++;
      }
    }


    y = vstart, x1 = hstarthex, x2=hstartascii;

    /// draw UI box
    drawUiBox( 5.0f, y-2.0f, 470.0f, (flag_use_legend) ? 171.0f : 199.0f, 2.0f, COLOR_UIBORDER, COLOR_UIBACKGROUND); //main  //x, y, width, height, border, color, color

    /// draw current address
    COLOR_TEMP = RED;
    if( hex_addressmode == 1 ) {
      snprintf(buffer, sizeof(buffer), "0x%08X", FROMTEXTADDR(hex_adr));
      COLOR_TEMP = YELLOW;
    } else if( hex_addressmode == 2 ) {
      snprintf(buffer, sizeof(buffer), "0x%08X", hex_adr - gp_);
      COLOR_TEMP = ORANGE;
    } else snprintf(buffer, sizeof(buffer), "0x%08X", hex_adr);
    drawStringNoTVarg(ALIGN_FREE, FONT_DIALOG, GameManager.game == GTA_LCS ? 0.675f : SIZE_HEXEDIT, SHADOW_OFF, 8, y-line_spaceing-8, COLOR_TEMP, buffer);

    /// draw 0 to F legend
    for( uint8 i = 0x0; i <= 0xF; i++, x1+=hex_spaceing ) {
      drawStringNoT(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, x1+5, y-line_spaceing-8, COLOR_TEXT, "%X", i); // *16
    } x1 = hstarthex;

    /// draw "ASCII" text
    drawStringNoTVarg(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, x2, y-line_spaceing-8, COLOR_TEXT, "ASCII");

    counter = 0;
    while( counter < hexeditor_lines ){

      /// print address (left)
      if( hexeditor_mode ) {  // for editor mode 1 and 2
        snprintf(buffer, sizeof(buffer), "0x%08X", (hexeditor_showadr+(counter*0x10)) ); // draw 0x000000+

     } else {
        if( hex_addressmode == 1 )
          snprintf(buffer, sizeof(buffer), "0x%08X", FROMTEXTADDR((hexeditor_address+(counter*0x10))) ); // display real address "0x%08X" [TextAddr]
        else if( hex_addressmode == 2 )
          snprintf(buffer, sizeof(buffer), "0x%08X", (hexeditor_address+(counter*0x10)) - gp_ ); // display real address "0x%08X" [gp register]
        else
          snprintf(buffer, sizeof(buffer), "0x%08X", (hexeditor_address+(counter*0x10)) ); // display physical address "0x%08X"

     } drawStringNoTVarg(ALIGN_FREE, FONT_DIALOG, SIZE_HEXEDIT, SHADOW_OFF, 8, y, COLOR_TEXT, buffer);


    /// print hex & ascii
    scounter = 0;
    while( scounter < 0x10 && ((hexeditor_address + ( (counter*0x10) + scounter ) ) < hexeditor_highbound ) ) {
      current = *((unsigned char*)((hexeditor_address+(counter*0x10))+scounter));

      if( (hexeditor_address % 0x10) == 0x0 && (scounter == 0x0 || scounter == 0x4 || scounter == 0x8 || scounter == 0xC) ) // before && is fix for odd first byte in hexeditor_mode 1 -> disable pointer detection
        current2 = *((int*)((hexeditor_address+(counter*0x10))+scounter)); // for pointer check;

      if( hexeditor_memory[counter][scounter] != current )
        hexeditor_memtime[counter][scounter] = sceKernelGetSystemTimeLow();

      /// color for currently selected hex
      if( counter == hexeditor_browse_y && scounter == hexeditor_browse_x ) {
        SOMECOLOR = RED; // its the selected value #color_adjust
      } else {

        /// check if the value has changed (for color adjustment)
        if( (sceKernelGetSystemTimeLow() <= hexeditor_memtime[counter][scounter] + hexeditor_colordelay) ) {
          SOMECOLOR = WHITE;

        /// check if matches pplayer address
        } else if( current2 == pplayer ) {
          SOMECOLOR = CYAN;

        /// check if matches pcar address
        } else if( pcar && current2 == pcar ) {
          SOMECOLOR = BLUE;

        } else if( pcar && current2 == pcar ) {
          SOMECOLOR = BLUE;

        /// check if pointer (for different color)
        } else if( ValidMemAddress(current2) ) {

          if( current2 >= TEXTADDR(0x0) && current2 <= TEXTADDR(GameManager.modInfo.TextSize) ) //pointer to TEXT area
            SOMECOLOR = ORANGE;
          else
            SOMECOLOR = YELLOW;

        /// normal
        } else
          SOMECOLOR = COLOR_VALUE;
      }

      /// draw markers
      for( array_uidx i = 0; i < MARKERS; i++ ) {
        if( hex_markers[i] == ((hexeditor_address+(counter*0x10))+scounter)) {
          drawBox(x1-2.0f, y + (GameManager.game == GTA_LCS ? 0 : 1.5f), 18, 11, COLOR_HEX_MARKER); // on hex
          //drawBox(x2-2, y, 8, 11, COLOR_HEX_MARKER); // on ascii
          break;
        }
      }

      /// draw hex
      drawStringNoT(ALIGN_FREE, FONT_DIALOG, SIZE_HEXEDIT, SHADOW_OFF, x1, y, SOMECOLOR, "%02X", current); // TODO: color

      hexeditor_memory[counter][scounter] = current; // save same or new value in memory array

      if( (current <= 0x20) || (current >= 0x7E) )
        current = '.'; //replace none exisiting (+ FIX -> displaying 0x7E on LCS crashes game!)

      /// color for currently selected ascii
      if( counter == hexeditor_browse_y && scounter == hexeditor_browse_x ) {
        SOMECOLOR = RED; // its the selected value (color_adjust)
      } else SOMECOLOR = COLOR_TEXT; // normal

      ///draw Ascii
      drawStringNoT(ALIGN_FREE, FONT_DIALOG, SIZE_HEXEDIT, SHADOW_OFF, x2, y, SOMECOLOR, "%c", current); //draw if in bound

      scounter++;
      x1 += hex_spaceing; // hex spacing
      x2 += ascii_spaceing; // ascii spacing
    }
    y += line_spaceing;
    x2 = hstartascii;
    x1 = hstarthex;
    counter++;
  }

  ////////////////////////////////////////////////

  /// current values
  if( flag_use_legend ) {
    drawStringNoVarg(ALIGN_RIGHT, FONT_DIALOG, SIZE_SMALL, SHADOW_OFF,  50.0f, 222.0f, COLOR_TEXT, "short:");
    drawStringNoVarg(ALIGN_RIGHT, FONT_DIALOG, SIZE_SMALL, SHADOW_OFF,  50.0f, 233.0f, COLOR_TEXT, "integer:");
    drawStringNoVarg(ALIGN_RIGHT, FONT_DIALOG, SIZE_SMALL, SHADOW_OFF,  50.0f, 244.0f, COLOR_TEXT, "float:");
    drawStringNoVarg(ALIGN_RIGHT, FONT_DIALOG, SIZE_SMALL, SHADOW_OFF,  50.0f, 255.0f, COLOR_TEXT, "address:");
  } else {
    drawStringNoVarg(ALIGN_RIGHT, FONT_DIALOG, SIZE_SMALL, SHADOW_OFF,  40.0f, 255.0f, COLOR_TEXT, "short:");
    drawStringNoVarg(ALIGN_RIGHT, FONT_DIALOG, SIZE_SMALL, SHADOW_OFF, 150.0f, 255.0f, COLOR_TEXT, "integer:");
    drawStringNoVarg(ALIGN_RIGHT, FONT_DIALOG, SIZE_SMALL, SHADOW_OFF, 260.0f, 255.0f, COLOR_TEXT, "float:");
    drawStringNoVarg(ALIGN_RIGHT, FONT_DIALOG, SIZE_SMALL, SHADOW_OFF, 400.0f, 255.0f, COLOR_TEXT, "address:");
  }

  switch( hex_adr % 0x10 ) {
    case 0x0: case 0x4: case 0x8: case 0xC:
      if( flag_use_legend )
        drawStringNoT(ALIGN_FREE, FONT_DIALOG, SIZE_SMALL, SHADOW_OFF, 56.0f, 222.0f, RED, "%d", *((short*)(hex_adr)));
      else
        drawStringNoT(ALIGN_FREE, FONT_DIALOG, SIZE_SMALL, SHADOW_OFF, 45.0f, 255.0f, RED, "%d", *((short*)(hex_adr)));

      if( flag_use_legend )
        drawStringNoT(ALIGN_FREE, FONT_DIALOG, SIZE_SMALL, SHADOW_OFF, 56.0f, 233.0f, RED, "%d", *((int*)(hex_adr)));
      else
        drawStringNoT(ALIGN_FREE, FONT_DIALOG, SIZE_SMALL, SHADOW_OFF, 155.0f, 255.0f, RED, "%d", *((int*)(hex_adr)));

      if( flag_use_legend )
        drawStringNoT(ALIGN_FREE, FONT_DIALOG, SIZE_SMALL, SHADOW_OFF, 56.0f, 244.0f, RED, "%f", *((float*)(hex_adr)));
      else
        drawStringNoT(ALIGN_FREE, FONT_DIALOG, SIZE_SMALL, SHADOW_OFF, 265.0f, 255.0f, RED, "%f", *((float*)(hex_adr)));


      if( ValidMemAddress(Read(uaddr, hex_adr)) ) { // link to accessible memory
        if( flag_use_legend )
          drawStringNoT(ALIGN_FREE, FONT_DIALOG, SIZE_SMALL, SHADOW_OFF, 56.0f, 255.0f, RED, "0x%08X", *((int*)(hex_adr)));
        else
          drawStringNoT(ALIGN_FREE, FONT_DIALOG, SIZE_SMALL, SHADOW_OFF, 405.0f, 255.0f, RED, "0x%08X", *((int*)(hex_adr)));
      }
      break;

    case 0x2: case 0x6: case 0xA: case 0xE:
      if( flag_use_legend )
        drawStringNoT(ALIGN_FREE, FONT_DIALOG, SIZE_SMALL, SHADOW_OFF, 56.0f, 222.0f, RED, "%d", *((short*)(hex_adr)));
      else
        drawStringNoT(ALIGN_FREE, FONT_DIALOG, SIZE_SMALL, SHADOW_OFF, 45.0f, 255.0f, RED, "%d", *((short*)(hex_adr)));
      break;
  }


  /// button legend
  if( flag_use_legend && !flag_draw_DBGVALS ) {
    drawBox(320, 220, 155, 50, COLOR_BACKGROUND);
    drawString(ALIGN_FREE, FONT_DIALOG, SIZE_SMALL, SHADOW_OFF, 325.0f, 222.0f, COLOR_TEXT, "%s Edit selected Byte", INPUTSTR(Control.config.controlsMenu.InteractItem));
    drawString(ALIGN_FREE, FONT_DIALOG, SIZE_SMALL, SHADOW_OFF, 325.0f, 233.0f, COLOR_TEXT, "%s Set Byte to 0x00", INPUTSTR(Control.config.controlsHexEditor.NullifyByte));
    drawString(ALIGN_FREE, FONT_DIALOG, SIZE_SMALL, SHADOW_OFF, 325.0f, 244.0f, COLOR_TEXT, "%s Open Address", INPUTSTR(Control.config.controlsHexEditor.GoToAddress));
    drawString(ALIGN_FREE, FONT_DIALOG, SIZE_SMALL, SHADOW_OFF, 325.0f, 255.0f, COLOR_TEXT, "%s Exit HexEditor", INPUTSTR(Control.config.controlsMenu.ExitEditor));

    drawBox(160, 220, 155, 50, COLOR_BACKGROUND);
    drawString(ALIGN_FREE, FONT_DIALOG, SIZE_SMALL, SHADOW_OFF, 165.0f, 233.0f, COLOR_TEXT, "%s Zero 4 Bytes", INPUTSTR(Control.config.controlsHexEditor.Nullify4Bytes));
    drawString(ALIGN_FREE, FONT_DIALOG, SIZE_SMALL, SHADOW_OFF, 165.0f, 244.0f, COLOR_TEXT, "%s Teleport to XYZ", INPUTSTR(Control.config.controlsHexEditor.TeleportToXYZ));
    drawString(ALIGN_FREE, FONT_DIALOG, SIZE_SMALL, SHADOW_OFF, 165.0f, 255.0f, COLOR_TEXT, "%s Cycle Baseadr.", INPUTSTR(Control.config.controlsHexEditor.CycleBaseAddress));
    drawString(ALIGN_FREE, FONT_DIALOG, SIZE_SMALL, SHADOW_OFF, 165.0f, 222.0f, COLOR_TEXT, "%s Mark selected", INPUTSTR(Control.config.controlsHexEditor.AddHexMarker));
  }


  #if DEBUG
  if( flag_draw_DBGVALS ) {
    drawStringNoT(ALIGN_FREE, FONT_DIALOG, SIZE_SMALL, SHADOW_OFF, 250.0f, 222.0f, RED, "hexeditor_lines = %i", hexeditor_lines);
    drawStringNoT(ALIGN_FREE, FONT_DIALOG, SIZE_SMALL, SHADOW_OFF, 250.0f, 233.0f, RED, "hexeditor_address = 0x%08lX", hexeditor_address);
    drawStringNoT(ALIGN_FREE, FONT_DIALOG, SIZE_SMALL, SHADOW_OFF, 250.0f, 244.0f, RED, "hexeditor_showadr = 0x%08X", hexeditor_showadr);
    drawStringNoT(ALIGN_FREE, FONT_DIALOG, SIZE_SMALL, SHADOW_OFF, 250.0f, 255.0f, RED, "hex_adr = 0x%08X", hex_adr);

    /*int u, e = hstartascii, r = 80;
    for(u = 0; u < MARKERS; u++, r+=20) {
      drawStringNoT(ALIGN_FREE, FONT_DIALOG, SIZE_SMALL, SHADOW_OFF, e, r, ORANGE, "%d: 0x%08X", u, hex_markers[u]);
    }*/
  }
  #endif
}

static void hexeditor_ctrl() {
  if( Control.MenuDirectionalBeingHeld(INPUT_DOWN) ) {
    if( hexeditor_browse_y == hexeditor_lines-1 && (hexeditor_address+(hexeditor_lines*0x10) < hexeditor_highbound) ) {
      hexeditor_address+=0x10;
      hexeditor_showadr+=0x10;
      memset(hexeditor_memory, 0, sizeof(hexeditor_memory[0][0]) * hexeditor_lines * 0x10);
      memset(hexeditor_memtime, 0, sizeof(hexeditor_memtime[0][0]) * hexeditor_lines * 0x10);
      while( (hexeditor_address + (hexeditor_browse_y*0x10) + hexeditor_browse_x) >= hexeditor_highbound ) // bound_handling
      {
        if ( hexeditor_browse_x > 0 ) hexeditor_browse_x--;
        else {
          hexeditor_browse_x = 0;
          hexeditor_browse_y--;
        }
      }

    } else {
      if( hexeditor_browse_y != hexeditor_lines-1 ) {
        hexeditor_browse_y++;
        while( (hexeditor_address + (hexeditor_browse_y*0x10) + hexeditor_browse_x) >= hexeditor_highbound )
        {
          if ( hexeditor_browse_x > 0 ) hexeditor_browse_x--;
          else {
            hexeditor_browse_x = 0;
            hexeditor_browse_y--;
          }
        }
      }
    }
  }

  else if( Control.MenuDirectionalBeingHeld(INPUT_UP) ) {
    if( hexeditor_browse_y == 0 && hexeditor_address+hexeditor_browse_y > hexeditor_lowbound ) {
      hexeditor_address-=0x10;
      hexeditor_showadr-=0x10;
      memset(hexeditor_memory, 0, sizeof(hexeditor_memory[0][0]) * hexeditor_lines * 0x10);
      memset(hexeditor_memtime, 0, sizeof(hexeditor_memtime[0][0]) * hexeditor_lines * 0x10);
    } else {
      if( hexeditor_address+hexeditor_browse_y > hexeditor_lowbound )
        hexeditor_browse_y--;
    }
  }

  else if( Control.MenuDirectionalBeingHeld(INPUT_LEFT) ) {
    if( hexeditor_browse_x == 0 ) {
      hexeditor_browse_x = 0x10-1;
      while( (hexeditor_address + (hexeditor_browse_y*0x10) + hexeditor_browse_x) >= hexeditor_highbound ) // bound handling
      {
        if ( hexeditor_browse_x > 0 ) hexeditor_browse_x--;
        else {
          hexeditor_browse_x = 0;
          hexeditor_browse_y--;
        }
      }
    } else hexeditor_browse_x--;
  }

  else if( Control.MenuDirectionalBeingHeld(INPUT_RIGHT) ) {
    if( (hexeditor_address + (hexeditor_browse_y*0x10) + hexeditor_browse_x+1) < hexeditor_highbound ){ // only allow go right when there is a value next to it (bound handling)
      if( hexeditor_browse_x == 0x10-1 )
        hexeditor_browse_x = 0;
      else hexeditor_browse_x++;
    } else hexeditor_browse_x = 0;
  }


  if( Control.WasPressedThisFrame(Control.config.controlsHexEditor.CycleBaseAddress) ) {
    if( hex_addressmode < (GameManager.game == GTA_LCS ? 1 : 2) )
      hex_addressmode++;
    else hex_addressmode = 0;
  }

  else if ( Control.WasPressedThisFrame(Control.config.controlsHexEditor.AddHexMarker) )
  {
    if( hex_marker_check(hex_adr) )
      hex_marker_remove(hex_adr);
    else hex_marker_add(hex_adr);
  }

  else if ( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) )
  {
    editbyte_create(); // edit byte
  }

  else if( Control.BeingPressed(Control.config.controlsHexEditor.Nullify4Bytes) ) {
    Write(uint8, hex_adr+0x0, 0x00);
    Write(uint8, hex_adr+0x1, 0x00);
    Write(uint8, hex_adr+0x2, 0x00);
    Write(uint8, hex_adr+0x3, 0x00);
    ClearICache(hex_adr); // for PPSSPP
  }

  else if ( Control.BeingHeld(Control.config.controlsHexEditor.NullifyByte) )
  {
    Write(uint8, hex_adr, 0x00); // set zero
    ClearICache(hex_adr); // for PPSSPP
  }

  /// open location
  else if( Control.WasPressedThisFrame(Control.config.controlsHexEditor.TeleportToXYZ) ) {
    if( hex_adr % 0x4 == 0x0 )
      SetPlayerPosition( Read(float, hex_adr), Read(float, hex_adr+0x4), Read(float, hex_adr+0x8) ); // Note: no value check!
  }

  else if ( Control.WasPressedThisFrame(Control.config.controlsHexEditor.GoToAddress) )
  {
    if( hex_adr % 0x4 == 0x0 && ValidMemAddress(Read(uaddr, hex_adr)) ) { // pointer to accessible memory
      /* old version (drop mode 1)
      hex_adr = Read(uaddr, hex_adr);
      hexeditor_address=(hex_adr/0x10)*0x10; //get rid of last hex 0xX
      hexeditor_browse_x = hex_adr-hexeditor_address;
      hexeditor_browse_y = 0;
      hexeditor_mode = 0;

      hexeditor_lowbound = pluginMemory.LowestMemoryAddr;
      hexeditor_highbound = pluginMemory.HighestMemoryAddr;*/

      memset(hexeditor_memory, 0, sizeof(hexeditor_memory[0][0]) * hexeditor_lines * 0x10);
      memset(hexeditor_memtime, 0, sizeof(hexeditor_memtime[0][0]) * hexeditor_lines * 0x10);

      add_adr_to_history(hex_adr); // add address to history array
      snprintf(hexeditor_infobuffer, sizeof(hexeditor_infobuffer), "> via offset at 0x%08X", hex_adr);
      hexeditor_create(Read(uaddr, hex_adr), 0, pluginMemory.LowestMemoryAddr, pluginMemory.HighestMemoryAddr, hexeditor_infobuffer);
    }
  }

  else if( Control.WasPressedThisFrame(Control.config.controlsMenu.ExitEditor) ) {
    flag_hexeditor = false;
  }
}
#endif

/// These functions are 'original display settings -save' and only reset if enabled there!
static void hideHUD() {
  if( getDisplaySettingsToggleHUD() ) {
    setDisplaySettingsToggleHUD(OFF);
    flag_hudwashidden = true;
  }
}

static void showHUD() { // only show if it was enabled before
  if( flag_hudwashidden ) {
    setDisplaySettingsToggleHUD(ON); // re-enable
    flag_hudwashidden = false;
  }
}

static void hideRadar() {
  if( getDisplaySettingsToggleRadar() ) {
    setDisplaySettingsToggleRadar(OFF);
    flag_mapwashidden = true;
  }
}

static void showRadar() { // only show if it was enabled before
  if( flag_mapwashidden ) {
    setDisplaySettingsToggleRadar(ON); // re-enable
    flag_mapwashidden = false;
  }
}

void draw() { // called by hijacked game function
  flag_menu_show = true; // menu is allowed

  float watermarkTextY = 0.0f;
  /// add 'watermark'
  // #if PREVIEW
  drawStringNoTVarg(ALIGN_RIGHT, FONT_DIALOG, SIZE_SMALL, SHADOW_OFF, 478.0f, watermarkTextY, WHITE, "PREVIEW");
  // #endif

  /// add 'watermark'
  #if DEBUG
  // #if PREVIEW
  watermarkTextY += 9.5f;
  // #endif
  drawStringNoTVarg(ALIGN_RIGHT, FONT_DIALOG, SIZE_SMALL, SHADOW_OFF, 478.0f, watermarkTextY, RED, "DEBUG");
  #endif

  /// draw welcome message in textbox (only when menu autostart is disabled!)
  if( flag_draw_welcomsg ) {
    DEBUG_LOG("%lu: drawing welcome message", getGametime());
    setTimedTextbox(_t("~y~CheatDevice Remastered ~w~is now ready! Press ~h~L + UP ~w~to open the menu. Happy cheating!"), 7.00f);
    flag_draw_welcomsg = false;
  }

  /// draw low-memory message in textbox
  #if !LITE
  if( flag_draw_memwarn && !flag_menu_running && !isTextboxShowing() && getGametime() > 14000 && memory_main_free < KiB(120) ) { // only show after 14 seconds into game & when there is less than 120 KiB
    DEBUG_LOG("%lu: drawing memory message", getGametime());
    setTimedTextbox(_t("~r~Warning! ~w~The Game is running low on memory and may crash soon. Enable 'Extra Memory' in the CFW Settings or use the 'lite' version!"), 10.00f);
    flag_draw_memwarn = false;
  }
  #endif

  /// draw Menu and everything that uses button input
  if( flag_menu_running && flag_menu_show ) {

    /// reset hidden UI elements (for other 'menus')
    if( (
      #if FREECAM
      !flag_freecam &&
      #endif

      #if PREVIEW
      !flag_usercheats &&
      #endif

      #if HEXEDITOR
      !flag_hexeditor &&
      #endif

      #if EDITORS
      !flag_editor &&
      #endif

      #if USERSCRIPTS
      !flag_userscripts &&
      #endif

      true ) // in case all are disabled

      #if HEXEDITOR
      || flag_editbyte
      #endif

      ) {

      showHUD();
      showRadar();
    }

    /// decide menu to draw
    if( false ) { // never true (because ifdefs..)

    #if HEXEDITOR
    } else if( flag_address ) // enter address dialog
      address_draw();

    else if( flag_editbyte ) // editbyte dialog
      editbyte_draw();

    else if( flag_hexeditor ) { // hex editor
      if( flag_ui_blocking ) {
        blockTextBox();
        blockDialogs();
        //blockLocationText(); // TODO:
        hideHUD();
        hideRadar();
      } hexeditor_draw();
    #endif

    #if FREECAM
    } else if( flag_freecam ) { // freecam
      if( flag_ui_blocking ) {
        blockTextBox();
        blockDialogs();
        //blockLocationText();
        hideHUD();
        hideRadar();
      } freecam_draw(); // TODO: Also calls _ctrl();
    #endif

    #if EDITORS
    } else if( flag_editor ) { // editors
      if( flag_ui_blocking ) {
        blockTextBox();
        blockDialogs();
        //blockLocationText();
        hideHUD();
        hideRadar();
      } editor_draw();
    #endif

    #if PREVIEW
    } else if( flag_usercheats ) { // usercheats
      if( flag_ui_blocking ) {
        blockTextBox();
        blockDialogs();
        //blockLocationText();
        hideHUD();
        hideRadar();
      } usercheats_draw();
    #endif

    #if USERSCRIPTS
    } else if( flag_userscripts ) { // userscripts
      if( flag_ui_blocking ) {
        blockTextBox();
        blockDialogs();
        //blockLocationText();
        hideHUD();
        hideRadar();
      } userscripts_draw();
    #endif

    } else { // Main Menu
      if( flag_ui_blocking ) {
        blockTextBox();
        blockDialogs();
        //blockLocationText();
        hideRadar();
      } menu_draw();
    }

  } else { // reset hidden UI elements for good (if they were hidden)
    showHUD();
    showRadar();
  }

  /// SpeedOmeter (when enabled)
  if( pcar && flag_draw_SPEEDO && !flag_menu_running && !isHudDisabledWhileCutsceneCamera() && !flag_draw_DEBUG && !isDialogShowing() ) {
    float speedo_x = 15.0f; //default (left bound to screen)

    if( getDisplaySettingsToggleRadar() ) //minimap true
      speedo_x = multiplayer ? 120.0f : 90.0f; //fix for higher minimap in mp

    drawStringNoTVarg(ALIGN_FREE, FONT_NAMES, SIZE_BIG, SHADOW_ON, speedo_x, 225.0f, WHITE, speed);
    drawStringNoTVarg(ALIGN_FREE, FONT_NAMES, SIZE_BIG, SHADOW_ON, speedo_x, 245.0f, WHITE, gear);
  }

  const bool textboxShowing = isTextboxShowing();

  /// free Memory (when enabled)
  if( flag_draw_MEM && !flag_menu_running && !flag_draw_DEBUG ) {
    if ( !textboxShowing ) drawStringNoVarg(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, 8.0f, 5.0f, WHITE, "MEM:");

    // Show Memory at the side (like menu) if textbox is currently being shown
    const Vector2D position = { textboxShowing ? 469.f : 48.0f, textboxShowing ? 80.0f : 5.0f };
    drawStringNoTVarg(textboxShowing ? ALIGN_RIGHT : ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, position.x, position.y, memory_main_free < MiB(4) ? (memory_main_free < KiB(150) ? (memory_main_free < KiB(100) ? (memory_main_free < KiB(50) ? RED : ORANGE) : YELLOW) : GREEN) : CYAN, SIZESTR(memory_main_free));
  }


  /// FPS indicator (when enabled)
  if( flag_draw_FPS && !flag_menu_running && !flag_draw_DEBUG ) {
    if ( !textboxShowing ) drawStringNoVarg(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, 8.0f, 5.0f + (flag_draw_MEM ? row_spacing : 0), WHITE, "FPS:");

    // Show Memory at the side (like menu) if textbox is currently being shown
    const Vector2D position = { textboxShowing ? 469.f : 43.0f, textboxShowing ? 80.0f : 5.0f };
    drawStringNoT(textboxShowing ? ALIGN_RIGHT : ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, position.x, position.y + (flag_draw_MEM ? row_spacing : 0), fps < 57.0f ? (fps < 27.0f ? (fps < 20.0f ? (fps < 15.0f ? RED : ORANGE) : YELLOW) : GREEN) : CYAN, "%.0f", fps);
  }


  /// Config saveing
  #if DEBUG
  extern bool saveing;
  if( saveing )
    drawStringNoVarg(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, 18.0f, 15.0f, WHITE, "Saving config..");
  #endif


  /// Coordinates (when enabled)
  if( flag_draw_COORDS &&
      #if HEXEDITOR
      !flag_hexeditor &&
      #endif
      #if FREECAM
      !flag_freecam &&
      #endif
      #if USERSCRIPTS
      !flag_userscripts &&
      #endif
      #if EDITORS
      !flag_editor &&
      #endif
      !flag_draw_DEBUG ) {

    if( pplayer ) {
      drawUiBox(384.0f, 115.0f, 85.0f, 75.0f, 2.0f, BLACK, ALPHABLACK);

      drawStringNoTVarg(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, 389.0f, 117.0f, WHITE, "X");
      drawStringNoTVarg(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, 389.0f, 131.0f, WHITE, "Y");
      drawStringNoTVarg(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, 389.0f, 144.0f, WHITE, "Z");
      drawStringNoTVarg(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, 389.0f, 170.0f, WHITE, "R");

      drawStringNoT(ALIGN_RIGHT, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, 464.0f, 117.0f, GREEN, "%.2f", Read(float, pplayer+0x30));
      drawStringNoT(ALIGN_RIGHT, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, 464.0f, 131.0f, GREEN, "%.2f", Read(float, pplayer+0x34));
      drawStringNoT(ALIGN_RIGHT, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, 464.0f, 144.0f, GREEN, "%.2f", Read(float, pplayer+0x38));
      drawStringNoT(ALIGN_RIGHT, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, 464.0f, 170.0f, GREEN, "%.0f", getPedHeadingDeg(pplayer));

   /* if( pcar ) { // beacause og CD
        drawStringNoT(ALIGN_RIGHT, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, 470.0f, 190.0f, COLOR_VALUE, "%.0f", getVehicleSpeed(pcar) * 100);
      } */
    }
  }

}

void closeMenu() { // can be called by cheat (see teleport)
  DEBUG_LOG("%lu: closeMenu() called", getGametime());
  flag_menu_running = false; // trigger closing cheat device menu
  Control.blockMainGameControls = false; // free keys to work in-game again

  #if CONFIG
  if( flag_use_liveconfig ) {
    //setTimedTextbox("Autosaving..", 3.00f); // 4 of 4 locations
    save_config();
  }
  #endif
}

void stopMenu() { // called by hijacked game function
  flag_menu_show = false; // menu is not allowed

  if( flag_menu_running ) { // menu is open
    DEBUG_LOG("%lu: stopMenu() called", getGametime());
    flag_menu_running = false; // stop and exit menu thread (if running)
    Control.blockMainGameControls = false; // reset to be able to use keys when menu closed
    flag_menu_start = 1;   // restart flag since the running menu was interrupted

    #if CONFIG
    if( flag_use_liveconfig ) {
      //setTimedTextbox("Autosaving..", 3.00f); // 3 of 4 locations
      save_config();
    }
    #endif
  }
}

////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

/**
current_buttons = "currently pressed"
pressed_buttons = "on button down"
hold_buttons    = for scrolling
**/

void buttonInput() // called by hijacked game function
{
  Control.Update();

  if( flag_menu_running ) { // menu is open

    /// get input for control
    if( false ) { } // never true (because ifdefs..)

    #if HEXEDITOR
    else if( flag_address ) // enter address dialog
      address_ctrl();

    else if( flag_editbyte ) // edit byte dialog
      editbyte_ctrl();

    else if( flag_hexeditor ) // hex editor
      hexeditor_ctrl();
    #endif

    #if FREECAM
    else if ( flag_freecam ) { /* TODO: ctrl is being called inside freecam_draw() (i know, bad code) */ }
    #endif

    #if EDITORS
    else if( flag_editor ) // editor
      editor_ctrl();
    #endif

    #if PREVIEW
    else if( flag_usercheats ) // usercheats
      usercheats_ctrl();
    #endif

    #if USERSCRIPTS
    else if( flag_userscripts ) // userscripts
      userscripts_ctrl();
    #endif

    else  // main menu
      menu_ctrl();

    if( Control.WasPressedThisFrame(Control.config.controlsMain.OpenMenu) ) {
      DEBUG_LOG("%lu: closing menu via L + UP", getGametime());
      flag_menu_running = false; // stop menu
      Control.blockMainGameControls = false; // set keys work in-game & for menu

      #if CONFIG
      if( flag_use_liveconfig ) {
        //setTimedTextbox("Autosaving..", 3.00f); // 1 of 4 locations
        save_config();
      }
      #endif
    }

    if( Control.WasPressedThisFrame(Control.config.controlsMain.OpenMenuAlternative) ) {
      DEBUG_LOG("%lu: closing menu via L + DOWN", getGametime());
      flag_menu_running = false; // stop menu
      Control.blockMainGameControls = false; // set keys work in-game & for menu

      #if CONFIG
      if( flag_use_liveconfig ) {
        //setTimedTextbox("Autosaving..", 3.00f); // 2 of 4 locations
        save_config();
      }
      #endif
    }

  } else { // menu is closed

    if( flag_menu_show ) { // menu is allowed to be opened at this point

      /// Normal Mode ( L + UP )
      if( flag_menu_start == 1 || Control.WasPressedThisFrame(Control.config.controlsMain.OpenMenu) ) { //) && (pressed_buttons &
        DEBUG_LOG("%lu: starting menu", getGametime());
        flag_menu_start = 0;   // reset
        Control.blockMainGameControls = true; // set keys exlusive for menu
        flag_menu_running = true; // start menu
      }

      /// Don't Eat Keys Mode ( L + DOWN )
      if( flag_menu_start == 2 || Control.WasPressedThisFrame(Control.config.controlsMain.OpenMenuAlternative) ) {
        DEBUG_LOG("%lu: starting menu (without key eating)", getGametime());
        flag_menu_start = 0;   // reset
        Control.blockMainGameControls = false; // set keys work in-game & for menu
        flag_menu_running = true; // start menu
      }

    }
  }

}


void checkCheats() { // called by hijacked game function
  menu_check(); // FUNC_CHECK
}

void applyCheats() { // called by hijacked game function
  menu_apply(); // FUNC_GET_STATUS & FUNC_APPLY

  /// make Dodo flyable
  if( GameManager.game == GTA_LCS && pcar_id == 0xA4 && !flag_menu_running ) {
    if( Control.BeingPressed(Control.config.controlsOthers.AccelerateVehicle) ) {  // thrust
      Write(float, GTA_ADDR(pcar, 0x70, 0x140), Read(float, GTA_ADDR(pcar, 0x70, 0x140)) + Read(float, pcar+0x10) * (getVehicleSpeed() + 5.0f) * 0.001f );
      Write(float, GTA_ADDR(pcar, 0x74, 0x144), Read(float, GTA_ADDR(pcar, 0x74, 0x144)) + Read(float, pcar+0x14) * (getVehicleSpeed() + 5.0f) * 0.001f );
      Write(float, GTA_ADDR(pcar, 0x78, 0x148), Read(float, GTA_ADDR(pcar, 0x78, 0x148)) + Read(float, pcar+0x18) * (getVehicleSpeed() + 5.0f) * 0.002f );

    } else if(Control.BeingPressed(Control.config.controlsOthers.BrakeVehicle) ) { // brake/reverse
      Write(float, GTA_ADDR(pcar, 0x70, 0x140), Read(float, GTA_ADDR(pcar, 0x70, 0x140)) - Read(float, pcar+0x10) * 0.002f );
      Write(float, GTA_ADDR(pcar, 0x74, 0x144), Read(float, GTA_ADDR(pcar, 0x74, 0x144)) - Read(float, pcar+0x14) * 0.002f );
      Write(float, GTA_ADDR(pcar, 0x78, 0x148), Read(float, GTA_ADDR(pcar, 0x78, 0x148)) - Read(float, pcar+0x18) * 0.005f );
    }
  }

  #if SPECIAL_VEHICLES
  // temporary controls
  // TODO: create custom physics like for dodo
  if( pcar && ((GameManager.game == GTA_LCS && (pcar_id == 0xC8 || pcar_id == 0xC9)) || (GameManager.game == GTA_VCS && pcar_id == 0x118)) ){ // AEROPL & (Dead)DODO
    hover_vehicle(FUNC_CT(FUNC_APPLY), -1, -1); // apply hover cheat in loop
  }
  #endif
}

void applyOnce() { //called by hijacked game function
  DEBUG_LOG("%lu: applyOnce()", getGametime());

  #if PREVIEW
  if( GameManager.game == GTA_LCS ) {
    SetPlayerPosition(918.f, 194.f, 5.f); // Portland ferry area ocean ramp
  }
  //if( GameManager.game == GTA_VCS ) {
  //  createParkedVehicleSpawnViaSlot(65, 187, -807.20f, -1187.13f, 12.0f, 300.0f,  -1,  -1,  0,  0); // Deluxo in front of Safehouse
  //  teleport(-811, -1179.2, 14); // Bayshore
  //}
  #endif

  /// make RC Cars drivable (this sets "model flag 2" in handling.cfg to "NO_DOORS")
  if( GameManager.game == GTA_LCS ) {
    Write(uint8, getAddressOfHandlingSlotForID(0xC7) + 0xD0, 16); // HELI (tiny inv. heli)
    Write(uint8, getAddressOfHandlingSlotForID(0xA9) + 0xD0, 16); // RCBANDIT
    Write(uint8, getAddressOfHandlingSlotForID(0xD3) + 0xD0, 16); // RCGOBLIN
    Write(uint8, getAddressOfHandlingSlotForID(0xD4) + 0xD0, 16); // RCRAIDER
    Write(uint8, getAddressOfHandlingSlotForID(201) + 0xD0, 16); // "DeadDodo"
  }

  /// make "TOPFUN" spawnable (this sets the missing colision model of "TOPFUN" to the "PONY" one)
  if( GameManager.game == GTA_VCS ) {
    Write(uaddr, getAddressOfIdeSlotForID(0xF2) + 0x14, Read(uaddr, getAddressOfIdeSlotForID(0xD2) + 0x14));
  }

  /// set unused gang colors
  if( GameManager.game == GTA_VCS ) {
    static byte empire_gang_colors[] = {
      0x86, 0x04, 0x07, 0, 0x07, 228, 0x07, 125, 0x07,  69, 0x07, 0, // (0, 228, 125,  69, 0); // Umberto's guys
      0x86, 0x04, 0x07, 3, 0x07,   0, 0x07, 139, 0x07, 139, 0x07, 3, // (3,   0, 139, 139, 3); // Army
      0x86, 0x04, 0x07, 4, 0x07,   0, 0x07, 183, 0x07, 255, 0x07, 4, // (4,   0, 183, 255, 4); // Security
      0x86, 0x04, 0x07, 7, 0x07, 246, 0x07, 134, 0x07, 244, 0x07, 7, // (7, 246, 134, 244, 7); // Golfer
      0x23, 0x00 // 0023: terminate_this_script
    };
    CustomScriptExecute((uaddr)&empire_gang_colors); // make game execute it
  }

  /// disable map legend by default
  setMapLegendToggle(OFF);

  /// remove ocean pipe's collision(s)
  if( GameManager.game == GTA_LCS ) {
    removeIPLObjectsCollision(0x1C5); // disables ocean blockades by removing object collision (inside buildings.ipl id: 453)
  }

  /// fix invisible garage door in Staunton


  /// heli height limit (also planes in VCS)
  if( PlatformManager.Platform.type != PLTF_PPSSPP ) setHeliHeightLimit(996.0f); // 996.0f = 0x4479 (original is 0x42A0 = 80.0f)  addr_heliheight
  // -> for PPSSPP this is set in Patch function(s) so that its being set as early as possible so that PPSSPP doesn't crash (for some strange jit bug reason)

  ///Custom Vehicle Spawns in World
  if( GameManager.game == GTA_LCS ) {
    //Portland 000 - 063:   19, 31
    //Staunton 064 - 135:   81, 89, 104, 109, 120
    //Shoresid 136 - 177:   147, 153, 161, 165, 175
    //178 - 194 (side mission vehicles?)

    //north is right is 0 degree https://sites.google.com/site/trigbookprojecttttttttttttt/4-2-degrees-and-radians

    /***
    019 (only allowed to spawn between 07:00 to 18:00)
    031 (only allowed to spawn between 18:00 to 07:00) @ night
    081 (only allowed to spawn between 07:00 to 00:00)
    089  always
    147 (only allowed to spawn between 07:00 to 18:00)
    153 (only allowed to spawn between 18:00 to 07:00) @ night
    161  always
    165  always
    ***/
                                 //slot   id      x           y         z    deg    col1  col2 alarm door_lock
    createParkedVehicleSpawnViaSlot( 19, 0xCD,  1152.0f,  -253.0f,  18.0f, 340.0f,   0,   0,    0,    0); // black PCJ600 in front of Portland Savehouse
    createParkedVehicleSpawnViaSlot( 89, 0xCD,   287.2f,  -441.0f,  26.0f, 180.0f,   0,   0,    0,    0); // black PCJ600 in front of Staunton Savehouse
    createParkedVehicleSpawnViaSlot(161, 0xCD,  -822.3f,   296.8f,  40.0f,  30.0f,   0,   0,    0,    0); // black PCJ600 in front of Shoreside Savehouse

    createParkedVehicleSpawnViaSlot( 81, 0xD5,   341.0f, -1111.0f,  77.0f,  28.0f,  -1,  -1,    0,    0); // Hunter on Landing Pad in Staunton
    createParkedVehicleSpawnViaSlot(147, 0xD6, -1558.0f,  -909.0f,  15.0f, 190.0f,  -1,  -1,    0,    0); // Maverick on Landing Pad in SSV
    createParkedVehicleSpawnViaSlot(161, 0xA4,  -908.0f,  -751.0f,  12.0f, 154.0f,  -1,  -1,    0,    0); // Dodo in airport hangar in SSV


    /// fix Slot 111 (Bobcat with wrong y coordinate)
    uaddr addr = getVehicleWorldSpawnSlotAddress(110);
    if( Read(usize, addr) == 0x99 && FLOATEQL(Read(float, addr+0x8), 534.99f)) { // make sure its a bobcat with the exact wrong coord
      Write(float, addr+0x8, Read(float, addr+0x8) * -1.0f); // make y negative  (534.99 -> -534.99)
    }
  }

  if( GameManager.game == GTA_VCS ) {

    /***
    64  always
    88  always
    156 always
    ***/
                                  //slot   id      x           y         z     deg    col1  col2 alarm door_lock
    createParkedVehicleSpawnViaSlot(  64, 0xFC,  -800.5f,  -1186.8f,  11.0f, 290.0f,  -1,  -1,    0,    0); // Streetfighter in front of 101 Bayshore Safehouse
    createParkedVehicleSpawnViaSlot(  88, 0xFC, -1073.2f,    345.0f,  11.0f, 110.0f,  -1,  -1,    0,    0); // Streetfighter in front of Compound Safehouse
    createParkedVehicleSpawnViaSlot( 156, 0xFC,   262.8f,   -161.8f,  11.5f, 190.0f,  -1,  -1,    0,    0); // Streetfighter in front of Clymens Suit Safehouse

    createParkedVehicleSpawnViaSlot( 101, 260,  -469.5f,    1124.0f,  65.0f, 200.0f,  -1,  -1,    0,    0); // VNC Maverick on VCN building Landing Pad

  }

  ///Custom pickup spawns in world
  //if( GameManager.game == GTA_LCS )
    //spawnPickup(0x10F, 0x3, 0xA, float x, float y, float z); // teargas in ssv pool like in alpha

  DEBUG_LOG("%lu: applyOnce() done!", getGametime());
}


////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

void *category_toggle(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {
  static u8char buffer[8];

  switch ( callInfo.callType )
  {
    case FUNC_GET_STRING:
      if( !flag_coll_cats )
        return ""; // categories can't be expanded/collapsed -> don't show any indicator

      snprintf(buffer, sizeof(buffer), !category_index[callInfo.category] ? " +" : " -");
      return (void *)buffer;

    case FUNC_READ_INPUT:
      if ( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) )
        category_index[callInfo.category] = !category_index[callInfo.category];
      break;

    case FUNC_SET:
      category_index[callInfo.category] = defaultStatus;
      break;

    default:
      break;
  }

  return NULL;
}

static int checkMenuEntryAllowedToBeDisplayed(int entry) {
  if( (main_menu[entry].type != MENU_CATEGORY && !category_index[(int)main_menu[entry].cat]) ||
    (GameManager.game == GTA_LCS && !main_menu[entry].LC) ||
    (GameManager.game == GTA_VCS && !main_menu[entry].VC) ||
    (!multiplayer && !main_menu[entry].SP) ||
    (multiplayer && !main_menu[entry].MP) ) {
      return 0; // nope
    }
  return 1; // ok
}


static uint16 menu_sel;    // currently/last selected option
static uint16 toption = 0; // the option on top when there are more options than showoptions
static uint16 hidden = 0;  // skipping menu draw with disabled entries

void menu_draw() {
  u8str val;
  static CRGBA color;
  static float x, y;

  /// title
  #if LITE
  drawString(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_ON, 8.0f, 5.0f, COLOR_TITLE, PLUGIN_NAME " " PLUGIN_VERSION " Lite by " PLUGIN_AUTHOR);
  #else
  drawString(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_ON, 8.0f, 5.0f, COLOR_TITLE, PLUGIN_NAME " " PLUGIN_VERSION " by " PLUGIN_AUTHOR);
  #endif

  /// GameID & version
  //drawStringNoT(ALIGN_FREE, FONT_DIALOG, SIZE_SMALL, SHADOW_OFF, 8.0f, 15.0f, LGREY, "%s v%s", buf_titleid, buf_version);

  /// free memory (in menu)
  if( flag_draw_MEM ) {
    drawStringNoTVarg(ALIGN_RIGHT, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, 469.f, 80.0f, memory_main_free < MiB(4) ? (memory_main_free < KiB(150) ? (memory_main_free < KiB(100) ? (memory_main_free < KiB(50) ? RED : ORANGE) : YELLOW) : GREEN) : CYAN, SIZESTR(memory_main_free));
  }

  /// fps counter (in menu)
  if( flag_draw_FPS ) {
    drawStringNoT(ALIGN_RIGHT, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, 469.f, (80.0f + ( flag_draw_MEM ? row_spacing : 0.0f )), fps < 57.0f ? (fps < 27.0f ? (fps < 20.0f ? (fps < 15.0f ? RED : ORANGE) : YELLOW) : GREEN) : CYAN, "%.0f", fps);
  }

  /// menu
  x = 65.0f; // horizontal menu draw start
  y = flag_use_legend ? 28.0f : 30.0f; // vertical menu draw start
  hidden = 0;

  /// ui box
  // drawUiBox(x-50.0f, y-5.0f, 340.0f, flag_use_legend ? 190.0f : 235.0f, 2.0f, COLOR_UIBORDER, COLOR_UIBACKGROUND); // main  //x, y, width, height, border, color, color

  if( menu_sel >= main_menu_size )
    menu_sel = 0; // fix for switching between Menus or other out of bounds bug

  if( menu_sel < toption )
    toption = menu_sel; // for scrolling up with selection

  for( array_uidx i = toption; i < main_menu_size; i++ ) { // skip all unallowed from toption to next available on the way scrolling down
    if( checkMenuEntryAllowedToBeDisplayed(i) == 0 ) {
      toption = i;
    } else break;
  }

  for( array_uidx i = toption; i < showoptions+toption+hidden && i < main_menu_size; i++, y += row_spacing ) {
    if( checkMenuEntryAllowedToBeDisplayed(i) == 0 ) { // do not display
      y -= row_spacing;
      hidden++;

    } else { // OK to display

      val = ""; // set & reset value string

      /// draw cursor
      if( i == menu_sel )
        drawBox(x-50.0f, y, 340.0f, 16.0f, COLOR_CURSOR); // adjust for vcs

      /// draw cheat
      switch( main_menu[i].type )  {

        case MENU_CDR_USER: case MENU_CDR_USCM:
          color = COLOR_USERCHEATS;
          break;

        #if FREECAM
        case MENU_CDR_FREECAM:
          color = COLOR_FREECAM;
          break;
        #endif

        #if HEXEDITOR
        case MENU_CDR_HEX:
          color = COLOR_HEX;
          break;
        #endif

        #if EDITORS
        case MENU_CDR_EDITOR:
          color = COLOR_EDITOR;
          val = main_menu[i].function(FUNC_CT(FUNC_GET_STRING), false, 0);
          break;
        #endif

        case MENU_CDR_FILES:
          color = COLOR_FILES;
          val = main_menu[i].function(FUNC_CT(FUNC_GET_STRING), false, 0);
          break;

        case MENU_CATEGORY:
          color = COLOR_CATEGORY;
          val = main_menu[i].function(FUNC_CI(FUNC_GET_STRING, .category = main_menu[i].cat), false, 0);
          break;

        case MENU_FUNCTION: case MENU_CONFIG:
          color = COLOR_CHEAT_OFF;
          break;

        case MENU_VALUE: // value list
          if( main_menu[i].function(FUNC_CT(FUNC_GET_STATUS), false, 0) ) { // if cheat "ON"
            color = COLOR_CHEAT_ON;
          } else {
            color = COLOR_CHEAT_OFF;
          }
          val = main_menu[i].function(FUNC_CT(FUNC_GET_STRING), false, 0);
          break;

        case MENU_SWITCH: // ON/OFF
          if( main_menu[i].function(FUNC_CT(FUNC_GET_STATUS), false, 0) ) { // if cheat "ON"
            color = COLOR_CHEAT_ON;
            drawStringNoVarg(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, x-25, y, color, "ON");
          } else {
            color = COLOR_CHEAT_OFF;
            drawStringNoVarg(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, x-30, y, color, "OFF");
          }
          val = main_menu[i].function(FUNC_CT(FUNC_GET_STRING), false, 0);
          break;

        case MENU_VALSWITCH: // ON/OFF + values
          if( main_menu[i].function(FUNC_CT(FUNC_GET_STATUS), false, 0) ) {
            color = COLOR_CHEAT_ON;
            drawStringNoVarg(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, x-25, y, color, "ON");
          } else {
            color = COLOR_CHEAT_OFF;
            drawStringNoVarg(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, x-30, y, color, "OFF");
          }
          val = main_menu[i].function(FUNC_CT(FUNC_GET_STRING), false, 0);
          break;

        default:
          color = COLOR_TEXT;
      }

      /// draw menu
      //if( main_menu[i].type != MENU_DUMMY ) {
        memset(&buffer[0], 0, sizeof(buffer));

        const u8str buffer_menu_path = main_menu[i].path;

        if ( STR_ENDSWITH_CHAR(buffer_menu_path, ':') )
          snprintf(buffer, sizeof(buffer), "%s %s", _t(main_menu[i].path), _t(val));
        else
          snprintf(buffer, sizeof(buffer), "%s%s", _t(main_menu[i].path), _t(val));


        if( flag_use_cataltfont && main_menu[i].type == MENU_CATEGORY ) // alternative font
          drawStringNoVarg(ALIGN_FREE, FONT_GTA, GameManager.game == GTA_LCS ? 0.9f : 0.33f, SHADOW_ON, x, y, color, buffer);
        else
          drawStringNoVarg(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, x, y, color, buffer);

        #if DEBUG
        if( flag_draw_DBGVALS ) {
          drawStringNoT(ALIGN_FREE, FONT_DIALOG, SIZE_SMALL, SHADOW_OFF, 5, y, RED, "%i", i);
        }
        #endif
      //}

      /// draw message
      if( flag_use_legend ) {
        if( i == menu_sel )
        {
          CDRMenuItemCommand **commands = main_menu[i].commands;
          if ( commands )
          {
            // TODO: Kinda ugly code
            static const Vector2DInt text_positions[4] = { {0, 2}, {1, 2}, {0, 1}, {1, 1} };

            for (array_uidx command_index = 0; command_index < 4; command_index++)
            {
              CDRMenuItemCommand * current_command = commands[command_index];

              if ( !current_command || (current_command->inputIsConfig && !ValidMemAddress((uaddr)current_command->input.inputPtr)) ||
                  (STR_NULL(current_command->name) || STR_EMPTY(current_command->name)) )
                break;

              u8str input_string = INPUTSTR(current_command->inputIsConfig ? *current_command->input.inputPtr : current_command->input.input);
              drawLegendMessage(text_positions[command_index].x, text_positions[command_index].y, COLOR_TEXT, "%s %s", input_string, current_command->name);
            }
          }

          if (!STR_NULL(main_menu[i].desc) && !STR_EMPTY(main_menu[i].desc)) {
            u8char desc_formatted[128];

            // Write translation author in description
            // TODO: There really isn't a better way to this?
            #if LANG
            if ( main_menu[i].conf_id == 0x1FB9 && main_file_table && main_file_table->size > 1 )
            {
              int currSelectedLangID = (int)main_menu[i].function(FUNC_CT(FUNC_GET_VALUE), false, 0);

              // Check if it's valid to do it, this looks excessive I know...
              if ( currSelectedLangID > 0 && main_file_table->lang_files[currSelectedLangID] && main_file_table->lang_files[currSelectedLangID]->author_name )
                snprintf(desc_formatted, sizeof(desc_formatted), "> %s %s", _t("Translation done by"), main_file_table->lang_files[currSelectedLangID]->author_name);
              else
                snprintf(desc_formatted, sizeof(desc_formatted), "> %s", _t(main_menu[i].desc));
            }
            else
            #endif
              snprintf(desc_formatted, sizeof(desc_formatted), "> %s", _t(main_menu[i].desc));

            drawLegendMessageNoTVarg(0, 0, COLOR_TEXT, desc_formatted); // left side, third row
          }
        }
      }

    }
  }

  /// msg
  if( flag_use_legend )
    drawLegendBox(3, COLOR_BACKGROUND);

  /// draw debug stuff (when enabled)
  #if DEBUG //menu specific for debugging
  if( flag_draw_DBGVALS ) {
    drawStringNoT(ALIGN_RIGHT, FONT_DIALOG, SIZE_SMALL, SHADOW_OFF, 460.0f, 100.0f, RED, "toption: %i", toption);
    drawStringNoT(ALIGN_RIGHT, FONT_DIALOG, SIZE_SMALL, SHADOW_OFF, 460.0f, 120.0f, RED, "menu_sel: %i", menu_sel);
    drawStringNoT(ALIGN_RIGHT, FONT_DIALOG, SIZE_SMALL, SHADOW_OFF, 460.0f, 140.0f, RED, "hidden: %i", hidden);
    drawStringNoT(ALIGN_RIGHT, FONT_DIALOG, SIZE_SMALL, SHADOW_OFF, 460.0f, 160.0f, RED, "main_menu_size: %i", main_menu_size);
    drawStringNoT(ALIGN_RIGHT, FONT_DIALOG, SIZE_SMALL, SHADOW_OFF, 460.0f, 252.0f, RED, "TextAddr: 0x%08lX", GameManager.modInfo.TextAddr);
  }
  #endif
}


void menu_ctrl() { // for blocked buttons check "CPad_UpdatePatched()" in cheats.c
  int last_sel = 0;

  if( !(Control.BeingPressed(INPUT_L)) ) { // fix unwanted scrolling with open menu combo

    /// Navigation UP ////////////////////////////////////////
    if( Control.MenuDirectionalBeingHeld(INPUT_UP) && !(Control.BeingPressed(INPUT_R)) ) {
      #if DEBUG
      drawStringNoVarg(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, 140.0f, 50.0f, RED, "hold_buttons INPUT_UP");
      #endif

      last_sel = menu_sel;

      if( menu_sel <= 0 ) {
        menu_sel = 0;
        toption = 0; // scroll
      } else menu_sel--;

      /// skip dummy & disabled on the way up
      while( checkMenuEntryAllowedToBeDisplayed(menu_sel) == 0 || main_menu[menu_sel].type == MENU_DUMMY || (!flag_coll_cats ? main_menu[menu_sel].type == MENU_CATEGORY : 0) ) {
        if ( menu_sel > 0 ) menu_sel--;
        else menu_sel = last_sel; // go back to last working if only disabled on top of cheatslist

      if( toption > 1 && menu_sel == 1 ) // scroll up for each dummy / disabled entry
        toption--;
      }

      if( toption > 1 && menu_sel == 1 ) // scroll up one more time
        toption--;

    }

    /// Navigation DOWN //////////////////////////////////////
    if( Control.MenuDirectionalBeingHeld(INPUT_DOWN) && !Control.BeingPressed(INPUT_R) ) {
      #if DEBUG
      drawStringNoVarg(ALIGN_FREE, FONT_DIALOG, SIZE_NORMAL, SHADOW_OFF, 140.0f, 50.0f, RED, "hold_buttons INPUT_DOWN");
      #endif

      last_sel = menu_sel;

      if( menu_sel < main_menu_size-1 )
        menu_sel++;
      }

    //////////////////////////////////////////////////////////////////

    /// category scrolling
    if( Control.BeingPressed(INPUT_R) ) {

      if( Control.WasPressedThisFrame(INPUT_UP) ) {
        last_sel = menu_sel;
        do {
          do {
            if ( menu_sel > 0 ) menu_sel--;
            else menu_sel = last_sel; // go back to last working
          } while( checkMenuEntryAllowedToBeDisplayed(menu_sel) == 0 || main_menu[menu_sel].type == MENU_DUMMY );
        } while( main_menu[menu_sel].type != MENU_CATEGORY );
      }

      if( Control.WasPressedThisFrame(INPUT_DOWN) ) {
        last_sel = menu_sel;
        do {
          if( menu_sel < main_menu_size-1 )
            menu_sel++;
          if( menu_sel >= main_menu_size-1 ) { // go back to last working
            menu_sel = last_sel;
            break;
          }
        } while( main_menu[menu_sel].type != MENU_CATEGORY );
        toption = menu_sel; // set always on top
      }

    }

  }

  //////////////////////////////////////////////////////////////////////

    /// skip dummy & disabled on the way down (out of navigation-if to handle hidden/disabled on top of menu struct)
    while( checkMenuEntryAllowedToBeDisplayed(menu_sel) == 0 || main_menu[menu_sel].type == MENU_DUMMY || (!flag_coll_cats ? main_menu[menu_sel].type == MENU_CATEGORY : 0) ) {
      menu_sel++;

      if( menu_sel > main_menu_size-1 ) { // go back to last working if only disabled on bottom of cheatslist
        menu_sel = last_sel;
        break;
      }

      if( (usize)(toption+showoptions+hidden) < main_menu_size )  { // scroll down for each dummy / disabled entry
        if( menu_sel >= toption+showoptions+hidden-1 )
          toption++;
      }
    }
    if( (usize)(toption+showoptions+hidden) < main_menu_size )  { // scroll down one more time
      if( menu_sel >= toption+showoptions+hidden-1 )
        toption++;
    }

    main_menu[menu_sel].function(FUNC_CI(FUNC_READ_INPUT, .category = main_menu[menu_sel].cat), false, 0);
}


void menu_check() {
  for( array_uidx i = 0; i < main_menu_size; i++ ) {
    if( main_menu[i].cat != CAT_ALIAS && (((GameManager.game == GTA_LCS && main_menu[i].LC) || (GameManager.game == GTA_VCS && main_menu[i].VC)) && ((!multiplayer && main_menu[i].SP) || (multiplayer && main_menu[i].MP))) ) { // do not check anything for copies of already exisitng cheat functions & disabled
      switch( main_menu[i].type )  {
        case MENU_VALUE:     // value list
        case MENU_SWITCH:    // ON/OFF
        case MENU_VALSWITCH: // ON/OFF + value
          main_menu[i].function(FUNC_CT(FUNC_CHECK), false, 0);
          break;

        default:
          break;
      }
    }
  }
}

void menu_apply() {
  for( array_uidx i = 0; i < main_menu_size; i++ ) {
    if( main_menu[i].cat != CAT_ALIAS && (((GameManager.game == GTA_LCS && main_menu[i].LC) || (GameManager.game == GTA_VCS && main_menu[i].VC)) && ((!multiplayer && main_menu[i].SP) || (multiplayer && main_menu[i].MP))) ) { // do not apply anything for copies of already exisitng cheat functions & disabled
      switch( main_menu[i].type )  {
        case MENU_VALUE:  // value list
        case MENU_SWITCH:  // ON/OFF
        case MENU_VALSWITCH:  // ON/OFF + value
          if( main_menu[i].function(FUNC_CT(FUNC_GET_STATUS), false, 0) )
            main_menu[i].function(FUNC_CT(FUNC_APPLY), false, 0);
          break;

        default:
          break;
      }
    }
  }
}


///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

#if NAMERESOLVE
uint32 hash_to_check = 0;
uint32 last_hash = 0;
u8char hashbuffer[32];
bool name_resolver_status = false;

int name_resolver(SceSize args UNUSED, void *argp UNUSED) {
  DEBUG_LOG("name_resolver Thread started");

  char hashstr[16];
  name_resolver_status = true;

  while( true ) {
    if( hash_to_check != last_hash ) {
      snprintf(hashstr, sizeof(hashstr), "0x%08lX", hash_to_check); //0x%08X
      snprintf(buffer, sizeof(buffer), PLUGIN_NAMES_GAME_FILE, BOOLGTA_NAME); //ini file

      ini_gets(BOOLSTRCUSTOM(GameManager.game == GTA_LCS, "NAMES_LCS", "NAMES_VCS"), hashstr, "unknown", hashbuffer, 32, buffer); //

      DEBUG_LOG("%lu: name_resolver(0x%08lX) loaded '%s'", getGametime(), hash_to_check, hashbuffer);

      last_hash = hash_to_check;
    }
    sceKernelDelayThread(tomsec(100)); // 100ms
  }
  name_resolver_status = false;
  sceKernelExitDeleteThread(0);
  return 0;
}
#endif

static PatchFunc const GamePatchFuncs[GTA_TOTAL_GAMES] =
{
  PatchLCS,
  PatchVCS,
};

extern SceUID memcreate(SceSize vplSize);
static func_stat patch() {
  INFO_LOG("Found 'GTA3' module! Text Addr = 0x%08X, Text Size = 0x%08X, Data Size = 0x%08X", GameManager.modInfo.TextAddr, GameManager.modInfo.TextSize, GameManager.modInfo.DataSize);
  DEBUG_LOG("> searching & patching EBOOT..");

  if ( pluginMemory.ExtraMemory )
    memcreate(KiB(256)); // Should be enough
#if USERSCRIPTS // Userscripts make use of dynamic memory, for the lite version we can leave a bit of room for them
  else
    memcreate(KiB(8)); // Should be enough
#endif

  usize patched_counter = 0;

  for( uaddr offset = 0; offset < GameManager.modInfo.TextSize; offset += sizeof(uaddr) ) {
    patched_counter += ((GamePatchFuncs[GameManager.game]))(TEXTADDR(offset));
  }

  DEBUG_LOG("Patched stuff: %u", patched_counter);

  /// set default cheat text color
  DEBUG_LOG("> setting default color..");
  COLOR_CHEAT_OFF = GameManager.game == GTA_LCS ? CHDVC_ORANGE : CHDVC_AZURE;


  /// set default start address for HexEditor
  #if HEXEDITOR
  DEBUG_LOG("> setting default hexeditor address..");
  hex_adr = TEXTADDR(GameManager.modInfo.TextSize + GameManager.modInfo.DataSize);
  add_adr_to_history(TEXTADDR(0x0));
  #endif

  /// decide draw "welcome helpbox"
  if( flag_menu_start == 0 )
    flag_draw_welcomsg = true;

  /// decide draw "low memory warning"
  #if !LITE
  if( PlatformManager.Platform.type != PLTF_PPSSPP )
    flag_draw_memwarn = true;
  #endif

  /// set text draw sizes
  SIZE_SMALL    = GameManager.game == GTA_LCS ? SIZE_LCS_SMALL  : SIZE_VCS_SMALL;
  SIZE_HEXEDIT  = GameManager.game == GTA_LCS ? SIZE_LCS_SMALL  : 0.5f;
  SIZE_NORMAL   = GameManager.game == GTA_LCS ? SIZE_LCS_NORMAL : SIZE_VCS_NORMAL;
  SIZE_BIG      = GameManager.game == GTA_LCS ? SIZE_LCS_BIG    : SIZE_VCS_BIG;
  SIZE_HUGE     = GameManager.game == GTA_LCS ? SIZE_LCS_HUGE   : SIZE_VCS_HUGE;


  /// (temporary) move everything from old location "ms0:/CDR/.." to "ms0:/PSP/PLGUINS/cheatdevice_remastered/.."
  /*if( doesDirExist("ms0:/CDR/") ) { //old folder found -> should be moved
    if( !doesDirExist(scripts_folder) ) {  //but only if nothing found in new location (ms0:/PSP/PLUGINS/cheatdevice_remastered/assets/userscripts/)
      //sceIoMvdir("ms0:/CDR/", "ms0:/PSP/PLUGINS/cheatdevice_remastered/");
    }
  }*/


  /// create sub folders for the noobs
  #if PREVIEW
  snprintf(buffer, sizeof(buffer), PLUGIN_USERCHEATS_GAME_PATH, BOOLGTA_NAME); // "../cheats/xCS"
  sceIoMkdir(buffer, 0777);

  // snprintf(buffer, sizeof(buffer), "%s%s", basefolder, folder_textures); // "../TEXTURES/"
  // sceIoMkdir(buffer, 0777);
  #endif

  #if USERSCRIPTS
  snprintf(buffer, sizeof(buffer), PLUGIN_USERSCRIPTS_GAME_PATH, BOOLGTA_NAME); // "../userscripts/xCS"
  makedirs(buffer);
  #endif

  #if LANG
  snprintf(buffer, sizeof(buffer), PLUGIN_LANG_PATH); // "../translations/"
  makedirs(buffer);
  #endif


  /// create name resolver thread (if .ini found)
  #if NAMERESOLVE
  snprintf(buffer, sizeof(buffer), PLUGIN_NAMES_GAME_FILE, BOOLGTA_NAME);
  if( doesFileExist(buffer) ) {

    DEBUG_LOG("%s found! Starting name_resolver thread", buffer);

    SceUID thid = sceKernelCreateThread("name_resolver", name_resolver, 0x18, 0x1000, PSP_THREAD_ATTR_USER, NULL);
    if( thid < 0 ) {
      ERROR_LOG("Could not create thread");
      sceKernelSleepThread();
    }
    sceKernelStartThread(thid, 0, NULL);
  }
  #endif

  /// intialize random number generator (for real random loadscreens cheat in the first place)
  time_t t; // for real rand() #loadscreens
  srand((unsigned int)sceKernelLibcTime(&t));


  /// TODO: read TitleID & version from PARAM.SFO
  /*  DEBUG_LOG("Reading PARAM.SFO");
  if( doesFileExist("disc0:/PSP_GAME/PARAM.SFO") ) {
    //https://github.com/PSP-Archive/TNmenu/blob/main/utils.c#L200
    //https://github.com/DaveeFTW/Chronoswitch/blob/master/src/main.c#L53
    //https://github.com/TheOfficialFloW/Adrenaline/blob/e0fef64b5c7514398532f93176f210bc4c5f4a08/cef/systemctrl/adrenaline.c#L70
  }*/


  /// PREVIEW ONLY STUFF
  #if PREVIEW
  skip_intros(FUNC_CT(FUNC_SET), -1, ON); //skip intro movies
  cdr_autostartmenu(FUNC_CT(FUNC_SET), -1, ON); //autostart on
  #endif

  DEBUG_LOG("> Setup all done! Starting game..\n");

  return FUNC_OK; //success
}

static const uint32 gamePatchingThreadWait = tousec(1); // 1 second
static int GamePatchingThread(SceSize args, void *argp)
{
  DEBUG_LOG("Waiting some time before staring patch...");
  sceKernelDelayThread(gamePatchingThreadWait);

  DEBUG_LOG("Wait is over! Patching!");

  func_stat ret = initTextBlit();
  if( ret != FUNC_OK ) // blit patching returned error
  {
    ERROR_LOG("Blit patching failed!");
    goto FINISH_THREAD;
  }

  DEBUG_LOG("Text blit patching done!");

  ret = patch();
  if( ret != FUNC_OK ) // patching returned error
  {
    ERROR_LOG("Normal patching failed!");
    goto FINISH_THREAD;
  }

  DEBUG_LOG("Normal patching done!");

  FINISH_THREAD:
  sceKernelDcacheWritebackAll();
  sceKernelIcacheInvalidateAll();
  sceKernelExitDeleteThread(0);
  return 0;
}

func_stat RunGamePatchingThread()
{
  SceUID thid = sceKernelCreateThread("CDR Game Patching Thread", GamePatchingThread, 24, 0x1000, PSP_THREAD_ATTR_USER, NULL);
  if (thid < 0)
  {
    ERROR_LOG("sceKernelCreateThread returned error: 0x%08X", thid);
    return thid;
  }

  INFO_LOG("Starting Game Patching Thread...");
  sceKernelStartThread(thid, 0, NULL);

  return FUNC_OK;
}

static void CheckModules() { // PPSSPP only
  SceUID modules[10];
  int count = 0;
  if( sceKernelGetModuleIdList(modules, sizeof(modules), &count) >= 0 ) {
    SceKernelModuleInfo info;
    for( int i = 0; i < count; i++ ) {

      info.size = sizeof(SceKernelModuleInfo);
      if (sceKernelQueryModuleInfo(modules[i], &info) < 0) continue;

      if ( !strcmp(info.name, "GTA3") ) {
        GameManager.modInfo.TextAddr = info.text_addr;
        GameManager.modInfo.TextSize = info.text_size;
        GameManager.modInfo.DataSize = info.data_size;

        /// with this approach the game continues to run when patch() is still in progress

        GameManager.Initialise();

        if ( GameManager.gameEboot == GTA_EBOOT_UNKNOWN ) // unknown gta
          return;

        // SKIP INTRO MOVIES /////////// for PPSSPP /// TEMP ///
        #if PREVIEW
        if( GameManager.gameEboot == GTA_LCS_ULUX80146_0_02 ) { // ULUX
          MAKE_DUMMY_FUNCTION(TEXTADDR(0x00076000), 0);
          ClearICache(TEXTADDR(0x00076000));
          ClearICache(TEXTADDR(0x00076004));
        }
        else if( GameManager.gameEboot == GTA_LCS_ULUS10041_3_00 ) { // LCS US v3.00
          MAKE_DUMMY_FUNCTION(TEXTADDR(0x001BCFD0), 0);
          ClearICache(TEXTADDR(0x001BCFD0));
          ClearICache(TEXTADDR(0x001BCFD4));
        }
        #endif
        ////////////////////////////////////////////////////////

        RunGamePatchingThread();
        return;
      }
    }
  }
}

int OnModuleStart(SceModule *mod) {
  const u8str modname = mod->modname;

  if( !strcmp(modname, "GTA3") ) {
    GameManager.modInfo.TextAddr = mod->text_addr;
    GameManager.modInfo.TextSize = mod->text_size;
    GameManager.modInfo.DataSize = mod->data_size;

    GameManager.Initialise();
    if ( GameManager.gameEboot == GTA_EBOOT_UNKNOWN ) // unknown gta
      return 0;

    func_stat patch_thread_ret = RunGamePatchingThread();

    if ( patch_thread_ret != FUNC_OK )
      return patch_thread_ret; // Something went wrong creating the thread
  }

  if( !previous )
    return 0;

  return previous(mod);
}

int module_start(SceSize args UNUSED, void *argp UNUSED) {
  /// create basefolder
  makedirs(PLUGIN_ASSETS_PATH); // recursively create the path until "assets/"

  // create logs folder
  #if LOGGING
  if ( !doesDirExist(PLUGIN_LOGS_PATH) )
    sceIoMkdir(PLUGIN_LOGS_PATH, 0777);

  if ( doesFileExist(PLUGIN_LOGS_FILE) ) // Remove at startup
    sceIoRemove(PLUGIN_LOGS_FILE);
  #endif

  /// /// /// /// /// /// /// /// /// /// /// /// /// /// /// ///

  PlatformManager.Initialise();

  INFO_LOG("Starting " PLUGIN_NAME " " PLUGIN_VERSION);
  DEBUG_LOG("args: %i, argp: %s", args, (u8str)argp);

  /// config init
  #if CONFIG
  if ( doesFileExist(PLUGIN_CONFIG_FILE) )
  {
    INFO_LOG("Config .ini found! (%s)", PLUGIN_CONFIG_FILE);
  }
  #endif

  INFO_LOG("Running on %s", PlatformManager.fullName);

  /// check PPSSPP
  if ( PlatformManager.Platform.type == PLTF_PPSSPP )
  {
    sceKernelDelayThread(tomsec(10)); // 10ms (bad fix for invalid memory crash with lite version?!)
  }

  /// check available memory (high memory layout)
  GetMemConfig(&pluginMemory);

  DEBUG_LOG("Memory Setting: %s", SIZESTR(pluginMemory.MemoryConfig));
  DEBUG_LOG("Extra Memory: %s", BOOLSTR(pluginMemory.ExtraMemory));

  Control.Update();

  /// startup key combos
  #if CONFIG
  if( Control.BeingPressed(INPUT_SQUARE) ) { //delete config .ini file
    sceIoRemove(PLUGIN_CONFIG_FILE);
    INFO_LOG("> R-TRIGGER: '%s' deleted!", PLUGIN_CONFIG_FILE);
  }
  #endif


  if( PlatformManager.Platform.type == PLTF_PPSSPP )
    CheckModules(); // scan the modules using normal/official syscalls (https://github.com/hrydgard/ppsspp/pull/13335#issuecomment-689026242)
  else // PSP
    previous = sctrlHENSetStartModuleHandler(OnModuleStart);

  return 0;
}

// On module unload / stop
int module_stop(SceSize args UNUSED, void* argp UNUSED)
{
  free_alloc_mem_cdr();
  return 0;
}

extern void memdestroy();
void free_alloc_mem_cdr()
{
  #if USERSCRIPTS
  free_userscripts_array();
  #endif

  #if LANG
  langTableFree(main_lang_table);
  langFileTableFree(main_file_table);
  #endif

  memdestroy();
}

void _exit(int status UNUSED)
{
  sceKernelExitGame();
  for (;;) ; /* Should never return */
}