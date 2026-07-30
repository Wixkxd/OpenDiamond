#pragma once

#include <libs/mc/client/Minecraft.hpp>
#include <libs/mc/rendering/LevelRenderer.hpp>
#include <utils/kernel.hpp>

#include <cstdint>

#include "../../../interfaces/module/OpenDToggleModule.h"
#include "../../MCHookEvent.h"


class OpenD;

class MCShader : public OpenDToggleModule, public MCHookEvent
{
private:
    float lightColor[3] = {1.0f, 0.6f, 0.0f};
    float blinkRange = 0.5f;

    int64_t toggleTimeMs = -1;
    
public:
    inline MCShader(OpenD *opend)
        : OpenDToggleModule(opend, ("Shader"), OPEN_D_MESSAGE_RENDER_SHADER, OPEN_D_TEXTURE_NULL)
    {
    }

    inline void ModuleConfigMenu() override
    {
        OpenDModule::ModuleConfigMenu();

        GHUI::ColorEdit3("LightColor", lightColor, GHUIColorEditFlags_NoInputs);
        InsertConfig("light_color", (int) uint(GHColor(lightColor[0], lightColor[1], lightColor[2], 1.0f)));
    }

    inline void SyncConfig(toml::table &config) override
    {
        OpenDToggleModule::SyncConfig(config);
        
        auto ilightColor = GetConfig("light_color", (int) uint(GHColor(lightColor[0], lightColor[1], lightColor[2], 1.0f)));
        GHVec4 v4lightColor = GHColor(ilightColor);
        lightColor[0] = v4lightColor.x; 
        lightColor[1] = v4lightColor.y;
        lightColor[2] = v4lightColor.z;
    }

    inline void Main() override
    {
        if (IsActive())
        {
            toggleTimeMs = mc::Minecraft::currentTimeMillis();

            if (IsEnable())
            {
                kernel_write_value(0x108A3DF0_IA, 0x3E900000);
                kernel_write_value(0x108A3DF4_IA, 0x3FD00000);
                kernel_write_value(0x108A3DF8_IA, 0x3EA00000);
                kernel_write_value(0x108A3DFC_IA, 0x3F900000);
                kernel_write_value(0x108E0C68_IA, 0x3EE00000);
                kernel_write_value(0x108CA938_IA, 0x3EB00000);
                kernel_write_value(0x0308850C, 0x3C60002A);
                kernel_write_value(0x03088510, 0x6063465C);

                uint32_t ptr = (uint32_t) &blinkRange;
                uint16_t upper = (ptr >> 16) & 0xFFFF;
                uint16_t lower = ptr & 0xFFFF;
                if (lower > 0x7FFF)
                {
                    upper += 1;
                    lower -= 0x10000;
                }
                kernel_write_value(0x03104ECC, 0x3CE00000 | upper);
                kernel_write_value(0x03104EE0, 0xC2870000 | lower);
            }
            else
            {
                kernel_write_value(0x108A3DF0_IA, 0x3F4CCCCD);
                kernel_write_value(0x108A3DF4_IA, 0x3F4CCCCD);
                kernel_write_value(0x108A3DF8_IA, 0x3F19999A);
                kernel_write_value(0x108A3DFC_IA, 0x3F19999A);
                kernel_write_value(0x108E0C68_IA, 0x3F19999A);
                kernel_write_value(0x108CA938_IA, 0x3ECCCCCD);
                kernel_write_value(0x0308850C, 0x4082000C);
                kernel_write_value(0x03088510, 0x3860FFFF);

                kernel_write_value(0x03104ECC, 0x3CE0103C);
                kernel_write_value(0x03104EE0, 0xC2877824);
            }

            mc::Minecraft *minecraft = mc::Minecraft::GetInstance();
            if (auto *levelRenderer = minecraft->levelRenderer)
                levelRenderer->allChanged();
        }

        DisableActive();
    }

    bool Dimension_getBlockLightColour_Hook_SkipReal() override
    {
        return IsEnable();
    }

    void Dimension_getBlockLightColour_Hook_GetResult(unsigned int &result) override
    {
        if (!IsEnable())
            return;
        
        int r = lightColor[0] * 255,
            g = lightColor[1] * 255,
            b = lightColor[2] * 255;

        result = (r << 16) | (g << 8) | b;
    }

#if OPEND_EDITION == OPEND_EDITION_FREE
    bool LevelRenderer_renderEntities_Hook_SkipReal() override
    {
        if (toggleTimeMs == -1)
            return false;
        
        int64_t now = mc::Minecraft::currentTimeMillis();
        return (now - toggleTimeMs) < 500;
    }
#endif
};
