// ghui: Platform Backend for the Wii U
#pragma once
#include "../ghui.h"      // GHUI_IMPL_API

// GamePad Input
#include <vpad/input.h>
// Controller Input
#include <padscore/kpad.h>

struct GHUI_ImplWiiU_ControllerInput
{
   VPADStatus* vpad = nullptr;
   GHVec2 vpad_touch;
   KPADStatus* kpad[4] = { nullptr };
};

enum GHUI_ImplWiiU_KeyboardOverlayType
{
   //! Draw for the DRC
   GHUI_KeyboardOverlay_DRC,
   //! Draw for the TV
   GHUI_KeyboardOverlay_TV,
   //! Draw for the controller which requested the keyboard
   GHUI_KeyboardOverlay_Auto
};

GHUI_IMPL_API bool     GHUI_ImplWiiU_Init();
GHUI_IMPL_API void     GHUI_ImplWiiU_Shutdown();
GHUI_IMPL_API bool     GHUI_ImplWiiU_ProcessInput();
GHUI_IMPL_API void     GHUI_ImplWiiU_DrawKeyboardOverlay(GHUI_ImplWiiU_KeyboardOverlayType type = GHUI_KeyboardOverlay_Auto);
GHUI_IMPL_API void     GHUI_ImplWiiU_PadEnabled();
GHUI_IMPL_API void     GHUI_ImplWiiU_PadDisabled();