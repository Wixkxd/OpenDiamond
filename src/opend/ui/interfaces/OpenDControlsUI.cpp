#include "OpenDControlsUI.h"

#include <cstring>
#include <utils/VPadInput.h>

#include "../ghui/ghui.h"
#include "../OpenD.h"

OpenDControlsUI::OpenDControlsUI(OpenD *opend, const char *controlsName, unsigned int originButtonCode)
    : opend(opend)
    , controlsName(controlsName)
    , originButtonCode(originButtonCode)
    , buttonCode(originButtonCode)
{
}

OpenDControlsUI::~OpenDControlsUI()
{
}

// ボタンのビットフラグと対応する日本語名を返す関数
std::string OpenDControlsUI::GetButtonName(unsigned int buttonCode) {
    std::vector<std::pair<unsigned int, std::string>> buttonNames = {
        {VPAD_BUTTON_A,                 opend->getOpenDMsgTable()[OPEN_D_MESSAGE_SETTINGS_INPUT_CONTROLS_UI_A]},
        {VPAD_BUTTON_B,                 opend->getOpenDMsgTable()[OPEN_D_MESSAGE_SETTINGS_INPUT_CONTROLS_UI_B]},
        {VPAD_BUTTON_X,                 opend->getOpenDMsgTable()[OPEN_D_MESSAGE_SETTINGS_INPUT_CONTROLS_UI_X]},
        {VPAD_BUTTON_Y,                 opend->getOpenDMsgTable()[OPEN_D_MESSAGE_SETTINGS_INPUT_CONTROLS_UI_Y]},
        {VPAD_BUTTON_LEFT,              opend->getOpenDMsgTable()[OPEN_D_MESSAGE_SETTINGS_INPUT_CONTROLS_UI_DPAD_LEFT]},
        {VPAD_BUTTON_RIGHT,             opend->getOpenDMsgTable()[OPEN_D_MESSAGE_SETTINGS_INPUT_CONTROLS_UI_DPAD_RIGHT]},
        {VPAD_BUTTON_UP,                opend->getOpenDMsgTable()[OPEN_D_MESSAGE_SETTINGS_INPUT_CONTROLS_UI_DPAD_UP]},
        {VPAD_BUTTON_DOWN,              opend->getOpenDMsgTable()[OPEN_D_MESSAGE_SETTINGS_INPUT_CONTROLS_UI_DPAD_DOWN]},
        {VPAD_BUTTON_ZL,                opend->getOpenDMsgTable()[OPEN_D_MESSAGE_SETTINGS_INPUT_CONTROLS_UI_ZL]},
        {VPAD_BUTTON_ZR,                opend->getOpenDMsgTable()[OPEN_D_MESSAGE_SETTINGS_INPUT_CONTROLS_UI_ZR]},
        {VPAD_BUTTON_L,                 opend->getOpenDMsgTable()[OPEN_D_MESSAGE_SETTINGS_INPUT_CONTROLS_UI_L]},
        {VPAD_BUTTON_R,                 opend->getOpenDMsgTable()[OPEN_D_MESSAGE_SETTINGS_INPUT_CONTROLS_UI_R]},
        {VPAD_BUTTON_PLUS,              opend->getOpenDMsgTable()[OPEN_D_MESSAGE_SETTINGS_INPUT_CONTROLS_UI_START]},
        {VPAD_BUTTON_MINUS,             opend->getOpenDMsgTable()[OPEN_D_MESSAGE_SETTINGS_INPUT_CONTROLS_UI_SELECT]},
        {VPAD_BUTTON_HOME,              opend->getOpenDMsgTable()[OPEN_D_MESSAGE_SETTINGS_INPUT_CONTROLS_UI_HOME]},
        {VPAD_BUTTON_SYNC,              opend->getOpenDMsgTable()[OPEN_D_MESSAGE_SETTINGS_INPUT_CONTROLS_UI_SYNC]},
        {VPAD_BUTTON_STICK_R,           opend->getOpenDMsgTable()[OPEN_D_MESSAGE_SETTINGS_INPUT_CONTROLS_UI_RIGHT_STICK]},
        {VPAD_BUTTON_STICK_L,           opend->getOpenDMsgTable()[OPEN_D_MESSAGE_SETTINGS_INPUT_CONTROLS_UI_LEFT_STICK]},
        {VPAD_BUTTON_TV,                opend->getOpenDMsgTable()[OPEN_D_MESSAGE_SETTINGS_INPUT_CONTROLS_UI_TV]},
        {VPAD_STICK_R_EMULATION_LEFT,   opend->getOpenDMsgTable()[OPEN_D_MESSAGE_SETTINGS_INPUT_CONTROLS_UI_RIGHT_STICK_LEFT]},
        {VPAD_STICK_R_EMULATION_RIGHT,  opend->getOpenDMsgTable()[OPEN_D_MESSAGE_SETTINGS_INPUT_CONTROLS_UI_RIGHT_STICK_RIGHT]},
        {VPAD_STICK_R_EMULATION_UP,     opend->getOpenDMsgTable()[OPEN_D_MESSAGE_SETTINGS_INPUT_CONTROLS_UI_RIGHT_STICK_UP]},
        {VPAD_STICK_R_EMULATION_DOWN,   opend->getOpenDMsgTable()[OPEN_D_MESSAGE_SETTINGS_INPUT_CONTROLS_UI_RIGHT_STICK_DOWN]},
        {VPAD_STICK_L_EMULATION_LEFT,   opend->getOpenDMsgTable()[OPEN_D_MESSAGE_SETTINGS_INPUT_CONTROLS_UI_LEFT_STICK_LEFT]},
        {VPAD_STICK_L_EMULATION_RIGHT,  opend->getOpenDMsgTable()[OPEN_D_MESSAGE_SETTINGS_INPUT_CONTROLS_UI_LEFT_STICK_RIGHT]},
        {VPAD_STICK_L_EMULATION_UP,     opend->getOpenDMsgTable()[OPEN_D_MESSAGE_SETTINGS_INPUT_CONTROLS_UI_LEFT_STICK_UP]},
        {VPAD_STICK_L_EMULATION_DOWN,   opend->getOpenDMsgTable()[OPEN_D_MESSAGE_SETTINGS_INPUT_CONTROLS_UI_LEFT_STICK_DOWN]},
    };

    std::string result;
    for (const auto& button : buttonNames) {
        if (buttonCode & button.first) {
            if (!result.empty()) {
                result += " + ";
            }
            result += button.second;
        }
    }

    return result.empty() ? opend->getOpenDMsgTable()[OPEN_D_MESSAGE_SETTINGS_INPUT_CONTROLS_UI_NONE] : result;
}

