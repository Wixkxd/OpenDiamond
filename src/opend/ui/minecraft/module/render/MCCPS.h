#pragma once

#include <vector>

#include <OpenDiamondConfig.h>
#include <libs/mc/mc.h>
#include <utils/DeltaTime.h>
#include <utils/kernel.hpp>

#include "../../../interfaces/module/OpenDOverlayModule.h"

class OpenD;

extern uint64_t DeltaTime_PresentTime;

class MCCPS : public OpenDOverlayModule
{
    std::vector<uint64_t> leftCounts;
    std::vector<uint64_t> rightCounts;
    bool leftHold{false};
    bool rightHold{false};
    float backgroundColor[4] = {0.315f, 0.0f, 0.25f, 0.5f};
    float textColor[4] = {1.0f, 1.0f, 1.0f, 1.0f};
    float rounding{5.0f};
    float freeEditionLimitTimer{0.0f};
public:
    inline MCCPS(OpenD *opend)
        : OpenDOverlayModule(opend, ("CPS"), OPEN_D_MESSAGE_RENDER_CPS, OPEN_D_TEXTURE_NULL)
    {
    }

    inline void Main() override
    {
        if(mc::GameSettings::IsKeyDown(mc::GameSettings::KEY_ACTION))
        {
            if(!leftHold)
            {
                leftCounts.emplace_back(DeltaTime_PresentTime);
                leftHold = true;
            }
        }
        else leftHold = false;
        if(mc::GameSettings::IsKeyDown(mc::GameSettings::KEY_USE))
        {
            if(!rightHold)
            {
                rightCounts.emplace_back(DeltaTime_PresentTime);
                rightHold = true;
            }
        }
        else rightHold = false;
        for(auto itr = leftCounts.begin(); itr != leftCounts.end(); )
        {
            if(*itr + 1000 < DeltaTime_PresentTime)
            {
                itr = leftCounts.erase(itr);
            }
            else itr++;
        }
        for(auto itr = rightCounts.begin(); itr != rightCounts.end(); )
        {
            if(*itr + 1000 < DeltaTime_PresentTime)
            {
                itr = rightCounts.erase(itr);
            }
            else itr++;
        }

        if (IsEnable())
        {
            GHVec2 formSize{140.0f, 40.0f};
            auto text = std::to_string(leftCounts.size()) + std::string((" | ")) + std::to_string(rightCounts.size()) + std::string((" CPS"));

            Overlay(("CPS"), 
                [this, text, formSize]()
                {
                    auto textSize = GHUI::CalcTextSize(text.c_str());
                    GHUI::SetCursorPos(formSize * 0.5f - textSize * 0.5f);
                    GHUI::TextColored({textColor[0], textColor[1], textColor[2], textColor[3]}, "%s", text.c_str());
                }, formSize, GHColor(backgroundColor[0], backgroundColor[1], backgroundColor[2], backgroundColor[3]), {130.0f, 5.0f}, rounding);
        }
#if OPEND_EDITION == OPEND_EDITION_FREE
        if(freeEditionLimitTimer > 60.0f * 60.0f)
        {
            float bgTemp[4] = {0.315f, 0.0f, 0.25f, 0.5f};
            float txtTemp[4] = {1.0f, 1.0f, 1.0f, 1.0f};

            std::memcpy(backgroundColor, bgTemp, sizeof(backgroundColor));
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
        GHUI::ColorEdit4(("TextColor"), textColor);
        GHUI::SliderFloat(("Rounding"), &rounding, 0.0f, 10.0f);

        InsertConfig(("background_color"), (int)uint(GHColor(backgroundColor[0], backgroundColor[1], backgroundColor[2], backgroundColor[3])));
        InsertConfig(("text_color"), (int)uint(GHColor(textColor[0], textColor[1], textColor[2], textColor[3])));
        InsertConfig(("rounding"), rounding);
    }
};