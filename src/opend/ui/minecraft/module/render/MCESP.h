#pragma once
#include <utils/kernel.hpp>

#include "../../../interfaces/module/OpenDToggleModule.h"
#include "../../MCHookEvent.h"

class OpenD;
namespace mc { class BufferBuilder; class Vec3; }

class MCESP : public OpenDToggleModule, public MCHookEvent
{
private:
    struct Color
    {
        float r, g, b, a;
    };

    enum class BlockType
    {
        CHEST,
        TRAPPED_CHEST,
        ENDER_CHEST,
        SHULKER_BOX
    };
    
    bool shouldRenderPlayerBox; bool shouldRenderPlayerTracer; float playerColor[4];
    bool shouldRenderMobBox; bool shouldRenderMobTracer; float mobColor[4];
    bool shouldRenderMonsterBox; bool shouldRenderMonsterTracer; float monsterColor[4];

    float LevelRenderer_renderEntities_Hook_partialTicks;

public:
    MCESP(OpenD *opend);

    void ModuleConfigMenu() override;
    void SyncConfig(toml::table &config) override;

    void drawBox(mc::BufferBuilder *builder, const mc::Vec3 &box, Color &color);
    void drawBoxLines(mc::BufferBuilder *builder, const mc::Vec3 &box, Color &color);

    void renderEsp(float partialTicks, bool onEndCall);

    void LevelRenderer_renderEntities_Hook_GetArg(mc::LevelRenderer *this__, mc_boost::shared_ptr<mc::Entity> *entity, mc::Culler *culler, float partialTicks) override;
    void LevelRenderer_renderEntities_Hook_BeginCall() override;
    void LevelRenderer_renderEntities_Hook_EndCall() override;
};
