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

#include <pspctrl.h>
#include <string.h>

#include "controls.h"
#include "platform.h"
#include "putils.h"
#include "logs.h"
#include "game.h"
#include "blitn.h"

static const ButtonTimerMap mainButtonTimerMap[] = {
  { &Control.mainController.timeHeld.Select,       INPUT_SELECT    },
  { &Control.mainController.timeHeld.Start,        INPUT_START     },
  { &Control.mainController.timeHeld.Up,           INPUT_UP        },
  { &Control.mainController.timeHeld.Right,        INPUT_RIGHT     },
  { &Control.mainController.timeHeld.Down,         INPUT_DOWN      },
  { &Control.mainController.timeHeld.Left,         INPUT_LEFT      },
  { &Control.mainController.timeHeld.LeftTrigger,  INPUT_L         },
  { &Control.mainController.timeHeld.RightTrigger, INPUT_R         },
  { &Control.mainController.timeHeld.Triangle,     INPUT_TRIANGLE  },
  { &Control.mainController.timeHeld.Circle,       INPUT_CIRCLE    },
  { &Control.mainController.timeHeld.Cross,        INPUT_CROSS     },
  { &Control.mainController.timeHeld.Square,       INPUT_SQUARE    },
}; const array_size mainButtonTimerMapSize = ARRAY_SIZE(mainButtonTimerMap);

static float GetTimeHeld(Input32 input)
{
  float finalHoldTime = 0.0f;
  bool hasFoundAButton = false;

  // Check every button that user can press in a combination
  for (array_uidx i = 0; i < mainButtonTimerMapSize; i++)
  {
    // If user is pressing 2 buttons or more, we'll return the hold time of the button with the lowest hold time
    if ( input & mainButtonTimerMap[i].input )
    {
      if ( *mainButtonTimerMap[i].holdTimer < finalHoldTime || !hasFoundAButton )
      {
        finalHoldTime = *mainButtonTimerMap[i].holdTimer;
        hasFoundAButton = true;
      }
    }
  }

  return finalHoldTime;
}

static void DecreaseTimeHeld(Input32 input, float dec)
{
  for (array_uidx i = 0; i < mainButtonTimerMapSize; i++)
  {
    if ( input & mainButtonTimerMap[i].input )
      *mainButtonTimerMap[i].holdTimer -= dec;
  }
}

static inline bool InputChangedThisFrame()
{
  return ( Control.mainController.current.input32 != Control.mainController.old.input32 );
}

static inline bool WasPressedThisFrame(Input32 input)
{
  return input && ( ( Control.mainController.current.input32 & input ) == input ) && ( ( Control.mainController.old.input32 & input ) != input );
}

static inline bool WasReleasedThisFrame(Input32 input)
{
  return input && ( Control.mainController.old.input32 & input ) == input && ( ( Control.mainController.current.input32 & input ) != input );
}

static inline bool BeingPressed(Input32 input)
{
  return input && ( Control.mainController.current.input32 & input ) == input;
}

static inline bool BeingHeld(Input32 input)
{
  return GetTimeHeld(input) >= 0.3f;
}

static bool MenuDirectionalBeingHeld(Input32 input)
{
  bool held = BeingHeld(input);

  // Step
  if ( held )
    DecreaseTimeHeld(input, 0.07f);

  return WasPressedThisFrame(input) || held;
}

extern float fps_deltaTime;
static void UpdateButtonInput(ControlInput input)
{
  Control.mainController.old.input32       = Control.mainController.current.input32;
  Control.mainController.current.input32   = input.input32;
  Control.mainController.pressed.input32   = Control.mainController.current.input32 & ~Control.mainController.old.input32;
  Control.mainController.released.input32  = Control.mainController.old.input32 & ~Control.mainController.current.input32;

  // Update timers
  for (array_uidx i = 0; i < mainButtonTimerMapSize; i++)
  {
    float *holdTimer = mainButtonTimerMap[i].holdTimer;

    // If button is being pressed, increment its holdtimer
    if ( BeingPressed(mainButtonTimerMap[i].input) )
      *holdTimer += fps_deltaTime;
    else *holdTimer = 0.0f;
  }
}

static void ClearController()
{
  memset(&Control.mainController, 0x00, sizeof(Controller));
}

static void SetStickAxis(float *axis, uchar padRead, float deadzone)
{
  if ( !axis || deadzone < 0.0f ) return; // Invalid args

  *axis = ( (float)( padRead - 128 ) ) / 128.0f;
  if ( ABS(*axis) <= deadzone ) *axis = 0.0f;
}

