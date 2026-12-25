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

#ifndef CONTROLS_H_
#define CONTROLS_H_

#include <pspctrl.h>

#include "mctypes.h"
#include "game.h"

typedef uint32 Input32;

typedef enum : Input32
{
  INPUT_CROSS         = PSP_CTRL_CROSS,
  INPUT_SQUARE        = PSP_CTRL_SQUARE,
  INPUT_TRIANGLE      = PSP_CTRL_TRIANGLE,
  INPUT_CIRCLE        = PSP_CTRL_CIRCLE,

  INPUT_DOWN          = PSP_CTRL_DOWN,
  INPUT_LEFT          = PSP_CTRL_LEFT,
  INPUT_UP            = PSP_CTRL_UP,
  INPUT_RIGHT         = PSP_CTRL_RIGHT,

  INPUT_L             = PSP_CTRL_LTRIGGER,
  INPUT_R             = PSP_CTRL_RTRIGGER,

  INPUT_L1            = PSP_CTRL_L1,
  INPUT_R1            = PSP_CTRL_R1,

  INPUT_L2            = PSP_CTRL_L2,
  INPUT_R2            = PSP_CTRL_R2,

  INPUT_L3            = PSP_CTRL_L3,
  INPUT_R3            = PSP_CTRL_R3,

  INPUT_SELECT        = PSP_CTRL_SELECT,
  INPUT_START         = PSP_CTRL_START,

  INPUT_DIRECTIONAL   = INPUT_UP | INPUT_DOWN  | INPUT_LEFT  | INPUT_RIGHT,
  INPUT_UP_DOWN       = INPUT_UP    | INPUT_DOWN,
  INPUT_LEFT_RIGHT    = INPUT_LEFT  | INPUT_RIGHT,
  INPUT_LR            = INPUT_L     | INPUT_R,

  INPUT_LSTICK        = 0x3000,
  INPUT_RSTICK        = 0x3001,
} PSPButtons;

typedef union
{
  struct
  {
    bool Select             : 1;
    bool L3                 : 1;
    bool R3                 : 1;
    bool Start              : 1;
    bool Up                 : 1;
    bool Right              : 1;
    bool Down               : 1;
    bool Left               : 1;
    bool L                  : 1;
    bool R                  : 1;
    bool L1                 : 1;
    bool R1                 : 1;
    bool Triangle           : 1;
    bool Circle             : 1;
    bool Cross              : 1;
    bool Square             : 1;
    bool Home               : 1;
    bool Hold               : 1;
    bool Note               : 1;
    bool Screen             : 1;
    bool VolumeUp           : 1;
    bool VolumeDown         : 1;
    bool WLANSwitchUp       : 1;
    bool RemoteHold         : 1;
    bool DiscPresent        : 1;
    bool MemoryStickPresent : 1;
    byte padding            : 2;
  } PSPInput;

  Input32 input32;
} ControlInput;

typedef struct {
  Input32 input32;
  u8str   inputName;
  u8str   game[GTA_TOTAL_GAMES];
} InputLabel;

// Add the ~w~ terminator as every input label will either have a ~y~ / ~h~ at the start (LCS / VCS, respectively)
#define ILBL_TEXT(input, text)              (InputLabel){ .input32 = input, .inputName = (text "~w~") }
#define ILBL_ICON(input, LCSCode, VCSCode)  (InputLabel){ .input32 = input, .game = { LCSCode, VCSCode } }

typedef struct
{
  float Select;
  float Start;

  float Up;
  float Right;
  float Down;
  float Left;

  float LeftTrigger;
  float RightTrigger;

  float Triangle;
  float Circle;
  float Cross;
  float Square;
} ButtonHoldTimers;

typedef struct
{
  float *holdTimer;
  Input32 input;
} ButtonTimerMap;

typedef struct
{
  float x, y;
  float deadzone;
  uint8 originalX, originalY;
  byte padding[2];
} ControlStick;

typedef struct
{
  ControlInput current;
  ControlInput pressed;
  ControlInput released;
  ControlInput old;
  ButtonHoldTimers timeHeld;
} Controller;

typedef struct {
  Input32 OpenMenu;
  Input32 OpenMenuAlternative;
} ControlsMain;

typedef struct {
  Input32 InteractItem;
  Input32 DisableItem;
  Input32 OpenWithHexEditor;
  Input32 RunAlternativeItemFunction;
  Input32 GoUpCategory;
  Input32 GoDownCategory;
  Input32 ExitEditor;
  Input32 FastScroll;
} ControlsMenu;

typedef struct {
  Input32 ExitCurrentDirectory;
} ControlsUserScripts;

typedef struct {
  Input32 AddHexMarker;
  Input32 NullifyByte;
  Input32 Nullify4Bytes;
  Input32 GoToAddress;
  Input32 TeleportToXYZ;
  Input32 CycleBaseAddress;
} ControlsHexEditor;

typedef struct {
  Input32 ToggleHUD;
  Input32 ActivateTurningMode;
  Input32 ActivateHeightFOVMode;
  Input32 DecreaseCameraSpeed;
  Input32 IncreaseCameraSpeed;
  Input32 ChangeCameraTurnSpeedMode;
  Input32 TeleportPlayerToCamera;
} ControlsFreeCamera;

typedef struct {
  Input32 RunFunction;
  Input32 TeleportToXYZ;
} ControlsEditors;

typedef struct {
  Input32 AccelerateVehicle;
  Input32 BrakeVehicle;
} ControlsOthers;

typedef struct
{
  ControlsMain        controlsMain;
  ControlsMenu        controlsMenu;
  ControlsUserScripts controlsUserScripts;
  ControlsHexEditor   controlsHexEditor;
  ControlsFreeCamera  controlsFreeCamera;
  ControlsEditors     controlsEditors;
  ControlsOthers      controlsOthers;
} CDRControls;

struct ControlMgr
{
  SceCtrlData rawCtrlData;
  Controller mainController;
  ControlStick LeftStick;
  ControlStick RightStick;

  CDRControls config;

  void      (*Terminate)();
  void      (*Update)();
  bool      (*WasPressedThisFrame)(Input32 input);
  bool      (*WasReleasedThisFrame)(Input32 input);
  bool      (*BeingPressed)(Input32 input);
  bool      (*BeingHeld)(Input32 input);
  float     (*GetTimeHeld)(Input32 input);
  bool      (*MenuDirectionalBeingHeld)(Input32 input);

  u8str     (*InputToString)(Input32 input, u8str out, usize outSize);

  bool blockMainGameControls;
};

extern struct ControlMgr Control;

#define INPUTSTR(input) Control.InputToString(input, (u8char[32]){ 0 }, 32)

#endif /* CONTROLS_H */