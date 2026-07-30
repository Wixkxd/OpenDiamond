#pragma once

#include "../../../interfaces/module/OpenDToggleModule.h"
#include "../../MCHookEvent.h"

class OpenD;
namespace mc_boost { template <typename T> class shared_ptr; }
namespace mc { class LevelRenderer; class Entity; }

class MCChunkBorders : public OpenDToggleModule, public MCHookEvent
{
private:
    mc_boost::shared_ptr<mc::Entity> LevelRenderer_render_Hook_entity;
    float LevelRenderer_render_Hook_partialTicks;

    int chunkBorderList = -1;
    
public:
    MCChunkBorders(OpenD *opend);

    void Main() override;

    void RenderChunkBorder();
    void OnRender(mc_boost::shared_ptr<mc::Entity> entity, float partialTicks);

    void LevelRenderer_render_Hook_EndCall() override;
    void LevelRenderer_render_Hook_GetArg(mc::LevelRenderer *this__, mc_boost::shared_ptr<mc::Entity> entity, int arg1, double partialTicks, bool arg3) override;
};