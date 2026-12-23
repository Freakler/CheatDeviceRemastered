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
#include <pspctrl.h>
#include <limits.h>
#include <psptypes.h>

#include "main.h"
#include "editor.h"
#include "functions.h"
#include "putils.h"
#include "lang.h"
#include "game.h"
#include "memory.h"

#ifdef EDITORS

extern uaddr gp_;
extern bool multiplayer;

/// from cheats.c
extern usize peds_max;
extern array_uidx peds_cur;
extern uaddr peds_base;
extern usize vehicles_max;
extern array_uidx vehicles_cur;
extern uaddr vehicles_base;
extern usize worldobjs_max;
extern array_uidx worldobjs_cur;
extern uaddr worldobjs_base;
//extern usize businessobjs_max;
//extern array_uidx businessobjs_cur;
//extern uaddr businessobjs_base;
extern array_uidx pickups_cur;
extern array_uidx mapicons_cur;
extern array_uidx vehspawns_cur;
extern array_uidx empire_cur;
extern array_uidx handlingcfg_cur;
extern array_uidx garage_cur;

extern usize var_pedobjsize;
extern usize var_vehobjsize;
extern usize var_wldobjsize;
extern usize var_bsnobjsize;
extern uaddr global_pickups;
extern uaddr var_pickupslots;
extern usize var_pickupslotsize;
extern uaddr var_radarblipslots;
extern usize var_radarblipslotsize;
extern uaddr var_radarblipspadding;
extern uaddr global_radarblips;
extern uaddr ptr_handlingCFG;
extern usize var_handlingcfgslotsize;
extern uaddr buildingsIPL_base;
extern usize buildingsIPL_max;
extern usize var_buildingsIPLslotsize;
extern uaddr treadablesIPL_base;
extern usize treadablesIPL_max;
extern usize var_treadablesIPLslotsize;
extern uaddr dummysIPL_base;
extern usize dummysIPL_max;
extern usize var_dummysIPLslotsize;
extern uaddr carcolsDAT_base;
extern uaddr pedcolsDAT_base;
extern usize var_carcolsdatslots;
extern usize var_carcolsdatslotsize;
extern uaddr ptr_particleCFG;
extern usize var_particleCFGslots;
extern usize var_particleCFGslotsize;
extern uaddr ptr_pedstatTable;
extern usize var_pedstatDATslots;
extern usize var_pedstatDATslotsize;
extern uaddr ptr_weaponTable;
extern usize var_weaponDATslots;
extern usize var_weaponDATslotsize;
extern uaddr ptr_timecycDAT;
extern uaddr ptr_IDEs;
extern uaddr ptr_IDETable;
extern uaddr global_garagedata;
extern uaddr global_ScriptSpace;
extern usize var_garageslots;
extern usize var_garageslotsize;
extern uaddr addr_vehiclesworldspawn;
extern usize var_vehiclesworldspawnslots;
extern usize var_vehiclesworldspawnslotsize;
extern uaddr var_radios;

/// from functions.c
extern const GTAWorldLocation lcs_teleports[];
extern const array_size lcs_teleportersize;

extern const GTAWorldLocation vcs_teleports[];
extern const array_size vcs_teleportersize;

extern const GTAPickup lcs_pickups[];
extern const array_size lcs_pickupsize;

extern const GTAPickup vcs_pickups[];
extern const array_size vcs_pickupsize;


///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

/*const EditorItem stats_menu[] = {
  //name                           //postfix    //address   //edit_bool  //type       //precision  //value    //steps   //min    //max
  {"Tires popped with gunfire"      , ""        , 0x08B5E058  , true    , TYPE_INTEGER  , DEC    , 0          , 1      , 0      , 999999999 },
  {"Property destroyed"             , " $"      , 0x08B5E074  , true    , TYPE_INTEGER  , DEC    , 0          , 1      , 0      , 999999999 },
  {"Days passed in game"            , ""        , 0x08B5E10C  , true    , TYPE_INTEGER  , DEC    , 0          , 1      , 0      , 999999999 },

  {NULL,NULL,0,0,0,0,0,0,0}
};*/


const EditorItem lcs_garage_menu[] = {
// name                               postfix     address     edit_bool type            precis   *value                steps
  {"Vehicle Identifier"             , ""        , 0x00      , true    , TYPE_INTEGER  , DEC    , garage_vehicle      , 1      },

  {"X position"                     , ""        , 0x04      , true    , TYPE_FLOAT    , 2      , 0                   , 0.1    },
  {"Y position"                     , ""        , 0x08      , true    , TYPE_FLOAT    , 2      , 0                   , 0.1    },
  {"Z position"                     , ""        , 0x0C      , true    , TYPE_FLOAT    , 2      , 0                   , 0.1    },

  // {"Orientation"                    , " Degree" , 0x10      , true    , TYPE_FLOAT    , 2      , garage_orientation  , 1.00   },
  // {"Rotation vector"                , ""        , 0x10      , true    , TYPE_FLOAT    , 2      , 0                   , 0.01   },  // TODO:
  // {"Rotation vector"                , ""        , 0x14      , true    , TYPE_FLOAT    , 2      , 0                   , 0.01   },
  // {"Rotation vector"                , ""        , 0x18      , true    , TYPE_FLOAT    , 2      , 0                   , 0.01   },
  // {"Pitch"                          , " Degree" , 0x18      , true    , TYPE_FLOAT    , 2      , garage_pitch        , 1.00   },

  {"Traction multiplier"            , ""        , 0x1C      , true    , TYPE_FLOAT    , 2      , 0                   , 0.01   },

  {"Flag: Bullet-proof (BP)"        , NULL      , 0x20      , true    , TYPE_BIT      , 0      , 0                   , 0      },
  {"Flag: Fire-proof (FP)"          , NULL      , 0x20      , true    , TYPE_BIT      , 1      , 0                   , 0      },
  {"Flag: Explosion-proof (EP)"     , NULL      , 0x20      , true    , TYPE_BIT      , 2      , 0                   , 0      },
  {"Flag: Damage-proof (DP)"        , NULL      , 0x20      , true    , TYPE_BIT      , 3      , 0                   , 0      },
  {"Flag: Melee-proof"              , NULL      , 0x20      , true    , TYPE_BIT      , 4      , 0                   , 0      },
  {"Flag: Tires pop-proof (PP)"     , NULL      , 0x20      , true    , TYPE_BIT      , 5      , 0                   , 0      },
  {"Flag: Strong (QD)"              , NULL      , 0x20      , true    , TYPE_BIT      , 6      , 0                   , 0      },
  {"Flag: Heavy (H) (WP)"           , NULL      , 0x20      , true    , TYPE_BIT      , 7      , 0                   , 0      },

  {"Flag: Permanent Color (PC)"     , NULL      , 0x21      , true    , TYPE_BIT      , 0      , 0                   , 0      },
  {"Flag: Car bomb installed"       , NULL      , 0x21      , true    , TYPE_BIT      , 1      , 0                   , 0      },
  {"Flag: Tip-proof (TP)"           , NULL      , 0x21      , true    , TYPE_BIT      , 2      , 0                   , 0      },
  {"Flag: Marked (0677)"            , NULL      , 0x21      , true    , TYPE_BIT      , 3      , 0                   , 0      },
  // {"? 0x21"                         , NULL      , 0x21      , true    , TYPE_BIT      , 4      , 0                   , 0      }, // unused ?
  // {"? 0x21"                         , NULL      , 0x21      , true    , TYPE_BIT      , 5      , 0                   , 0      }, // unused ?
  // {"? 0x21"                         , NULL      , 0x21      , true    , TYPE_BIT      , 6      , 0                   , 0      }, // unused ?
  // {"? 0x21"                         , NULL      , 0x21      , true    , TYPE_BIT      , 7      , 0                   , 0      }, // unused ?

  // {"? 0x22"                         , ""        , 0x22      , true    , TYPE_BYTE     , 0      , 0                   , 1      }, // unused ?
  // {"? 0x23"                         , ""        , 0x23      , true    , TYPE_BYTE     , 0      , 0                   , 1      }, // unused ?

  {"Primary Color"                  , ""        , 0x24      , true    , TYPE_BYTE     , 1 /*dec*/ , 0                , 1      },
  {"Secondary Color"                , ""        , 0x25      , true    , TYPE_BYTE     , 1 /*dec*/ , 0                , 1      },

  {"Radio Station"                  , ""        , 0x26      , true    , TYPE_BYTE     , 0 /*hex*/ , radiostation     , 0      },

  {"Variation 1"                    , ""        , 0x27      , true    , TYPE_BYTE     , 0 /*hex*/ , 0                , 1      },
  {"Variation 2"                    , ""        , 0x28      , true    , TYPE_BYTE     , 0 /*hex*/ , 0                , 1      },


  /// Variations:   set one of both (doesn't matter which, the other 0xFF), or even both for 2 addons!!

  // Landstalker  0x00 = roofrack
  //              0x01 = boxes in back
  //              0xFF = nothing

  // Partriot     0x00 = low tarp
  //              0x01 = high tarp
  //              0x02 = pipes
  //              0xFF = nothing

  /// Variation Vehivcles: Mule / Yankee / Hearse / BARRACKS OL / Stallion / Phobos VT / Deimos / Stinger / Manana / ..

  // https://gta.fandom.com/wiki/Special_Vehicles_in_GTA_Liberty_City_Stories
  // https://gtaforums.com/topic/838112-gta-vcs-special-vehicle-guide/
  // http://gtaforums.com/topic/849155-gta-lcs-special-vehicle-guide/page-47#entry1069557353

  {NULL,NULL,0,0,0,0,0,0}
};


const EditorItem vcs_garage_menu[] = {
// name                           postfix     address     edit_bool type            precis   *value                steps
  {"Vehicle Identifier"         , ""        , 0x00      , true    , TYPE_INTEGER  , DEC      , garage_vehicle     , 1       },

  {"X position"                 , ""        , 0x04      , true    , TYPE_FLOAT    , 2        , 0                  , 0.1     },
  {"Y position"                 , ""        , 0x08      , true    , TYPE_FLOAT    , 2        , 0                  , 0.1     },
  {"Z position"                 , ""        , 0x0C      , true    , TYPE_FLOAT    , 2        , 0                  , 0.1     },

  // {"Orientation"                , " Degree" , 0x10      , true    , TYPE_FLOAT    , 2        , garage_orientation , 1.00    },
  // {"Rotation vector"            , ""        , 0x10      , true    , TYPE_FLOAT    , 2        , 0                  , 0.01    },  // TODO:
  // {"Rotation vector"            , ""        , 0x14      , true    , TYPE_FLOAT    , 2        , 0                  , 0.01    },
  // {"Rotation vector"            , ""        , 0x18      , true    , TYPE_FLOAT    , 2        , 0                  , 0.01    },
  // {"Pitch"                      , " Degree" , 0x18      , true    , TYPE_FLOAT    , 2        , garage_pitch       , 1.00    },

  {"Traction multiplier"        , ""        , 0x1C      , true    , TYPE_FLOAT    , 2        , 0                  , 0.01    },

  {"Flag: Bullet-proof (BP)"    , NULL      , 0x20      , true    , TYPE_BIT      , 0        , 0                  , 0       },
  {"Flag: Fire-proof (FP)"      , NULL      , 0x20      , true    , TYPE_BIT      , 1        , 0                  , 0       },
  {"Flag: Explosion-proof (EP)" , NULL      , 0x20      , true    , TYPE_BIT      , 2        , 0                  , 0       },
  {"Flag: Damage-proof (DP)"    , NULL      , 0x20      , true    , TYPE_BIT      , 3        , 0                  , 0       },
  {"Flag: Melee-proof"          , NULL      , 0x20      , true    , TYPE_BIT      , 4        , 0                  , 0       },
  {"Flag: Tires pop-proof (PP)" , NULL      , 0x20      , true    , TYPE_BIT      , 5        , 0                  , 0       },
  {"Flag: Strong (QD)"          , NULL      , 0x20      , true    , TYPE_BIT      , 6        , 0                  , 0       },
  {"Flag: Heavy (H) (WP)"       , NULL      , 0x20      , true    , TYPE_BIT      , 7        , 0                  , 0       },

  {"Flag: Permanent Color (PC)" , NULL      , 0x21      , true    , TYPE_BIT      , 0        , 0                  , 0       },
  {"Flag: Car bomb installed"   , NULL      , 0x21      , true    , TYPE_BIT      , 1        , 0                  , 0       },
  {"Flag: Tip-proof (TP)"       , NULL      , 0x21      , true    , TYPE_BIT      , 2        , 0                  , 0       },
  {"Flag: Marked (0677)"        , NULL      , 0x21      , true    , TYPE_BIT      , 3        , 0                  , 0       },
  // {"? 0x21"                     , NULL      , 0x21      , true    , TYPE_BIT      , 4        , 0                  , 0       }, // unused ?
  // {"? 0x21"                     , NULL      , 0x21      , true    , TYPE_BIT      , 5        , 0                  , 0       }, // ?
  // {"? 0x21"                     , NULL      , 0x21      , true    , TYPE_BIT      , 6        , 0                  , 0       }, // unused ?
  // {"? 0x21"                     , NULL      , 0x21      , true    , TYPE_BIT      , 7        , 0                  , 0       }, // unused ?

  // {"? 0x22"                     , ""        , 0x22      , true    , TYPE_BYTE      , 0      , 0                   , 1       }, // unused ?
  // {"? 0x23"                     , ""        , 0x23      , true    , TYPE_BYTE      , 0      , 0                   , 1       }, // unused ?

  {"Primary Color R"            , "/255"    , 0x24      , true    , TYPE_BYTE      , 1      , 0                   , 1       },
  {"Primary Color G"            , "/255"    , 0x25      , true    , TYPE_BYTE      , 1      , 0                   , 1       },
  {"Primary Color B"            , "/255"    , 0x26      , true    , TYPE_BYTE      , 1      , 0                   , 1       },
  {"Primary Color Alpha"        , "/255"    , 0x27      , true    , TYPE_BYTE      , 1      , 0                   , 1       },
  {"Secondary Color R"          , "/255"    , 0x28      , true    , TYPE_BYTE      , 1      , 0                   , 1       },
  {"Secondary Color G"          , "/255"    , 0x29      , true    , TYPE_BYTE      , 1      , 0                   , 1       },
  {"Secondary Color B"          , "/255"    , 0x2A      , true    , TYPE_BYTE      , 1      , 0                   , 1       },
  {"Secondary Color Alpha"      , "/255"    , 0x2B      , true    , TYPE_BYTE      , 1      , 0                   , 1       },

  {"Radio Station"              , ""        , 0x2C      , true    , TYPE_BYTE      , 0 /*hex*/ , radiostation     , 0       },

  {"Variation 1"                , ""        , 0x2D      , true    , TYPE_BYTE      , 0 /*hex*/ , 0                , 1       },
  {"Variation 2"                , ""        , 0x2E      , true    , TYPE_BYTE      , 0 /*hex*/ , 0                , 1       },

  {NULL,NULL,0,0,0,0,0,0}
};


void *garage_vehicle(MenuItemFuncCallInfo callInfo, uaddr baseAddress, uaddr address, EditorItemFuncArgs args) {
  static char buffer[32];

  switch( callInfo.callType ) {
    case FUNC_GET_STRING:
      snprintf(buffer, sizeof(buffer), "%s", getRealVehicleNameViaID(Read(uint16, address))); // on error print hex
      if( STR_EMPTY(buffer) ) // some vehicles don't have translations..
        snprintf(buffer, sizeof(buffer), "%s", getGxtIdentifierForVehicleViaID(Read(uint16, address))); // on error print hex
      // snprintf(buffer, sizeof(buffer), "%i - %s", Read(int16, address), buffer); //on error print hex
      return (void *)buffer;

    case FUNC_READ_INPUT:
      if ( Control.MenuDirectionalBeingHeld(INPUT_LEFT) && Read(array_idx, address) > getFirstIdeOfType(MODELINFO_VEHICLE) ) { // LEFT
        Write(int16, address, Read(int16, address) - 1);
      } else if ( Control.MenuDirectionalBeingHeld(INPUT_RIGHT) && Read(array_idx, address) < getLastIdeOfType(MODELINFO_VEHICLE) ) { // RIGHT
        Write(int16, address, Read(int16, address) + 1);
      }
      break;

    default:
      break;
  }
  return NULL;
}

void *radiostation(MenuItemFuncCallInfo callInfo, uaddr baseAddress, uaddr address, EditorItemFuncArgs args) {
  static uint8 i = 0;
  static char buffer[16];

  switch( callInfo.callType ) {
    case FUNC_GET_STRING:
      i = Read(uint8, address);
      snprintf(buffer, sizeof(buffer), "%s", getRadioStationName(i));
      return (void *)buffer;

    case FUNC_READ_INPUT:
      i = Read(uint8, address);
      if( Control.MenuDirectionalBeingHeld(INPUT_LEFT) && i > 0 ) { ///LEFT
        i--;
      } else if( Control.MenuDirectionalBeingHeld(INPUT_RIGHT) ) { ///RIGHT
        if( i < var_radios )
          i++;
      }
      Write(uint8, address, i);
      break;

    default:
      break;
  }
  return NULL;
}

void *pedstatname(MenuItemFuncCallInfo callInfo, uaddr baseAddress, uaddr address, EditorItemFuncArgs args) {
  static uint8 i = 0;
  static char buffer[16];

  switch( callInfo.callType ) {
    case FUNC_GET_STRING:
      i = Read(uint8, address);
      snprintf(buffer, sizeof(buffer), "%s", getPedstatName(i) );
      return (void *)buffer;

    case FUNC_READ_INPUT:
      i = Read(uint8, address);
      if( Control.MenuDirectionalBeingHeld(INPUT_LEFT) && i > 0 ) { // LEFT
        i--;
      } else if( Control.MenuDirectionalBeingHeld(INPUT_RIGHT) ) { // RIGHT
        if( i < var_pedstatDATslots - 1 )
          i++;
      }
      Write(uint8, address, i);
      break;

    default:
      break;
  }
  return NULL;
}


const EditorItem lcs_pedobj_menu[] = {
  //name                          //postfix    //address     //edit_bool  //type   //precision  //*value    //steps
  {"World Coord X"              , ""      , 0x30      , true    , TYPE_FLOAT    , 2      , 0            , 0.1    },
  {"World Coord Y"              , ""      , 0x34      , true    , TYPE_FLOAT    , 2      , 0            , 0.1    },
  {"World Coord Z"              , ""      , 0x38      , true    , TYPE_FLOAT    , 2      , 0            , 0.1    },

  {"Identifier"                      , ""      , 0x58      , false   , TYPE_BYTE     , DEC    , 0            , 0x1    },

  {"Weight 1"                        , ""      , 0xD0      , true    , TYPE_FLOAT    , 2      , 0            , 1      },
  {"Weight 2"                        , ""      , 0xD4      , true    , TYPE_FLOAT    , 2      , 0            , 1      },

//  {"PED to ?"                      , ""      , 0x10C     , false    , TYPE_INTEGER    , HEX    , 0            , 1      },

//  {"0x197 Flags"                   , ""      , 0x197     , true    , TYPE_BIT      , 0      , 0            , 0      },
//  {"0x197 Flags"                   , ""      , 0x197     , true    , TYPE_BIT      , 1      , 0            , 0      },
  {"Bleeding bool"                   , ""      , 0x197     , true    , TYPE_BIT      , 2      , 0            , 0      },
//  {"0x197 Flags"                   , ""      , 0x197     , true    , TYPE_BIT      , 3      , 0            , 0      },
  {"Cannot land bool"                , ""      , 0x197     , true    , TYPE_BIT      , 4      , 0            , 0      },
//  {"0x197 Flags"                   , ""      , 0x197     , true    , TYPE_BIT      , 5      , 0            , 0      },
//  {"0x197 Flags"                   , ""      , 0x197     , true    , TYPE_BIT      , 6      , 0            , 0      },
//  {"0x197 Flags"                   , ""      , 0x197     , true    , TYPE_BIT      , 7      , 0            , 0      },

//  {"0x19A Flags"                   , ""      , 0x19A     , true    , TYPE_BIT      , 0      , 0            , 0      },
//  {"0x19A Flags"                     , ""      , 0x19A     , true    , TYPE_BIT      , 1      , 0            , 0      },
//  {"0x19A Flags"                     , ""      , 0x19A     , true    , TYPE_BIT      , 2      , 0            , 0      },
//  {"0x19A Flags"                     , ""      , 0x19A     , true    , TYPE_BIT      , 3      , 0            , 0      },
//  {"0x19A Flags"                     , ""      , 0x19A     , true    , TYPE_BIT      , 4      , 0            , 0      },
//  {"0x19A Flags"                     , ""      , 0x19A     , true    , TYPE_BIT      , 5      , 0            , 0      },
//  {"0x19A Flags"                     , ""      , 0x19A     , true    , TYPE_BIT      , 6      , 0            , 0      },
  {"Invisible bool"                  , ""      , 0x19A     , true    , TYPE_BIT      , 7      , 0            , 0      },

  {"Bloody footprints"               , ""      , 0x198     , false   , TYPE_BYTE     , HEX    , 0            , 0x1    },

  {"PED to focus?"                   , ""      , 0x258     , false   , TYPE_INTEGER  , HEX    , 0            , 1      },
  {"VEH to focus?"                   , ""      , 0x25C     , false   , TYPE_INTEGER  , HEX    , 0            , 1      },
  {"PED to follow?"                  , ""      , 0x274     , false   , TYPE_INTEGER  , HEX    , 0            , 1      },

  {"PED to ?"                        , ""      , 0x310     , false   , TYPE_INTEGER  , HEX    , 0            , 1      },

  {"Movement Status"                 , ""      , 0x354     , false   , TYPE_BYTE     , HEX    , 0            , 0x1    }, // 0x01 = standing, 0x02 = walking, 0x04 = running, 0x05 = sprinting

  {"Health"                          , ""      , 0x4B8     , true    , TYPE_FLOAT    , 2      , 0            , 1      },
  {"Armor"                           , ""      , 0x4BC     , true    , TYPE_FLOAT    , 2      , 0            , 1      },

  {"Facing Direction (currently)"    , ""      , 0x4E0     , false   , TYPE_FLOAT    , 2      , 0            , 0.10   },
  {"Facing Direction (to be applied)", ""      , 0x4E4     , true    , TYPE_FLOAT    , 2      , 0            , 0.10   }, // 0.00  = North, 1.50 = East, 3.00 South, -1.50 West

  {"In-Vehicle bool"                 , ""      , 0x538     , false   , TYPE_BOOL     , 0      , 0            , 0      },


  {"WeaponID - Melee Slot"           , ""      , 0x594     , false   , TYPE_BYTE      , HEX    , 0            , 0x1    },
  {"WeaponID - Projectile Slot"      , ""      , 0x5CC     , false   , TYPE_BYTE      , HEX    , 0            , 0x1    },

  {"WeaponID - Handgun Slot"         , ""      , 0x5E8     , false   , TYPE_BYTE      , HEX    , 0            , 0x1    },
  {"Handgun Ammo (loaded)"           , ""      , 0x5F0     , true    , TYPE_INTEGER   , DEC    , 0            , 1      },
  {"Handgun Ammo (total)"            , ""      , 0x5F4     , true    , TYPE_INTEGER   , DEC    , 0            , 1      },

  {"WeaponID - Shotgun Slot"         , ""      , 0x604     , false   , TYPE_BYTE      , HEX    , 0            , 0x1    },
  {"Shotgun Ammo (loaded)"           , ""      , 0x60C     , true    , TYPE_INTEGER   , DEC    , 0            , 1      },
  {"Shotgun Ammo (total)"            , ""      , 0x610     , true    , TYPE_INTEGER   , DEC    , 0            , 1      },

  {"WeaponID - SMG Slot"             , ""      , 0x620     , false   , TYPE_BYTE      , HEX    , 0            , 0x1    },
  {"SMG Ammo (loaded)"               , ""      , 0x628     , true    , TYPE_INTEGER   , DEC    , 0            , 1      },
  {"SMG Ammo (total)"                , ""      , 0x62C     , true    , TYPE_INTEGER   , DEC    , 0            , 1      },

  {"WeaponID - Assault Rifle Slot"   , ""      , 0x63C     , false   , TYPE_BYTE      , HEX    , 0            , 0x1    },
  {"Assault Rifle Ammo (loaded)"     , ""      , 0x644     , true    , TYPE_INTEGER   , DEC    , 0            , 1      },
  {"Shotgun Ammo (total)"            , ""      , 0x648     , true    , TYPE_INTEGER   , DEC    , 0            , 1      },

  {"WeaponID - Launcher Slot"        , ""      , 0x658     , false   , TYPE_BYTE      , HEX    , 0            , 0x1    },
  {"Launcher Ammo (loaded)"          , ""      , 0x660     , true    , TYPE_INTEGER   , DEC    , 0            , 1      },
  {"Launcher Ammo (total)"           , ""      , 0x664     , true    , TYPE_INTEGER   , DEC    , 0            , 1      },

  {"WeaponID - Sniper Slot"          , ""      , 0x674     , false   , TYPE_BYTE      , HEX    , 0            , 0x1    },
  {"Sniper Ammo (loaded)"            , ""      , 0x67C     , true    , TYPE_INTEGER   , DEC    , 0            , 1      },
  {"Sniper Ammo (total)"             , ""      , 0x680     , true    , TYPE_INTEGER   , DEC    , 0            , 1      },

  {"WeaponID - Other Slot"           , ""      , 0x690     , false   , TYPE_BYTE      , HEX    , 0            , 0x1    },
  {"Photos (loaded)"                 , ""      , 0x698     , true    , TYPE_INTEGER   , DEC    , 0            , 1      },
  {"Photos (total)"                  , ""      , 0x69C     , true    , TYPE_INTEGER   , DEC    , 0            , 1      },

  {"Selected Weapon Slot"            , ""      , 0x6B8     , false   , TYPE_BYTE      , DEC    , 0            , 1      /*, 0x0    , 0x9 */  },

  {"PED aiming at"                   , ""      , 0x6BC     , false   , TYPE_INTEGER   , HEX    , 0            , 1      },
  {"Last touched PED"                , ""      , 0x6E0     , false   , TYPE_INTEGER   , HEX    , 0            , 1      },
  {"Ped in range 1 (nearest)"       , ""      , 0x724     , false   , TYPE_INTEGER   , HEX    , 0            , 1      },
  {"Ped in range 2"                 , ""      , 0x728     , false   , TYPE_INTEGER   , HEX    , 0            , 1      },
  //..
  {"Ped in range 10 (farest)"       , ""      , 0x748     , false   , TYPE_INTEGER   , HEX    , 0            , 1      },
  {"Ped in range counter"            , "/10", 0x74C     , false   , TYPE_BYTE      , DEC    , 0            , 1      },

  {"Ped ??"                          , ""      , 0x780     , false    , TYPE_INTEGER  , HEX    , 0            , 1      },

  {"Selected Weapon Slot"            , ""      , 0xB84     , true     , TYPE_BYTE     , DEC    , 0            , 1      },

  {"Is targeted bool"                , ""      , 0xBB4     , false    , TYPE_BOOL     , 0      , 0            , 0      },

  {NULL,NULL,0,0,0,0,0,0}
};

