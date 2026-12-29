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

#ifndef __FUNCTIONS_H__
#define __FUNCTIONS_H__

#include "mctypes.h"
#include "putils.h"
#include "storiesrwsdk.h"

typedef struct {
  u8str name;
  Vector3D position;
} GTAWorldLocation;

typedef struct { // vehicles struct
  uint16    id;
  int16     type;
  u8str  GXTname;   // like internal name
  u8str  name;      // In-Game name
  int16     hndlng_no; // number of vehicle in handling order (@ 0x52 in vehicle style block)
  bool16    spawnsave; // bool crashes game when spawned
} GTAVehicle;

typedef struct { // character struct
  uint8     id;
  u8str  model;   // model name
  u8str  name;    // Real name
  int16     row;
  bool32    spawnsave; // bool crashes game when spawned
} GTACharacter;

typedef struct {
  u8str  name;
  uint16    id;
  uint8     type;    // LCS: 00 clothes?? | 03 save_cd, rampage | 08 money | 0F weapons, health, adrenaline    -> 0xF are re-appearing ones? rest one-time pickups
  uint16    amount; // standard value for ammo / money object holds
} GTAPickup;

typedef struct {
  u8str  name;
  uint8     id;   // short in LCS, char in VCS
  uint8     color;
} GTAMapIcon;

enum {
  VEHICLE,
  PEDESTRIAN,
  WORLDOBJ,
  MAP
};

enum {
  VEHICLE_CAR,
  VEHICLE_BIKE,
  VEHICLE_HELI,
  VEHICLE_PLANE,
  VEHICLE_BOAT,
  //VEHICLE_TRAIN,   // LCS only
  //VEHICLE_FERRY,   // LCS only
  //VEHICLE_BICYCLE, // VCS only
  //VEHICLE_JETSKI,  // VCS only

};

enum {
  WEAPON_FIST,    // 0
  WEAPON_MEELE,   // 1
  WEAPON_GRENADE, // ..
  WEAPON_HANDGUN,
  WEAPON_SHOTGUN,
  WEAPON_SMG,
  WEAPON_ASSAULT,
  WEAPON_ROCKET,
  WEAPON_SNIPER,
  WEAPON_CAMERA
};

typedef enum : uint32 {
	LCS_PED_NONE,
	LCS_PED_IDLE,
	LCS_PED_LOOK_ENTITY,
	LCS_PED_LOOK_HEADING,
	LCS_PED_WANDER_RANGE,
	LCS_PED_WANDER_PATH,
	LCS_PED_SEEK_POS,
	LCS_PED_SEEK_ENTITY,
	LCS_PED_FLEE_POS,
	LCS_PED_FLEE_ENTITY,
	LCS_PED_PURSUE,
	LCS_PED_FOLLOW_PATH,
	LCS_PED_SNIPER_MODE,
	LCS_PED_ROCKET_MODE,
	LCS_PED_DUMMY,
	LCS_PED_PAUSE,
	LCS_PED_ATTACK,
	LCS_PED_FIGHT,
	LCS_PED_FACE_PHONE,
	LCS_PED_MAKE_CALL,
	LCS_PED_CHAT,
	LCS_PED_MUG,
	LCS_PED_AIM_GUN,
	LCS_PED_AI_CONTROL,
	LCS_PED_SEEK_CAR,
	LCS_PED_SEEK_IN_BOAT,
	LCS_PED_FOLLOW_ROUTE,
	LCS_PED_CPR,
	LCS_PED_SOLICIT,
	LCS_PED_BUY_ICECREAM,
	LCS_PED_INVESTIGATE,
	LCS_PED_STEP_AWAY,
	LCS_PED_ON_FIRE,
	LCS_PED_SUN_BATHE,
	LCS_PED_FLASH,
	LCS_PED_JOG,
	LCS_PED_ANSWER_MOBILE,

	LCS_PED_UNKNOWN,	// Same with IDLE, but also infects up to 5 peds with same pedType and WANDER_PATH, so they become stone too. HANG_OUT in Fire_Head's idb

	LCS_PED_STATES_NO_AI,

	LCS_PED_ABSEIL,
	LCS_PED_SIT,
	LCS_PED_JUMP,
	LCS_PED_FALL,
	LCS_PED_GETUP,
	LCS_PED_STAGGER,
	LCS_PED_DIVE_AWAY,

	LCS_PED_STATES_NO_ST,
	LCS_PED_ENTER_TRAIN,
	LCS_PED_EXIT_TRAIN,
	LCS_PED_ARREST_PLAYER,

	LCS_PED_DRIVING,
	LCS_PED_PASSENGER,
	LCS_PED_TAXI_PASSENGER,
	LCS_PED_OPEN_DOOR,
	LCS_PED_DIE,
	LCS_PED_DEAD,
	LCS_PED_CARJACK,
	LCS_PED_DRAG_FROM_CAR,
	LCS_PED_ENTER_CAR,
	LCS_PED_STEAL_CAR,
	LCS_PED_EXIT_CAR,
	LCS_PED_HANDS_UP,
	LCS_PED_ARRESTED,
	LCS_PED_DEPLOY_STINGER,
	LCS_PED_STATE64
} PedStateLCS;

