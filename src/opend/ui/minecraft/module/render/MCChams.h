#pragma once
#include <libs/mc/rendering/GlStateManager.hpp>

#include "../../../interfaces/module/OpenDToggleModule.h"
#include "../../MCHookEvent.h"

class OpenD;

class MCChams : public OpenDToggleModule, public MCHookEvent
{
public:
    MCChams(OpenD *opend)
        : OpenDToggleModule(opend, ("Chams"), OPEN_D_MESSAGE_RENDER_CHAMS, OPEN_D_TEXTURE_NULL)
    {
    }

    void onPostRenderEntity_Hook_Call() override
    {
        if (!IsEnable())
            return;
        
        mc::GlStateManager::polygonOffset(1.0f, 10000000.0f);
        mc::GlStateManager::disablePolygonOffset();
    }

    void onPreRenderEntity_Hook_Call() override
    {
        if (!IsEnable())
            return;
        
        mc::GlStateManager::enablePolygonOffset();
        mc::GlStateManager::polygonOffset(1.0f, -10000000.0f);
    }
};