const EditorItem vcs_pedobj_menu[] = {
  //name                  //postfix    //address     //edit_bool  //type        //precision  //*value         //steps      //min    //max
  {"World Coord X"             , ""       , 0x30      , true    , TYPE_FLOAT      , 2      , 0            , 0.1    },
  {"World Coord Y"             , ""       , 0x34      , true    , TYPE_FLOAT      , 2      , 0            , 0.1    },
  {"World Coord Z"             , ""       , 0x38      , true    , TYPE_FLOAT      , 2      , 0            , 0.1    },

  {"Identifier"                     , ""       , 0x58      , false   , TYPE_BYTE       , DEC    , 0            , 0x1    },

  {"Weight 1"                       , ""      , 0xD0       , true    , TYPE_FLOAT      , 2      , 0            , 1      },
  {"Weight 2"                       , ""      , 0xD4       , true    , TYPE_FLOAT      , 2      , 0            , 1      },

  {"Health"                         , ""      , 0x4E4      , true    , TYPE_FLOAT      , 2      , 0            , 1      },
  {"Armor"                          , ""      , 0x4E8      , true    , TYPE_FLOAT      , 2      , 0            , 1      },

  {"Color R"                   , "/255"  , 0x4FC      , true   , TYPE_BYTE       , DEC    , 0            , 0x1    },
  {"Color G"                   , "/255"  , 0x4FD      , true   , TYPE_BYTE       , DEC    , 0            , 0x1    },
  {"Color B"                   , "/255"  , 0x4FE      , true   , TYPE_BYTE       , DEC    , 0            , 0x1    },
  {"Color Alpha"               , "/255"  , 0x4FF      , true   , TYPE_BYTE       , DEC    , 0            , 0x1    },

  {"Color R"                   , "/255"  , 0x500      , true   , TYPE_BYTE       , DEC    , 0            , 0x1    },
  {"Color G"                   , "/255"  , 0x501      , true   , TYPE_BYTE       , DEC    , 0            , 0x1    },
  {"Color B"                   , "/255"  , 0x502      , true   , TYPE_BYTE       , DEC    , 0            , 0x1    },
  {"Color Alpha"               , "/255"  , 0x503      , true   , TYPE_BYTE       , DEC    , 0            , 0x1    },

  {"Color R"                   , "/255"  , 0x504      , true   , TYPE_BYTE       , DEC    , 0            , 0x1    },
  {"Color G"                   , "/255"  , 0x505      , true   , TYPE_BYTE       , DEC    , 0            , 0x1    },
  {"Color B"                   , "/255"  , 0x506      , true   , TYPE_BYTE       , DEC    , 0            , 0x1    },
  {"Color Alpha"               , "/255"  , 0x507      , true   , TYPE_BYTE       , DEC    , 0            , 0x1    },

  {"Color R"                   , "/255"  , 0x508      , true   , TYPE_BYTE       , DEC    , 0            , 0x1    },
  {"Color G"                   , "/255"  , 0x509      , true   , TYPE_BYTE       , DEC    , 0            , 0x1    },
  {"Color B"                   , "/255"  , 0x50A      , true   , TYPE_BYTE       , DEC    , 0            , 0x1    },
  {"Color Alpha"               , "/255"  , 0x50B      , true   , TYPE_BYTE       , DEC    , 0            , 0x1    },

  {"Color R"                   , "/255"  , 0x50C      , true   , TYPE_BYTE       , DEC    , 0            , 0x1    },
  {"Color G"                   , "/255"  , 0x50D      , true   , TYPE_BYTE       , DEC    , 0            , 0x1    },
  {"Color B"                   , "/255"  , 0x50E      , true   , TYPE_BYTE       , DEC    , 0            , 0x1    },
  {"Color Alpha"               , "/255"  , 0x50F      , true   , TYPE_BYTE       , DEC    , 0            , 0x1    },

  {"Color R"                   , "/255"  , 0x510      , true   , TYPE_BYTE       , DEC    , 0            , 0x1    },
  {"Color G"                   , "/255"  , 0x511      , true   , TYPE_BYTE       , DEC    , 0            , 0x1    },
  {"Color B"                   , "/255"  , 0x512      , true   , TYPE_BYTE       , DEC    , 0            , 0x1    },
  {"Color Alpha"               , "/255"  , 0x513      , true   , TYPE_BYTE       , DEC    , 0            , 0x1    },


  {"WeaponID - Melee Slot"          , ""      , 0x578      , false   , TYPE_BYTE       , HEX    , 0            , 0x1    },

  {"WeaponID - Handgun Slot"        , ""      , 0x5CC      , false   , TYPE_BYTE       , HEX    , 0            , 0x1    },
  {"Handgun Ammo (loaded)"          , ""      , 0x5D4      , true    , TYPE_INTEGER    , DEC    , 0            , 1      },
  {"Handgun Ammo (total)"           , ""      , 0x5D8      , true    , TYPE_INTEGER    , DEC    , 0            , 1      },

  {"Selected Weapon Slot"           , ""      , 0x789      , false   , TYPE_BYTE       , DEC    , 0            , 1      },

  {NULL,NULL,0,0,0,0,0,0}
};

const EditorItem lcs_vehicleobj_menu[] = {

  //name                      //postfix    //address     //edit_bool  //type   //precision  //*value      //steps      //min    //max
  {"World Coord X"            , ""      , 0x30      , true    , TYPE_FLOAT    , 2      , 0            , 0.1    },
  {"World Coord Y"            , ""      , 0x34      , true    , TYPE_FLOAT    , 2      , 0            , 0.1    },
  {"World Coord Z"            , ""      , 0x38      , true    , TYPE_FLOAT    , 2      , 0            , 0.1    },

//{"0x44 Flag 0"                   , ""      , 0x44      , true    , TYPE_BIT      , 0      , 0            , 0      },
//{"0x44 Flag 1"                   , ""      , 0x44      , true    , TYPE_BIT      , 1      , 0            , 0      },
//{"0x44 Flag 2"                   , ""      , 0x44      , true    , TYPE_BIT      , 2      , 0            , 0      },
//{"0x44 Flag 3"                   , ""      , 0x44      , true    , TYPE_BIT      , 3      , 0            , 0      },
//{"0x44 Flag 4)"                  , ""      , 0x44      , true    , TYPE_BIT      , 4      , 0            , 0      },
//{"0x44 Flag 5"                   , ""      , 0x44      , true    , TYPE_BIT      , 5      , 0            , 0      },
//{"0x44 Flag 6"                   , ""      , 0x44      , true    , TYPE_BIT      , 6      , 0            , 0      },
//{"0x44 Flag 7"                   , ""      , 0x44      , true    , TYPE_BIT      , 7      , 0            , 0      },

//{"0x45 Flag 0"                   , ""      , 0x45      , true    , TYPE_BIT      , 0      , 0            , 0      },
//{"0x45 Flag 1"                   , ""      , 0x45      , true    , TYPE_BIT      , 1      , 0            , 0      },
//{"0x45 Flag 2"                   , ""      , 0x45      , true    , TYPE_BIT      , 2      , 0            , 0      },
//{"0x45 Flag 3"                   , ""      , 0x45      , true    , TYPE_BIT      , 3      , 0            , 0      },
//{"0x45 Flag 4)"                  , ""      , 0x45      , true    , TYPE_BIT      , 4      , 0            , 0      },
//{"0x45 Flag 5"                   , ""      , 0x45      , true    , TYPE_BIT      , 5      , 0            , 0      },
//{"0x45 Flag 6"                   , ""      , 0x45      , true    , TYPE_BIT      , 6      , 0            , 0      },
//{"0x45 Flag 7"                   , ""      , 0x45      , true    , TYPE_BIT      , 7      , 0            , 0      },

//{"0x46 Flag 0"                   , ""      , 0x46      , true    , TYPE_BIT      , 0      , 0            , 0      }, // model
//{"0x46 Flag 1 (fix)"             , ""      , 0x46      , true    , TYPE_BIT      , 1      , 0            , 0      },
//{"0x46 Flag 2"                   , ""      , 0x46      , true    , TYPE_BIT      , 2      , 0            , 0      },
  {"Is Rendered bool"              , ""      , 0x46      , true    , TYPE_BIT      , 3      , 0            , 0      },
//{"0x46 Flag 4 (fix)"             , ""      , 0x46      , true    , TYPE_BIT      , 4      , 0            , 0      },
  {"Disable Lighting bool"         , ""      , 0x46      , true    , TYPE_BIT      , 5      , 0            , 0      },
//{"0x46 Flag 6"                   , ""      , 0x46      , true    , TYPE_BIT      , 6      , 0            , 0      },
//{"0x46 Flag 7"                   , ""      , 0x46      , true    , TYPE_BIT      , 7      , 0            , 0      },


  {"Unload Vehicle"                , ""      , 0x48      , true    , TYPE_BIT      , 0      , 0            , 0      }, //
//{"0x48 Flag 1"                   , ""      , 0x48      , true    , TYPE_BIT      , 1      , 0            , 0      },
//{"0x48 Flag 2"                   , ""      , 0x48      , true    , TYPE_BIT      , 2      , 0            , 0      },
//{"Disable Refelection (alt?)"    , ""      , 0x48      , true    , TYPE_BIT      , 3      , 0            , 0      },
//{"0x48 Flag 4"                   , ""      , 0x48      , true    , TYPE_BIT      , 4      , 0            , 0      },
  {"Disable Reflection"            , ""      , 0x48      , true    , TYPE_BIT      , 5      , 0            , 0      },
//{"0x48 Flag 6"                   , ""      , 0x48      , true    , TYPE_BIT      , 6      , 0            , 0      },
//{"0x48 Flag 7"                   , ""      , 0x48      , true    , TYPE_BIT      , 7      , 0            , 0      },

  {"Identifier"                    , ""      , 0x58      , false   , TYPE_SHORT    , DEC    , 0            , 0x1    }, // garage_vehicle

  {"Mass 1"                        , ""      , 0xD0      , true    , TYPE_FLOAT    , 2      , 0            , 0.1    },
  {"Mass 2"                        , ""      , 0xD4      , true    , TYPE_FLOAT    , 2      , 0            , 0.1    },

  {"Reactiontime multiplier"       , ""      , 0xD8      , true    , TYPE_FLOAT    , 2      , 0            , 0.1    },

//{"0x142 Flag 0"                  , ""      , 0x142      , true    , TYPE_BIT      , 0     , 0            , 0      },
  {"Gravity applies bool"          , ""      , 0x142      , true    , TYPE_BIT      , 1     , 0            , 0      },
  {"Freeze position bool"          , ""      , 0x142      , true    , TYPE_BIT      , 2     , 0            , 0      },
//{"0x142 Flag 3"                  , ""      , 0x142      , true    , TYPE_BIT      , 3     , 0            , 0      },
//{"0x142 Flag 4"                  , ""      , 0x142      , true    , TYPE_BIT      , 4     , 0            , 0      },
//{"0x142 Flag 5"                  , ""      , 0x142      , true    , TYPE_BIT      , 5     , 0            , 0      },
//{"0x142 Flag 6"                  , ""      , 0x142      , true    , TYPE_BIT      , 6     , 0            , 0      },
//{"0x142 Flag 7"                  , ""      , 0x142      , true    , TYPE_BIT      , 7     , 0            , 0      },

  {"Ground type"                   , ""      , 0x145      , false    , TYPE_BYTE    , HEX   , 0            , 0x1    },

  {"Primary Color"                 , ""      , 0x1F0      , true    , TYPE_BYTE     , DEC   , 0            , 0x1    },
  {"Secondary Color"               , ""      , 0x1F1      , true    , TYPE_BYTE     , DEC   , 0            , 0x1    },

  {"Health"                        , ""      , 0x268      , true    , TYPE_FLOAT    , 2     , 0            , 1      },
  {"Current Gear"                  , ""      , 0x270      , true    , TYPE_BYTE     , DEC   , 0            , 0x1    },
  {"Radio Station"                 , ""      , 0x2A0      , true    , TYPE_BYTE     , 0     , radiostation , 0      },

  {"Honking Bool"                  , ""      , 0x2A8      , true    , TYPE_BOOL     , 0     , 0            , 0      },

  {"0x5E5 Flag 0 carbomb installed"     , ""      , 0x5E5      , true    , TYPE_BIT      , 0     , 0            , 0      }, // Car Bomb
  {"0x5E5 Flag 1 use remote detonator"  , ""      , 0x5E5      , true    , TYPE_BIT      , 1     , 0            , 0      }, // Car Bomb
  {"0x5E5 Flag 2 detonate entering car" , ""      , 0x5E5      , true    , TYPE_BIT      , 2     , 0            , 0      }, // Car Bomb
  {"0x5E5 Flag 3"                       , ""      , 0x5E5      , true    , TYPE_BIT      , 3     , 0            , 0      }, // Car Bomb
  {"0x5E5 Flag 4 someone is in car"     , ""      , 0x5E5      , true    , TYPE_BIT      , 4     , 0            , 0      }, // Car Bomb
//{"0x5E5 Flag 5"                       , ""      , 0x5E5      , true    , TYPE_BIT      , 5     , 0            , 0      }, // Car Bomb
//{"0x5E5 Flag 6"                       , ""      , 0x5E5      , true    , TYPE_BIT      , 6     , 0            , 0      }, // Car Bomb
//{"0x5E5 Flag 7"                       , ""      , 0x5E5      , true    , TYPE_BIT      , 7     , 0            , 0      }, // Car Bomb

  {"Wheel Camber"                  , ""      , 0x618      , true    , TYPE_FLOAT    , 2      , 0            , 1      },

  {NULL,NULL,0,0,0,0,0,0}
};

const EditorItem vcs_vehicleobj_menu[] = {
  //name                  //postfix     //address     //edit_bool  //type      //precision  //*value     //steps    //min    //max
  {"World Coord X"        , ""        , 0x30      , true    , TYPE_FLOAT    , 2      , 0            , 0.1    },
  {"World Coord Y"        , ""        , 0x34      , true    , TYPE_FLOAT    , 2      , 0            , 0.1    },
  {"World Coord Z"        , ""        , 0x38      , true    , TYPE_FLOAT    , 2      , 0            , 0.1    },

  {"Identifier"                , ""        , 0x58      , false   , TYPE_SHORT    , DEC    , 0            , 0x1    }, // garage_vehicle

  {"Mass"                      , " kg"     , 0xD0      , true    , TYPE_FLOAT    , 2      , 0            , 0.1    },
  {"TurnMass"                  , " kg m3"  , 0xD4      , true    , TYPE_FLOAT    , 2      , 0            , 0.1    },

  {"Health"                    , ""        , 0x27C     , true    , TYPE_FLOAT    , 2      , 0            , 0.1    }, // 0x29C for ULUS v1.01

  {"Primary Color"             , ""        , 0x224     , true    , TYPE_INTEGER  , HEX    , 0            , 1      },
  {"Secondary Color"           , ""        , 0x228     , true    , TYPE_INTEGER  , HEX    , 0            , 1      },

  {NULL,NULL,0,0,0,0,0,0}
};

const EditorItem lcs_worldobj_menu[] = {
  //name                  //postfix     //address     //edit_bool  //type      //precision  //*value      //steps    //min    //max
  {"World Coord X"        , ""        , 0x30      , true    , TYPE_FLOAT    , 2      , 0            , 0.1    },
  {"World Coord Y"        , ""        , 0x34      , true    , TYPE_FLOAT    , 2      , 0            , 0.1    },
  {"World Coord Z"        , ""        , 0x38      , true    , TYPE_FLOAT    , 2      , 0            , 0.1    },

  {"Identifier"                , ""        , 0x58      , false   , TYPE_SHORT    , DEC    , 0            , 0x1    },

  {"Mass"                      , " kg"     , 0xD0      , true    , TYPE_FLOAT    , 2      , 0            , 0.1    },
  {"TurnMass"                  , " kg m3"  , 0xD4      , true    , TYPE_FLOAT    , 2      , 0            , 0.1    },

  {"Air Resistance"            , ""        , 0xDC      , true    , TYPE_FLOAT    , 2      , 0            , 0.01   },
  {"Elasticity"                , ""        , 0xE0      , true    , TYPE_FLOAT    , 2      , 0            , 0.01   },

  {NULL,NULL,0,0,0,0,0,0}
};

const EditorItem vcs_worldobj_menu[] = {
  //name                  //postfix    //address     //edit_bool  //type      //precision  //*value    //steps      //min    //max
  {"World Coord X"        , ""      , 0x30      , true    , TYPE_FLOAT    , 2      , 0            , 0.1    },
  {"World Coord Y"        , ""      , 0x34      , true    , TYPE_FLOAT    , 2      , 0            , 0.1    },
  {"World Coord Z"        , ""      , 0x38      , true    , TYPE_FLOAT    , 2      , 0            , 0.1    },

  {"Identifier"                , ""      , 0x58      , false   , TYPE_SHORT    , DEC    , 0            , 0x1    },

  {NULL,NULL,0,0,0,0,0,0}
};

const EditorItem lcs_pickups_menu[] = {
  //name                  //postfix    //address     //edit_bool  //type        //precision  //*value    //steps    //min    //max
  {"World Coord X"          , ""      , 0x00      , true    , TYPE_FLOAT    , 2      , 0            , 0.1    },
  {"World Coord Y"          , ""      , 0x04      , true    , TYPE_FLOAT    , 2      , 0            , 0.1    },
  {"World Coord Z"          , ""      , 0x08      , true    , TYPE_FLOAT    , 2      , 0            , 0.1    },
//{"pointer to world object"     , ""      , 0x14      , true    , TYPE_FLOAT    , 2      , 0            , 0.1    },
  {"Ammo/Amount"                 , ""      , 0x1C      , true    , TYPE_SHORT    , DEC    , 0            , 0.1    },

//{"0x22 ?"                      , ""      , 0x22      , true    , TYPE_BYTE     , HEX    , 0            , 0x1    },

  {"Identifier"                  , ""      , 0x26      , false   , TYPE_SHORT    , DEC    , 0            , 0x1    },
  {"Type"                        , ""      , 0x32      , true    , TYPE_BYTE     , HEX    , 0            , 0x1    },

  {"is collected?"               , ""      , 0x33      , true    , TYPE_BOOL     , 0      , 0            , 0      },

  {NULL,NULL,0,0,0,0,0,0}
};

