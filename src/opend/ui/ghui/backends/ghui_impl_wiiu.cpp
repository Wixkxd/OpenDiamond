// ghui: Platform Backend for the Wii U
#include "../ghui.h"
#include "../ghui_internal.h"
#include "ghui_impl_wiiu.h"
#include <stdlib.h> // malloc/free

// Software keyboard
#include <nn/swkbd.h>

#include <vpad/input.h>

#include <libs/hook/ReplaceFunc.hpp>
#include <libs/mc/client/app/CInput.hpp>
#include <libs/mc/client/nn/swkbd.hpp>

#include <utils/logger.h>
#include <utils/VPadInput.h>

bool isClientPadDisabled = false;

// Wii U Data
struct GHUI_ImplWiiU_Data
{
    nn::swkbd::CreateArg CreateArg;
    nn::swkbd::ControllerType LastController;

    bool WantedTextInput;
    bool WasTouched;

    GHUI_ImplWiiU_Data()   { memset((void*)this, 0, sizeof(*this)); }
};

hook::ReplaceFunc<void, mc::CInput*> CInput_TickKeyboardFuncHook;

bool isKeyboardDecideOkButton = false;
bool isKeyboardDecideCancelButton = false;

void CInput_TickKeyboardReplaceFunc(mc::CInput *this_){
    kernel_write_value((void*)0x0340AD00, 0x60000000);
    kernel_write_value((void*)0x0340AC90, 0x60000000);
    CInput_TickKeyboardFuncHook.real(this_);

    isKeyboardDecideOkButton = mc_nn::swkbd::IsDecideOkButton(NULL);
    isKeyboardDecideCancelButton = mc_nn::swkbd::IsDecideCancelButton(NULL);

    if(isKeyboardDecideOkButton || isKeyboardDecideCancelButton)
        mc_nn::swkbd::DisappearInputForm();
}

// Backend data stored in io.BackendPlatformUserData
static GHUI_ImplWiiU_Data* GHUI_ImplWiiU_GetBackendData()
{
    return GHUI::GetCurrentContext() ? (GHUI_ImplWiiU_Data*)GHUI::GetIO().BackendPlatformUserData : NULL;
}

bool     GHUI_ImplWiiU_Init()
{
    GHUIIO& io = GHUI::GetIO();
    GH_ASSERT(io.BackendPlatformUserData == NULL && "Already initialized a platform backend!");

    // Setup backend data
    GHUI_ImplWiiU_Data* bd = GH_NEW(GHUI_ImplWiiU_Data)();
    io.BackendPlatformUserData = (void*)bd;
    io.BackendPlatformName = "ghui_impl_wiiu";
    io.BackendFlags |= GHUIBackendFlags_HasGamepad;

    isKeyboardDecideOkButton = false;
    isKeyboardDecideCancelButton = false;

    CInput_TickKeyboardFuncHook.init();
    CInput_TickKeyboardFuncHook.replace(0x0340A984, CInput_TickKeyboardReplaceFunc);

    return true;
}

void     GHUI_ImplWiiU_Shutdown()
{
    GHUI_ImplWiiU_Data* bd = GHUI_ImplWiiU_GetBackendData();
    GH_ASSERT(bd != NULL && "No platform backend to shutdown, or already shutdown?");
    GHUIIO& io = GHUI::GetIO();

    // Destroy software keyboard
    free(bd->CreateArg.workMemory);
    bd->CreateArg.workMemory = NULL;

    io.BackendPlatformName = NULL;
    io.BackendPlatformUserData = NULL;
    GH_DELETE(bd);
}

static void GHUI_ImplWiiU_UpdateKeyboardInput()
{
    GHUIIO& io = GHUI::GetIO();
    GHUIInputTextState* state = GHUI::GetInputTextState(GHUI::GetActiveID());
    if (!state)
        return;

    if (isKeyboardDecideOkButton)
    {
        state->ClearText();

        // Add entered text
        wchar_t* string = (wchar_t*) state->TextW.Data;
        mc::CInput::instance->GetText(string, state->BufCapacityA);
        for (int i = 0; *string; string++)
            io.AddInputCharacterUTF16(string[i]);

        isKeyboardDecideOkButton = false;
    }
    if (isKeyboardDecideCancelButton)
    {
        isKeyboardDecideCancelButton = false;
    }
}

