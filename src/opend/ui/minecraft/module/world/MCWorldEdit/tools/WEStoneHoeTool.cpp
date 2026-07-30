#include "OpenDiamondConfig.h"
#ifndef MICRO_DIAMOND_ENABLED

#include "WEStoneHoeTool.h"

#include "../WorldEdit.h"
#include "../WEState.h"
#include "../utils/rendering.h"

#include <libs/mc/entity/Entity.hpp>
#include <libs/mc/entity/player/MultiplayerLocalPlayer.hpp>
#include <libs/mc/rendering/GlStateManager.hpp>
#include <libs/mc/rendering/BufferBuilder.hpp>
#include <libs/mc/rendering/Tesselator.hpp>
#include <libs/mc/rendering/MemoryTracker.hpp>

namespace we
{

WEStoneHoeTool::WEStoneHoeTool(OpenD *opend, WorldEdit *worldEdit, WEState *state)
    : WETool(opend, worldEdit, state, "StoneHoe", 291),
        lastCacheClearTime(mc::Minecraft::currentTimeMillis())
{
}

vector<Vec3i> WEStoneHoeTool::getBlocks(mc::Level *level, const Vec3i &centerPos)
{
    const int radius = getState()->getRadius();

    vector<Vec3i> blocks;

    if (centerPos.y < 0)
        return blocks;
    
    for (int i = -radius; i <= radius; i++)
    for (int k = -radius; k <= radius; k++)
    {
        int x = centerPos.x + i;
        int y = centerPos.y;
        int z = centerPos.z + k;

        if (level->getBlockId(x, y, z))
            continue;
        
        Vec3i pos(x, y, z);

        if (modifiedBlockCache.find(pos) != modifiedBlockCache.end())
            continue;

        blocks.push_back(pos);
    }

    return blocks;
}

void WEStoneHoeTool::onUse(mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> me)
{
    if (!isItemABlock(me->handHoldItem->getItem()))
        return;
    
    mc::ClientPacketListener *listener = me->packetListener;
    if (!listener)
        return;
    
    mc::Level *level = me->level;
    if (!level)
        return;
    
    mc::BlockPos playerPos(me.get());

    const int radius = getState()->getRadius();

    vector<Vec3i> blocks = getBlocks(level, {playerPos.x, playerPos.y - 1, playerPos.z});

    getState()->getHistory()->push_back(level, blocks);

    worldEdit->Put(playerPos, radius + 1,
        [blocks, playerPos, level](const mc::BlockPos& blockPos, std::mutex &) -> bool {
            return std::find(blocks.begin(), blocks.end(), Vec3i(blockPos.x, blockPos.y, blockPos.z)) != blocks.end();
        }
    );

    modifiedBlockCache.insert(blocks.begin(), blocks.end());
    lastCacheClearTime = mc::Minecraft::currentTimeMillis();
}

void WEStoneHoeTool::onUpdate()
{
    int64_t currentTime = mc::Minecraft::currentTimeMillis();
    
    if (currentTime - lastCacheClearTime >= 1000)
    {
        modifiedBlockCache.clear();
        lastCacheClearTime = currentTime;
    }
}

void WEStoneHoeTool::onRender(mc::Entity *entity, float partialTicks)
{
    mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> me = mc::Minecraft::GetInstance()->thePlayer;
    if (!me)
        return;
    
    mc::Level *level = me->level;
    if (!level)
        return;
    
    mc::ClientPacketListener *listener = me->packetListener;
    if (!listener)
        return;
    
    mc::BufferBuilder *builder = mc::Tesselator::getInstance()->getBuilder();

    mc::GlStateManager::pushMatrix();
    rendering::SetupStates();
    mc::GlStateManager::disableDepthTest();
    
    rendering::AdjustPositionWithEntity(entity, partialTicks);

    Vec3i centerPos(entity);
    centerPos.y--;

    vector<Vec3i> blocks = getBlocks(level, centerPos);

    mc::BlockPos currentPos(me.get());
    static mc::BlockPos lastPos = currentPos;
    size_t currentSize = blocks.size();
    static size_t lastSize = -1;
    static int displayListId = mc::MemoryTracker::genLists(1);
    if (currentSize != lastSize || currentPos != lastPos)
    {
        mc::GlStateManager::newList(displayListId, 0);
        
        if (isItemABlock(me->handHoldItem->getItem()))
            mc::GlStateManager::color4f(0.0f, 1.0f, 0.0f, 1.0f); // Green
        else
            mc::GlStateManager::color4f(1.0f, 1.0f, 1.0f, 1.0f); // White
        
        for (const Vec3i &pos : blocks)
        {
            mc::GlStateManager::pushMatrix();
            mc::GlStateManager::translatef(pos.x, pos.y, pos.z);
            
            builder->begin(mc::BufferBuilder::DrawMode::LINES);
            rendering::vertex::cubeForLines(builder);
            builder->end();
            
            mc::GlStateManager::popMatrix();
        }

        mc::GlStateManager::endList(0);

        lastPos = currentPos;
        lastSize = currentSize;
    }
    mc::GlStateManager::callList(displayListId);

    mc::GlStateManager::enableDepthTest();
    rendering::FinalizeStates();
    mc::GlStateManager::popMatrix();
}

}

#endif // MICRO_DIAMOND_ENABLED