const EditorItem vcs_pickups_menu[] = {
  //name                  //postfix    //address     //edit_bool  //type     //precision  //*value      //steps    //min    //max
  {"World Coord X"          , ""      , 0x00      , true    , TYPE_FLOAT    , 2      , 0            , 0.1    },
  {"World Coord Y"          , ""      , 0x04      , true    , TYPE_FLOAT    , 2      , 0            , 0.1    },
  {"World Coord Z"          , ""      , 0x08      , true    , TYPE_FLOAT    , 2      , 0            , 0.1    },

  {"Ammo/Amount"                 , ""      , 0x2C      , true    , TYPE_SHORT    , DEC    , 0            , 0.1    },

  {"Identifier"                  , ""      , 0x34      , false   , TYPE_SHORT    , DEC    , 0            , 0x1    },
  {"Type"                        , ""      , 0x38      , true    , TYPE_BYTE     , HEX    , 0            , 0x1    },

//{"0x36 always 0x2 for active?" , ""      , 0x36      , true    , TYPE_BYTE     , HEX    , 0            , 0x1    },
  {"is collected?"               , ""      , 0x39      , true    , TYPE_BOOL     , 0      , 0            , 0      },
//{"0x3A able to take now?!"     , ""      , 0x39      , true    , TYPE_BYTE     , HEX    , 0            , 0x1    },

  {NULL,NULL,0,0,0,0,0,0}
};

/****** LCS tests **********************************************************************
icon  Color  "0x4"  "0x8"
-----------------------------------
0    2    1    0x1101     "friend" blue vehicle with vincenzo on passaenger seat
               0x1201
               0x1000     -> vehicle on slot 16

0    4    4    0          "destination" yellow location with sphere
40   2    5    0          Vincenzo Icon
0    0    2    0x1614     "Threat" red PED enemy to kill  (world coordinates are NOT updated)
0    0    2    0x2D04     "Threat" red PED enemy to kill  (world coordinates are NOT updated)
0    0    2    0x3601     "Threat" red PED enemy to kill  (world coordinates are NOT updated)

018B add blip for car               ->  FUN_001640b0(1,    DAT_val,  0,      3);
018C add blip for char              ->  FUN_001640b0(2,    DAT_val,  0,      3);
018D add blip for object            ->  FUN_001640b0(3,    DAT_val,  1,      3);
018F add blip for coordinate        ->  FUN_00163e40(4,    &local_b0,  4)
018E blip with sphere to coordinate ->  FUN_00163e40(5,    &local_b0,  5);
****/
const EditorItem lcs_mapicons_menu[] = {
  //name                  //postfix    //address     //edit_bool  //type        //precision  //*value         //steps      //min    //max
  {"Color"                             , ""      , 0x00      , true    , TYPE_INTEGER  , 0      , mapicon_color, 0      }, // RGBA!!!
  {"Linked Object Type"                , ""      , 0x04      , false   , TYPE_INTEGER  , 0      , mapicon_type , 0      }, // 1 = car, 2 = Ped, 3 = world obj, 4 = coordinate, 5 = sphere to coordinate
  {"Linked Object Slot"                , ""      , 0x08      , false   , TYPE_INTEGER  , 0      , mapicon_slot , 0      }, // shift by >> 8 to get Slot number of Vehicle / Pedestrian / World Obj

  {"World Coord X"                , ""      , 0x0C      , true    , TYPE_FLOAT    , 2      , 0            , 0.1    }, // only for coordinate type(s)
  {"World Coord Y"                , ""      , 0x10      , true    , TYPE_FLOAT    , 2      , 0            , 0.1    },
  {"World Coord Z"                , ""      , 0x14      , true    , TYPE_FLOAT    , 2      , 0            , 0.1    },

  {"? Coord X"                    , ""      , 0x20      , true    , TYPE_FLOAT    , 2      , 0            , 0.1    },
  {"? Coord Y"                    , ""      , 0x24      , true    , TYPE_FLOAT    , 2      , 0            , 0.1    },
  {"? Coord Z"                    , ""      , 0x28      , true    , TYPE_FLOAT    , 2      , 0            , 0.1    },

  {"mp counter ?"                      , ""      , 0x30      , true    , TYPE_SHORT    , HEX    , 0            , 0x1    },

  {"Brightness"                        , ""      , 0x32      , true    , TYPE_BOOL     , 0      , 0            , 0x1    },
//  {"Display Bool ?"                  , ""      , 0x33      , false   , TYPE_BYTE     , HEX    , 0            , 0x1    }, // 0xFF
  {"Display on radar only when close"  , ""      , 0x34      , true    , TYPE_BOOL     , 0      , 0            , 0x1    },
//{"?"                                 , ""      , 0x35      , false   , TYPE_BYTE     , HEX    , 0            , 0x1    },
//0x36 / 0x37?
  {"?"                                 , ""      , 0x38      , true    , TYPE_FLOAT    , 2      , 0            , 0.1f   },
  {"Size"                              , ""      , 0x3C      , true    , TYPE_SHORT    , DEC    , 0            , 0x1    },
  {"Display"                           , ""      , 0x3E      , true    , TYPE_SHORT    , DEC    , 0            , 0x1    },
  {"Icon"                              , ""      , 0x40      , true    , TYPE_SHORT    , DEC    , 0            , 0x1    }, // short?!
  {"?"                                 , ""      , 0x42      , true    , TYPE_SHORT    , HEX    , 0            , 0x1    },
  {NULL,NULL,0,0,0,0,0,0}
};

const EditorItem vcs_mapicons_menu[] = {
  //name                  //postfix    //address     //edit_bool  //type        //precision  //*value         //steps    //min    //max
  {"Color"                             , ""      , 0x00      , true    , TYPE_INTEGER  , 0     , mapicon_color , 0      }, // OK
  {"Linked Object Type"                , ""      , 0x04      , false   , TYPE_INTEGER  , 0     , mapicon_type  , 0      }, // 1 = car, 2 = Ped, 3 = world obj,
  {"Linked Object Slot"                , ""      , 0x08      , false   , TYPE_INTEGER  , 0     , mapicon_slot  , 0      }, // shift by >> 8 to get Slot number of Vehicle / Pedestrian / World Obj

  {"?"                                 , ""      , 0x0C      , true    , TYPE_INTEGER  , HEX   , 0            , 1      },

  {"World Coord X"                , ""      , 0x10      , true    , TYPE_FLOAT    , 2     , 0            , 0.1    },
  {"World Coord Y"                , ""      , 0x14      , true    , TYPE_FLOAT    , 2     , 0            , 0.1    },
  {"World Coord Z"                , ""      , 0x18      , true    , TYPE_FLOAT    , 2     , 0            , 0.1    },

  {"display bool ?"                    , ""      , 0x20      , true    , TYPE_BIT      , 0     , 0            , 0      },
  {"Brightness"                        , ""      , 0x20      , true    , TYPE_BIT      , 1     , 0            , 0      },
  {"?remove replace save?"             , ""      , 0x20      , true    , TYPE_BIT      , 2     , 0            , 0      },
  {"Display on radar only when close"  , ""      , 0x20      , true    , TYPE_BIT      , 3     , 0            , 0      },
  {"unknown"                           , ""      , 0x20      , true    , TYPE_BIT      , 4     , 0            , 0      },
  {"show arrow"                        , ""      , 0x20      , true    , TYPE_BIT      , 5     , 0            , 0      },
  {"display on map"                    , ""      , 0x20      , true    , TYPE_BIT      , 6     , 0            , 0      },
  {"display bool ?"                    , ""      , 0x20      , true    , TYPE_BIT      , 7     , 0            , 0      },

  {"? float"                           , ""      , 0x24      , true    , TYPE_FLOAT    , 2      , 0            , 0.1f   },

  {"Size"                              , ""      , 0x28      , true    , TYPE_BYTE     , DEC    , 0            , 0x1    }, // 0xFF
  {"Icon"                              , ""      , 0x29      , true    , TYPE_BYTE     , DEC    , 0            , 0x1    },
  {"?"                                 , ""      , 0x2A      , true    , TYPE_BYTE     , HEX    , 0            , 0x1    },
  {"?"                                 , ""      , 0x2B      , true    , TYPE_BYTE     , HEX    , 0            , 0x1    },

  {NULL,NULL,0,0,0,0,0,0}
};


void *mapicon_color(MenuItemFuncCallInfo callInfo, uaddr baseAddress, uaddr address, EditorItemFuncArgs args) {
  static uint32 color = 0;
  static char buffer[16];

  switch( callInfo.callType ) {
    case FUNC_GET_STRING:
      if( getMapiconColor(baseAddress) <= 8 )
        snprintf(buffer, sizeof(buffer), "%s", getMapiconColorName(baseAddress));
      else
        snprintf(buffer, sizeof(buffer), "RGBA: %08X", getMapiconColor(baseAddress));
      return (void *)buffer;

    case FUNC_READ_INPUT:
      if( getMapiconColor(baseAddress) <= 8 ) {
        if( Control.MenuDirectionalBeingHeld(INPUT_LEFT) && color > 0 ) { ///LEFT
          color--;
        } else if ( Control.MenuDirectionalBeingHeld(INPUT_RIGHT) && color < 8 ) { ///RIGHT
          color++;
        }
        Write(uint32, address, color);
      }
      break;

    default:
      break;
  }
  return NULL;
}

void *mapicon_type(MenuItemFuncCallInfo callInfo, uaddr baseAddress, uaddr address, EditorItemFuncArgs args) {
  static char buffer[16];

  switch( callInfo.callType ) {

    case FUNC_GET_STRING:
      snprintf(buffer, sizeof(buffer), "%s", getMapiconTypeName(baseAddress));
      return (void *)buffer;

    default:
      break;

  }
  return NULL;
}

void *mapicon_slot(MenuItemFuncCallInfo callInfo, uaddr baseAddress, uaddr address, EditorItemFuncArgs args) {
  static char buffer[16];

  switch( callInfo.callType ) {
    case FUNC_GET_STRING:
      snprintf(buffer, sizeof(buffer), "#%i", getMapiconLinkedObjectSlotNumber(baseAddress)+1);
      return (void *)buffer;

    default:
      break;
  }
  return NULL;
}

/*****************************************************************************************************************************
typedef struct lcs_handling_item {
    float       fMass;              //B
    float       fTurnMass;          //C
    float       fTractionMultiplier;//J
    float       fCollisionDamageMultiplier; (fCollisionDamageMultiplier = (fMass/2000.0)*fCollisionDamageMultiplier) //ab
    DWORD       CarId;
    float       1/fMass;
    float       fDragMult;          //D
    float       _f1C;               //null
    float       CentreOfMassX;      //F
    float       CentreOfMassY;      //G
    float       CentreOfMassZ;      //H
    float       _f2C;               //null
    int         nPercentSubmerged   //I
    float       (fMass*0.8)/nPercentSubmerged;
    float       _f38; //дублирует значение _f94 //выставляет движок
    float       _f3C; //0xBC23D70A //выставляет движок
    float       _f40; //дублирует значение _f94 //выставляет движок
    float       _f44; //Unknown, transmission gear 1 related
    float       _f48; //Unknown, transmission gear 1 related
    float       _f4C; //0xBC23D70A //выставляет движок
    float       _f50; //Unknown, transmission gear 2 related
    float       _f54; //Unknown, transmission gear 2 related
    float       _f58; //Unknown, transmission gear 2 related
    float       _f5C; //Unknown, transmission gear 3 related
    float       _f60; //Unknown, transmission gear 3 related
    float       _f64; //Unknown, transmission gear 3 related
    float       _f68; //Unknown, transmission gear 4 related
    float       _f6C; //Unknown, transmission gear 4 related
    float       _f70; //Unknown, transmission gear 4 related
    float       _f74; //Unknown, transmission gear 5 related
    float       _f78; //Unknown, transmission gear 5 related
    float       _f7C; //Unknown, transmission gear 5 related
    char        cDriveType_TransmissionData;    //Q
    char        cEngineType_TransmissionData;   //R
    byte        nNumberOfGears_TransmissionData;//M
    byte        padding;                           //null
    float       fEngineAcceleration; fEngineAcceleration=fEngineAcceleration*2500*5(*2 for 4wd)  //O
    float       fEngineInertia;                 //P
    float       fMaxVelocity; fMaxVelocity=fMaxVelocity*180.0
    float       fMaxVelocity/1.2;
    float       _f94 //=-0.2 для всего транспорта, -0.05 для байков; //выставляет движок
    float       _f98;
    float       fBrakeDeceleration; fBrakeDeceleration=fBrakeDeceleration*2500; //S
    float       fBrakeBias;                     //T
    float       bABS;                           //U
    float       fSteeringLock;                  //V
    float       fTractionLoss;                  //K
    float       fTractionBias;                  //L
    float       _fB4;                           //null
    float       fSuspensionForceLevel;          //a
    float       fSuspensionDampingLevel;        //b
    float       fSuspensionUpperLimit;          //d
    float       fSuspensionLowerLimit;          //e
    float       fSuspensionBias;                //f
    float       fSuspensionAntiDive;            //g
    DWORD       dwflags <format=hex>;           //ag
    float       fSeatOffsetDistance;            //aa
    DWORD       dwMonetaryValue;                //ac
    byte        bFrontLights;                   //ah
    byte        bRearLights;                    //ai
    byte        padding[18];
  };
***********************************************************************************************************************************/
const EditorItem lcs_handlingcfg_menu[] = {
  //name                               //postfix  //address   //edit_bool    //type    //precision  //*value              //steps    //min    //max
  {"fMass"                              , " Kg"   , 0x00      , true    , TYPE_FLOAT      , 2      , 0                    , 1.00f    }, // B - OK
  {"fTurnMass"                          , " Kg"   , 0x04      , true    , TYPE_FLOAT      , 2      , 0                    , 1.00f    }, // C - OK
  {"fTractionMultiplier"                , " x1.0" , 0x08      , true    , TYPE_FLOAT      , 2      , 0                    , 0.05f    }, // J - OK
  {"fCollisionDamageMultiplier"         , ""      , 0x0C      , true    , TYPE_FLOAT      , 2      , 0                    , 0.01f    }, // ab

  {"Identifier"                         , ""      , 0x10      , true    , TYPE_INTEGER    , DEC    , 0                    , 1        }, // A
  {"1/fMass"                            , ""      , 0x14      , true    , TYPE_FLOAT      , 4      , 0                    , 0.0001f  }, // ok
  {"fDragMult"                          , ""      , 0x18      , true    , TYPE_FLOAT      , 2      , 0                    , 0.1f     }, // D
//{"_f1C"                               , ""      , 0x1C      , true    , TYPE_FLOAT      , 2      , 0                    , 0.01f    }, // unused?

  {"CentreOfMass.x"                     , ""      , 0x20      , true    , TYPE_FLOAT      , 2      , 0                    , 0.01f    }, // F - OK
  {"CentreOfMass.y"                     , ""      , 0x24      , true    , TYPE_FLOAT      , 2      , 0                    , 0.01f    }, // G - OK
  {"CentreOfMass.z"                     , ""      , 0x28      , true    , TYPE_FLOAT      , 2      , 0                    , 0.01f    }, // H - OK
//{"_f2C"                               , ""      , 0x2C      , true    , TYPE_FLOAT      , 2      , 0                    , 0.01f    }, // unused?

  {"nPercentSubmerged"                  , " %"    , 0x30      , true    , TYPE_INTEGER    , DEC    , 0                    , 1        }, // I - OK
  {"(fMass * 0.8) / nPercentSubmerged"  , ""      , 0x34      , true    , TYPE_FLOAT      , 2      , 0                    , 0.01f    }, // OK
//{"?"                                  , ""      , 0x38      , true    , TYPE_FLOAT      , 2      , 0                    , 0.01f    }, // OK
//{"?"                                  , ""      , 0x3C      , true    , TYPE_FLOAT      , 2      , 0                    , 0.01f    }, // OK

  ///** TODO: transmission gears related **///

  {"TransmissionData.nDriveType"       , ""      , 0x80      , true    , TYPE_BYTE        , 0      , vehicle_transtype    , 0x1      }, // Q - OK
  {"TransmissionData.nEngineType"      , ""      , 0x81      , true    , TYPE_BYTE        , 0      , vehicle_enginetype   , 0x1      }, // R - OK
  {"TransmissionData.nNumberOfGears"   , ""      , 0x82      , true    , TYPE_BYTE        , DEC    , 0                    , 1        }, // M - OK
//{"_f83"                              , ""      , 0x83      , true    , TYPE_BYTE        , HEX    , 0                    , 0x1      }, // unused?

  {"fEngineAcceleration"               , ""      , 0x84      , true    , TYPE_FLOAT       , 3      , 0                    , 0.001f   }, // O - OK
  {"fEngineInertia"                    , ""      , 0x88      , true    , TYPE_FLOAT       , 1      , 0                    , 0.5f     }, // P - OK
  {"fMaxVelocity"                      , ""      , 0x8C      , true    , TYPE_FLOAT       , 3      , 0                    , 0.001f   }, // fMaxVelocity=fMaxVelocity*180.0

  {"fMaxVelocity/1.2"                  , ""      , 0x90      , true    , TYPE_FLOAT       , 3      , 0                    , 0.001f   },
  {"_f94"                              , ""      , 0x94      , true    , TYPE_FLOAT       , 2      , 0                    , 0.05f    }, // -0.05f for bikes else -0.2f
//  {"_f98 speed?"                     , ""      , 0x98      , true    , TYPE_FLOAT       , 2      , 0                    , 0.05f    }, // updated by game?? Is this the vehicles speed?
  {"fBrakeDeceleration"                , ""      , 0x9C      , true    , TYPE_FLOAT       , 3      , 0                    , 0.001f   }, // S - fBrakeDeceleration=fBrakeDeceleration*2500; [0.1 to 10.0]   =????

  {"fBrakeBias"                        , ""      , 0xA0      , true    , TYPE_FLOAT       , 2      , 0                    , 0.01f    }, // T - OK
  {"bABS"                              , ""      , 0xA4      , true    , TYPE_BOOL        , 0      , 0                    , 0        }, // U
  {"fSteeringLock"                     , ""      , 0xA8      , true    , TYPE_FLOAT       , 1      , 0                    , 1.00f    }, // V - OK
  {"fTractionLoss"                     , ""      , 0xAC      , true    , TYPE_FLOAT       , 2      , 0                    , 0.01f    }, // K - OK
  {"fTractionBias"                     , ""      , 0xB0      , true    , TYPE_FLOAT       , 2      , 0                    , 0.01f    }, // L - OK
//  {"_fB4"                            , ""      , 0xB4      , true    , TYPE_FLOAT       , 2      , 0                    , 0.01f    }, // unused?

  {"fSuspensionForceLevel"             , ""      , 0xB8      , true    , TYPE_FLOAT       , 2      , 0                    , 0.01f    }, // a
  {"fSuspensionDampingLevel"           , ""      , 0xBC      , true    , TYPE_FLOAT       , 2      , 0                    , 0.01f    }, // b

  {"fSuspensionUpperLimit"             , ""      , 0xC0      , true    , TYPE_FLOAT       , 2      , 0                    , 0.01f    }, // d
  {"fSuspensionLowerLimit"             , ""      , 0xC4      , true    , TYPE_FLOAT       , 2      , 0                    , 0.01f    }, // e
  {"fSuspensionBias"                   , ""      , 0xC8      , true    , TYPE_FLOAT       , 2      , 0                    , 0.01f    }, // f (suspension bias between front and rear)
  {"fSuspensionAntiDive"               , ""      , 0xCC      , true    , TYPE_FLOAT       , 2      , 0                    , 0.05f    }, // g
                                                                                                                                                                             // D0 D1 D2 D3
                                                                                                                                   /// ag   dwflags <format=hex>;    Digits: 0x 21 43 65 87
  {"ModelFlag 1"                       , ""      , 0xD0      , true    , TYPE_NIBBLE_LOW   , DEC    , model_flag       , 0      }, // 1st digit =      1: 1G_BOOST         2: 2G_BOOST       4: REV_BONNET    8: HANGING_BOOT
  {"ModelFlag 2"                       , ""      , 0xD0      , true    , TYPE_NIBBLE_HIGH  , DEC    , model_flag       , 1      }, // 2nd digit =      1: NO_DOORS           2: IS_VAN         4: IS_BUS        8: IS_LOW
  {"ModelFlag 3"                       , ""      , 0xD1      , true    , TYPE_NIBBLE_LOW   , DEC    , model_flag       , 2      }, // 3rd digit =       1: DBL_EXHAUST       2: TAILGATE_BOOT  4: NOSWING_BOOT  8: NONPLAYER_STABILISER
  {"ModelFlag 4"                       , ""      , 0xD1      , true    , TYPE_NIBBLE_HIGH  , DEC    , model_flag       , 3      }, // 4th digit =      1: NEUTRALHANDLING  2: HAS_NO_ROOF    4: IS_BIG        8: HALOGEN_LIGHTS
  {"ModelFlag 5"                       , ""      , 0xD2      , true    , TYPE_NIBBLE_LOW   , DEC    , model_flag       , 4      }, // 5th digit =      1: IS_BIKE         2: IS_HELI        4: IS_PLANE      8: IS_BOAT
  {"ModelFlag 6"                       , ""      , 0xD2      , true    , TYPE_NIBBLE_HIGH  , DEC    , model_flag       , 5      }, // 6th digit =      1: NO_EXHAUST      2: REARWHEEL_1ST  4: HANDBRAKE_TYRE8: SIT_IN_BOAT
  {"ModelFlag 7"                       , ""      , 0xD3      , true    , TYPE_NIBBLE_LOW   , DEC    , model_flag       , 6      }, // 7th digit =      1: FAT_REARW      2: NARROW_FRONTW  4: GOOD_INSAND
  {"ModelFlag 8"                       , ""      , 0xD3      , true    , TYPE_NIBBLE_HIGH  , DEC    , model_flag       , 7      }, // 8th digit =      1: FORCE_GRND_CLR


  {"fSeatOffsetDistance"               , ""      , 0xD4      , true    , TYPE_FLOAT       , 2      , 0                    , 0.01f    }, // aa
  {"nMonetaryValue"                    , " $"    , 0xD8      , true    , TYPE_INTEGER     , DEC    , 0                    , 1        }, // ac

  {"bFrontLights"                      , ""      , 0xDC      , true    , TYPE_BYTE        , 0      , vehicle_lights_front , 1        }, // ah (0 = long, 1 = small, 2 = big, 3 = tall)
  {"bRearLights"                       , ""      , 0xDD      , true    , TYPE_BYTE        , 0      , vehicle_lights_rear  , 1        }, // ai (0 = long, 1 = small, 2 = big, 3 = tall)

  ///** unused padding ***///

  {NULL,NULL,0,0,0,0,0,0}
};