static void GHUI_ImplWiiU_UpdateTouchInput()
{
    GHUI_ImplWiiU_Data* bd = GHUI_ImplWiiU_GetBackendData();
    GHUIIO& io = GHUI::GetIO();

    static bool touched = false;
    if(!VPadInputTouched()) touched = false;

    if (touched)
    {
        float scale_x = (io.DisplaySize.x / io.DisplayFramebufferScale.x) / 1280.0f;
        float scale_y = (io.DisplaySize.y / io.DisplayFramebufferScale.y) / 720.0f;

        io.AddMousePosEvent(VPadInputTouchPosX() * scale_x, VPadInputTouchPosY() * scale_y);
    }

    if (touched != bd->WasTouched)
    {
        io.AddMouseButtonEvent(GHUIMouseButton_Left, touched);
        bd->WasTouched = touched;
        bd->LastController = nn::swkbd::ControllerType::DrcGamepad;
    }

    touched = VPadInputTouched();
}

#define GH_CLAMP(V, MN, MX)     ((V) < (MN) ? (MN) : (V) > (MX) ? (MX) : (V))

static void GHUI_ImplWiiU_UpdateControllerInput()
{
    GHUI_ImplWiiU_Data* bd = GHUI_ImplWiiU_GetBackendData();
    GHUIIO& io = GHUI::GetIO();
    if ((io.ConfigFlags & GHUIConfigFlags_NavEnableGamepad) == 0)
        return;

    uint32_t vpad_buttons = VPadInputHold();
    uint32_t wpad_buttons = 0;
    uint32_t classic_buttons = 0;
    uint32_t pro_buttons = 0;

    float stick_l_x = VPadInputLeftStickX();
    float stick_l_y = VPadInputLeftStickY();
    float stick_r_x = VPadInputRightStickX();
    float stick_r_y = VPadInputRightStickY();

    if(isClientPadDisabled){
        vpad_buttons = 0;
        stick_l_x = 0;
        stick_l_y = 0;
        stick_r_x = 0;
        stick_r_y = 0;
    }

    /*for (int i = 0; i < 4; i++)
    {
        KPADStatus* kpad = input->kpad[i];
        if (!kpad)
            continue;

        switch (kpad->extensionType)
        {
        case WPAD_EXT_CORE:
        case WPAD_EXT_NUNCHUK:
        case WPAD_EXT_MPLUS:
        case WPAD_EXT_MPLUS_NUNCHUK:
            wpad_buttons |= kpad->hold;
            break;
        case WPAD_EXT_CLASSIC:
        case WPAD_EXT_MPLUS_CLASSIC:
            classic_buttons |= kpad->classic.hold;
            if (classic_buttons & WPAD_CLASSIC_BUTTON_Y)
                bd->LastController = (nn::swkbd::ControllerType) i;

            stick_l_x += kpad->classic.leftStick.x;
            stick_l_y += kpad->classic.leftStick.y;
            stick_r_x += kpad->classic.rightStick.x;
            stick_r_y += kpad->classic.rightStick.y;
            break;
        case WPAD_EXT_PRO_CONTROLLER:
            pro_buttons |= kpad->pro.hold;
            if (pro_buttons & WPAD_PRO_BUTTON_Y)
                bd->LastController = (nn::swkbd::ControllerType) i;

            stick_l_x += kpad->pro.leftStick.x;
            stick_l_y += kpad->pro.leftStick.y;
            stick_r_x += kpad->pro.rightStick.x;
            stick_r_y += kpad->pro.rightStick.y;
            break;
        }
    }*/

    if (vpad_buttons & VPAD_BUTTON_Y)
        bd->LastController = nn::swkbd::ControllerType::DrcGamepad;

    io.AddKeyEvent(GHUIKey_GamepadStart, (vpad_buttons & VPAD_BUTTON_PLUS) || (wpad_buttons & WPAD_BUTTON_PLUS) || (classic_buttons & WPAD_CLASSIC_BUTTON_PLUS) || (pro_buttons & WPAD_PRO_BUTTON_PLUS));
    io.AddKeyEvent(GHUIKey_GamepadBack, (vpad_buttons & VPAD_BUTTON_MINUS) || (wpad_buttons & WPAD_BUTTON_MINUS) || (classic_buttons & WPAD_CLASSIC_BUTTON_MINUS) || (pro_buttons & WPAD_PRO_BUTTON_MINUS));
    io.AddKeyEvent(GHUIKey_GamepadFaceLeft, (vpad_buttons & VPAD_BUTTON_X) || (classic_buttons & WPAD_CLASSIC_BUTTON_X) || (pro_buttons & WPAD_PRO_BUTTON_X));
    io.AddKeyEvent(GHUIKey_GamepadFaceRight, (vpad_buttons & VPAD_BUTTON_B) || (wpad_buttons & WPAD_BUTTON_B) || (classic_buttons & WPAD_CLASSIC_BUTTON_B) || (pro_buttons & WPAD_PRO_BUTTON_B));
    io.AddKeyEvent(GHUIKey_GamepadFaceUp, (vpad_buttons & VPAD_BUTTON_Y) || (classic_buttons & WPAD_CLASSIC_BUTTON_Y) || (pro_buttons & WPAD_PRO_BUTTON_Y));
    io.AddKeyEvent(GHUIKey_GamepadFaceDown, (vpad_buttons & VPAD_BUTTON_A) || (wpad_buttons & WPAD_BUTTON_A) || (classic_buttons & WPAD_CLASSIC_BUTTON_A) || (pro_buttons & WPAD_PRO_BUTTON_A));
    io.AddKeyEvent(GHUIKey_GamepadDpadLeft, (vpad_buttons & VPAD_BUTTON_LEFT) || (wpad_buttons & WPAD_BUTTON_LEFT) || (classic_buttons & WPAD_CLASSIC_BUTTON_LEFT) || (pro_buttons & WPAD_PRO_BUTTON_LEFT));
    io.AddKeyEvent(GHUIKey_GamepadDpadRight, (vpad_buttons & VPAD_BUTTON_RIGHT) || (wpad_buttons & WPAD_BUTTON_RIGHT) || (classic_buttons & WPAD_CLASSIC_BUTTON_RIGHT) || (pro_buttons & WPAD_PRO_BUTTON_RIGHT));
    io.AddKeyEvent(GHUIKey_GamepadDpadUp, (vpad_buttons & VPAD_BUTTON_UP) || (wpad_buttons & WPAD_BUTTON_UP) || (classic_buttons & WPAD_CLASSIC_BUTTON_UP) || (pro_buttons & WPAD_PRO_BUTTON_UP));
    io.AddKeyEvent(GHUIKey_GamepadDpadDown, (vpad_buttons & VPAD_BUTTON_DOWN) || (wpad_buttons & WPAD_BUTTON_DOWN) || (classic_buttons & WPAD_CLASSIC_BUTTON_DOWN) || (pro_buttons & WPAD_PRO_BUTTON_DOWN));
    io.AddKeyEvent(GHUIKey_GamepadL1, (vpad_buttons & VPAD_BUTTON_L) || (classic_buttons & WPAD_CLASSIC_BUTTON_L) || (pro_buttons & WPAD_PRO_TRIGGER_L));
    io.AddKeyEvent(GHUIKey_GamepadR1, (vpad_buttons & VPAD_BUTTON_R) || (classic_buttons & WPAD_CLASSIC_BUTTON_R) || (pro_buttons & WPAD_PRO_TRIGGER_R));
    io.AddKeyEvent(GHUIKey_GamepadL2, (vpad_buttons & VPAD_BUTTON_ZL) || (classic_buttons & WPAD_CLASSIC_BUTTON_ZL) || (pro_buttons & WPAD_PRO_TRIGGER_ZL));
    io.AddKeyEvent(GHUIKey_GamepadR2, (vpad_buttons & VPAD_BUTTON_ZR) || (classic_buttons & WPAD_CLASSIC_BUTTON_ZR) || (pro_buttons & WPAD_PRO_TRIGGER_ZR));
    io.AddKeyEvent(GHUIKey_GamepadL3, (vpad_buttons & VPAD_BUTTON_STICK_L) || (pro_buttons & WPAD_PRO_BUTTON_STICK_L));
    io.AddKeyEvent(GHUIKey_GamepadR3, (vpad_buttons & VPAD_BUTTON_STICK_R) || (pro_buttons & WPAD_PRO_BUTTON_STICK_R));

    stick_l_x = GH_CLAMP(stick_l_x, -1.0f, 1.0f);
    io.AddKeyAnalogEvent(GHUIKey_GamepadLStickLeft, stick_l_x < -0.1f, (stick_l_x < -0.1f) ? (stick_l_x * -1.0f) : 0.0f);
    io.AddKeyAnalogEvent(GHUIKey_GamepadLStickRight, stick_l_x > 0.1f, (stick_l_x > 0.1f) ? stick_l_x : 0.0f);

    stick_l_y = GH_CLAMP(stick_l_y, -1.0f, 1.0f);
    io.AddKeyAnalogEvent(GHUIKey_GamepadLStickUp, stick_l_y > 0.1f, (stick_l_y > 0.1f) ? stick_l_y : 0.0f);
    io.AddKeyAnalogEvent(GHUIKey_GamepadLStickDown, stick_l_y < -0.1f, (stick_l_y < -0.1f) ? (stick_l_y * -1.0f) : 0.0f);

    stick_r_x = GH_CLAMP(stick_r_x, -1.0f, 1.0f);
    io.AddKeyAnalogEvent(GHUIKey_GamepadRStickLeft, stick_r_x < -0.1f, (stick_r_x < -0.1f) ? (stick_r_x * -1.0f) : 0.0f);
    io.AddKeyAnalogEvent(GHUIKey_GamepadRStickRight, stick_r_x > 0.1f, (stick_r_x > 0.1f) ? stick_r_x : 0.0f);

    stick_r_y = GH_CLAMP(stick_r_y, -1.0f, 1.0f);
    io.AddKeyAnalogEvent(GHUIKey_GamepadRStickUp, stick_r_y > 0.1f, (stick_r_y > 0.1f) ? stick_r_y : 0.0f);
    io.AddKeyAnalogEvent(GHUIKey_GamepadRStickDown, stick_r_y < -0.1f, (stick_r_y < -0.1f) ? (stick_r_y * -1.0f) : 0.0f);
}

