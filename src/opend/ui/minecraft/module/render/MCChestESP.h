#pragma once
#include <utils/kernel.hpp>

#include <libs/mc/internal/boost/shared_ptr.hpp>

#include "../../../interfaces/module/OpenDToggleModule.h"
#include "../../MCHookEvent.h"

class OpenD;
namespace mc { class BufferBuilder; class Vec3; }

class MCChestESP : public OpenDToggleModule, public MCHookEvent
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
    
    bool shouldRenderChestBox; bool shouldRenderChestTracer; float chestColor[4];
    bool shouldRenderTrappedChestBox; bool shouldRenderTrappedChestTracer; float trappedChestColor[4];
    bool shouldRenderEnderChestBox; bool shouldRenderEnderChestTracer; float enderChestColor[4];
    bool shouldRenderShulkerBoxBox; bool shouldRenderShulkerBoxTracer; float shulkerBoxColor[4];
    bool shouldRenderMinecartChestBox; bool shouldRenderMinecartChestTracer; float minecartChestColor[4];

    mc_boost::shared_ptr<mc::BlockEntity> BlockEntityRenderDispatcher_render_Hook_blockEntity;
    double BlockEntityRenderDispatcher_render_Hook_posx;
    double BlockEntityRenderDispatcher_render_Hook_posy;
    double BlockEntityRenderDispatcher_render_Hook_posz;
    float BlockEntityRenderDispatcher_render_Hook_partialTicks;

    float LevelRenderer_renderEntities_Hook_partialTicks;

public:
    MCChestESP(OpenD *opend);

    void ModuleConfigMenu() override;
    void SyncConfig(toml::table &config) override;

    void drawBox(mc::BufferBuilder *builder, const mc::Vec3 &box, Color &color);
    void drawBoxLines(mc::BufferBuilder *builder, const mc::Vec3 &box, Color &color);

    void renderEsp(mc_boost::shared_ptr<mc::BlockEntity> blockEntity, double posx, double posy, double posz, float partialTicks, bool onEndCall);
    void renderEsp(float partialTicks, bool onEndCall);

    void BlockEntityRenderDispatcher_render_Hook_GetArg(mc::BlockEntityRenderDispatcher *this__, mc_boost::shared_ptr<mc::BlockEntity> blockEntity, double posx, double posy, double posz, float unk_f0, int unk_i0, bool unk_b0, float unk_f1, bool unk_b1) override;
    void BlockEntityRenderDispatcher_render_Hook_BeginCall() override;
    void BlockEntityRenderDispatcher_render_Hook_EndCall() override;

    void LevelRenderer_renderEntities_Hook_GetArg(mc::LevelRenderer *this__, mc_boost::shared_ptr<mc::Entity> *entity, mc::Culler *culler, float partialTicks) override;
    void LevelRenderer_renderEntities_Hook_BeginCall() override;
    void LevelRenderer_renderEntities_Hook_EndCall() override;
};