const EditorItem vcs_handlingcfg_menu[] = {
  //name                              //postfix   //address   //edit_bool    //type  //precision  //*value              //steps
  {"fMass"                             , " Kg"    , 0xBC      , true    , TYPE_FLOAT   , 2      , 0                    , 1.00f    }, // B
  {"fTurnMass"                         , " Kg"    , 0xC0      , true    , TYPE_FLOAT   , 2      , 0                    , 1.00f    }, // C
  {"fTractionMultiplier"               , " x1.0"  , 0xC4      , true    , TYPE_FLOAT   , 2      , 0                    , 0.05f    }, // J - OK
  {"fCollisionDamageMultiplier"        , ""       , 0xC8      , true    , TYPE_FLOAT   , 2      , 0                    , 0.01f    }, // ab

  {"fDragMult"                         , ""      , 0x98      , true    , TYPE_FLOAT    , 2      , 0                    , 0.1f     }, // D

  {"CentreOfMass.x"                    , ""      , 0xA0      , true    , TYPE_FLOAT    , 2      , 0                    , 0.01f    }, // F - OK
  {"CentreOfMass.y"                    , ""      , 0xA4      , true    , TYPE_FLOAT    , 2      , 0                    , 0.01f    }, // G - OK
  {"CentreOfMass.z"                    , ""      , 0xA8      , true    , TYPE_FLOAT    , 2      , 0                    , 0.01f    }, // H - OK
//{"_f2C"                              , ""      , 0xAC      , true    , TYPE_FLOAT    , 2      , 0                    , 0.01f    }, // unused?

  {"nPercentSubmerged"                 , " %"    , 0xB0      , true    , TYPE_INTEGER  , DEC    , 0                    , 1        }, // I - OK
  {"(fMass * 0.8) / nPercentSubmerged" , ""      , 0xB4      , true    , TYPE_FLOAT    , 2      , 0                    , 0.01f    }, // OK
//{"?"                                 , ""      , 0xB8      , true    , TYPE_FLOAT    , 2      , 0                    , 0.01f    }, // OK

  {"TransmissionData.nDriveType"       , ""      , 0x5C      , true    , TYPE_BYTE     , 0      , vehicle_transtype    , 0x1      }, // Q - OK
  {"TransmissionData.nEngineType"      , ""      , 0x5D      , true    , TYPE_BYTE     , 0      , vehicle_enginetype   , 0x1      }, // R - OK
  {"TransmissionData.nNumberOfGears"   , ""      , 0x5E      , true    , TYPE_BYTE     , DEC    , 0                    , 1        }, // M - OK
//{"_f83"                              , ""      , 0x5F      , true    , TYPE_BYTE     , HEX    , 0                    , 0x1      }, // unused?

  {"fEngineAcceleration"               , ""      , 0x48      , true    , TYPE_FLOAT    , 3      , 0                    , 0.001f   }, // O - OK
  {"fEngineInertia"                    , ""      , 0x4C      , true    , TYPE_FLOAT    , 1      , 0                    , 0.5f     }, // P - OK
  {"fMaxVelocity"                      , ""      , 0x50      , true    , TYPE_FLOAT    , 3      , 0                    , 0.001f   }, // fMaxVelocity=fMaxVelocity*180.0

  {"fMaxVelocity/1.2"                  , ""      , 0x54      , true    , TYPE_FLOAT    , 3      , 0                    , 0.001f   },
  {"_f94"                              , ""      , 0x58      , true    , TYPE_FLOAT    , 2      , 0                    , 0.05f    }, // -0.05f for bikes else -0.2f
//{"_f98 speed?"                       , ""      , 0x5C      , true    , TYPE_FLOAT    , 2      , 0                    , 0.05f    }, // updated by game?? Is this the vehicles speed?
  {"fBrakeDeceleration"                , ""      , 0x60      , true    , TYPE_FLOAT    , 3      , 0                    , 0.001f   }, // S - fBrakeDeceleration=fBrakeDeceleration*2500; [0.1 to 10.0]   =????

  {"fBrakeBias"                        , ""      , 0x64      , true    , TYPE_FLOAT    , 2     , 0                     , 0.01f    }, // T - OK

  {"fSteeringLock"                     , ""      , 0x68      , true    , TYPE_FLOAT    , 1      , 0                    , 1.00f    }, // V - OK
  {"fTractionLoss"                     , ""      , 0x6C      , true    , TYPE_FLOAT    , 2      , 0                    , 0.01f    }, // K - OK
  {"fTractionBias"                     , ""      , 0x70      , true    , TYPE_FLOAT    , 2      , 0                    , 0.01f    }, // L - OK

  {"fSuspensionForceLevel"             , ""      , 0x74      , true    , TYPE_FLOAT    , 2      , 0                    , 0.01f    }, // a
  {"fSuspensionDampingLevel"           , ""      , 0x78      , true    , TYPE_FLOAT    , 2      , 0                    , 0.01f    }, // b

  {"fSuspensionUpperLimit"             , ""      , 0x7C      , true    , TYPE_FLOAT    , 2      , 0                    , 0.01f    }, // d
  {"fSuspensionLowerLimit"             , ""      , 0x80      , true    , TYPE_FLOAT    , 2      , 0                    , 0.01f    }, // e
  {"fSuspensionBias"                   , ""      , 0x84      , true    , TYPE_FLOAT    , 2      , 0                    , 0.01f    }, // f (suspension bias between front and rear)
  {"fSuspensionAntiDive"               , ""      , 0x88      , true    , TYPE_FLOAT    , 2      , 0                    , 0.05f    }, // g
                                                                                                                                     //     D0 D1 D2 D3
  {"fSeatOffsetDistance"               , ""      , 0x8C      , true    , TYPE_FLOAT    , 2      , 0                    , 0.01f    }, // aa
  {"nMonetaryValue"                    , " $"    , 0x90      , true    , TYPE_INTEGER  , DEC    , 0                    , 1        }, // ac

  {"bFrontLights"                      , ""      , 0x94      , true    , TYPE_BYTE     , 0      , vehicle_lights_front , 1        }, // ah (0 = long, 1 = small, 2 = big, 3 = tall)
  {"bRearLights"                       , ""      , 0x95      , true    , TYPE_BYTE     , 0      , vehicle_lights_rear  , 1        }, // ai (0 = long, 1 = small, 2 = big, 3 = tall)

  {"HandlingFlag 1"                    , ""      , 0xCC      , true    , TYPE_NIBBLE_LOW   , DEC    , handling_flag    , 0      }, //
  {"HandlingFlag 2"                    , ""      , 0xCC      , true    , TYPE_NIBBLE_HIGH  , DEC    , handling_flag    , 1      }, // NO_HANDBRAKE, STEER_REARWHEELS..
  {"HandlingFlag 3"                    , ""      , 0xCD      , true    , TYPE_NIBBLE_LOW   , DEC    , handling_flag    , 2      }, //
  {"HandlingFlag 4"                    , ""      , 0xCD      , true    , TYPE_NIBBLE_HIGH  , DEC    , handling_flag    , 3      }, //
  {"HandlingFlag 5"                    , ""      , 0xCE      , true    , TYPE_NIBBLE_LOW   , DEC    , handling_flag    , 4      }, //
  {"HandlingFlag 6"                    , ""      , 0xCE      , true    , TYPE_NIBBLE_HIGH  , DEC    , handling_flag    , 5      }, // GOOD_INSAND..
  {"HandlingFlag 7"                    , ""      , 0xCF      , true    , TYPE_NIBBLE_LOW   , DEC    , handling_flag    , 6      }, //
  {"HandlingFlag 8"                    , ""      , 0xCF      , true    , TYPE_NIBBLE_HIGH  , DEC    , handling_flag    , 7      }, //

  {"ModelFlag 1"                       , ""      , 0xD0      , true    , TYPE_NIBBLE_LOW   , DEC    , model_flag       , 0      }, //
  {"ModelFlag 2"                       , ""      , 0xD0      , true    , TYPE_NIBBLE_HIGH  , DEC    , model_flag       , 1      }, //
  {"ModelFlag 3"                       , ""      , 0xD1      , true    , TYPE_NIBBLE_LOW   , DEC    , model_flag       , 2      }, //
  {"ModelFlag 4"                       , ""      , 0xD1      , true    , TYPE_NIBBLE_HIGH  , DEC    , model_flag       , 3      }, //
  {"ModelFlag 5"                       , ""      , 0xD2      , true    , TYPE_NIBBLE_LOW   , DEC    , model_flag       , 4      }, //
  {"ModelFlag 6"                       , ""      , 0xD2      , true    , TYPE_NIBBLE_HIGH  , DEC    , model_flag       , 5      }, //
  {"ModelFlag 7"                       , ""      , 0xD3      , true    , TYPE_NIBBLE_LOW   , DEC    , model_flag       , 6      }, // 1: IS_BIKE      2: IS_HELI        4: IS_PLANE      8: IS_BOAT
  {"ModelFlag 8"                       , ""      , 0xD3      , true    , TYPE_NIBBLE_HIGH  , DEC    , model_flag       , 7      }, //

  {NULL,NULL,0,0,0,0,0,0}
};

/************************************
example modelflag LCS: "Idaho"
0x10200002 = 02 00 20 10
    ^              ^
   "6th digit"    "REARWHEEL_1ST"

0x 21 43 65 87
************************************/

static const u8str lcs_modelflags[] = {"1G_BOOST",        "2G_BOOST",      "REV_BONNET",     "HANGING_BOOT",
                                          "NO_DOORS",        "IS_VAN",        "IS_BUS",         "IS_LOW",
                                          "DBL_EXHAUST",     "TAILGATE_BOOT", "NOSWING_BOOT",   "NONPLAYER_STABILISER",
                                          "NEUTRALHANDLING", "HAS_NO_ROOF",   "IS_BIG",         "HALOGEN_LIGHTS",
                                          "IS_BIKE",         "IS_HELI",       "IS_PLANE",       "IS_BOAT",
                                          "NO_EXHAUST",      "REARWHEEL_1ST", "HANDBRAKE_TYRE", "SIT_IN_BOAT",
                                          "FAT_REARW",       "NARROW_FRONTW", "GOOD_INSAND",    "FLAG_7D",
                                          "FORCE_GRND_CLR",  "FLAG_8B",       "FLAG_8C",        "FLAG_8D" };

static const u8str vcs_modelflags[] = {"FLAG_1A",      "FLAG_1B",      "FLAG_1C",     "FLAG_1D",
                                          "FLAG_2A",      "FLAG_2B",      "FLAG_2C",     "FLAG_2D",
                                          "FLAG_3A",      "FLAG_3B",      "FLAG_3C",     "FLAG_3D",
                                          "FLAG_4A",      "FLAG_4B",      "FLAG_4C",     "FLAG_4D",
                                          "FLAG_5A",      "FLAG_5B",      "FLAG_5C",     "FLAG_5D",
                                          "FLAG_6A",      "FLAG_6B",      "FLAG_6C",     "FLAG_6D",
                                          "IS_BIKE",      "IS_HELI",      "IS_PLANE",    "IS_BOAT",
                                          "FLAG_8A",      "FLAG_8B",      "FLAG_8C",     "FLAG_8D" };

void *model_flag(MenuItemFuncCallInfo callInfo, uaddr baseAddress, uaddr address, EditorItemFuncArgs args) { // ".steps" is alienated here to identify the position as "arg"
  static u8char buffer[64];
  uint8 nibble = (args.customArg.uint32_ % 2 ? ReadNibble(address, 1) : ReadNibble(address, 0));

  if( callInfo.callType == FUNC_GET_STRING ) {
    buffer[0] = '\0';

    if( nibble == 0 ) { // 0000
      snprintf(buffer, sizeof(buffer), "NONE");
    }
    if( 0x1 & nibble ) { // 0001
      snprintf(buffer, sizeof(buffer), "%s (%u)", GameManager.game == GTA_LCS ? lcs_modelflags[(args.customArg.uint32_ * 4) + 0] : vcs_modelflags[(args.customArg.uint32_ * 4) + 0], nibble);
    }
    if( 0x2 & nibble ) { // 0010
      snprintf(buffer, sizeof(buffer), "%s (%u)", GameManager.game == GTA_LCS ? lcs_modelflags[(args.customArg.uint32_ * 4) + 1] : vcs_modelflags[(args.customArg.uint32_ * 4) + 1], nibble);
    }
    if( 0x4 & nibble ) { // 0100
      snprintf(buffer, sizeof(buffer), "%s (%u)", GameManager.game == GTA_LCS ? lcs_modelflags[(args.customArg.uint32_ * 4) + 2] : vcs_modelflags[(args.customArg.uint32_ * 4) + 2], nibble);
    }
    if( 0x8 & nibble ) { // 1000
      snprintf(buffer, sizeof(buffer), "%s (%u)", GameManager.game == GTA_LCS ? lcs_modelflags[(args.customArg.uint32_ * 4) + 3] : vcs_modelflags[(args.customArg.uint32_ * 4) + 3], nibble);
    }

    return (void *)buffer;
  }

  if( callInfo.callType == FUNC_READ_INPUT ) {
    if( Control.MenuDirectionalBeingHeld(INPUT_LEFT) && nibble > 0x0 ) // LEFT
      nibble--;

    if( Control.MenuDirectionalBeingHeld(INPUT_RIGHT) && nibble < 0xF ) // RIGHT
      nibble++;

    (args.customArg.uint32_ % 2 ? WriteNibble(address, nibble, 1) : WriteNibble(address, nibble, 0));
  }

  return NULL;
}

static const u8str vcs_handlingflags[] = { "FLAG_1A",      "FLAG_1B",          "FLAG_1C",   "FLAG_1D",
                                              "NO_HANDBRAKE", "STEER_REARWHEELS", "FLAG_2C",   "FLAG_2D",
                                              "FLAG_3A",      "NARROW_FRONTW",    "FLAG_3C",   "FLAG_3D",
                                              "FLAG_4A",      "FLAG_4B",          "FAT_REARW", "FLAG_4D",
                                              "FLAG_5A",      "FLAG_5B",          "FLAG_5C",   "FLAG_5D",
                                              "FLAG_6A",      "GOOD_INSAND",      "FLAG_6C",   "floating_car",
                                              "FLAG_7A",      "FLAG_7B",          "FLAG_7C",   "FLAG_7D",
                                              "FLAG_8A",      "FLAG_8B",          "FLAG_8C",   "FLAG_8D" };


void *handling_flag(MenuItemFuncCallInfo callInfo, uaddr baseAddress, uaddr address, EditorItemFuncArgs args) { // ".steps" is alienated here to identify the position as "arg"
  static u8char buffer[64];
  uint8 nibble = (args.customArg.uint32_ % 2 ? ReadNibble(address, 1) : ReadNibble(address, 0));

  if( callInfo.callType == FUNC_GET_STRING ) {
    buffer[0] = '\0';

    if( nibble == 0 ) { // 0000
      snprintf(buffer, sizeof(buffer), "NONE");
    }
    if( 0x1 & nibble ) { // 0001
      snprintf(buffer, sizeof(buffer), "%s (%u)", vcs_handlingflags[(args.customArg.uint32_ * 4) + 0], nibble);
    }
    if( 0x2 & nibble ) { // 0010
      snprintf(buffer, sizeof(buffer), "%s (%u)", vcs_handlingflags[(args.customArg.uint32_ * 4) + 1], nibble);
    }
    if( 0x4 & nibble ) { // 0100
      snprintf(buffer, sizeof(buffer), "%s (%u)", vcs_handlingflags[(args.customArg.uint32_ * 4) + 2], nibble);
    }
    if( 0x8 & nibble ) { // 1000
      snprintf(buffer, sizeof(buffer), "%s (%u)", vcs_handlingflags[(args.customArg.uint32_ * 4) + 3], nibble);
    }

    return (void *)buffer;
  }

  if( callInfo.callType == FUNC_READ_INPUT ) {
    if( Control.MenuDirectionalBeingHeld(INPUT_LEFT) && nibble > 0x0 ) // LEFT
      nibble--;

    if( Control.MenuDirectionalBeingHeld(INPUT_RIGHT) && nibble < 0xF ) // RIGHT
      nibble++;

    args.customArg.uint32_ % 2 ? WriteNibble(address, nibble, 1) : WriteNibble(address, nibble, 0);
  }

  return NULL;
}


void *vehicle_enginetype(MenuItemFuncCallInfo callInfo, uaddr baseAddress, uaddr address, EditorItemFuncArgs args) {
  static const u8str list_name[] = { "Diesel", "Electro", "Petrol"};
  const uint8 list_val[] = { 0x44, 0x45, 0x50 };
  static array_size list_size = ARRAY_SIZE(list_val);
  static short i = 0;
  static char buffer[16];
  uint8 current;

  switch( callInfo.callType ) {

    case FUNC_GET_STRING:
      current = Read(uint8, address);
      for( i = 0; i < list_size; i++ ) {
        if( current == list_val[i] ) break;
      }
      if( i == list_size && current != list_val[i-1]) {
        i = -1; // error - not found in list
        // else unknown -> output id
        snprintf(buffer, sizeof(buffer), "0x%X", current);
        return (void *)buffer;
      }
      return (void *)list_name[i];

    case FUNC_READ_INPUT:
      if( Control.MenuDirectionalBeingHeld(INPUT_LEFT) && i > 0 ) { // LEFT
        i--;
      } else if( Control.MenuDirectionalBeingHeld(INPUT_RIGHT) && i < list_size-1 ) { // RIGHT
        i++;
      }
      if(i >= 0)
        Write(uint8, address, list_val[i]);
      break;

    default:
      break;
  }
  return NULL;
}

void *vehicle_lights_front(MenuItemFuncCallInfo callInfo, uaddr baseAddress, uaddr address, EditorItemFuncArgs args) {
  static const u8str list_name[] = { "Long", "Small", "Big", "Tall"};
  const uint8 list_val[] = { 0x00, 0x01, 0x02, 0x03 }; // 0 = long, 1 = small, 2 = big, 3 = tall
  static array_size list_size = ARRAY_SIZE(list_val);
  static short i = 0;
  static char buffer[16];
  uint8 current;

  switch( callInfo.callType ) {

    case FUNC_GET_STRING:
      current = Read(uint8, address);
      for( i = 0; i < list_size; i++ ) {
        if( current == list_val[i] ) break;
      }
      if( i == list_size && current != list_val[i-1]) {
        i = -1; // error - not found in list
        // else unknown -> output id
        snprintf(buffer, sizeof(buffer), "0x%X", current);
        return (void *)buffer;
      }
      return (void *)list_name[i];

    case FUNC_READ_INPUT:
      if( Control.MenuDirectionalBeingHeld(INPUT_LEFT) && i > 0 ) { // LEFT
        i--;
      } else if( Control.MenuDirectionalBeingHeld(INPUT_RIGHT) && i < list_size-1 ) { // RIGHT
        i++;
      }
      if(i >= 0)
        Write(uint8, address, list_val[i]);
      break;

    default:
      break;
  }
  return NULL;
}

void *vehicle_lights_rear(MenuItemFuncCallInfo callInfo, uaddr baseAddress, uaddr address, EditorItemFuncArgs args ) {
  static const u8str list_name[] = { "Long", "Small", "Big", "Tall"};
  const uint8 list_val[] = { 0x00, 0x01, 0x02, 0x03 }; // 0 = long, 1 = small, 2 = big, 3 = tall
  static array_size list_size = ARRAY_SIZE(list_val);
  static short i = 0;
  static char buffer[16];
  uint8 current;

  switch( callInfo.callType ) {

    case FUNC_GET_STRING:
      current = Read(uint8, address);
      for( i = 0; i < list_size; i++ ) {
        if( current == list_val[i] ) break;
      }
      if( i == list_size && current != list_val[i-1]) {
        i = -1; // error - not found in list
        // else unknown -> output id
        snprintf(buffer, sizeof(buffer), "0x%X", current);
        return (void *)buffer;
      }
      return (void *)list_name[i];

    case FUNC_READ_INPUT:
      if( Control.MenuDirectionalBeingHeld(INPUT_LEFT) && i > 0 ) { // LEFT
        i--;
      } else if( Control.MenuDirectionalBeingHeld(INPUT_RIGHT) && i < list_size-1 ) { // RIGHT
        i++;
      }
      if(i >= 0)
        Write(uint8, address, list_val[i]);
      break;

    default:
      break;
  }
  return NULL;
}

void *vehicle_transtype(MenuItemFuncCallInfo callInfo, uaddr baseAddress, uaddr address, EditorItemFuncArgs args ) {
  static const u8str list_name[] = { "Rear", "Front", "4-Wheel"};
  const uint8 list_val[] = { 0x52, 0x46, 0x34 };
  static array_size list_size = ARRAY_SIZE(list_val);
  static short i = 0;
  static char buffer[16];
  uint8 current;

  switch( callInfo.callType ) {
    case FUNC_GET_STRING:
      current = Read(uint8, address);
      for( i = 0; i < list_size; i++ ) {
        if( current == list_val[i] ) break;
      }
      if( i == list_size && current != list_val[i-1]) {
        i = -1; // error - not found in list
        // else unknown -> output id
        snprintf(buffer, sizeof(buffer), "0x%X", current);
        return (void *)buffer;
      }
      return (void *)list_name[i];

    case FUNC_READ_INPUT:
      if( Control.MenuDirectionalBeingHeld(INPUT_LEFT) && i > 0 ) { // LEFT
        i--;
      } else if( Control.MenuDirectionalBeingHeld(INPUT_RIGHT) && i < list_size-1) { // RIGHT
        i++;
      }
      if(i >= 0)
        Write(uint8, address, list_val[i]);
      break;

    default:
      break;
  }
  return NULL;
}



const EditorItem lcs_vehiclespawns_menu[] = {
  //name                        //postfix    //address   //edit_bool  //type      //precision  //*value      //steps    //min    //max
  {"Identifier"                     , ""      , 0x00      , true    , TYPE_INTEGER  , DEC    , 0            , 1      /*, 0x82      , 0xD8  */   },

  {"World Coord X"                  , ""      , 0x04      , true    , TYPE_FLOAT    , 2      , 0            , 0.1f   },
  {"World Coord Y"                  , ""      , 0x08      , true    , TYPE_FLOAT    , 2      , 0            , 0.1f   },
  {"World Coord Z"                  , ""      , 0x0C      , true    , TYPE_FLOAT    , 2      , 0            , 0.1f   },

  {"Rotation"                       , ""      , 0x10      , true    , TYPE_FLOAT    , 2      , 0            , 1.0f   },

  {"Primary Color"                  , ""      , 0x14      , true    , TYPE_SHORT    , DEC    , 0            , 0x1    }, // -1 for random
  {"Secondary Color"                , ""      , 0x16      , true    , TYPE_SHORT    , DEC    , 0            , 0x1    }, // -1 for random

  {"force_spawn"                    , ""      , 0x18      , true    , TYPE_BOOL     , 0      , 0            , 0      },
  {"alarm"                          , ""      , 0x19      , true    , TYPE_BYTE     , DEC    , 0            , 0x1    },
  {"door_lock"                      , ""      , 0x1A      , true    , TYPE_SHORT    , DEC    , 0            , 0x1    },
  {"min_delay ?"                    , ""      , 0x1C      , true    , TYPE_SHORT    , DEC    , 0            , 0x1    },
  {"max_delay ? *1000 ?"            , ""      , 0x1E      , true    , TYPE_SHORT    , DEC    , 0            , 0x1    },

  {"gametime + delay (after spawn)" , ""      , 0x20      , true    , TYPE_INTEGER  , DEC    , 0            , 1      }, // when gametime >= value then new vehicle can spawn
  {"?"                              , ""      , 0x24      , true    , TYPE_SHORT    , DEC    , 0            , 1      },
  {"?"                              , ""      , 0x26      , true    , TYPE_SHORT    , DEC    , 0            , 1      },

  {"bool (can spawn when -1)"       , ""      , 0x28      , true    , TYPE_SHORT    , DEC    , 0            , 1      }, // -1 to allow spawn (inside time window which is different for slots)
  {"bool (cannot spawn when 1)"     , ""      , 0x2A      , true    , TYPE_BYTE     , DEC    , 0            , 1      }, // 0 to allow spawn (enough time since last spawn passed and nothing blocking in world)

  // TODO: spawn in specific time period only? how handled???

  {NULL,NULL,0,0,0,0,0,0}
};

