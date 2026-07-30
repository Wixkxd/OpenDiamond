#pragma once

#include <vpad/input.h>

#include <OpenDiamondConfig.h>
#include <libs/mc/mc.h>
#include <utils/kernel.hpp>
#include <utils/VPadInput.h>

#include "../../../interfaces/module/OpenDOverlayModule.h"

class OpenD;

class MCKeyStrokes : public OpenDOverlayModule
{
    float backgroundColor[4] = {0.315f, 0.0f, 0.25f, 0.5f};
    float activeColor[4] = {1.0f, 0.18f, 0.875f, 0.5f};
    float textColor[4] = {1.0f, 1.0f, 1.0f, 1.0f};
    float rounding{5.0f};
    float freeEditionLimitTimer{0.0f};
public:
    inline MCKeyStrokes(OpenD *opend)
        : OpenDOverlayModule(opend, ("KeyStrokes"), OPEN_D_MESSAGE_RENDER_KEY_STROKES, OPEN_D_TEXTURE_NULL)
    {
    }

    inline void Main() override
    {
        if (IsEnable())
        {
            std::string text;
            GHVec2 formSize = {60.0f, 60.0f};

            int index{0};
            auto drawWASD = [this, text, &formSize, &index]()
            {
                const char *text[6] = {"W", "A", "S", "D", "LMB", "RMB"};
                auto textSize = GHUI::CalcTextSize(text[index]);

                if(index > 3) formSize = GHVec2{90.0f, 60.0f};
                
                GHUI::SetCursorPos(formSize * 0.5f - textSize * 0.5f);
                GHUI::TextColored({textColor[0], textColor[1], textColor[2], textColor[3]}, "%s", text[index]);
                index++;
            };

            Overlay(("W"), drawWASD, {60.0f, 60.0f}, VPadInputHold() & VPAD_STICK_L_EMULATION_UP ? 
                uint(GHColor(activeColor[0], activeColor[1], activeColor[2], activeColor[3])) : 
                uint(GHColor(backgroundColor[0], backgroundColor[1], backgroundColor[2], backgroundColor[3])), {130.0f, 410.0f}, rounding);
            Overlay(("A"), drawWASD, {60.0f, 60.0f}, VPadInputHold() & VPAD_STICK_L_EMULATION_LEFT ? 
                uint(GHColor(activeColor[0], activeColor[1], activeColor[2], activeColor[3])) : 
                uint(GHColor(backgroundColor[0], backgroundColor[1], backgroundColor[2], backgroundColor[3])), {65.0f, 475.0f}, rounding);
            Overlay(("S"), drawWASD, {60.0f, 60.0f}, VPadInputHold() & VPAD_STICK_L_EMULATION_DOWN ? 
                uint(GHColor(activeColor[0], activeColor[1], activeColor[2], activeColor[3])) : 
                uint(GHColor(backgroundColor[0], backgroundColor[1], backgroundColor[2], backgroundColor[3])), {130.0f, 475.0f}, rounding);
            Overlay(("D"), drawWASD, {60.0f, 60.0f}, VPadInputHold() & VPAD_STICK_L_EMULATION_RIGHT ? 
                uint(GHColor(activeColor[0], activeColor[1], activeColor[2], activeColor[3])) : 
                uint(GHColor(backgroundColor[0], backgroundColor[1], backgroundColor[2], backgroundColor[3])), {195.0f, 475.0f}, rounding);
            Overlay(("LMB"), drawWASD, {90.0f, 60.0f}, mc::GameSettings::IsKeyDown(mc::GameSettings::KEY_ACTION) ? 
                uint(GHColor(activeColor[0], activeColor[1], activeColor[2], activeColor[3])) : 
                uint(GHColor(backgroundColor[0], backgroundColor[1], backgroundColor[2], backgroundColor[3])), {65.0f, 540.0f}, rounding);
            Overlay(("RMB"), drawWASD, {90.0f, 60.0f}, mc::GameSettings::IsKeyDown(mc::GameSettings::KEY_USE) ? 
                uint(GHColor(activeColor[0], activeColor[1], activeColor[2], activeColor[3])) : 
                uint(GHColor(backgroundColor[0], backgroundColor[1], backgroundColor[2], backgroundColor[3])), {165.0f, 540.0f}, rounding);

            formSize = GHVec2{190.0f, 30.0f};

            auto drawSpace = [this, formSize]()
            {
                auto lineSize = GHVec2{formSize.x * 0.8f, formSize.y * 0.1f};
                GHUI::SetCursorPos(formSize * 0.5f - lineSize * 0.5f);
                GHUI::GetFormDrawList()->AddRectFilled(GHUI::GetCursorScreenPos(), GHUI::GetCursorScreenPos() + lineSize, 
                    uint(GHColor(textColor[0], textColor[1], textColor[2], textColor[3])));
            };

            Overlay(("Space"), drawSpace, formSize, mc::GameSettings::IsKeyDown(mc::GameSettings::KEY_JUMP) ? 
                    uint(GHColor(activeColor[0], activeColor[1], activeColor[2], activeColor[3]))
                 :  uint(GHColor(backgroundColor[0], backgroundColor[1], backgroundColor[2], backgroundColor[3])), {65.0f, 605.0f}, rounding);
        }
#if OPEND_EDITION == OPEND_EDITION_FREE
        if(freeEditionLimitTimer > 60.0f * 60.0f)
        {
            float bgTemp[4] = {0.315f, 0.0f, 0.25f, 0.5f};
            float acTemp[4] = {1.0f, 0.18f, 0.875f, 0.5f};
            float txtTemp[4] = {1.0f, 1.0f, 1.0f, 1.0f};

            std::memcpy(backgroundColor, bgTemp, sizeof(backgroundColor));
            std::memcpy(activeColor, acTemp, sizeof(activeColor));
            std::memcpy(textColor, txtTemp, sizeof(textColor));
            rounding = 5.0f;
            freeEditionLimitTimer = 0.0f;
        }
        freeEditionLimitTimer += 1_DeltaTime;
#endif
    }