bool     GHUI_ImplWiiU_ProcessInput()
{
    
    GHUI_ImplWiiU_Data* bd = GHUI_ImplWiiU_GetBackendData();
    GH_ASSERT(bd != NULL && "Did you call GHUI_ImplWiiU_Init()?");
    GHUIIO& io = GHUI::GetIO();

    // Show keyboard if wanted
    if (io.WantTextInput && !bd->WantedTextInput) 
    {
        GHUIInputTextState* state = GHUI::GetInputTextState(GHUI::GetActiveID());
        if (state)
        {
            mc::CInput::instance->RequestKeyboard(
                L"", (wchar_t*) state->TextW.Data, 0, state->BufCapacityA, (int(*)(void *, bool))nullptr, nullptr, 4
            );
        }
    }
    bd->WantedTextInput = io.WantTextInput;

    // Update keyboard input
    GHUI_ImplWiiU_UpdateKeyboardInput();

    if(mc::CInput::instance->isShowKeyboard) return false;
    // Update touch screen
    VPadInputRead();

    GHUI_ImplWiiU_UpdateTouchInput();

    // Update gamepads
    GHUI_ImplWiiU_UpdateControllerInput();

    return false;
}

void     GHUI_ImplWiiU_DrawKeyboardOverlay(GHUI_ImplWiiU_KeyboardOverlayType type)
{
    /*GHUI_ImplWiiU_Data* bd = GHUI_ImplWiiU_GetBackendData();
    GH_ASSERT(bd != NULL && "Did you call GHUI_ImplWiiU_Init()?");

    if (nn::swkbd::GetStateInputForm() != nn::swkbd::State::Hidden)
    {
        if (type == GHUI_KeyboardOverlay_Auto)
        {
            if (bd->LastController == nn::swkbd::ControllerType::DrcGamepad)
                nn::swkbd::DrawDRC();
            else
                nn::swkbd::DrawTV();
        }
        else if (type == GHUI_KeyboardOverlay_DRC)
            nn::swkbd::DrawDRC();
        else if (type == GHUI_KeyboardOverlay_TV)
            nn::swkbd::DrawTV();
    }*/
}

void     GHUI_ImplWiiU_PadEnabled()
{
    isClientPadDisabled = false;
}

void     GHUI_ImplWiiU_PadDisabled()
{
    isClientPadDisabled = true;
}