const EditorItem vcs_vehiclespawns_menu[] = {
  //name                          //postfix    //address     //edit_bool  //type   //precision  //*value   //steps    //min    //max
  {"Identifier"                     , ""      , 0x00      , true    , TYPE_INTEGER  , DEC    , 0            , 1      },
  {"World Coord X"                  , ""      , 0x04      , true    , TYPE_FLOAT    , 2      , 0            , 0.1    },
  {"World Coord Y"                  , ""      , 0x08      , true    , TYPE_FLOAT    , 2      , 0            , 0.1    },
  {"World Coord Z"                  , ""      , 0x0C      , true    , TYPE_FLOAT    , 2      , 0            , 0.1    },

  {"Rotation"                       , ""      , 0x10      , true    , TYPE_FLOAT    , 2      , 0            , 1.0f   },

  {"color ?"                        , ""      , 0x14      , true    , TYPE_INTEGER  , HEX    , 0            , 1      },
  {"color ?"                        , ""      , 0x18      , true    , TYPE_INTEGER  , HEX    , 0            , 1      },

  {"force_spawn"                    , ""      , 0x1C      , true    , TYPE_BOOL     , 0      , 0            , 0      },
  {"alarm"                          , ""      , 0x1D      , true    , TYPE_BYTE     , DEC    , 0            , 0x1    },
  {"door_lock"                      , ""      , 0x1E      , true    , TYPE_SHORT    , DEC    , 0            , 0x1    },

  {"gametime + delay (after spawn)" , ""      , 0x20      , true    , TYPE_INTEGER  , DEC    , 0            , 1      }, // when gametime >= value then new vehicle can spawn

  {"bool (can spawn when -1)"       , ""      , 0x2C      , true    , TYPE_SHORT    , DEC    , 0            , 1      }, // -1 to allow spawn
  {"bool (cannot spawn when 1)"     , ""      , 0x2E      , true    , TYPE_BYTE     , DEC    , 0            , 1      }, // 0 to allow spawn (enough time since last spawn passed and nothing blocking in world)

  /// TODO:

  {NULL,NULL,0,0,0,0,0,0}
};


const EditorItem lcs_colsdat_menu[] = {
  //name                    //postfix    //address    //edit_bool //type        //precision  //*value     //steps    //min    //max
  {"Red value"              , "/255"    , 0x00      , true    , TYPE_BYTE      , DEC    , 0            , 0x1    },
  {"Green value"            , "/255"    , 0x01      , true    , TYPE_BYTE      , DEC    , 0            , 0x1    },
  {"Blue value"             , "/255"    , 0x02      , true    , TYPE_BYTE      , DEC    , 0            , 0x1    },
  {"Alpha value"            , "/255"    , 0x03      , true    , TYPE_BYTE      , DEC    , 0            , 0x1    },
  {NULL,NULL,0,0,0,0,0,0}
};
const EditorItem vcs_colsdat_menu[] = {
  //name                    //postfix    //address    //edit_bool //type        //precision  //*value      //steps    //min    //max
  {"Red value"              , "/255"    , 0x00      , true    , TYPE_BYTE      , DEC    , 0            , 0x1    },
  {"Green value"            , "/255"    , 0x01      , true    , TYPE_BYTE      , DEC    , 0            , 0x1    },
  {"Blue value"             , "/255"    , 0x02      , true    , TYPE_BYTE      , DEC    , 0            , 0x1    },
  {NULL,NULL,0,0,0,0,0,0}
};

const EditorItem lcs_ipl_menu[] = { // TODO: rotation : https://gtamods.com/wiki/Game.dtz#Generating_IPL_in_text_format
  //name                  //postfix       //address     //edit_bool  //type     //precision  //*value      //steps    //min    //max
  {"World Coord X"          , ""        , 0x30       , true    , TYPE_FLOAT    , 2      , 0            , 0.1f    },
  {"World Coord Y"          , ""        , 0x34       , true    , TYPE_FLOAT    , 2      , 0            , 0.1f    },
  {"World Coord Z"          , ""        , 0x38       , true    , TYPE_FLOAT    , 2      , 0            , 0.1f    },

  {"Identifier"             , ""        , 0x58       , true    , TYPE_SHORT    , DEC    , 0            , 1       },

  // TODO:

  {NULL,NULL,0,0,0,0,0,0}
};


const EditorItem lcs_ide_menu[] = {
  //name                                 //postfix   //address  //edit_bool  //type        //precision  //*value    //steps
  {"Name (CRC32 hashed)"                   , ""      , 0x08      , true    , TYPE_INTEGER   , HEX    , 0            , 1      },
  {"Type"                                  , ""      , 0x10      , true    , TYPE_BYTE      , DEC    , 0            , 1      },
  {"Number of 2dfx"                        , ""      , 0x11      , true    , TYPE_BYTE      , DEC    , 0            , 1      },
  {"Collision in DTZ"                      , ""      , 0x12      , true    , TYPE_BOOL      , 0      , 0            , 1      },
  {"Offset to Collision"                   , ""      , 0x14      , true    , TYPE_INTEGER   , HEX    , 0            , 1      },
  {"2dfx ID"                               , ""      , 0x18      , true    , TYPE_SHORT     , DEC    , 0            , 1      },
  {"Object.DAT ID"                         , ""      , 0x1A      , true    , TYPE_SHORT     , DEC    , 0            , 1      },
  {"?"                                     , ""      , 0x1C      , true    , TYPE_SHORT     , DEC    , 0            , 1      },
  {"Texture ID"                            , ""      , 0x1E      , true    , TYPE_SHORT     , DEC    , 0            , 1      },
  {"Type (CRC32 hashed)"                   , ""      , 0x20      , true    , TYPE_INTEGER   , HEX    , 0            , 1      },
  {"Offset to model in .DTZ"               , ""      , 0x24      , true    , TYPE_INTEGER   , HEX    , 0            , 1      },
  {NULL,NULL,0,0,0,0,0,0}
};
const EditorItem lcs_ide_obj_menu[] = {  /// 1 - obj
  {"Drawdistance 1"                        , ""      , 0x28      , true    , TYPE_FLOAT    , 2      , 0            , 1.0f    },
  {"Drawdistance 2"                        , ""      , 0x2C      , true    , TYPE_FLOAT    , 2      , 0            , 1.0f    },
  {"Drawdistance 3 / (Disap-dist. if LOD)" , ""      , 0x30      , true    , TYPE_FLOAT    , 2      , 0            , 1.0f    },
  {"Mesh Count"                            , ""      , 0x34      , true    , TYPE_BYTE     , DEC    , 0            , 1       },
  {"?"                                     , ""      , 0x35      , true    , TYPE_BYTE     , DEC    , 0            , 1       },
  {"flags ?"                               , ""      , 0x36      , true    , TYPE_BYTE     , HEX    , 0            , 1       },
  {"flags ?"                               , ""      , 0x37      , true    , TYPE_BYTE     , HEX    , 0            , 1       },
  {"Offset to orig. IDE object (if LOD)"   , ""      , 0x38      , true    , TYPE_INTEGER  , HEX    , 0            , 1       },
  {NULL,NULL,0,0,0,0,0,0}
};

const EditorItem lcs_ide_tobj_menu[] = {  /// 3 - tobj
  {"Drawdistance 1"                        , ""      , 0x28      , true    , TYPE_FLOAT    , 2      , 0            , 1.0f    },
  {"Drawdistance 2"                        , ""      , 0x2C      , true    , TYPE_FLOAT    , 2      , 0            , 1.0f    },
  {"Drawdistance 3 / (Disap-dist. if LOD)" , ""      , 0x30      , true    , TYPE_FLOAT    , 2      , 0            , 1.0f    },
  {"Mesh Count"                            , ""      , 0x34      , true    , TYPE_BYTE     , DEC    , 0            , 1       },
  {"?"                                     , ""      , 0x35      , true    , TYPE_BYTE     , DEC    , 0            , 1       },
  {"flags ?"                               , ""      , 0x36      , true    , TYPE_BYTE     , HEX    , 0            , 1       },
  {"flags ?"                               , ""      , 0x37      , true    , TYPE_BYTE     , HEX    , 0            , 1       },
  {"Offset to orig. IDE object (if LOD)"   , ""      , 0x38      , true    , TYPE_INTEGER  , HEX    , 0            , 1       },
  {"Time On"                               , ""      , 0x3C      , true    , TYPE_INTEGER  , DEC    , 0            , 1       },
  {"Time Off"                              , ""      , 0x40      , true    , TYPE_INTEGER  , DEC    , 0            , 1       },
  {NULL,NULL,0,0,0,0,0,0}
};

const EditorItem lcs_ide_weap_menu[] = {  /// 4 - weap
  {"Drawdistance 1"                        , ""      , 0x28      , true    , TYPE_FLOAT    , 2      , 0            , 1.0f    },
  {"Drawdistance 2"                        , ""      , 0x2C      , true    , TYPE_FLOAT    , 2      , 0            , 1.0f    },
  {"Drawdistance 3 / (Disap-dist. if LOD)" , ""      , 0x30      , true    , TYPE_FLOAT    , 2      , 0            , 1.0f    },
  {"Mesh Count"                            , ""      , 0x34      , true    , TYPE_BYTE     , DEC    , 0            , 1       },
  {"?"                                     , ""      , 0x35      , true    , TYPE_BYTE     , DEC    , 0            , 1       },
  {"flags ?"                               , ""      , 0x36      , true    , TYPE_BYTE     , HEX    , 0            , 1       },
  {"flags ?"                               , ""      , 0x37      , true    , TYPE_BYTE     , HEX    , 0            , 1       },
  {"Weapon.DAT ID"                         , ""      , 0x38      , true    , TYPE_INTEGER  , DEC    , 0            , 1       },
  {"Animation ID"                          , ""      , 0x3C      , true    , TYPE_INTEGER  , DEC    , 0            , 1       },
  {NULL,NULL,0,0,0,0,0,0}
};

const EditorItem lcs_ide_hier_menu[] = {  /// 5 - hier
  // unused
  {NULL,NULL,0,0,0,0,0,0}
};

const EditorItem lcs_ide_cars_menu[] = {  /// 6 - cars
  {"Primary Color"                        , ""      , 0x2C      , true    , TYPE_BYTE     , DEC    , 0            , 1      },
  {"Secondary Color"                      , ""      , 0x2D      , true    , TYPE_BYTE     , DEC    , 0            , 1      },

  {"GXT name"                             , ""      , 0x2E      , true    , TYPE_STRING   , 8      , 0            , 0      },
  {"Vehicle Type"                         , ""      , 0x38      , true    , TYPE_INTEGER  , DEC    , 0            , 1      /*, 0      , 6   */      }, // 0 = Car / Heli, 1 = Boat, 2 = train, 3 = toyheli(s), 4 = deaddodo / aeroplane, 5 = Bike, 6 = Ferry

  {"Wheel Scale"                          , ""      , 0x3C      , true    , TYPE_FLOAT    , 2      , 0            , 0.01f  ,  },
  {"Wheel ID (IDE)"                       , ""      , 0x40      , true    , TYPE_SHORT    , DEC    , 0            , 1      /*, 237    , 256  */     }, // IDE

  {"Handling ID"                          , ""      , 0x42      , true    , TYPE_BYTE     , DEC    , 0            , 1      },
  {"Number of Doors"                      , ""      , 0x44      , true    , TYPE_BYTE     , DEC    , 0            , 1      },

  {"Headlights spacing"                   , ""      , 0x50      , true    , TYPE_FLOAT    , 2      , 0            , 1.0f   },
  {"Headlights position y"                , ""      , 0x54      , true    , TYPE_FLOAT    , 2      , 0            , 1.0f   },
  {"Headlights position z"                , ""      , 0x58      , true    , TYPE_FLOAT    , 2      , 0            , 1.0f   },
  {"Rearlights spacing"                   , ""      , 0x60      , true    , TYPE_FLOAT    , 2      , 0            , 1.0f   },
  {"Rearlights position y"                , ""      , 0x64      , true    , TYPE_FLOAT    , 2      , 0            , 1.0f   },
  {"Rearlights position z"                , ""      , 0x68      , true    , TYPE_FLOAT    , 2      , 0            , 1.0f   },
  {"Frontseats position x"                , ""      , 0x70      , true    , TYPE_FLOAT    , 2      , 0            , 1.0f   },
  {"Frontseats position y"                , ""      , 0x74      , true    , TYPE_FLOAT    , 2      , 0            , 1.0f   },
  {"Frontseats position z"                , ""      , 0x78      , true    , TYPE_FLOAT    , 2      , 0            , 1.0f   },
  {"Backseats position x"                 , ""      , 0x80      , true    , TYPE_FLOAT    , 2      , 0            , 1.0f   },
  {"Backseats position y"                 , ""      , 0x84      , true    , TYPE_FLOAT    , 2      , 0            , 1.0f   },
  {"Backseats position z"                 , ""      , 0x88      , true    , TYPE_FLOAT    , 2      , 0            , 1.0f   },

  {"?"                                    , ""      , 0xA4      , true    , TYPE_FLOAT    , 2      , 0            , 1.0f   },
  {"?"                                    , ""      , 0x184     , true    , TYPE_FLOAT    , 2      , 0            , 1.0f   },
  {NULL,NULL,0,0,0,0,0,0}
};

const EditorItem lcs_ide_ped_menu[] = {  /// 7 - ped
  {"?"                                    , ""      , 0x2C      , true    , TYPE_INTEGER  , DEC    , 0            , 1      },
  {"Threat (ped.dat)"                     , ""      , 0x30      , true    , TYPE_INTEGER  , DEC    , 0            , 1      },
  {"Behaviour (pedstat.dat)"              , ""      , 0x34      , true    , TYPE_INTEGER  , 0      , pedstatname  , 0      },
  {"?"                                    , ""      , 0x38      , true    , TYPE_INTEGER  , HEX    , 0            , 1      },
  {"Offset to ?"                          , ""      , 0x3C      , true    , TYPE_INTEGER  , HEX    , 0            , 1      },
  {"RadioA"                               , ""      , 0x40      , true    , TYPE_BYTE     , 0      , radiostation , 0      },
  {"RadioB"                               , ""      , 0x41      , true    , TYPE_BYTE     , 0      , radiostation , 0      },
  {NULL,NULL,0,0,0,0,0,0}
};

const EditorItem vcs_ide_menu[] = {
  //name                               //postfix    //address  //edit_bool  //type        //precision  //*value  //steps
  {"Name (CRC32 hashed)"                  , ""      , 0x08      , true    , TYPE_INTEGER  , HEX    , 0            , 1      },
  {"Type"                                 , ""      , 0x10      , true    , TYPE_BYTE     , DEC    , 0            , 1      },
  {"Number of 2dfx"                       , ""      , 0x11      , true    , TYPE_BYTE     , DEC    , 0            , 1      },
  {"Collision in DTZ"                     , ""      , 0x12      , true    , TYPE_BOOL     , 0      , 0            , 1      },
  {"Offset to Collision"                  , ""      , 0x14      , true    , TYPE_INTEGER  , HEX    , 0            , 1      },
  {"2dfx ID"                              , ""      , 0x18      , true    , TYPE_SHORT    , DEC    , 0            , 1      },
  {"Object.DAT ID"                        , ""      , 0x1A      , true    , TYPE_SHORT    , DEC    , 0            , 1      },
  {"Texture ID"                           , ""      , 0x1E      , true    , TYPE_SHORT    , DEC    , 0            , 1      },
  {"?"                                    , ""      , 0x20      , true    , TYPE_SHORT    , DEC    , 0            , 1      },
  {"Type (CRC32 hashed)"                  , ""      , 0x24      , true    , TYPE_INTEGER  , HEX    , 0            , 1      },
  {"Offset to model in .DTZ"              , ""      , 0x28      , true    , TYPE_INTEGER  , HEX    , 0            , 1      },
  {NULL,NULL,0,0,0,0,0,0}
};

const EditorItem vcs_ide_obj_menu[] = {
  {"Drawdistance 1"                       , ""      , 0x2C      , true    , TYPE_FLOAT    , 2      , 0            , 1.0f   },
  {"Drawdistance 2"                       , ""      , 0x30      , true    , TYPE_FLOAT    , 2      , 0            , 1.0f   },
  {"Drawdistance 3 / (Disap-dist. if LOD)", ""      , 0x34      , true    , TYPE_FLOAT    , 2      , 0            , 1.0f   },
  {"Mesh Count"                           , ""      , 0x38      , true    , TYPE_BYTE     , DEC    , 0            , 1      },
  {"?"                                    , ""      , 0x39      , true    , TYPE_BYTE     , DEC    , 0            , 1      },
  {"flags ?"                              , ""      , 0x3A      , true    , TYPE_BYTE     , HEX    , 0            , 1      },
  {"flags ?"                              , ""      , 0x3B      , true    , TYPE_BYTE     , HEX    , 0            , 1      },
  {"Offset to orig. IDE object (if LOD)"  , ""      , 0x3C      , true    , TYPE_INTEGER  , HEX    , 0            , 1      },
  {NULL,NULL,0,0,0,0,0,0}
};

const EditorItem vcs_ide_tobj_menu[] = {
  {"Drawdistance 1"                       , ""      , 0x2C      , true    , TYPE_FLOAT    , 2      , 0            , 1.0f   },
  {"Drawdistance 2"                       , ""      , 0x30      , true    , TYPE_FLOAT    , 2      , 0            , 1.0f   },
  {"Drawdistance 3 / (Disap-dist. if LOD)", ""      , 0x34      , true    , TYPE_FLOAT    , 2      , 0            , 1.0f   },
  {"Mesh Count"                           , ""      , 0x38      , true    , TYPE_BYTE     , DEC    , 0            , 1      },
  {"?"                                    , ""      , 0x39      , true    , TYPE_BYTE     , DEC    , 0            , 1      },
  {"flags ?"                              , ""      , 0x3A      , true    , TYPE_BYTE     , HEX    , 0            , 1      },
  {"flags ?"                              , ""      , 0x3B      , true    , TYPE_BYTE     , HEX    , 0            , 1      },
  {"Offset to orig. IDE object (if LOD)"  , ""      , 0x3C      , true    , TYPE_INTEGER  , HEX    , 0            , 1      },
  {"Time On"                              , ""      , 0x40      , true    , TYPE_INTEGER  , DEC    , 0            , 1      },
  {"Time Off"                             , ""      , 0x44      , true    , TYPE_INTEGER  , DEC    , 0            , 1      },
  {NULL,NULL,0,0,0,0,0,0}
};

const EditorItem vcs_ide_weap_menu[] = {
  {"Drawdistance 1"                       , ""      , 0x2C      , true    , TYPE_FLOAT    , 2      , 0            , 1.0f   },
  {"Drawdistance 2"                       , ""      , 0x30      , true    , TYPE_FLOAT    , 2      , 0            , 1.0f   },
  {"Drawdistance 3 / (Disap-dist. if LOD)", ""      , 0x34      , true    , TYPE_FLOAT    , 2      , 0            , 1.0f   },
  {"?"                                    , ""      , 0x38      , true    , TYPE_INTEGER  , DEC    , 0            , 1      },
  {"Weapon.DAT ID"                        , ""      , 0x3C      , true    , TYPE_INTEGER  , DEC    , 0            , 1      },
  {"?"                                    , ""      , 0x40      , true    , TYPE_INTEGER  , DEC    , 0            , 1      },

  {NULL,NULL,0,0,0,0,0,0}
};

const EditorItem vcs_ide_hier_menu[] = {
//{"Unknown"                 , ""      , 0x34      , true    , TYPE_INTEGER    , DEC    , 0            , 1      , INT_MIN  , INT_MAX   },
  {NULL,NULL,0,0,0,0,0,0}
};

const EditorItem vcs_ide_cars_menu[] = {
  {"Collision Model Pointer"  , ""           , 0x14      , false   , TYPE_INTEGER  , HEX    , 0            , 1      },
/*{"Colouring R"              , " of 255"    , 0x30      , true    , TYPE_BYTE     , DEC    , 0            , 1      },
  {"Colouring G"              , " of 255"    , 0x31      , true    , TYPE_BYTE     , DEC    , 0            , 1      },
  {"Colouring B"              , " of 255"    , 0x32      , true    , TYPE_BYTE     , DEC    , 0            , 1      },
  {"Colouring Alpha"          , " of 255"    , 0x33      , true    , TYPE_BYTE     , DEC    , 0            , 1      },

  {"Colouring R"              , " of 255"    , 0x34      , true    , TYPE_BYTE     , DEC    , 0            , 1      },
  {"Colouring G"              , " of 255"    , 0x35      , true    , TYPE_BYTE     , DEC    , 0            , 1      },
  {"Colouring B"              , " of 255"    , 0x36      , true    , TYPE_BYTE     , DEC    , 0            , 1      },
  {"Colouring Alpha"          , " of 255"    , 0x37      , true    , TYPE_BYTE     , DEC    , 0            , 1      },*/

  {"?"                        , ""           , 0x50      , true    , TYPE_FLOAT    , 2      , 0            , 1.0f   },
  {"Vehicle Type"             , ""           , 0x54      , true    , TYPE_INTEGER  , DEC    , 0            , 1      }, // 0 = Car / Heli, 1 = Boat, 2 = train, 3 = toyheli(s), 4 = deaddodo / aeroplane, 5 = Bike, 6 = Ferry

  {"Wheel Scale"              , ""           , 0x58      , true    , TYPE_FLOAT    , 2      , 0            , 0.01f  },
  {"rear height ?"            , ""           , 0x5C      , true    , TYPE_FLOAT    , 2      , 0            , 0.01f  },
  {"?"                        , ""           , 0x60      , true    , TYPE_FLOAT    , 2      , 0            , 0.01f  },
  {"?"                        , ""           , 0x64      , true    , TYPE_FLOAT    , 2      , 0            , 0.01f  },
  {"?"                        , ""           , 0x68      , true    , TYPE_FLOAT    , 2      , 0            , 0.01f  },

  {"?"                        , ""           , 0x154     , true    , TYPE_FLOAT    , 2      , 0            , 1.0f   },

  {"Name"                     , ""           , 0x158     , true    , TYPE_STRING   , 8      , 0            , 0      },

  {"Color ?"                  , ""           , 0x162     , true    , TYPE_BYTE     , DEC    , 0            , 1      },

//{"?"                        , ""           , 0x168     , true    , TYPE_INTEGER  , DEC    , 0            , 1      },

  {"Decal ?"                  , ""           , 0x277     , true    , TYPE_BYTE     , DEC    , 0            , 1      },

  {NULL,NULL,0,0,0,0,0,0}
};

