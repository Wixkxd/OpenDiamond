#pragma once

#include <OpenDiamondConfig.h>
#include <libs/mc/mc.h>
#include <libs/mc/rendering/GlStateManager.hpp>
#include <utils/kernel.hpp>

#include "../../../interfaces/module/OpenDToggleModule.h"
#include "../../MCHookEvent.h"


class OpenD;

class MCNoFog : public OpenDToggleModule, public MCHookEvent
{
public:
    inline MCNoFog(OpenD *opend)
        : OpenDToggleModule(opend, ("NoFog"), OPEN_D_MESSAGE_RENDER_NO_FOG, OPEN_D_TEXTURE_NULL)
    {
    }

    inline void LevelRenderer_render_Hook_BeginCall() override
    {
        if (IsEnable())
            mc::GlStateManager::disableFog();
    }

    inline void LevelRenderer_render_Hook_EndCall() override
    {
        if (IsEnable())
            mc::GlStateManager::enableFog();
    }
};