// TODO: complete enumerator
typedef enum : uint32 {
	VCS_PED_NONE,
	VCS_PED_IDLE,

	VCS_PED_FALL 	= 45,
	VCS_PED_GETUP	= 46
} PedStateVCS;

typedef uint32 PedState;

////////////////////////////////////

extern void (* SetActorSkinTo)(int ped_obj, const char *name); // name must be lower case!!
extern void (* LoadAllModelsNow)(char x);
extern void (* RefreshActorSkin)(int ped_obj);

////////////////////////////////////

#if SAVEDITOR
extern u8char *getSavedataKey();
#endif

////////////////////////////////////////////////////////////////////////

extern uint16 SetPlayerPositionFadeTimeWait;
extern void SetPlayerPosition(float x, float y, float z);
extern void SetPlayerPositionFix();

/// Player flags
extern uint8 getMaxHealthMultiplier();
extern void setMaxHealthMultiplier(uint8 value);
extern uint8 getMaxArmorMultiplier();
extern void setMaxArmorMultiplier(uint8 value);
extern bool getUnlimitedSprintStatus();
extern void setUnlimitedSprintStatus(bool value);
extern bool getUnlimitedSwimStatus();
extern void setUnlimitedSwimStatus(bool value);
extern bool getFireproofStatus();
extern void setFireproofStatus(bool value);

extern float getPedHeadingRad(uaddr ped_base_addr);
extern float getPedHeadingDeg(uaddr ped_base_addr);
extern void setPedHeading(uaddr ped_base_addr, float rad);

extern uaddr getObjectsTouchedObjectAddress(uaddr base_adr);
extern uint8 getTypeFromAddress(uaddr address);

/// PEDs
extern float getPedHealth(uaddr ped_base_adr);
extern float getPedArmor(uaddr ped_base_adr);

extern int getWantedLevel(uaddr ped_base_adr);
extern int getMediaAttentionValue(uaddr ped_base_adr);

extern void setPedHealthAndArmor(uaddr ped_base_adr, float health, float armor);
extern void setPedNeverOnFire(uaddr ped_base_adr);
extern void setPedAmmoForWeapon(uaddr ped_base_adr, int type, int loaded, int total);
extern void setPedMass(uaddr ped_base_adr, float mass1, float mass2);
extern void setPedExitVehicleNow(uaddr ped_base_adr);
extern void setPedInvisible(uaddr ped_base_adr, bool boolean);
extern void setPedIgnoredByEveryone(uaddr ped_base_adr, bool boolean);
extern void setPedCanBeTargeted(uaddr ped_base_adr, bool boolean);
extern void setPedFlagToUnload(uaddr ped_base_adr);

