#pragma once

#include <memory>
#include <mutex>
#include <vector>

#include <OpenDiamondConfig.h>
#include <libs/mc/mc.h>
#include <utils/kernel.hpp>
#include <utils/strUtils.h>

#include "../../../interfaces/module/OpenDOverlayModule.h"
#include "../../cheat/KauraCore.hpp"

class MCKaura4 : public OpenDOverlayModule
{
    KauraCore kaura;

    float backgroundColor[4] = {0.315f, 0.0f, 0.25f, 0.5f};
    float textColor[4] = {1.0f, 1.0f, 1.0f, 1.0f};
    float rounding{5.0f};
public:
    inline MCKaura4(OpenD *opend)
        : OpenDOverlayModule(opend, ("Kaura4"), OPEN_D_MESSAGE_COMBAT_KAURA4, OPEN_D_TEXTURE_NULL)
    {
    }

    inline void Main() override
    {
        if (IsEnable())
        {
            auto buf = kaura.update();
            if (buf == nullptr)
                return;
            auto text = UCS2ToUTF8(buf->data());
            GHVec2 formSize{GHUI::CalcTextSize(text.c_str()).x, 40.0f};

            Overlay(("Kaura4"), 
                [this, text, formSize]()
                {
                    auto textSize = GHUI::CalcTextSize(text.c_str());
                    GHUI::SetCursorPos(formSize * 0.5f - textSize * 0.5f);
                    GHUI::TextColored({textColor[0], textColor[1], textColor[2], textColor[3]}, "%s", text.c_str());
                }, formSize, GHColor(backgroundColor[0], backgroundColor[1], backgroundColor[2], backgroundColor[3]), {5.0f, 120.0f}, rounding);
        }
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
        GHUI::ColorEdit4(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_COMBAT_KAURA4_BACKGROUND_COLOR], backgroundColor);
        GHUI::ColorEdit4(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_COMBAT_KAURA4_TEXT_COLOR], textColor);
        GHUI::SliderFloat(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_COMBAT_KAURA4_ROUNDING], &rounding, 0.0f, 10.0f);

        InsertConfig(("background_color"), (int)uint(GHColor(backgroundColor[0], backgroundColor[1], backgroundColor[2], backgroundColor[3])));
        InsertConfig(("text_color"), (int)uint(GHColor(textColor[0], textColor[1], textColor[2], textColor[3])));
        InsertConfig(("rounding"), rounding);
    }
};
