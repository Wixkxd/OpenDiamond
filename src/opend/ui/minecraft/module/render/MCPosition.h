#pragma once

#include <vector>
#include <sstream>

#include <OpenDiamondConfig.h>
#include <libs/mc/mc.h>
#include <utils/kernel.hpp>

#include "../../../interfaces/module/OpenDOverlayModule.h"

class OpenD;

class MCPosition : public OpenDOverlayModule
{
    float backgroundColor[4] = {0.315f, 0.0f, 0.25f, 0.5f};
    float textColor[4] = {1.0f, 1.0f, 1.0f, 1.0f};
    float rounding{5.0f};
    float freeEditionLimitTimer{0.0f};
public:
    inline MCPosition(OpenD *opend)
        : OpenDOverlayModule(opend, ("Position"), OPEN_D_MESSAGE_RENDER_POSITION, OPEN_D_TEXTURE_NULL)
    {
    }

    inline void Main() override
    {
        auto minecraft = mc::Minecraft::GetInstance();
        mc::Player *player = minecraft->thePlayer.get();
        
        if (IsEnable() && player)
        {
            
            GHVec2 formSize{300.0f, 40.0f};
            std::stringstream stream;
            stream << "XYZ " << std::fixed << std::setprecision(1) << player->position.x - 0.5f << ", " << std::fixed << std::setprecision(1) << player->position.y << ", " << std::fixed << std::setprecision(1) << player->position.z - 0.5f;
            auto text = stream.str();

            Overlay(("Position"),
                [this, text, formSize]()
                {
                    auto textSize = GHUI::CalcTextSize(text.c_str());
                    GHUI::SetCursorPos(formSize * 0.5f - textSize * 0.5f);
                    GHUI::TextColored({textColor[0], textColor[1], textColor[2], textColor[3]}, "%s", text.c_str());
                }, formSize, GHColor(backgroundColor[0], backgroundColor[1], backgroundColor[2], backgroundColor[3]), {490.0f, 5.0f}, rounding);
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
