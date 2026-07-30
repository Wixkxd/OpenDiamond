#pragma once

#include <vector>
#include <string>

#include <utils/VPadInput.h>

class OpenD;

class OpenDControlsUI
{
    OpenD *opend;
    std::string controlsName;
    unsigned int originButtonCode;
    unsigned int buttonCode{0};
    unsigned int buttonCodeTmp{0};
    bool isInputMode{false};
    bool isInputting{false};
    char buf[200] = {};

public:
    OpenDControlsUI(OpenD *opend, const char *controlsName, unsigned int originButtonCode);
    ~OpenDControlsUI();

    inline unsigned int GetButtonCode(){ return buttonCode; }
    std::string GetButtonName(unsigned int buttonCode);
    void SetButtonCode(unsigned int buttonCode){ this->buttonCode = buttonCode; }
    bool IsInputting(){ return isInputMode; }
    bool Hold(){ return buttonCode && (VPadInputHold() & buttonCode) == buttonCode; }
    void Update();
};