void OpenDControlsUI::Update()
{
    GHUI::PushID(controlsName.c_str());
    if (GHUI::Button(isInputMode ? opend->getOpenDMsgTable()[OPEN_D_MESSAGE_SETTINGS_INPUT_CONTROLS_UI_CANCEL] : opend->getOpenDMsgTable()[OPEN_D_MESSAGE_SETTINGS_INPUT_CONTROLS_UI_CHANGE]))
    {
        isInputMode = !isInputMode;
    }

    GHUI::SameLine();

    if (GHUI::Button(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_SETTINGS_INPUT_CONTROLS_UI_RESET]))
    {
        buttonCode = originButtonCode;
    }

    GHUI::SameLine();

    if (GHUI::Button(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_SETTINGS_INPUT_CONTROLS_UI_CLEAR]))
    {
        buttonCode = 0;
    }

    if (unsigned int hold = VPadInputHold())
    {
        if (isInputMode)
        {
            if (!isInputting)
            {
                buttonCodeTmp = 0;
                isInputting = true;
            }
            buttonCodeTmp |= hold;
        }
    }
    else if (isInputting)
    {
        buttonCode = buttonCodeTmp;
        isInputMode = false;
        isInputting = false;
    }

    // ボタンの状態を日本語で表示
    auto buttonName = GetButtonName(buttonCode);

    if(buttonName.size() < sizeof(buf))
    {
        std::strcpy(buf, buttonName.c_str());
    }

    GHUI::SameLine();
    GHUI::PushItemFlag(GHUIItemFlags_Disabled, true);
    GHUI::PushStyleColor(GHUICol_FrameBg, 0xA0000000);
    GHUI::InputTextEx(('#' + controlsName).c_str(), nullptr, buf, sizeof(buf), {0.0f, 0.0f}, GHUIInputTextFlags_NoLabelText);
    GHUI::PopStyleColor();
    GHUI::PopItemFlag();
    GHUI::PopID();
}
