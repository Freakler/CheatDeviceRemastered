/*
 * Copyright (C) 2026-, StoriesPatch Team <stories.patch.dev@protonmail.com>
 *
 * This file is part of LCSPatch.
 *
 * This project is licensed under the PolyForm Noncommercial License 1.0.0.
 * See the LICENSE file in the project root for the full terms.
 *
 * SPDX-License-Identifier: PolyForm-Noncommercial-1.0.0
 */

#include <pspctrl.h>

#include "controls.h"
#include "platform.h"
#include "putils.h"
#include "logs.h"
#include "game.h"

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

  // Only read stick if enabled
  if (Control.LeftStick.enabled)
  {
    Control.LeftStick.originalX = pad->Lx;
    Control.LeftStick.originalY = pad->Ly;
    SetStickAxis(&Control.LeftStick.x, pad->Lx, Control.LeftStick.deadzone);
    SetStickAxis(&Control.LeftStick.y, pad->Ly, Control.LeftStick.deadzone);
  }
  if (Control.RightStick.enabled)
  {
    Control.RightStick.originalX = pad->Rx;
    Control.RightStick.originalY = pad->Ry;
    SetStickAxis(&Control.RightStick.x, pad->Rx, Control.RightStick.deadzone);
    SetStickAxis(&Control.RightStick.y, pad->Ry, Control.RightStick.deadzone);
  }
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
  if ( !Control.Initialised ) return;

  if ( sceCtrlPeekBufferPositive(&Control.rawCtrlData, 1) < 0 ) // Failure obtaining pad data!
  {
    ClearController();
    ClearSticksInput();
    return;
  }

  UpdateButtonInput((ControlInput)((Input32)Control.rawCtrlData.Buttons));
  UpdateSticksInput(&Control.rawCtrlData);
}

static u8str const PSPInputsString[] =
{
  "SELECT",
  "L3",
  "R3",
  "START",
  "^",
  "->",
  "v",
  "<-",
  "L",
  "R",
  "L1",
  "R1",
  "TRIANGLE",
  "O",
  "X",
  "[]",
  "Home",
  "Hold Button",
  "Note",
  "Screen",
  "Volume +",
  "Volume -",
  "WLAN",
  "Remote Hold",
  "Disc",
  "Memory Stick",
}; static const array_size PSPInputsStringSize = ARRAY_SIZE(PSPInputsString);

static u8str InputToString(Input32 input, u8str out, usize outSize)
{
  if ( STR_NULL(out) || outSize == 0 )
    return out;

  CLEAR_STR(out);

  if ( !input )
    return out;

  switch (input)
  {
    case INPUT_DIRECTIONAL:
      StrAppend(out, outSize, "D-PAD");
      return out;

    case INPUT_UP_DOWN:
      StrAppend(out, outSize, "^ / v");
      return out;

    case INPUT_LEFT_RIGHT:
      StrAppend(out, outSize, "<- / ->");
      return out;

    case INPUT_LSTICK:
      StrAppend(out, outSize, "Left Stick");
      return out;

    case INPUT_RSTICK:
      StrAppend(out, outSize, "Right Stick");
      return out;

    case INPUT_LR:
      StrAppend(out, outSize, "L / R");
      return out;

    default:
      break;
  }

  bool addedOneInputAlready = false;

  for (array_uidx i = 0; i < PSPInputsStringSize; i++)
  {
    if ( input & (Input32)BIT1(i) )
    {
      if ( addedOneInputAlready )
        StrAppend(out, outSize, " + ");

      StrAppend(out, outSize, PSPInputsString[i]);
      addedOneInputAlready = true;
    }
  }

  return out;
}

static void Initialise()
{
  if ( Control.Initialised ) return; // Already initialised!

  // Detect if platform is compatible with Right Stick
  switch (PlatformManager.Platform.type)
  {
    case PLTF_PSVITA:
    case PLTF_PPSSPP:
    {
      Control.RightStick.enabled = true;
      break;
    }

    default: // TODO: There are PSPs with Right Joystick mods, also you can have a PSP GO with a DualShock 3 (Bluetooth)
    {
      Control.RightStick.enabled = false;
      break;
    }
  }

  Control.Initialised = true;
}

static void Terminate()
{
  if ( !Control.Initialised ) return;

  ClearController();
  ClearSticksInput();

  Control.Initialised = false;
}

struct ControlMgr Control =
{
  .LeftStick.enabled        = true,
  .RightStick.enabled       = false, // Could be enabled depending on platform

  // Default deadzone
  .LeftStick.deadzone       = 0.10f,
  .RightStick.deadzone      = 0.10f,

  .Initialised              = false,
  .Initialise               = Initialise,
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
      .RunFunction          = INPUT_SELECT,
      .TeleportToXYZ              = INPUT_SQUARE,
    },

    .controlsOthers =
    {
      .AccelerateVehicle          = INPUT_CROSS,
      .BrakeVehicle               = INPUT_SQUARE,
    }
  },
};