const EditorItem vcs_ide_ped_menu[] = {
  {"?"                        , ""           , 0x30      , true    , TYPE_INTEGER   , DEC   , 0            , 1      },
  {"Threat (ped.dat)"         , ""           , 0x34      , true    , TYPE_INTEGER   , DEC   , 0            , 1      },
  {"Behaviour (pedstat.dat)"  , ""           , 0x38      , true    , TYPE_INTEGER   , 0     , pedstatname  , 0      },
  {"?"                        , ""           , 0xB8      , true    , TYPE_INTEGER   , DEC   , 0            , 1      },
  {"?"                        , ""           , 0xC8      , true    , TYPE_INTEGER   , DEC   , 0            , 1      },
  {"Name"                     , ""           , 0xE4      , true    , TYPE_STRING    , 8     , 0            , 0      },
  {NULL,NULL,0,0,0,0,0,0}
};


const EditorItem lcs_particlecfg_menu[] = {
  //name                  //postfix    //address     //edit_bool  //type        //precision  //*value         //steps    //min    //max
  {"Particle Type Name"                   , ""        , 0x04      , true    , TYPE_STRING    , 20    , 0            , 0      }, // A

  {"Render Colouring R"                   , "/255"    , 0x70      , true    , TYPE_BYTE      , DEC   , 0            , 1      }, // B
  {"Render Colouring G"                   , "/255"    , 0x71      , true    , TYPE_BYTE      , DEC   , 0            , 1      }, // C
  {"Render Colouring B"                   , "/255"    , 0x72      , true    , TYPE_BYTE      , DEC   , 0            , 1      }, // D
  {"Initial Color Variation"              , ""        , 0x74      , true    , TYPE_BYTE      , DEC   , 0            , 1      }, // CV (for r,g,b only, in %) (0-100);

  {"0x18 ?"                               , ""        , 0x18      , true    , TYPE_FLOAT    , 2      , 0            , 1.00f  }, //

  {"Default Initial Radius"               , ""        , 0x1C      , true    , TYPE_FLOAT    , 4      , 0            , 0.001f }, // E
  {"Expansion Rate"                       , ""        , 0x20      , true    , TYPE_FLOAT    , 4      , 0            , 0.001f }, // F

  ///Color "Fade-to-Black" options:
  {"Initial Intensity (0-255)"            , "/255"    , 0x36      , true    , TYPE_SHORT    , DEC    , 0            , 1      }, // G
  {"Fade Time"                            , ""        , 0x34      , true    , TYPE_SHORT    , DEC    , 0            , 1      }, // H
  {"Fade Amount (-255 to 255)"            , ""        , 0x38      , true    , TYPE_SHORT    , DEC    , 0            , 1      }, // I

  ///"Fade Alpha" options:
  {"Initial Intensity (alpha)"            , "/255"    , 0x3A      , true    , TYPE_SHORT    , DEC    , 0            , 1      }, // GA
  {"Fade Time (alpha)"                    , ""        , 0x3C      , true    , TYPE_SHORT    , DEC    , 0            , 1      }, // HA
  {"Fade Amount (alpha)"                  , ""        , 0x3E      , true    , TYPE_SHORT    , DEC    , 0            , 1      }, // IA

  ///"Z Rotation" options:
  {"Initial Angle (0-1023)"               , ""        , 0x24      , true    , TYPE_SHORT    , DEC    , 0            , 1      }, // GZA
  {"Change Time"                          , ""        , 0x28      , true    , TYPE_SHORT    , DEC    , 0            , 1      }, // HZA
  {"Angle Change Amount"                  , ""        , 0x26      , true    , TYPE_SHORT    , DEC    , 0            , 1      }, // IZA
  {"Initial Z Radius"                     , ""        , 0x2C      , true    , TYPE_FLOAT    , 4      , 0            , 0.001f }, // GZR
  {"Change Time"                          , ""        , 0x2A      , true    , TYPE_SHORT    , DEC    , 0            , 1      }, // HZR
  {"Z Radius Change Amount"               , ""        , 0x30      , true    , TYPE_FLOAT    , 4      , 0            , 0.001f }, // IZR


  {"Animation Speed"                      , ""       , 0x42      , true    , TYPE_SHORT    , DEC    , 0            , 1       }, // J
  {"Start Animation Frame"                , ""       , 0x40      , true    , TYPE_BYTE     , DEC    , 0            , 1       }, // K
  {"Final Animation Frame"                , ""       , 0x41      , true    , TYPE_BYTE     , DEC    , 0            , 1       }, // L
  {"Rotation Speed (0: None,i-deg/frame)" , ""       , 0x44      , true    , TYPE_INTEGER  , DEC    , 0            , 1       }, // M
  {"Gravitational Acceleration"           , ""       , 0x48      , true    , TYPE_FLOAT    , 4      , 0            , 0.001f  }, // N

  {"Drag/Friction Decceleration"          , ""       , 0x4C      , true    , TYPE_INTEGER  , DEC    , 0            , 1       }, // O
  {"Default Life-Span of Particle"        , " msec"  , 0x50      , true    , TYPE_INTEGER  , DEC    , 0            , 1       }, // P
  {"Position Random Error"                , ""       , 0x54      , true    , TYPE_FLOAT    , 4      , 0            , 0.01f   }, // Q
  {"Velocity Random Error"                , ""       , 0x58      , true    , TYPE_FLOAT    , 4      , 0            , 0.01f   }, // R
  {"Expansion Rate Error"                 , ""       , 0x5C      , true    , TYPE_FLOAT    , 4      , 0            , 0.01f   }, // S
  {"Rotation Rate Error"                  , ""       , 0x60      , true    , TYPE_INTEGER  , DEC    , 0            , 1       }, // T
  {"Life-Span Error Shape"                , ""       , 0x64      , true    , TYPE_BYTE     , DEC    , 0            , 1       }, // U
  {"Trail Length Multiplier"              , ""       , 0x68      , true    , TYPE_FLOAT    , 1      , 0            , 0.1f    }, // V

  {"Stretch value of texture in X"        , ""       , 0x80      , true    , TYPE_FLOAT    , 4      , 0            , 0.01f   }, // WX
  {"Stretch value of texture in Y"        , ""       , 0x84      , true    , TYPE_FLOAT    , 4      , 0            , 0.01f   }, // WY
  {"Wind factor"                          , ""       , 0x88      , true    , TYPE_FLOAT    , 4      , 0            , 0.01f   }, // WI



  {"ZCHECK_FIRST"                         , ""      , 0x6C      , true    , TYPE_BIT      , 0     , 0            , 0      }, // Z
  {"ZCHECK_STEP"                          , ""      , 0x6C      , true    , TYPE_BIT      , 1     , 0            , 0      },
  {"DRAW_OPAQUE"                          , ""      , 0x6C      , true    , TYPE_BIT      , 2     , 0            , 0      },
  {"SCREEN_TRAIL"                         , ""      , 0x6C      , true    , TYPE_BIT      , 3     , 0            , 0      },
  {"SPEED_TRAIL"                          , ""      , 0x6C      , true    , TYPE_BIT      , 4     , 0            , 0      },
  {"RAND_VERT_V"                          , ""      , 0x6C      , true    , TYPE_BIT      , 5     , 0            , 0      },
  {"CYCLE_ANIM"                           , ""      , 0x6C      , true    , TYPE_BIT      , 6     , 0            , 0      },
  {"DRAW_DARK"                            , ""      , 0x6C      , true    , TYPE_BIT      , 7     , 0            , 0      },
  {"VERT_TRAIL"                           , ""      , 0x6D      , true    , TYPE_BIT      , 0     , 0            , 0      },
  {"DRAWTOP2D"                            , ""      , 0x6D      , true    , TYPE_BIT      , 1     , 0            , 0      },
  {"CLIPOUT2D"                            , ""      , 0x6D      , true    , TYPE_BIT      , 2     , 0            , 0      },
  {"ZCHECK_BUMP"                          , ""      , 0x6D      , true    , TYPE_BIT      , 3     , 0            , 0      },
  {"ZCHECK_BUMP_FIRST"                    , ""      , 0x6D      , true    , TYPE_BIT      , 4     , 0            , 0      },
//{"Flag 5"                               , ""      , 0x6D      , true    , TYPE_BIT      , 5     , 0            , 0      },
//{"Flag 6"                               , ""      , 0x6D      , true    , TYPE_BIT      , 6     , 0            , 0      },
//{"Flag 7"                               , ""      , 0x6D      , true    , TYPE_BIT      , 7     , 0            , 0      },

  //B2  C2  D2  FT  CR

  {NULL,NULL,0,0,0,0,0,0}
};

const EditorItem vcs_particlecfg_menu[] = {
  //name                                 //postfix    //address     //edit_bool  //type      //precision  //*value  //steps    //min    //max
  {"Particle Type Name"                   , ""        , 0x04      , true    , TYPE_STRING   , 20    , 0            , 0       },

  {"Render Colouring R"                   , "/255"    , 0x60      , true    , TYPE_BYTE     , DEC    , 0           , 1       }, // B
  {"Render Colouring G"                   , "/255"    , 0x61      , true    , TYPE_BYTE     , DEC    , 0           , 1       }, // C
  {"Render Colouring B"                   , "/255"    , 0x62      , true    , TYPE_BYTE     , DEC    , 0           , 1       }, // D
  {"Initial Color Variation"              , ""        , 0x64      , true    , TYPE_BYTE     , DEC    , 0           , 1       }, // CV (for r,g,b only, in %) (0-100);

  {"0x18 ?"                               , ""        , 0x18      , true    , TYPE_FLOAT    , 2      , 0           , 1.00f   }, //

  {"Default Initial Radius"               , ""        , 0x1C      , true    , TYPE_FLOAT    , 4      , 0           , 0.001f  }, // E LCS
  {"Expansion Rate"                       , ""        , 0x20      , true    , TYPE_FLOAT    , 4      , 0           , 0.001f  }, // F LCS

  ///Color "Fade-to-Black" options:
  {"Initial Intensity (0-255)"            , "/255"    , 0x26      , true    , TYPE_SHORT     , DEC    , 0           , 1       }, // G
  {"Fade Time"                            , ""        , 0x24      , true    , TYPE_SHORT     , DEC    , 0           , 1       }, // H
  {"Fade Amount (-255 to 255)"            , ""        , 0x28      , true    , TYPE_SHORT     , DEC    , 0           , 1       }, // I

  ///"Fade Alpha" options:
  {"Initial Intensity (alpha)"            , "/255"    , 0x2A      , true    , TYPE_SHORT     , DEC    , 0           , 1       }, // GA
  {"Fade Time (alpha)"                    , ""        , 0x2C      , true    , TYPE_SHORT     , DEC    , 0           , 1       }, // HA
  {"Fade Amount (alpha)"                  , ""        , 0x2E      , true    , TYPE_SHORT     , DEC    , 0           , 1       }, // IA


  {"Animation Speed"                      , ""        , 0x32      , true    , TYPE_SHORT     , DEC    , 0           , 1       }, // J
  {"Start Animation Frame"                , ""        , 0x30      , true    , TYPE_BYTE      , DEC    , 0           , 1       }, // K
  {"Final Animation Frame"                , ""        , 0x31      , true    , TYPE_BYTE      , DEC    , 0           , 1       }, // L
  {"Rotation Speed (0: None,i-deg/frame)" , ""        , 0x34      , true    , TYPE_INTEGER   , DEC    , 0           , 1       }, // M
  {"Gravitational Acceleration"           , ""        , 0x38      , true    , TYPE_FLOAT     , 4      , 0           , 0.001f  }, // N

  {"Drag/Friction Decceleration"          , ""        , 0x3C      , true    , TYPE_INTEGER  , DEC    , 0            , 1       }, // O
  {"Default Life-Span of Particle"        , " msec"   , 0x40      , true    , TYPE_INTEGER  , DEC    , 0            , 1       }, // P
  {"Position Random Error"                , ""        , 0x44      , true    , TYPE_FLOAT    , 4      , 0            , 0.01f   }, // Q
  {"Velocity Random Error"                , ""        , 0x48      , true    , TYPE_FLOAT    , 4      , 0            , 0.01f   }, // R
  {"Expansion Rate Error"                 , ""        , 0x4C      , true    , TYPE_FLOAT    , 4      , 0            , 0.01f   }, // S
  {"Rotation Rate Error"                  , ""        , 0x50      , true    , TYPE_INTEGER  , DEC    , 0            , 1       }, // T
  {"Life-Span Error Shape"                , ""        , 0x54      , true    , TYPE_BYTE     , DEC    , 0            , 1       }, // U
  {"Trail Length Multiplier"              , ""        , 0x58      , true    , TYPE_FLOAT    , 1      , 0            , 0.1f    }, // V

  {"Stretch value of texture in X"        , ""        , 0x70      , true    , TYPE_FLOAT    , 4      , 0            , 0.01f   }, // WX
  {"Stretch value of texture in Y"        , ""        , 0x74      , true    , TYPE_FLOAT    , 4      , 0            , 0.01f   }, // WY
  {"Wind factor"                          , ""        , 0x78      , true    , TYPE_FLOAT    , 4      , 0            , 0.01f   }, // WI


  {"ZCHECK_FIRST"                         , ""        , 0x5C      , true    , TYPE_BIT      , 0     , 0            , 0        }, // Z
  {"ZCHECK_STEP"                          , ""        , 0x5C      , true    , TYPE_BIT      , 1     , 0            , 0        },
  {"DRAW_OPAQUE"                          , ""        , 0x5C      , true    , TYPE_BIT      , 2     , 0            , 0        },
  {"SCREEN_TRAIL"                         , ""        , 0x5C      , true    , TYPE_BIT      , 3     , 0            , 0        },
  {"SPEED_TRAIL"                          , ""        , 0x5C      , true    , TYPE_BIT      , 4     , 0            , 0        },
  {"RAND_VERT_V"                          , ""        , 0x5C      , true    , TYPE_BIT      , 5     , 0            , 0        },
  {"CYCLE_ANIM"                           , ""        , 0x5C      , true    , TYPE_BIT      , 6     , 0            , 0        },
  {"DRAW_DARK"                            , ""        , 0x5C      , true    , TYPE_BIT      , 7     , 0            , 0        },
  {"VERT_TRAIL"                           , ""        , 0x5D      , true    , TYPE_BIT      , 0     , 0            , 0        },
  {"DRAWTOP2D"                            , ""        , 0x5D      , true    , TYPE_BIT      , 1     , 0            , 0        },
  {"CLIPOUT2D"                            , ""        , 0x5D      , true    , TYPE_BIT      , 2     , 0            , 0        },
  {"ZCHECK_BUMP"                          , ""        , 0x5D      , true    , TYPE_BIT      , 3     , 0            , 0        },
  {"ZCHECK_BUMP_FIRST"                    , ""        , 0x5D      , true    , TYPE_BIT      , 4     , 0            , 0        },
//{"Flag 5"                               , ""        , 0x5D      , true    , TYPE_BIT      , 5     , 0            , 0        },
//{"Flag 6"                               , ""        , 0x5D      , true    , TYPE_BIT      , 6     , 0            , 0        },
//{"Flag 7"                               , ""        , 0x5D      , true    , TYPE_BIT      , 7     , 0            , 0        },

  {NULL,NULL,0,0,0,0,0,0}
};





const EditorItem lcs_pedstatsdat_menu[] = {
  //name                  //postfix   //address     //edit_bool  //type   //precision //*value  //steps    //min    //max
//{"No"                    , ""      , 0x00      , false   , TYPE_INTEGER  , DEC   , 0            , 1      , INT_MIN  , INT_MAX  },
  {"PedStat Type Name"     , ""      , 0x04      , true    , TYPE_STRING   , 20    , 0            , 0      }, // A:  PedStat type name

  {"Flee Distance"         , ""      , 0x1C      , true    , TYPE_FLOAT    , 0     , 0            , 1.0f   }, // B:  Flee distance
  {"Heading change rate"   , " Deg"  , 0x20      , true    , TYPE_FLOAT    , 1     , 0            , 0.1f   }, // C:  Heading change rate

  {"Fear"                  , " %"    , 0x24      , true    , TYPE_BYTE     , DEC   , 0            , 1      }, // D:  Fear
  {"Temper"                , " %"    , 0x25      , true    , TYPE_BYTE     , DEC   , 0            , 1      }, // E:  Temper
  {"Lawfullness"           , " %"    , 0x26      , true    , TYPE_BYTE     , DEC   , 0            , 1      }, // F:  Lawfullness
  {"Sexiness"              , " %"    , 0x27      , true    , TYPE_BYTE     , DEC   , 0            , 1      }, // G:  Sexiness
  {"Attack strength"       , ""      , 0x28      , true    , TYPE_FLOAT    , 1     , 0            , 0.1f   }, // H: Attack strength
  {"Defend weakness"       , ""      , 0x2C      , true    , TYPE_FLOAT    , 1     , 0            , 0.1f   }, // I:  Defend weakness

  {"PunchOnly"             , ""      , 0x30      , true    , TYPE_BIT      , 0     , 0            , 0      }, // J: Flags
  {"CanKneeHead"           , ""      , 0x30      , true    , TYPE_BIT      , 1     , 0            , 0      },
  {"CanKick"               , ""      , 0x30      , true    , TYPE_BIT      , 2     , 0            , 0      },
  {"CanRoundHse"           , ""      , 0x30      , true    , TYPE_BIT      , 3     , 0            , 0      },
  {"NoDive"                , ""      , 0x30      , true    , TYPE_BIT      , 4     , 0            , 0      },
  {"1HitKnockdown"         , ""      , 0x30      , true    , TYPE_BIT      , 5     , 0            , 0      },
  {"ShoppingBags"          , ""      , 0x30      , true    , TYPE_BIT      , 6     , 0            , 0      },
  {"GunPanic"              , ""      , 0x30      , true    , TYPE_BIT      , 7     , 0            , 0      },

  {NULL,NULL,0,0,0,0,0,0}
};


const EditorItem vcs_pedstatsdat_menu[] = {
  //name                     //postfix    //address //edit_bool  //type  //precision  //*value     //steps    //min    //max
//  {"No"                     , ""      , 0x00      , false   , TYPE_INTEGER  , DEC   , 0            , 1      , INT_MIN , INT_MAX  },
  {"PedStat Type Name"        , ""      , 0x1A      , true    , TYPE_STRING   , 20    , 0            , 0      }, // A:  PedStat type name

  {"Flee Distance"            , ""      , 0x04      , true    , TYPE_FLOAT    , 0     , 0            , 1.0f   }, // B:  Flee distance
  {"Heading change rate"     , " Deg"  , 0x08      , true    , TYPE_FLOAT    , 1     , 0            , 0.1f   }, // C:  Heading change rate

  {"Fear"                     , " %"    , 0x16      , true    , TYPE_BYTE     , DEC   , 0            , 1      }, // D:  Fear
  {"Temper"                   , " %"    , 0x17      , true    , TYPE_BYTE     , DEC   , 0            , 1      }, // E:  Temper
  {"Lawfullness"               , " %"    , 0x18      , true    , TYPE_BYTE     , DEC   , 0            , 1      }, // F:  Lawfullness
  {"Sexiness"                 , " %"    , 0x19      , true    , TYPE_BYTE     , DEC   , 0            , 1      }, // G:  Sexiness
  {"Attack strength"          , ""      , 0x0C      , true    , TYPE_FLOAT    , 1     , 0            , 0.1f   }, // H: Attack strength
  {"Defend weakness"          , ""      , 0x10      , true    , TYPE_FLOAT    , 1     , 0            , 0.1f   }, // I:  Defend weakness

  {"PunchOnly"                , ""      , 0x14      , true    , TYPE_BIT      , 0     , 0            , 0      }, // J: Flags
  {"CanKneeHead"              , ""      , 0x14      , true    , TYPE_BIT      , 1     , 0            , 0      },
  {"CanKick"                  , ""      , 0x14      , true    , TYPE_BIT      , 2     , 0            , 0      },
  {"CanRoundHse"              , ""      , 0x14      , true    , TYPE_BIT      , 3     , 0            , 0      },
  {"NoDive"                   , ""      , 0x14      , true    , TYPE_BIT      , 4     , 0            , 0      },
  {"1HitKnockdown"            , ""      , 0x14      , true    , TYPE_BIT      , 5     , 0            , 0      },
  {"ShoppingBags"             , ""      , 0x14      , true    , TYPE_BIT      , 6     , 0            , 0      },
  {"GunPanic"                 , ""      , 0x14      , true    , TYPE_BIT      , 7     , 0            , 0      },

  {NULL,NULL,0,0,0,0,0,0}
};




/*const EditorItem vcs_businessobj_menu[] = {
  //name                  //postfix    //address  //edit_bool  //type  //precision  // *value       //steps    //min    //max
  {"World Coord X"      , ""      , 0x30      , true    , TYPE_FLOAT    , 2      , 0            , 0.1    },
  {"World Coord Y"      , ""      , 0x34      , true    , TYPE_FLOAT    , 2      , 0            , 0.1    },
  {"World Coord Z"      , ""      , 0x38      , true    , TYPE_FLOAT    , 2      , 0            , 0.1    },

  {"Identifier"              , ""      , 0x58      , false    , TYPE_SHORT   , DEC    , 0            , 0x1    },

  {NULL,NULL,0,0,0,0,0,0}
};*/