extern void setPedOrVehicleFreezePosition(uaddr ped_base_adr, bool boolean);

extern uint8 getPedsCurrentAnimation();
extern int getPedsCurrentWeapon(uaddr ped_base_adr);

extern ushort getPedID(uaddr ped_base_adr);
extern uaddr getPedsVehicleObjectAddress(uaddr base_adr);

extern bool getPedObjectIsActive(uaddr ped_base_adr);
extern usize getPedActiveObjects(uaddr peds_base, usize peds_max, usize peds_size);
extern bool checkPedIsInWater(uaddr ped_base_adr);
extern bool getPedDrowning(uaddr ped_base_adr);

extern PedState getPedState(uaddr ped_base_addr);
extern bool isPedKnockedDown(uaddr ped_base_addr);

/// Vehicle
extern uint8 lcs_getVehicleColorBase(uaddr vehicle_base_adr);
extern uint8 lcs_getVehicleColorStripe(uaddr vehicle_base_adr);
extern void lcs_setVehicleColorBase(uaddr vehicle_base_adr, uint8 x);
extern void lcs_setVehicleColorStripe(uaddr vehicle_base_adr, uint8 x);
extern CRGBA vcs_getVehicleColorBase(uaddr vehicle_base_adr);
extern CRGBA vcs_getVehicleColorStripe(uaddr vehicle_base_adr);
extern void vcs_setVehicleColorBase(uaddr vehicle_base_adr, CRGBA color);
extern void vcs_setVehicleColorStripe(uaddr vehicle_base_adr, CRGBA color);

extern void setVehicleRadioStation(uaddr vehicle_base_adr, uint8 id);
extern void setRadioStationNow(uint8 id);
extern void setVehicleGravityApplies(uaddr vehicle_base_adr, bool boolean);
extern void setVehicleWheelCamber(uaddr vehicle_base_adr, float val);
extern float getVehicleWheelCamber(uaddr vehicle_base_adr);
extern float getVehicleSpeed();
extern uint8 getVehicleCurrentGear(uaddr vehicle_base_adr);
extern void setVehicleFlagToUnload(uaddr vehicle_base_adr);
extern void setVehicleDoorsLocked(uaddr vehicle_base_adr, bool boolean);
extern void setVehicleMakePhysical(uaddr vehicle_base_adr);
extern int getVehicleAiStatus(uaddr vehicle_base_adr);

extern uint16 getVehicleID(uaddr vehicle_base_adr);
extern uint16 getVehicleTypeByID(uint16 id);

extern bool isVehicleInWater(uaddr vehicle_base_adr);
extern bool isVehicleInAir(uaddr vehicle_base_adr);
extern bool isVehicleUpsideDown(uaddr vehicle_base_adr);

extern void setVehicleHealth(uaddr vehicle_base_adr, float value);
extern float getVehicleHealth(uaddr vehicle_base_adr);
extern void setVehicleNoPhysicalDamage(uaddr vehicle_base_adr);
extern void setVehicleRepairTyres(uint16 vehicle_type);

extern void makeVehicleExplode(uaddr vehicle_base_adr);

extern bool getVehicleObjectIsActive(uaddr vehicle_base_adr);
extern usize getVehicleActiveObjects(uaddr vehicle_base, usize vehicle_max, usize vehicle_size);

extern int getVehicleDriverHandle(uaddr vehicle_base_adr);
extern int getVehiclePassengerHandle(uaddr vehicle_base_adr);
extern int getVehicleBackseatLeftHandle(uaddr vehicle_base_adr);
extern int getVehicleBackseatRightHandle(uaddr vehicle_base_adr);

extern void setHeliHeightLimit(float height);
extern void setPoliceChaseHeliModel(short model);

extern float getBmxJumpMultiplier();
extern void setBmxJumpMultiplier(float value);

