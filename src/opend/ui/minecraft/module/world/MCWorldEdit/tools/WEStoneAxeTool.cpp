#include "OpenDiamondConfig.h"
#ifndef MICRO_DIAMOND_ENABLED

#include "WEStoneAxeTool.h"

#include "../WorldEdit.h"
#include "../WEState.h"
#include "../utils/color.h"
#include "../utils/rendering.h"

#include <libs/mc/entity/Entity.hpp>
#include <libs/mc/entity/player/MultiplayerLocalPlayer.hpp>
#include <libs/mc/item/Item.hpp>
#include <libs/mc/rendering/GlStateManager.hpp>
#include <libs/mc/rendering/BufferBuilder.hpp>
#include <libs/mc/rendering/Tesselator.hpp>

namespace we
{

WEStoneAxeTool::WEStoneAxeTool(OpenD *opend, WorldEdit *worldEdit, WEState *state)
    : WETool(opend, worldEdit, state, "StoneAxe", 275)
{
}

void WEStoneAxeTool::onUse(mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> me, const Vec3i &pos)
{   
    mc::Level *level = me->level;
    if (!level)
        return;
    
    mc::ClientPacketListener *listener = me->packetListener;
    if (!listener)
        return;
    
    const int centerBlockId = level->getBlockId(pos.x, pos.y, pos.z),
              centerBlockData = level->getBlockData(pos.x, pos.y, pos.z);
    
    mc_boost::shared_ptr<mc::ItemInstance> &item = me->handHoldItem;

    const bool isSameBlock = item->getItemId() == centerBlockId &&
                             item->getAuxValue() == centerBlockData;
    
    if (isSameBlock)
        return;
    
    const bool destroyMode = me->handHoldItem->isEmpty();

    if (!destroyMode && !isItemABlock(item->getItem()))
        return;
    
    const int radius = getState()->getRadius();

    auto ifFunc = [pos, level, radius, centerBlockId, centerBlockData](const mc::BlockPos& blockPos) -> bool {
        int dx = blockPos.x - pos.x,
            dy = blockPos.y - pos.y,
            dz = blockPos.z - pos.z;

        int distance_squared = dx * dx + dy * dy + dz * dz;

        bool isInSphere = distance_squared < radius * radius;
        bool isSameBlock = level->getBlockId(blockPos.x, blockPos.y, blockPos.z) == centerBlockId &&
                           level->getBlockData(blockPos.x, blockPos.y, blockPos.z) == centerBlockData;
        
        return isInSphere && isSameBlock;
    };
    auto blockPacketIfFunc = [ifFunc](const mc::BlockPos &blockPos, std::mutex &mtx) -> bool {
        mtx.unlock();
        bool result = ifFunc(blockPos);
        mtx.lock();
        return result;
    };

    getState()->getHistory()->push_back(level, {pos.x, pos.y, pos.z}, radius, ifFunc);

    worldEdit->Put({pos.x, pos.y, pos.z}, radius, blockPacketIfFunc,
        [destroyMode](const mc::BlockPos& blockPos, std::mutex &mtx) -> std::vector<mc::Packet*> {
            std::vector<mc::Packet*> packets = MCBlockPacketAPI::DefaultBreakSendFunc(blockPos, mtx);
            
            if (!destroyMode)
            {
                std::vector<mc::Packet*> putPackets = MCBlockPacketAPI::DefaultPutSendFunc(blockPos, mtx);
                std::copy(putPackets.begin(), putPackets.end(), std::back_inserter(packets));
            }

            return packets;
        }
    );
}

void WEStoneAxeTool::onRender(mc::Entity *entity, float partialTicks)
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

    mc::Item *mainHandItem = me->handHoldItem->getItem();

    rendering::Color color = rendering::Color::White();
    if (mainHandItem->getId() == 0)
        color = rendering::Color::Red();
    else if (isItemABlock(mainHandItem))
        color = rendering::Color::Green();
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