const EditorItem lcs_weapondat_menu[] = {
  //name                  //postfix    //address     //edit_bool  //type        //precision  //*value  //steps    //min    //max
  {"Fire type"              , ""      , 0x00      , true    , TYPE_INTEGER  , DEC    , 0            , 0      }, // B: Fire type
  {"Range"                  , ""      , 0x04      , true    , TYPE_FLOAT    , 2      , 0            , 0.1    }, // C: Range
  {"Firing Rate"            , ""      , 0x08      , true    , TYPE_INTEGER  , DEC    , 0            , 1      }, // D: Firing Rate
  {"Reload"                 , ""      , 0x0C      , true    , TYPE_INTEGER  , DEC    , 0            , 1      }, // E: Reload
  {"Amount of Ammunition"   , ""      , 0x10      , true    , TYPE_INTEGER  , DEC    , 0            , 1      }, // F: Amount of Ammunition
  {"Damage"                 , ""      , 0x14      , true    , TYPE_INTEGER  , DEC    , 0            , 1      }, // G: Damage
  {"Speed"                  , ""      , 0x18      , true    , TYPE_FLOAT    , 2      , 0            , 0.1    }, // H: Speed
  {"Radius"                 , ""      , 0x1C      , true    , TYPE_FLOAT    , 2      , 0            , 0.1    }, // I: Radius
  {"Life span"              , ""      , 0x20      , true    , TYPE_FLOAT    , 2      , 0            , 0.1    }, // J: Life span
  {"Spread"                 , ""      , 0x24      , true    , TYPE_FLOAT    , 2      , 0            , 0.1    }, // K: Spread

  {"?"                      , ""      , 0x28      , true    , TYPE_INTEGER  , HEX    , 0            , 1      },
  {"?"                      , ""      , 0x2C      , true    , TYPE_INTEGER  , HEX    , 0            , 1      },

  {"Fire offset vector"     , ""      , 0x30      , true    , TYPE_FLOAT    , 2      , 0            , 0.1    }, // L: Fire offset vector
  {"Fire offset vector"     , ""      , 0x34      , true    , TYPE_FLOAT    , 2      , 0            , 0.1    }, // M: Fire offset vector
  {"Fire offset vector"     , ""      , 0x38      , true    , TYPE_FLOAT    , 2      , 0            , 0.1    }, // N: Fire offset vector

  {"animation to play"      , ""      , 0x40      , true    , TYPE_INTEGER  , DEC    , 0            , 1      }, // P: animation to play



  {"model id"              , ""      , 0x60      , true    , TYPE_INTEGER   , DEC    , 0            , 1      }, // Y: model id
  {"model2"                , ""      , 0x64      , true    , TYPE_INTEGER   , DEC    , 0            , 1      }, // Z: model2 id

  {"Weapon Slot"           , ""      , 0x68      , true    , TYPE_INTEGER   , DEC    , 0            , 1      }, // b: Weapon Slot

  //a: Flags -> Stored in HEX... so (from right to left)
  {"Flag 1"                , ""      , 0x6C      , true    , TYPE_NIBBLE_LOW  , HEX   , 0            , 0x1    }, // 1:USE_GRAVITY    2:SLOWS_DOWN    4:DISSIPATES    8:RAND_SPEED
  {"Flag 2"                , ""      , 0x6C      , true    , TYPE_NIBBLE_HIGH , HEX   , 0            , 0x1    }, // 1:EXPANDS      2:EXPLODES    4:CANAIM    8:CANAIM_WITHARM
  {"Flag 3"                , ""      , 0x6D      , true    , TYPE_NIBBLE_LOW  , HEX   , 0            , 0x1    }, // 1:1ST_PERSON    2:HEAVY      4:THROW      8:RELOAD_LOOP2START
  {"Flag 4"                , ""      , 0x6D      , true    , TYPE_NIBBLE_HIGH , HEX   , 0            , 0x1    }, // 1:USE_2ND    2:GROUND_2ND  4:FINISH_3RD  8:RELOAD
  {"Flag 5"                , ""      , 0x6E      , true    , TYPE_NIBBLE_LOW  , HEX   , 0            , 0x1    }, // 1:FIGHTMODE    2:CROUCHFIRE  4:COP3_RD    8:GROUND_3RD
  {"Flag 6"                , ""      , 0x6E      , true    , TYPE_NIBBLE_HIGH , HEX   , 0            , 0x1    }, // 1:PARTIALATTACK 2:ANIMDETONATE
  {"Flag 7 (unused)"       , ""      , 0x6F      , true    , TYPE_NIBBLE_LOW  , HEX   , 0            , 0x1    },
  {"Flag 8 (unused)"       , ""      , 0x6F      , true    , TYPE_NIBBLE_HIGH , HEX   , 0            , 0x1    },

  {NULL,NULL,0,0,0,0,0,0}
};

const EditorItem vcs_weapondat_menu[] = {
  //name                  //postfix    //address     //edit_bool  //type  //precision  //*value  //steps    //min    //max
  {"Fire type"             , ""      , 0x04      , true    , TYPE_INTEGER  , DEC    , 0            , 0      }, // B: Fire type
  {"Range"                 , ""      , 0x08      , true    , TYPE_FLOAT    , 2      , 0            , 0.1    }, // C: Range
  {"Firing Rate"           , ""      , 0x0C      , true    , TYPE_INTEGER  , DEC    , 0            , 1      }, // D: Firing Rate
  {"Reload"                , ""      , 0x10      , true    , TYPE_INTEGER  , DEC    , 0            , 1      }, // E: Reload
  {"Amount of Ammunition"  , ""      , 0x14      , true    , TYPE_INTEGER  , DEC    , 0            , 1      }, // F: Amount of Ammunition
  {"Damage"                , ""      , 0x18      , true    , TYPE_INTEGER  , DEC    , 0            , 1      }, // G: Damage
  {"Speed"                 , ""      , 0x1C      , true    , TYPE_FLOAT    , 2      , 0            , 0.1    }, // H: Speed
  {"Radius"                , ""      , 0x20      , true    , TYPE_FLOAT    , 2      , 0            , 0.1    }, // I: Radius
  {"Life span"             , ""      , 0x24      , true    , TYPE_FLOAT    , 2      , 0            , 0.1    }, // J: Life span
  {"Spread"                , ""      , 0x28      , true    , TYPE_FLOAT    , 2      , 0            , 0.1    }, // K: Spread

  {"Fire offset vector"    , ""      , 0x30      , true    , TYPE_FLOAT    , 2      , 0            , 0.1    }, // L: Fire offset vector
  {"Fire offset vector"    , ""      , 0x34      , true    , TYPE_FLOAT    , 2      , 0            , 0.1    }, // M: Fire offset vector
  {"Fire offset vector"    , ""      , 0x38      , true    , TYPE_FLOAT    , 2      , 0            , 0.1    }, // N: Fire offset vector

  {"animation to play"     , ""      , 0x40      , true    , TYPE_INTEGER  , DEC    , 0            , 1      }, // P: animation to play

  {"model id"              , ""      , 0x60      , true    , TYPE_INTEGER  , DEC    , 0            , 1      }, // Y: model id
  {"model2"                , ""      , 0x64      , true    , TYPE_INTEGER  , DEC    , 0            , 1      }, // Z: model2 id

  {"Weapon Slot"           , ""      , 0x68      , true    , TYPE_INTEGER  , DEC    , 0            , 1      }, // b: Weapon Slot

  ///a: Flags -> Stored in HEX... so (from right to left)
  {"Flag 1"                , ""      , 0x00      , true    , TYPE_NIBBLE_LOW  , HEX    , 0            , 0x1    },
  {"Flag 2"                , ""      , 0x00      , true    , TYPE_NIBBLE_HIGH , HEX    , 0            , 0x1    },
  {"Flag 3"                , ""      , 0x01      , true    , TYPE_NIBBLE_LOW  , HEX    , 0            , 0x1    },
  {"Flag 4"                , ""      , 0x01      , true    , TYPE_NIBBLE_HIGH , HEX    , 0            , 0x1    },
  {"Flag 5"                , ""      , 0x02      , true    , TYPE_NIBBLE_LOW  , HEX    , 0            , 0x1    },
  {"Flag 6"                , ""      , 0x02      , true    , TYPE_NIBBLE_HIGH , HEX    , 0            , 0x1    },
  {"Flag 7 (unused)"       , ""      , 0x03      , true    , TYPE_NIBBLE_LOW  , HEX    , 0            , 0x1    },
  {"Flag 8 (unused)"       , ""      , 0x03      , true    , TYPE_NIBBLE_HIGH , HEX    , 0            , 0x1    },

  {NULL,NULL,0,0,0,0,0,0}
};



//     Amb        Amb_Obj    Amb_bl    Amb_Obj_bl  Dir        Sky top    Sky bot    SunCore    SunCorona  SunSz  SprSz  SprBght    Shdw  LightShd  PoleShd    FarClip    FogSt  LightOnGround  LowCloudsRGB  TopCloudRGB    BottomCloudRGB  BlurRGB      WaterRGBA
//    178  183  255    95 95 95    20  20 20    63 63  51  92 92 97    0 0 5    16 16 29  255 255 0  5  0  0  1.0    1.3    1.0      239    99      0      900.0    100.0  1.5        30  20  0    23  32  33    3 3 3      18  26  23    80 92 99 80

// LC   Amb       Amb_Obj    Amb_bl    Amb_Obj_bl  Dir        Sky top    Sky bot    SunCore    SunCorona  SunSz  SprSz  SprBght    Shdw  LightShd  PoleShdw  FarClp    FogSt  LightOnGround  LowCloudsRGB  TopCloudRGB    BottomCloudRGB  BlurRGB      WaterRGBA
// GTA3 AMB        XXXX      XXXX      XXXX        DIR        SKY TOP    SKY BOT    SUNCORE   SUNCORONA  SUNSZ    SPRSZ  SPRBGHT   SHDW  LIGHTSHD  TREESHD    FARCLP    FOGST  LIGHTONGROUND  LOWCLOUDSRGB  TOPCLOUDRGB    BOTTOMCLOUDRGB  XXXX      WATERRGBA
//    55 55 45     95 95 95   55 55 45  55 55 45  255 255 255    0 0 5    05 05 05   255 255 0  5 0 0    1.0    1.0    1.0      200    100      0      2000.0    100.0  1.0        30 20 0      23 32 33    3 3 3      056  038  000  85  85  65  192

const EditorItem timecycdat_menu[] = {  // ~3KB
  //name                  //postfix //address   //edit_bool  //type        //precision  //value   //steps    //min     //max
  {"Amb R"                , ""      ,  0x180     , true    , TYPE_BYTE      , DEC    , 0           , 1       }, // Amb
  {"Amb G"                , ""      ,   0xC0     , true    , TYPE_BYTE      , DEC    , 0           , 1       }, //
  {"Amb B"                , ""      ,   0x00     , true    , TYPE_BYTE      , DEC    , 0           , 1       }, //

  {"Amb_Obj R"            , ""      ,  0x240     , true    , TYPE_BYTE      , DEC    , 0           , 1       }, // Amb_Obj
  {"Amb_Obj G"            , ""      ,  0x300     , true    , TYPE_BYTE      , DEC    , 0           , 1       }, //
  {"Amb_Obj B"            , ""      ,  0x3C0     , true    , TYPE_BYTE      , DEC    , 0           , 1       }, //

  {"Amb_bl R"             , ""      ,  0x480     , true    , TYPE_BYTE      , DEC    , 0           , 1       }, // Amb_bl
  {"Amb_bl G"             , ""      ,  0x540     , true    , TYPE_BYTE      , DEC    , 0           , 1       }, //
  {"Amb_bl B"             , ""      ,  0x600     , true    , TYPE_BYTE      , DEC    , 0           , 1       }, //

  {"Amb_Obj_bl R"         , ""      ,  0x6C0     , true    , TYPE_BYTE      , DEC    , 0           , 1       }, // Amb_Obj_bl
  {"Amb_Obj_bl G"         , ""      ,  0x780     , true    , TYPE_BYTE      , DEC    , 0           , 1       }, //
  {"Amb_Obj_bl B"         , ""      ,  0x840     , true    , TYPE_BYTE      , DEC    , 0           , 1       }, //

  {"Dir R"                , ""      ,  0x900     , true    , TYPE_BYTE      , DEC    , 0           , 1       }, // Dir
  {"Dir G"                , ""      ,  0x9C0     , true    , TYPE_BYTE      , DEC    , 0           , 1       }, //
  {"Dir B"                , ""      ,  0xA80     , true    , TYPE_BYTE      , DEC    , 0           , 1       }, //

  {"Sky top R"            , ""      ,  0xB40     , true    , TYPE_BYTE      , DEC    , 0           , 1       }, // Sky top
  {"Sky top G"            , ""      ,  0xC00     , true    , TYPE_BYTE      , DEC    , 0           , 1       }, //
  {"Sky top B"            , ""      ,  0xCC0     , true    , TYPE_BYTE      , DEC    , 0           , 1       }, //

  {"Sky bot R"            , ""      ,  0xD80     , true    , TYPE_BYTE      , DEC    , 0           , 1       }, // Sky bot
  {"Sky bot G"            , ""      ,  0xE40     , true    , TYPE_BYTE      , DEC    , 0           , 1       }, //
  {"Sky bot B"            , ""      ,  0xF00     , true    , TYPE_BYTE      , DEC    , 0           , 1       }, //

  {"SunCore R"            , ""      ,  0xFC0     , true    , TYPE_BYTE      , DEC    , 0           , 1       }, // SunCore
  {"SunCore G"            , ""      , 0x1080     , true    , TYPE_BYTE      , DEC    , 0           , 1       }, //
  {"SunCore B"            , ""      , 0x1140     , true    , TYPE_BYTE      , DEC    , 0           , 1       }, //

  {"SunCorona R"          , ""      , 0x1200     , true    , TYPE_BYTE      , DEC    , 0           , 1       }, // SunCorona
  {"SunCorona G"          , ""      , 0x12C0     , true    , TYPE_BYTE      , DEC    , 0           , 1       }, //
  {"SunCorona B"          , ""      , 0x1380     , true    , TYPE_BYTE      , DEC    , 0           , 1       }, //

  {"SunSz"                , ""      , 0x1440     , true    , TYPE_BYTE_AS_FLT , 1    , 0           , 1       }, // SunSz
  {"SprSz"                , ""      , 0x1500     , true    , TYPE_BYTE_AS_FLT , 1    , 0           , 1       }, // SprSz
  {"SprBght"              , ""      , 0x15C0     , true    , TYPE_BYTE_AS_FLT , 1    , 0           , 1       }, // SprBght

  {"Shdw"                 , ""      , 0x1680     , true    , TYPE_BYTE      , DEC    , 0           , 1       }, // Shdw
  {"LightShd"             , ""      , 0x1740     , true    , TYPE_BYTE      , DEC    , 0           , 1       }, // LightShd
  {"PoleShd"              , ""      , 0x1800     , true    , TYPE_BYTE      , DEC    , 0           , 1       }, // PoleShd

//{"FarClip"              , ""      , 0x18C0     , true    , TYPE_SHORT     , DEC    , 0           , 0x1     }, // FarClip
//{""                     , ""      , 0x1980     , true    , TYPE_SHORT     , DEC    , 0           , 0x1     }, //

//{"FogSt"                , ""      , 0x1A40     , true    , TYPE_SHORT     , DEC    , 0           , 0x1     }, // FogSt
//{""                     , ""      , 0x1B00     , true    , TYPE_SHORT     , DEC    , 0           , 0x1     }, //

  {"LightOnGround"        , ""      , 0x1BC0     , true    , TYPE_BYTE_AS_FLT , 1    , 0           , 1       }, // LightOnGround

  {"LowClouds R"          , ""      , 0x1C80     , true    , TYPE_BYTE      , DEC    , 0           , 1       }, // LowCloudsRGB
  {"LowClouds G"          , ""      , 0x1D40     , true    , TYPE_BYTE      , DEC    , 0           , 1       }, //
  {"LowClouds B"          , ""      , 0x1E00     , true    , TYPE_BYTE      , DEC    , 0           , 1       }, //

  {"TopCloud R"           , ""      , 0x1EC0     , true    , TYPE_BYTE      , DEC    , 0           , 1       }, // TopCloudRGB
  {"TopCloud G"           , ""      , 0x1F80     , true    , TYPE_BYTE      , DEC    , 0           , 1       }, //
  {"TopCloud B"           , ""      , 0x2040     , true    , TYPE_BYTE      , DEC    , 0           , 1       }, //

  {"BottomCloud R"        , ""      , 0x2100     , true    , TYPE_BYTE      , DEC    , 0           , 1       }, // BottomCloudRGB
  {"BottomCloud G"        , ""      , 0x21C0     , true    , TYPE_BYTE      , DEC    , 0           , 1       }, //
  {"BottomCloud B"        , ""      , 0x2280     , true    , TYPE_BYTE      , DEC    , 0           , 1       }, //

  {"Blur R"               , ""      , 0x2400     , true    , TYPE_BYTE      , DEC    , 0           , 1       }, // BlurRGB
  {"Blur G"               , ""      , 0x24C0     , true    , TYPE_BYTE      , DEC    , 0           , 1       }, //
  {"Blur B"               , ""      , 0x2340     , true    , TYPE_BYTE      , DEC    , 0           , 1       }, //

  {"Water R"              , ""      , 0x2580     , true    , TYPE_BYTE      , DEC    , 0           , 1       }, // WaterRGBA
  {"Water G"              , ""      , 0x2640     , true    , TYPE_BYTE      , DEC    , 0           , 1       }, //
  {"Water B"              , ""      , 0x2700     , true    , TYPE_BYTE      , DEC    , 0           , 1       }, //
  {"Water A"              , ""      , 0x27C0     , true    , TYPE_BYTE      , DEC    , 0           , 1       }, //

  {NULL,NULL,0,0,0,0,0,0}
};

/* by DenielX
AmbientBlue V
AmbientGreen V
AmbientRed V

Is not Ambient_Obj in principle. This is the color of particle effects that are not registered in particle.cfg.
For example, the color of some splashes from a boat (PSP&PS2), a splash from the sinking of land transport (PSP&PS2),
a trace of tire braking on soils such as grass and sand (PS2).Conditionally named Particle Color
AmbientRed_Obj ?
AmbientGreen_Obj ?
AmbientBlue_Obj ?

AmbientRed_Bl V
AmbientGreen_Bl V
AmbientBlue_Bl V
AmbientRed_Obj_Bl - in fact it is AmbientRed_Obj V
AmbientGreen_Obj_Bl - in fact it is AmbientGreen_Obj V
AmbientBlue_Obj_Bl - in fact it is AmbientBlue_Obj V
DirectionalRed V
DirectionalGreen V
DirectionalBlue V
SkyTopRed V
SkyTopGreen V
SkyTopBlue V
SkyBottomRed V
SkyBottomGreen V
SkyBottomBlue V
SunCoreRed V
SunCoreGreen V
SunCoreBlue V
SunCoronaRed V
SunCoronaGreen V
SunCoronaBlue V
SunSize V
SpriteSize V
SpriteBrightness V
ShadowStrength V
LightShadowStrength V
PoleShadowStrength ? The engine reads the data and uses it in calculations. But probably because of the disabled shadows of static objects - zero result.
FarClip V
FogStart V
LightsOnGroundBrightness V Light from traffic lights on the ground.
LowCloudsRed V
LowCloudsGreen V
LowCloudsBlue V
CloudsTopRed V
CloudsTopGreen V
CloudsTopBlue V
CloudsBottomRed V
CloudsBottomGreen V
CloudsBottomBlue V
BlurBlue V
BlurGreen V
BlurRed V
WaterRed V
WaterGreen V
WaterBlue V
WaterAlpha V


short FarClip[192];//interpreted as float
short FogStart[192];//interpreted as float

float SunSize = char SunSize / 10;
float SpriteSize= char SpriteSize /10;
float SpriteBrightness = char SpriteBrightness /10;
float LightsOnGroundBrightness = char LightsOnGroundBrightness / 10;
*/


const EditorItem vcs_empire_menu[] = {
  //name             //postfix    //address  //edit_bool  //type  //precision  //*value                //steps
  {"Ownership"          , ""       , 0x0      , true    , TYPE_INTEGER    , DEC      , empire_owner     , 1    }, // 373
  {"Type"               , ""       , 0xF0     , true    , TYPE_INTEGER    , DEC      , empire_type      , 1    }, // 433
  {"Scale"              , ""       , 0x168    , true    , TYPE_INTEGER    , DEC      , empire_scale     , 1    }, // 463
  {"Condition"          , ""       , 0x1E0    , true    , TYPE_INTEGER    , DEC      , empire_condition , 1    }, // 493
  {"State"              , ""       , 0x258    , true    , TYPE_INTEGER    , DEC      , empire_state     , 1    }, // 523
  {"Gang Density"       , ""       , 0x78     , true    , TYPE_INTEGER    , DEC      , 0                , 100  }, // 403 (depends on scale)
  {"Contruction Timer"  , " ms"    , 0x2D0    , true    , TYPE_INTEGER    , DEC      , 0                , 1000 }, // 553
  {NULL,NULL,0,0,0,0,0,0}
};

static byte empire_script[] = {
  /// set_empire_xyz A value B
  0x5F, 0x04, 0x07, 0, 0x07, 0, //

  ///terminate_this_script
  0x23, 0x00
};

u8str empire_owner_name(int16 val) {

  // For the JP versions, I think the GXT translations are in Japanese
  // which CDR doesn't support displaying (and, in this case, shouldn't anyways)
  if ( GameManager.IsJapanese() )
  {
    switch(val) {
      case -1:  return "None";
      case 0:   return "Umbertos Guys"; // PR_GAN1
      case 1:   return "Cholos";        // PR_GAN2
      case 2:   return "Sharks";        // ...
      case 3:   return "Army";
      case 4:   return "Security";
      case 5:   return "Bikers";
      case 6:   return "Martys / Vance (poor)"; // if $645 gang_wars_config == 0 then: PR_GA10 , else: PR_GAN7 + " (poor)" (concat or string "Vance (poor)")
      case 7:   return "Golfers";
      case 8:   return "Vance (rich)";
      default:  return "Unknown";
    }
  }

  static char buf[16];
  if( val == -1 ) {
    return getGxtTranslation("PR_NONE");
  } else if( val == 6 ) { // special case
  if( getScriptGlobalValue(645) == 0 ) { // $645 gang_wars_config
    return getGxtTranslation("PR_GA10"); // "Marty's"
    } else {
      snprintf(buf, sizeof(buf), "%s %s", getGxtTranslation("PR_GAN7"), _t("(poor)")); // "Vance"
    return buf;
    }
  } else if( val == 8 ) { // special case
    snprintf(buf, sizeof(buf), "%s %s", getGxtTranslation("PR_GAN9"), _t("(rich)")); // "Vance"
  return buf;
  } else if( val >= 0 && val <= 8 ) {
    snprintf(buf, sizeof(buf), "PR_GAN%i", val+1);
    return getGxtTranslation(buf);
  } else return "Unknown";
}

void *empire_owner(MenuItemFuncCallInfo callInfo, uaddr baseAddress, uaddr address, EditorItemFuncArgs args) {
  static int16 i = 0;
  static char buffer[32];

  switch( callInfo.callType ) {
    case FUNC_GET_STRING:
      i = Read(int16, address);
      snprintf(buffer, sizeof(buffer), "%s", _t(empire_owner_name(i)));
      return (void *)buffer;

    case FUNC_READ_INPUT:
      i = Read(int16, address);
      if( Control.MenuDirectionalBeingHeld(INPUT_LEFT) && i >= 0 ) { ///LEFT
        i--;
      } else if( Control.MenuDirectionalBeingHeld(INPUT_RIGHT) ) { ///RIGHT
        if( i < 8 )
          i++;
      }
      Write(uint32, address, i); // set global var first
      WriteUnaligned(uint16, (uaddr)&empire_script[0], 0x045F); // set opcode
      empire_script[3] = (byte)args.slot; // insert slot
      empire_script[5] = (byte)i; // insert value
      CustomScriptExecute((uaddr)&empire_script); // make game execute it
      break;

    default:
      break;
  }
  return NULL;
}