/// World
extern void setWaterLevel(float level);
extern void resetWaterLevel();
extern void setWindClipped(float wind);
extern float getWind();
extern bool getWorldObjectIsActive(uaddr worldobjs_base_adr);
extern usize getWorldActiveObjects(uaddr worldobjs_base, usize worldobjs_max, usize worldobjs_size);

extern float CWorld_FindGroundZForCoord(float x, float y);
extern float CWorld_FindRoofZForCoord(float x, float y);

/// pickups
extern bool getPickupIsActive(uaddr pickup_base_adr);
extern uint16 getPickupID(uaddr pickup_base_adr);
extern u8str getPickupNameByID(uint16 id);
extern usize getPickupsActiveObjects(uaddr pickups_base, usize pickups_max, usize pickups_size);
extern usize getPickupsActiveObjectsWithID(uint16 id);
extern iaddr spawnPickup(uint16 id, uint8 type, int16 amount, float x, float y, float z);

///mapicons
extern bool getMapiconIsActive(uaddr mapicon_base_adr);
extern bool getMapiconIsVisible(uaddr mapicon_base_adr);
extern usize getMapiconsActiveObjects(uaddr mapicon_base, usize mapicons_max, usize mapicons_size);
extern u8str getMapiconNameByID(uint16 id);
extern uint8 getMapiconID(uaddr mapicon_base_adr);
extern int getMapiconType(uaddr mapicon_base_adr);
extern u8str getMapiconTypeName(uaddr mapicon_base_adr);
extern uint8 getMapiconColor(uaddr mapicon_base_adr);
extern u8str getMapiconColorName(uaddr mapicon_base_adr);
extern array_uidx getMapiconLinkedObjectSlotNumber(uaddr mapicon_base_adr);

extern void removeMapIcon(uaddr mapicon_base_adr);
extern void removeAllMapIcons();
extern void removeAllCustomMapIcons();
extern iaddr createCustomMapIcon(uint8 icon, CRGBA color, bool onlywhenclose, uint8 size, float x, float y, float z);
extern usize createCustomMapIconsForPickupsWithID(uint16 id, uint8 icon, CRGBA color);
extern usize createCustomMapIconsForWeaponsInRange(float range);

extern void setLastButtonPressedInHistory(uint8 button);
extern void activateCheatCode(uint8 a, uint8 b, uint8 c, uint8 d, uint8 e, uint8 f, uint8 g, uint8 h);

extern iaddr getAddressOfHandlingSlotForID(uint16 id);

/// Misc
extern uint8 getClockHours();
extern uint8 getClockMinutes();
extern uint8 getClockSeconds();
extern int16 getClockMultiplier();
extern void setClockMultiplier(int16 val);
extern void setClockTime(uint8 hours, uint8 minutes, uint8 seconds);
extern void setClockHours(uint8 hours);
extern void setClockFreeze(bool boolean);
extern int16 getWeather();

extern uint32 getGametime();
extern bool getMultiplayer();

extern void setGamespeed(float val);
extern float getGamespeed();

extern void setDisplaySettingsToggleRadar(bool boolean);
extern bool getDisplaySettingsToggleRadar();
extern void setDisplaySettingsToggleHUD(bool boolean);
extern bool getDisplaySettingsToggleHUD();
extern void setFreezeGame(bool boolean);
extern void setMapLegendToggle(bool boolean);
extern bool getMapLegendToggle();

extern void setTimedTextbox(u8str sentence, float duration);
extern bool isTextboxShowing();
extern void blockTextBox();
extern bool isDialogShowing();
extern void blockDialogs();

extern bool isHudDisabledWhileCutsceneCamera();

extern int32 getIsland();
extern int32 getLanguage();

extern bool isPedInAir(uaddr ped_base_addr);
extern bool isPedCrouching(uaddr ped_base_addr);
extern void TaskDuck();

uaddr getPedVehicle(uaddr ped_base_addr);
bool isPedInVehicle(uaddr ped_base_addr);

extern void setRandomPedCheat(int8 id);