    inline void SyncConfig(toml::table &config) override
    {
        OpenDOverlayModule::SyncConfig(config);
        
        auto ibackgroundColor = GetConfig(("background_color"), (int)uint(GHColor(backgroundColor[0], backgroundColor[1], backgroundColor[2], backgroundColor[3])));
        GHVec4 v4backgroundColor = GHColor(ibackgroundColor);
        backgroundColor[0] = v4backgroundColor.x; backgroundColor[1] = v4backgroundColor.y;
        backgroundColor[2] = v4backgroundColor.z; backgroundColor[3] = v4backgroundColor.w;

        auto iactiveColor = GetConfig(("active_color"), (int)uint(GHColor(activeColor[0], activeColor[1], activeColor[2], activeColor[3])));
        GHVec4 v4activeColor = GHColor(iactiveColor);
        activeColor[0] = v4activeColor.x; activeColor[1] = v4activeColor.y;
        activeColor[2] = v4activeColor.z; activeColor[3] = v4activeColor.w;

        auto itextColor = GetConfig(("text_color"), (int)uint(GHColor(textColor[0], textColor[1], textColor[2], textColor[3])));
        GHVec4 v4textColor = GHColor(itextColor);
        textColor[0] = v4textColor.x; textColor[1] = v4textColor.y;
        textColor[2] = v4textColor.z; textColor[3] = v4textColor.w;

        rounding = GetConfig(("rounding"), rounding);
    }

    inline void ModuleConfigMenu() override
    {
        OpenDOverlayModule::ModuleConfigMenu();
#if OPEND_EDITION == OPEND_EDITION_FREE
        GHUI::TextUnformatted(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_RENDER_OVERLAY_FREE_EDITION_WARN]);
        freeEditionLimitTimer = 0.0f;
#endif
        GHUI::ColorEdit4(("BackgroundColor"), backgroundColor);
        GHUI::ColorEdit4(("ActiveColor"), activeColor);
        GHUI::ColorEdit4(("TextColor"), textColor);
        GHUI::SliderFloat(("Rounding"), &rounding, 0.0f, 10.0f);

        InsertConfig(("background_color"), (int)uint(GHColor(backgroundColor[0], backgroundColor[1], backgroundColor[2], backgroundColor[3])));
        InsertConfig(("active_color"), (int)uint(GHColor(activeColor[0], activeColor[1], activeColor[2], activeColor[3])));
        InsertConfig(("text_color"), (int)uint(GHColor(textColor[0], textColor[1], textColor[2], textColor[3])));
        InsertConfig(("rounding"), rounding);
    }
};