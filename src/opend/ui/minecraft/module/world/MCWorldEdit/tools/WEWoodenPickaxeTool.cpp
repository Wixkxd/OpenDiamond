#include "OpenDiamondConfig.h"
#ifndef MICRO_DIAMOND_ENABLED

#include "WEWoodenPickaxeTool.h"

#include "../WorldEdit.h"
#include "../WEState.h"
#include "../utils/color.h"
#include "../utils/rendering.h"

#include <libs/mc/entity/Entity.hpp>
#include <libs/mc/entity/player/MultiplayerLocalPlayer.hpp>
#include <libs/mc/rendering/GlStateManager.hpp>
#include <libs/mc/rendering/BufferBuilder.hpp>
#include <libs/mc/rendering/Tesselator.hpp>

namespace we
{

WEWoodenPickaxeTool::WEWoodenPickaxeTool(OpenD *opend, WorldEdit *worldEdit, WEState *state)
    : WETool(opend, worldEdit, state, "WoodenPickaxe", 270)
{
}

void WEWoodenPickaxeTool::onUse(mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> me, const Vec3i &pos)
{   
    mc::Level *level = me->level;
    if (!level)
        return;
    
    mc::ClientPacketListener *listener = me->packetListener;
    if (!listener)
        return;
    
    const int radius = getState()->getRadius();

    auto ifFunc = [level, pos, radius](const mc::BlockPos& blockPos) -> bool {
        int dx = blockPos.x - pos.x;
        int dy = blockPos.y - pos.y;
        int dz = blockPos.z - pos.z;

        if (level->getBlockId(blockPos.x, blockPos.y, blockPos.z) == 0)
            return false;

        bool inSphere = (dx * dx + dy * dy + dz * dz) < (radius * radius);

        return inSphere;
    };
    auto blockPacketIfFunc = [ifFunc](const mc::BlockPos &blockPos, std::mutex &mtx) -> bool {
        mtx.unlock();
        bool result = ifFunc(blockPos);
        mtx.lock();
        return result;
    };

    getState()->getHistory()->push_back(level, {pos.x, pos.y, pos.z}, radius, ifFunc);

    worldEdit->Break({pos.x, pos.y, pos.z}, radius, blockPacketIfFunc);
}

void WEWoodenPickaxeTool::onRender(mc::Entity *entity, float partialTicks)
{
    mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> &me = mc::Minecraft::GetInstance()->thePlayer;
    if (!me)
        return;
    
    const Vec3i *pos = getLookAt(entity, partialTicks);
    if (!pos)
        return;
    
    const int radius = getState()->getRadius();
    Vec3 center(pos->x + 0.5, pos->y + 0.5, pos->z + 0.5);
    
    rendering::SetupStates();
    mc::GlStateManager::pushMatrix();
    rendering::AdjustPositionWithEntity(entity, partialTicks);

    rendering::Color color = rendering::Color::Red();
    color.a = 0.4f;
    
    mc::BufferBuilder *builder = mc::Tesselator::getInstance()->getBuilder();
    rendering::shapes::drawWireframeSphere(builder, center, radius, 24, 16, color);
    rendering::shapes::drawAxis(builder, center, radius, true);
    rendering::shapes::drawAxisArrows(builder, center, radius, 0.3f);
    
    mc::GlStateManager::popMatrix();
    rendering::FinalizeStates();
    
    delete pos;
}

} // namespace we

#endif // MICRO_DIAMOND_ENABLED