extern void SpawnVehicle(float x, float y, float z, float heading, uint16 vehicleID);
extern void SpawnVehicleInFrontOfPlayer(uint16 vehicleID);

extern void AddOffsetToPedPosition(uaddr ped_base_addr, float offsetX, float offsetY, float offsetZ);
extern void GetOffsetFrontOfPed(uaddr ped_base_addr, float distance, float *outX, float *outY);

/// Parked Vehicle Spawns
extern bool getVehicleWorldSpawnSlotIsActive(uaddr base);
extern usize getVehicleWorldSpawnSlotActiveObjects(uaddr base);
extern uaddr getVehicleWorldSpawnSlotAddress(uint32 slot);
extern bool isCustomParkedVehicleSpawnViaSlot(uint32 slot);
extern uaddr createParkedVehicleSpawnViaSlot(uint32 slot, uint16 id, float x, float y, float z, float deg, int16 color1, int16 color2, bool alarm, int16 door_lock);
extern uaddr createParkedVehicleSpawnViaReplaceID(uint16 replace_id UNUSED, uint16 id UNUSED, float x UNUSED, float y UNUSED, float z UNUSED, float deg UNUSED, int16 color1 UNUSED, int16 color2 UNUSED, bool alarm UNUSED, int16 door_lock UNUSED);

/// Garage
extern bool getGarageVehicleSlotIsActive(uaddr base);
extern usize getGarageVehicleActiveObjects(uaddr base);
extern void createGarageVehicle(uaddr garage_base_adr, uint16 id, float x, float y, float z, float vec1, float vec2, float vec3, uint8 flags1, uint8 flags2, uint8 radio, uint8 var1, uint8 var2);

extern int8 getIdeType(array_uidx id);
extern array_idx getFirstIdeOfType(int8 type);
extern array_idx getLastIdeOfType(int8 type);
extern u8str getIdeTypeName(uint8 no);
extern uaddr getAddressOfIdeSlotForID(array_uidx id);
extern usize getIdeSlotSizeByType(uint8 no);

extern u8str getModelNameViaHash(uint32 hash, uint32 time);
extern u8str getModelNameViaID(uint32 id, uint32 time);
extern u8str getGxtTranslation(u8str identifier);
extern u8str getRealVehicleNameViaID(uint16 id);
extern u8str getGxtIdentifierForVehicleViaID(uint16 id);
extern u8str vcs_getNameForPedViaID(uint16 id);

extern u8str getRadioStationName(uint8 no);

extern u8str removeColor(u8str string);

/// Camera
extern void setCameraCenterBehindPlayer();
extern void setFieldOfView(float fov);
extern float getFieldOfView();

extern void setPedSkin(int ped_handle, const u8str name);
extern usize removeIPLObjectsCollision(uint16 id);

extern uaddr getParticleOffsetFor(const u8str name);
extern u8str getPedstatName(uint8 no);


/// SCM
extern void CustomScriptClear(uaddr address, usize size);
extern void CustomScriptPlace(const byte *script, uaddr address, usize size);
extern void CustomScriptExecute(SCRIPT *script);

extern int getScriptGlobalValue(uint32 var);

extern uint16 SCM_ConvertGlobalValueIDToHex(uint16 globalValueID);
extern uint16 SCM_ConvertHexToGlobalValueID(uint16 hexedGlobalValueID);
extern byte SCM_ConvertLocalValueIDToHex(byte localValueID);
extern uint16 SCM_GetPlayerActorGlobalValueID();
extern uint16 SCM_GetPlayerCharGlobalValueID();
extern uint16 SCM_GetPlayerSkinGlobalValueID();
extern uint16 SCM_GetOnMissionGlobalValueID();

extern void SCM_SetFadeColor(CRGBA color);
extern void SCM_FadeIn(uint16 ms);
extern void SCM_FadeOut(uint16 ms);
extern void SCM_SetCameraBehindPlayer();
extern void SCM_SetMusicFades(bool fades);

#endif