static void UpdateSticksInput(SceCtrlData *pad)
{
  if ( !pad ) return;

  Control.LeftStick.originalX = pad->Lx;
  Control.LeftStick.originalY = pad->Ly;
  SetStickAxis(&Control.LeftStick.x, pad->Lx, Control.LeftStick.deadzone);
  SetStickAxis(&Control.LeftStick.y, pad->Ly, Control.LeftStick.deadzone);

  Control.RightStick.originalX = pad->Rx;
  Control.RightStick.originalY = pad->Ry;
  SetStickAxis(&Control.RightStick.x, pad->Rx, Control.RightStick.deadzone);
  SetStickAxis(&Control.RightStick.y, pad->Ry, Control.RightStick.deadzone);
}

static void ClearSticksInput()
{
  Control.LeftStick.x  = 0.0f;
  Control.LeftStick.y  = 0.0f;
  Control.RightStick.x = 0.0f;
  Control.RightStick.y = 0.0f;
}

static void Update()
{
  if ( sceCtrlPeekBufferPositive(&Control.rawCtrlData, 1) < 0 ) // Failure obtaining pad data!
  {
    ClearController();
    ClearSticksInput();
    return;
  }

  UpdateButtonInput((ControlInput)((Input32)Control.rawCtrlData.Buttons));
  UpdateSticksInput(&Control.rawCtrlData);
}

static const InputLabel PSPInputLabels[] =
{
  ILBL_TEXT(INPUT_SELECT,     "SELECT"),
  ILBL_TEXT(PSP_CTRL_L3,      "L3"),
  ILBL_TEXT(PSP_CTRL_R3,      "R3"),
  ILBL_TEXT(INPUT_START,      "START"),
  ILBL_TEXT(INPUT_UP,         "^"),
  ILBL_TEXT(INPUT_RIGHT,      "->"),
  ILBL_TEXT(INPUT_DOWN,       "v"),
  ILBL_TEXT(INPUT_LEFT,       "<-"),
  ILBL_TEXT(INPUT_L,          "L"),
  ILBL_TEXT(INPUT_R,          "R"),
  ILBL_TEXT(INPUT_L1,         "L1"),
  ILBL_TEXT(INPUT_R1,         "R1"),

  ILBL_ICON(INPUT_TRIANGLE,   LCS_TRIANGLE, VCS_TRIANGLE),
  ILBL_ICON(INPUT_CIRCLE,     LCS_CIRCLE,   VCS_CIRCLE),
  ILBL_ICON(INPUT_CROSS,      LCS_CROSS,    VCS_CROSS),
  ILBL_ICON(INPUT_SQUARE,     LCS_SQUARE,   VCS_SQUARE),

  ILBL_TEXT(PSP_CTRL_HOME,    "Home"),
  ILBL_TEXT(PSP_CTRL_HOLD,    "Hold Button"),
  ILBL_TEXT(PSP_CTRL_WLAN_UP, "WLAN"),
  ILBL_TEXT(PSP_CTRL_REMOTE,  "Remote Hold"),
  ILBL_TEXT(PSP_CTRL_VOLUP,   "Vol +"),
  ILBL_TEXT(PSP_CTRL_VOLDOWN, "Vol -"),
  ILBL_TEXT(PSP_CTRL_SCREEN,  "Screen"),
  ILBL_TEXT(PSP_CTRL_NOTE,    "Note"),
  ILBL_TEXT(PSP_CTRL_DISC,    "Disc"),
  ILBL_TEXT(PSP_CTRL_MS,      "Memory Stick"),
}; static const array_size PSPInputLabelsSize = ARRAY_SIZE(PSPInputLabels);

static const InputLabel PSPCustomLabels[] =
{
  ILBL_TEXT(INPUT_DIRECTIONAL, "D-PAD"),
  ILBL_TEXT(INPUT_UP_DOWN,     "^ / v"),
  ILBL_TEXT(INPUT_LEFT_RIGHT,  "<- / ->"),
  ILBL_TEXT(INPUT_LSTICK,      "L Stick"),
  ILBL_TEXT(INPUT_RSTICK,      "R Stick"),
  ILBL_TEXT(INPUT_LR,          "L / R"),
}; static const array_size PSPCustomLabelsSize = ARRAY_SIZE(PSPCustomLabels);

static const u8str InputColorGTA[] = { "~y~", "~h~" }; // LCS / VCS