u8str empire_type_name(int16 val) {

  // For the JP versions, I think the GXT translations are in Japanese
  // which CDR doesn't support displaying (and, in this case, shouldn't anyways)
  if ( GameManager.IsJapanese() )
  {
    switch(val) {
      case -1:  return "Random";
      case 0:   return "Un-Developed";      // PROP_T1
      case 1:   return "Protection Racket"; // PROP_T2
      case 2:   return "Loan Shark";        // ...
      case 3:   return "Prostitution";
      case 4:   return "Drugs";
      case 5:   return "Smuggling";
      case 6:   return "Robbery";
      default:  return "Unknown";
    }
  }

  static char buf[16];
  if( val == -1 ) { // not selectable in editor though
    return "Random";
  } else if( val >= 0 && val <= 6 ) {
    snprintf(buf, sizeof(buf), "PROP_T%i", val+1);
    return getGxtTranslation(buf);
  } else return "Unknown";
}

void *empire_type(MenuItemFuncCallInfo callInfo, uaddr baseAddress, uaddr address, EditorItemFuncArgs args) {
  static int16 i = 0;
  static char buffer[32];

  switch( callInfo.callType ) {
    case FUNC_GET_STRING:
      i = Read(int16, address);
      snprintf(buffer, sizeof(buffer), "%s", _t(empire_type_name(i)));
      return (void *)buffer;

    case FUNC_READ_INPUT:
      i = Read(int16, address);
      if( Control.MenuDirectionalBeingHeld(INPUT_LEFT) && i > 0 ) { ///LEFT
        i--;
      } else if( Control.MenuDirectionalBeingHeld(INPUT_RIGHT) ) { ///RIGHT
        if( i < 6 )
          i++;
      }
      Write(uint32, address, i); // set global var first
      WriteUnaligned(uint16, (uaddr)&empire_script[0], 0x0460); // set opcode
      empire_script[3] = (byte)args.slot; // insert slot
      empire_script[5] = (byte)i; // insert value
      CustomScriptExecute((uaddr)&empire_script); // make game execute it
      break;

    default:
      break;
  }
  return NULL;
}


u8str empire_state_name(int16 val) {

  // For the JP versions, I think the GXT translations are in Japanese
  // which CDR doesn't support displaying (and, in this case, shouldn't anyways)
  switch(val) {
    case 0: return GameManager.IsJapanese() ? "Normal" : getGxtTranslation("PROPST1");    // "Normal";
    case 1: return GameManager.IsJapanese() ? "For Sale" : getGxtTranslation("PROPST2");  // "For Sale"
    case 2: return "?"; // getGxtTranslation("PROPST3"); // "Damaged"
    case 3: return GameManager.IsJapanese() ? "Under Attack" : getGxtTranslation("PROPST4"); // "Under Attack"
    case 4: return "Locked Type";
    case 5: return "Under Construction";
    default: return "Unknown";
  }
}

void *empire_state(MenuItemFuncCallInfo callInfo, uaddr baseAddress, uaddr address, EditorItemFuncArgs args) {
  static int16 i = 0;
  static char buffer[32];

  switch( callInfo.callType ) {
    case FUNC_GET_STRING:
      i = Read(int16, address);
      snprintf(buffer, sizeof(buffer), "%s", _t(empire_state_name(i)));
      return (void *)buffer;

    case FUNC_READ_INPUT:
      i = Read(int16, address);
      if( Control.MenuDirectionalBeingHeld(INPUT_LEFT) && i > 0 ) { ///LEFT
        i--;
      } else if( Control.MenuDirectionalBeingHeld(INPUT_RIGHT) ) { ///RIGHT
        if( i < 5 )
          i++;
      }
      Write(uint32, address, i); // set global var first
      WriteUnaligned(uint16, (uaddr)&empire_script[0], 0x0464); // set opcode
      empire_script[3] = (byte)args.slot; // insert slot
      empire_script[5] = (byte)i; // insert value
      CustomScriptExecute((uaddr)&empire_script); // make game execute it
      break;

    default:
      break;
  }
  return NULL;
}

u8str empire_scale_name(int16 val) {
  // For the JP versions, I think the GXT translations are in Japanese
  // which CDR doesn't support displaying (and, in this case, shouldn't anyways)
  if ( GameManager.IsJapanese() )
  {
    switch(val) {
      case 1:   return "Small-time";      // PROP_S1
      case 2:   return "Medium Venture";  // PROP_S2
      case 3:   return "High-Roller";     // PROP_S3
      default:  return "Unknown";
    }
  }
  
  static char buf[32];
  if( val >= 1 && val <= 3 ) {
    snprintf(buf, sizeof(buf), "PROP_S%i", val);
    return getGxtTranslation(buf);
  } else return "Unknown";
}

void *empire_scale(MenuItemFuncCallInfo callInfo, uaddr baseAddress, uaddr address, EditorItemFuncArgs args) {
  static int16 i = 0;
  static char buffer[16];

  switch( callInfo.callType ) {
    case FUNC_GET_STRING:
      i = Read(int16, address);
      snprintf(buffer, sizeof(buffer), "%s", _t(empire_scale_name(i)));
      return (void *)buffer;

    case FUNC_READ_INPUT:
      i = Read(int16, address);
      if( Control.MenuDirectionalBeingHeld(INPUT_LEFT) && i > 1 ) { ///LEFT
        i--;
      } else if( Control.MenuDirectionalBeingHeld(INPUT_RIGHT) ) { ///RIGHT
        if( i < 3 )
          i++;
      }
      Write(uint32, address, i); // set global var first
      WriteUnaligned(uint16, (uaddr)&empire_script[0], 0x0461); // set opcode
      empire_script[3] = (byte)args.slot; // insert slot
      empire_script[5] = (byte)i; // insert value
      CustomScriptExecute((uaddr)&empire_script); // make game execute it
      break;

    default:
      break;
  }
  return NULL;
}

void *empire_condition(MenuItemFuncCallInfo callInfo, uaddr baseAddress, uaddr address, EditorItemFuncArgs args) {
  static int16 i = 0;
  static char buffer[8];

  switch( callInfo.callType ) {
    case FUNC_GET_STRING:
      i = Read(int16, address);
      snprintf(buffer, sizeof(buffer), "%i", i);
      return (void *)buffer;

    case FUNC_READ_INPUT:
      i = Read(int16, address);
      if( Control.MenuDirectionalBeingHeld(INPUT_LEFT) /*&& i > 0*/ ) { ///LEFT
        i--;
      } else if( Control.MenuDirectionalBeingHeld(INPUT_RIGHT) ) { ///RIGHT
        //if( i < 4 )
          i++;
      }
      Write(uint32, address, i); // set global var first
      WriteUnaligned(uint16, (uaddr)&empire_script[0], 0x0462); // set opcode
      empire_script[3] = (byte)args.slot; // insert slot
      empire_script[5] = (byte)i; // insert value
      CustomScriptExecute((uaddr)&empire_script); // make game execute it
      break;

    default:
      break;
  }
  return NULL;
}

///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

extern array_uidx editor_garage_current;
extern array_uidx editor_garageslot_current; // not used here
void *editor_garage(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {
  static char buffer[16];
  switch ( callInfo.callType )
  {
    case FUNC_GET_STRING:
      snprintf(buffer, sizeof(buffer), " (%u/%u)", garage_cur, var_garageslots);
      return (void *)buffer;

    case FUNC_GET_VALUE:
      return (int*)(int)editor_garage_current;

    case FUNC_SET:
      editor_garage_current = (array_uidx)defaultValue;
      return NULL;

    case FUNC_READ_INPUT:
      if ( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) )
        editor_create(EDITOR_GARAGE, 2, "Garage", (GameManager.game == GTA_LCS ? lcs_garage_menu : vcs_garage_menu), global_garagedata, var_garageslotsize, var_garageslots);
      break;

    default:
      break;
  }
  return NULL;
}

extern array_uidx editor_pedobj_current;
void *editor_pedobj(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {
  static char buffer[16];

  switch ( callInfo.callType )
  {
    case FUNC_GET_STRING:
      snprintf(buffer, sizeof(buffer), " (%u/%u)", peds_cur, peds_max);
      return (void *)buffer;

    case FUNC_GET_VALUE:
      return (int*)(int)editor_pedobj_current;

    case FUNC_SET:
      editor_pedobj_current = (array_uidx)defaultValue;
      return 0;

    case FUNC_READ_INPUT:
      if ( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) )
        editor_create(EDITOR_PEDOBJ, 1, "People Objects", (GameManager.game == GTA_LCS ? lcs_pedobj_menu : vcs_pedobj_menu), peds_base, var_pedobjsize, peds_max);
      break;

    default:
      break;
  }

  return NULL;
}

extern array_uidx editor_vehicleobj_current;
void *editor_vehicleobj(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {
  static char buffer[16];

  switch ( callInfo.callType )
  {
    case FUNC_GET_STRING:
      snprintf(buffer, sizeof(buffer), " (%i/%i)", vehicles_cur, vehicles_max);
      return (void *)buffer;

    case FUNC_GET_VALUE:
      return (int*)(int)editor_vehicleobj_current;

    case FUNC_SET:
      editor_vehicleobj_current = (array_uidx)defaultValue;
      return 0;

    case FUNC_READ_INPUT:
      if ( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) )
        editor_create(EDITOR_VEHICLEOBJ, 1, "Vehicle Objects", (GameManager.game == GTA_LCS ? lcs_vehicleobj_menu : vcs_vehicleobj_menu), vehicles_base, var_vehobjsize, vehicles_max);
      break;

    default:
      break;
  }

  return NULL;
}

extern array_uidx editor_worldobj_current;
void *editor_worldobj(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {
  static char buffer[16];
  switch ( callInfo.callType )
  {
    case FUNC_GET_STRING:
      snprintf(buffer, sizeof(buffer), " (%i/%i)", worldobjs_cur, worldobjs_max);
      return (void *)buffer;

    case FUNC_GET_VALUE:
      return (int*)(int)editor_worldobj_current;

    case FUNC_SET:
      editor_worldobj_current = (array_uidx)defaultValue;
      return NULL;

    case FUNC_READ_INPUT:
      if ( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) )
        editor_create(EDITOR_WORLDOBJ, 1, "World Objects", (GameManager.game == GTA_LCS ? lcs_worldobj_menu : vcs_worldobj_menu), worldobjs_base, var_wldobjsize, worldobjs_max);
      break;

    default:
      break;
  }
  return NULL;
}

/*extern int editor_businessobj_current;
void *editor_businessobj(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {
  static char buffer[16];
  if( callInfo.callType == FUNC_GET_STRING ) {
    snprintf(buffer, sizeof(buffer), " (%i/%i)", businessobjs_cur, businessobjs_max);
    return (void *)buffer;

  } else if( callInfo.callType == FUNC_GET_VALUE ) {
    return (int*)editor_businessobj_current;

  } else if( callInfo.callType == FUNC_SET ) {
    editor_businessobj_current = value;
    return 0;
  }
  editor_create(EDITOR_BUSINESSOBJ, 1, "Business Objects", vcs_businessobj_menu, businessobjs_base, var_bsnobjsize, businessobjs_max);
  return NULL;
}*/

extern array_uidx editor_pickup_current;
void *editor_pickups(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {
  static char buffer[16];
  switch ( callInfo.callType )
  {
    case FUNC_GET_STRING:
      snprintf(buffer, sizeof(buffer), " (%u/%u)", pickups_cur, var_pickupslots);
      return (void *)buffer;

    case FUNC_GET_VALUE:
      return (int*)(int)editor_pickup_current;

    case FUNC_SET:
      editor_pickup_current = (array_uidx)defaultValue;
      return NULL;

    case FUNC_READ_INPUT:
      if ( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) )
        editor_create(EDITOR_PICKUPS, 1, "Pickups", (GameManager.game == GTA_LCS ? lcs_pickups_menu : vcs_pickups_menu), global_pickups, var_pickupslotsize, var_pickupslots);
      break;

    default:
      break;
  }
  return NULL;
}

extern array_uidx editor_mapicon_current;
void *editor_mapicons(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {
  static char buffer[16];
  switch ( callInfo.callType )
  {
    case FUNC_GET_STRING:
      snprintf(buffer, sizeof(buffer), " (%u/%u)", mapicons_cur, var_radarblipslots);
      return (void *)buffer;

    case FUNC_GET_VALUE:
      return (int*)(int)editor_mapicon_current;

    case FUNC_SET:
      editor_mapicon_current = (array_uidx)defaultValue;
      return NULL;

    case FUNC_READ_INPUT:
      if ( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) )
        editor_create(EDITOR_MAPICONS, 1, "Mapicons", (GameManager.game == GTA_LCS ? lcs_mapicons_menu : vcs_mapicons_menu), (GameManager.game == GTA_LCS ? global_radarblips : (Read(uaddr, global_radarblips+gp_)+var_radarblipspadding)), var_radarblipslotsize, var_radarblipslots);
      break;

    default:
      break;
  }
  return NULL;
}

extern array_uidx editor_vehiclespawn_current;
void *editor_vehspawns(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {
  static char buffer[16];
  switch ( callInfo.callType )
  {
    case FUNC_GET_STRING:
      snprintf(buffer, sizeof(buffer), " (%u/%u)", vehspawns_cur, var_vehiclesworldspawnslots);
      return (void *)buffer;

    case FUNC_GET_VALUE:
      return (int*)(int)editor_vehiclespawn_current;

    case FUNC_SET:
      editor_vehiclespawn_current = (array_uidx)defaultValue;
      return NULL;

    case FUNC_READ_INPUT:
      if ( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) )
        editor_create(EDITOR_VEHWORLDSPAWNS, 1, "Parked Vehicle Spawns", (GameManager.game == GTA_LCS ? lcs_vehiclespawns_menu : vcs_vehiclespawns_menu), addr_vehiclesworldspawn, var_vehiclesworldspawnslotsize, var_vehiclesworldspawnslots);
      break;

    default:
      break;
  }
  return NULL;
}


extern array_uidx editor_empire_current;
void *editor_empire(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {
  switch ( callInfo.callType )
  {
    case FUNC_GET_STRING:
      return "";

    case FUNC_GET_VALUE:
      return (int*)(int)editor_empire_current;

    case FUNC_SET:
      editor_empire_current = (array_uidx)defaultValue;
      return NULL;

    case FUNC_READ_INPUT:
      if ( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) )
        editor_create(EDITOR_EMPIRE, 1, "Empire", vcs_empire_menu, Read(uaddr, global_ScriptSpace + gp_) + (373 * 4), 999, 30);
      break;

    default:
      break;
  }
  return NULL;
}

///////////      ////////////      ////////////      ////////////      ////////////      ////////////      ////////////      ////////////      ////////////      ////////////

extern array_uidx editor_ide_current;
void *editor_ide(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {
  switch ( callInfo.callType )
  {
    case FUNC_GET_STRING:
      return "";

    case FUNC_GET_VALUE:
      return (int*)(int)editor_ide_current;

    case FUNC_SET:
      editor_ide_current = (array_uidx)defaultValue;
      return NULL;

    case FUNC_READ_INPUT:
      if ( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) )
        editor_create(EDITOR_IDE, 1, "IDEs", (GameManager.game == GTA_LCS ? lcs_ide_menu : vcs_ide_menu), Read(uaddr, ptr_IDETable+gp_), 0x4, Read(uaddr, ptr_IDEs+gp_));
      break;

    default:
      break;
  }
  return NULL;
}

extern array_uidx editor_buildingsIPL_current;
void *editor_buildingsipl(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {
  switch ( callInfo.callType )
  {
    case FUNC_GET_STRING:
      return "";

    case FUNC_GET_VALUE:
      return (int*)(int)editor_buildingsIPL_current;

    case FUNC_SET:
      editor_buildingsIPL_current = (array_uidx)defaultValue;
      return NULL;

    case FUNC_READ_INPUT:
      if ( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) )
        editor_create(EDITOR_BUILDINGSIPL, 1, "Buildings.ipl", lcs_ipl_menu, buildingsIPL_base, var_buildingsIPLslotsize, buildingsIPL_max);
      break;

    default:
      break;
  }
  return NULL;
}

extern array_uidx editor_treadablesIPL_current;
void *editor_treadablesipl(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {
  switch ( callInfo.callType )
  {
    case FUNC_GET_STRING:
      return "";

    case FUNC_GET_VALUE:
      return (int*)(int)editor_treadablesIPL_current;

    case FUNC_SET:
      editor_treadablesIPL_current = (array_uidx)defaultValue;
      return NULL;

    case FUNC_READ_INPUT:
      if ( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) )
        editor_create(EDITOR_TREADABLESIPL, 1, "Treadables.ipl", lcs_ipl_menu, treadablesIPL_base, var_treadablesIPLslotsize, treadablesIPL_max);
      break;

    default:
      break;
  }
  return NULL;
}

extern array_uidx editor_dummysIPL_current;
void *editor_dummysipl(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {
  switch ( callInfo.callType )
  {
    case FUNC_GET_STRING:
      return "";

    case FUNC_GET_VALUE:
      return (int*)(int)editor_dummysIPL_current;

    case FUNC_SET:
      editor_dummysIPL_current = (array_uidx)defaultValue;
      return NULL;

    case FUNC_READ_INPUT:
      if ( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) )
        editor_create(EDITOR_DUMMYSIPL, 1, "Dummys.ipl", lcs_ipl_menu, dummysIPL_base, var_dummysIPLslotsize, dummysIPL_max);
      break;

    default:
      break;
  }
  return NULL;
}

extern array_uidx editor_carcolsDAT_current;
void *editor_carcolsdat(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {
  switch ( callInfo.callType )
  {
    case FUNC_GET_STRING:
      return "";

    case FUNC_GET_VALUE:
      return (int*)(int)editor_carcolsDAT_current;

    case FUNC_SET:
      editor_carcolsDAT_current = (array_uidx)defaultValue;
      return NULL;

    case FUNC_READ_INPUT:
      if ( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) )
        editor_create(EDITOR_CARCOLSDAT, 1, "Carcols.dat", GameManager.game == GTA_LCS ? lcs_colsdat_menu : vcs_colsdat_menu, carcolsDAT_base, var_carcolsdatslotsize, var_carcolsdatslots);
      break;

    default:
      break;
  }
  return NULL;
}

extern array_uidx editor_pedcolsDAT_current;
void *editor_pedcolsdat(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {
  switch ( callInfo.callType )
  {
    case FUNC_GET_STRING:
      return "";

    case FUNC_GET_VALUE:
      return (int*)(int)editor_pedcolsDAT_current;

    case FUNC_SET:
      editor_pedcolsDAT_current = (array_uidx)defaultValue;
      return NULL;

    case FUNC_READ_INPUT:
      if ( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) )
        editor_create(EDITOR_PEDCOLSDAT, 1, "Pedcols.dat", GameManager.game == GTA_LCS ? lcs_colsdat_menu : vcs_colsdat_menu, pedcolsDAT_base, var_carcolsdatslotsize, var_carcolsdatslots);
      break;

    default:
      break;
  }
  return NULL;
}

extern array_uidx editor_vehicle_current;
void *editor_handlingcfg(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) { // for VCS there is no link in dtz to handling anymore! ptr to slot is in IDE + 0x38
  switch ( callInfo.callType )
  {
    case FUNC_GET_STRING:
      return "";

    case FUNC_GET_VALUE:
      return (int*)(int)editor_vehicle_current;

    case FUNC_SET:
      editor_vehicle_current = (array_uidx)defaultValue;
      return NULL;

    case FUNC_READ_INPUT:
      if ( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) )
        editor_create(EDITOR_HANDLINGCFG, 1, "Handling.cfg", (GameManager.game == GTA_LCS ? lcs_handlingcfg_menu : vcs_handlingcfg_menu), Read(uaddr, ptr_IDETable + gp_), 0x4, Read(uaddr, ptr_IDEs + gp_));
      break;

    default:
      break;
  }
  return NULL;
}

extern array_uidx editor_particleCFG_current;
void *editor_particlecfg(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {
  switch ( callInfo.callType )
  {
    case FUNC_GET_STRING:
      return "";

    case FUNC_GET_VALUE:
      return (int*)(int)editor_particleCFG_current;

    case FUNC_SET:
      editor_particleCFG_current = (array_uidx)defaultValue;
      return NULL;

    case FUNC_READ_INPUT:
      if ( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) )
        editor_create(EDITOR_PARTICLECFG, 1, "Particle.cfg", (GameManager.game == GTA_LCS ? lcs_particlecfg_menu : vcs_particlecfg_menu), Read(uaddr, ptr_particleCFG+gp_), var_particleCFGslotsize, var_particleCFGslots);
      break;

    default:
      break;
  }
  return NULL;
}

extern array_uidx editor_pedstatsDAT_current;
void *editor_pedstatsdat(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {
  switch ( callInfo.callType )
  {
    case FUNC_GET_STRING:
      return "";

    case FUNC_GET_VALUE:
      return (int*)(int)editor_pedstatsDAT_current;

    case FUNC_SET:
      editor_pedstatsDAT_current = (array_uidx)defaultValue;
      return NULL;

    case FUNC_READ_INPUT:
      if ( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) )
        editor_create(EDITOR_PEDSTATSDAT, 1, "Pedstats.dat", (GameManager.game == GTA_LCS ? lcs_pedstatsdat_menu : vcs_pedstatsdat_menu), Read(uaddr, Read(uaddr, ptr_pedstatTable+gp_)), var_pedstatDATslotsize, var_pedstatDATslots);
      break;

    default:
      break;
  }
  return NULL;
}

extern array_uidx editor_weaponDAT_current;
void *editor_weapondat(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {
  switch ( callInfo.callType )
  {
    case FUNC_GET_STRING:
      return "";

    case FUNC_GET_VALUE:
      return (int*)(int)editor_weaponDAT_current;

    case FUNC_SET:
      editor_weaponDAT_current = (array_uidx)defaultValue;
      return NULL;

    case FUNC_READ_INPUT:
      if ( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) )
        editor_create(EDITOR_WEAPONDAT, 1, "Weapon.dat", (GameManager.game == GTA_LCS ? lcs_weapondat_menu : vcs_weapondat_menu), Read(uaddr, Read(uaddr, ptr_weaponTable+gp_) + (multiplayer ? 0 : 4)), var_weaponDATslotsize, var_weaponDATslots);
      break;

    default:
      break;
  }
  return NULL;
}

extern array_uidx editor_timecycDAT_current;
void *editor_timecycdat(MenuItemFuncCallInfo callInfo, bool defaultStatus, int32 defaultValue) {
  switch ( callInfo.callType )
  {
    case FUNC_GET_STRING:
      return "";

    case FUNC_GET_VALUE:
      return (int*)(int)editor_timecycDAT_current;

    case FUNC_SET:
      editor_timecycDAT_current = (array_uidx)defaultValue;
      return NULL;

    case FUNC_READ_INPUT:
      if ( Control.WasPressedThisFrame(Control.config.controlsMenu.InteractItem) )
        editor_create(EDITOR_TIMECYCDAT, 1, "Timecyc.dat", timecycdat_menu, Read(uaddr, ptr_timecycDAT+gp_) + 0x280, -1, 8 * 24);
      break;

    default:
      break;
  }
  return NULL;
}
#endif