static void InputAppendLabel(u8str out, usize outSize, const InputLabel *label)
{
  if ( STR_NULL(out) || outSize == 0 || !label ) return;

  if ( label->inputName )
  {
    StrAppend(out, outSize, InputColorGTA[GameManager.game]);
    StrAppend(out, outSize, label->inputName);
    return;
  }

  // GTA Icon then
  StrAppend(out, outSize, label->game[GameManager.game]);

  if ( GameManager.game == GTA_LCS && GameManager.gameEboot != GTA_LCS_ULJM05255_1_01 && GameManager.gameEboot != GTA_LCS_ULUX80146_0_02 )
    StrAppend(out, outSize, " "); // padding for most LCSes
}

static u8str InputToString(Input32 input, u8str out, usize outSize)
{
  if ( STR_NULL(out) || outSize == 0 )
    return out;

  CLEAR_STR(out);

  if ( !input )
    return out;

  bool addedOneInputAlready = false;

  for ( array_uidx i = 0; i < PSPCustomLabelsSize; i++ )
  {
    if ( input == PSPCustomLabels[i].input32 )
    {
      InputAppendLabel(out, outSize, &PSPCustomLabels[i]);
      return out; // no need to check more
    }
  }

  for ( array_uidx i = 0; i < PSPInputLabelsSize; i++ )
  {
    if ( !(input & PSPInputLabels[i].input32) )
      continue;

    if ( addedOneInputAlready )
      StrAppend(out, outSize, " + "); // add + for next input

    InputAppendLabel(out, outSize, &PSPInputLabels[i]);
    addedOneInputAlready = true;
  }

  return out;
}

static void Terminate()
{
  ClearController();
  ClearSticksInput();
}

struct ControlMgr Control =
{
  // Default deadzone
  .LeftStick.deadzone       = 0.10f,
  .RightStick.deadzone      = 0.10f,

  .Terminate                = Terminate,
  .Update                   = Update,
  .WasPressedThisFrame      = WasPressedThisFrame,
  .WasReleasedThisFrame     = WasReleasedThisFrame,
  .BeingPressed             = BeingPressed,
  .BeingHeld                = BeingHeld,
  .GetTimeHeld              = GetTimeHeld,
  .MenuDirectionalBeingHeld = MenuDirectionalBeingHeld,

  .InputToString            = InputToString,

  // Default controls
  .config =
  {
    .controlsMain =
    {
      .OpenMenu                   = INPUT_L | INPUT_UP,
      .OpenMenuAlternative        = INPUT_L | INPUT_DOWN,
    },

    .controlsMenu =
    {
      .ExitEditor                 = INPUT_CIRCLE,
      .GoDownCategory             = INPUT_R | INPUT_DOWN,
      .GoUpCategory               = INPUT_R | INPUT_UP,
      .InteractItem               = INPUT_CROSS,
      .DisableItem                = INPUT_CIRCLE,
      .OpenWithHexEditor          = INPUT_TRIANGLE,
      .RunAlternativeItemFunction = INPUT_SQUARE,
      .FastScroll                 = INPUT_R,
    },

    .controlsUserScripts =
    {
      .ExitCurrentDirectory       = INPUT_TRIANGLE
    },

    .controlsHexEditor =
    {
      .AddHexMarker               = INPUT_R | INPUT_CROSS,
      .Nullify4Bytes              = INPUT_R | INPUT_SQUARE,
      .TeleportToXYZ              = INPUT_R | INPUT_TRIANGLE,
      .CycleBaseAddress           = INPUT_SELECT,
      .NullifyByte                = INPUT_SQUARE,
      .GoToAddress                = INPUT_TRIANGLE,
    },

    .controlsFreeCamera =
    {
      .ToggleHUD                  = INPUT_TRIANGLE,
      .ActivateTurningMode        = INPUT_CROSS,
      .ActivateHeightFOVMode      = INPUT_SQUARE,
      .DecreaseCameraSpeed        = INPUT_L,
      .IncreaseCameraSpeed        = INPUT_R,
      .ChangeCameraTurnSpeedMode  = INPUT_CROSS,
      .TeleportPlayerToCamera     = INPUT_SELECT,
    },

    .controlsEditors =
    {
      .RunFunction                = INPUT_SELECT,
      .TeleportToXYZ              = INPUT_SQUARE,
    },

    .controlsOthers =
    {
      .AccelerateVehicle          = INPUT_CROSS,
      .BrakeVehicle               = INPUT_SQUARE,
    }
  },
};