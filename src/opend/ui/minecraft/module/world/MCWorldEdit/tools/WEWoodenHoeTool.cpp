#include "OpenDiamondConfig.h"
#ifndef MICRO_DIAMOND_ENABLED

#include "WEWoodenHoeTool.h"

#include "../WorldEdit.h"
#include "../WEState.h"
#include "../utils/building_data/BuildingData.h"
#include "../utils/rendering.h"

#include <libs/mc/entity/Entity.hpp>
#include <libs/mc/entity/player/MultiplayerLocalPlayer.hpp>
#include <libs/mc/rendering/GlStateManager.hpp>
#include <libs/mc/rendering/BufferBuilder.hpp>
#include <libs/mc/rendering/Tesselator.hpp>


namespace we
{

WEWoodenHoeTool::WEWoodenHoeTool(OpenD *opend, WorldEdit *worldEdit, WEState *state)
    : WETool(opend, worldEdit, state, "WoodenHoe", 290),
        lastCacheClearTime(mc::Minecraft::currentTimeMillis()),
        lastRadius(state->getRadius())
{
}

vector<std::pair<Vec3i, int>> WEWoodenHoeTool::getBlocks(mc::Level *level, const Vec3i &centerPos)
{
    if (blockCache.find(centerPos) != blockCache.end())
        return blockCache[centerPos];

    const int radius = getState()->getRadius();

    vector<std::pair<Vec3i, int>> blocks;
    
    for (int i = -radius; i <= radius; i++)
    for (int j = -radius; j <= radius; j++)
    for (int k = -radius; k <= radius; k++)
    {
        int distance_squared = i * i + j * j + k * k;
        if (distance_squared >= radius * radius)
            continue;

        int x = centerPos.x + i;
        int y = centerPos.y + j;
        int z = centerPos.z + k;
    
        if (y <= 0)
            continue;

        if (level->getBlockId(x, y, z) == 0 || level->getBlockId(x, y - 1, z) != 0)
            continue;
    
        std::pair<Vec3i, int> blockAndSize;
        blockAndSize.first = {x, y, z};
        
        int sizeY = y - 1;
        while (sizeY >= 0 && level->getBlockId(x, sizeY - 1, z) == 0)
            sizeY--;

        blockAndSize.second = sizeY;

        blocks.push_back(blockAndSize);
    }

    if (blockCache.size() > 10000)
        blockCache.clear();

    blockCache[centerPos] = blocks;

    return blocks;
}

void WEWoodenHoeTool::onUse(mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> me, const Vec3i &pos)
{   
    mc_boost::shared_ptr<mc::ItemInstance> &item = me->handHoldItem;
    
    if (!isItemABlock(item->getItem()))
        return;
    
    mc::Level *level = me->level;
    if (!level)
        return;
    
    mc::ClientPacketListener *listener = me->packetListener;
    if (!listener)
        return;
    
    const int radius = getState()->getRadius();

    vector<std::pair<Vec3i, int>> blocks = getBlocks(level, pos);

    auto ifFunc = [blocks](const mc::BlockPos &blockPos) -> bool {
        for (const std::pair<Vec3i, int> &blockAndSize : blocks)
        {
            const Vec3i &bPos = blockAndSize.first;
            int sizeY = blockAndSize.second;

            if (bPos.x == blockPos.x && bPos.z == blockPos.z && blockPos.y < bPos.y && blockPos.y >= sizeY)
                return true;
        }
        return false;
    };
    auto blockPacketIfFunc = [ifFunc](const mc::BlockPos &blockPos, std::mutex &) -> bool {
        return ifFunc(blockPos);
    };

    getState()->getHistory()->push_back(level, {pos.x - radius, 0, pos.z - radius}, {pos.x + radius, level->getMaxBuildHeight(), pos.z + radius}, ifFunc);

    worldEdit->Put({pos.x - radius, 0, pos.z - radius}, {pos.x + radius, level->getMaxBuildHeight(), pos.z + radius}, blockPacketIfFunc);

    blockCache.clear();
}

void WEWoodenHoeTool::onUpdate()
{
    int64_t currentTime = mc::Minecraft::currentTimeMillis();
    
    if (currentTime - lastCacheClearTime >= 1000)
    {
        blockCache.clear();
        lastCacheClearTime = currentTime;
    }

    int currentRadius = getState()->getRadius();
    if (lastRadius != currentRadius)
    {
        blockCache.clear();
        lastRadius = currentRadius;
    }

    int currentThreshold = getState()->getThreshold();
    if (lastThreshold != currentThreshold)
    {
        blockCache.clear();
        lastThreshold = currentThreshold;
    }
}

void WEWoodenHoeTool::onRender(mc::Entity *entity, float partialTicks)
{
    mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> &me = mc::Minecraft::GetInstance()->thePlayer;
    if (!me)
        return;
    
    mc::Level *level = me->level;
    if (!level)
        return;
    
    Vec3i *centerPos = getLookAt(entity, partialTicks);
    if (!centerPos)
        return;
    
    mc::BufferBuilder *builder = mc::Tesselator::getInstance()->getBuilder();

    mc::GlStateManager::pushMatrix();
    rendering::SetupStates();
    mc::GlStateManager::disableDepthTest();

    rendering::AdjustPositionWithEntity(entity, partialTicks);

    if (isItemABlock(me->handHoldItem->getItem()))
        mc::GlStateManager::color4f(0.0f, 1.0f, 0.0f, 1.0f); // Green
    else
        mc::GlStateManager::color4f(1.0f, 1.0f, 1.0f, 1.0f); // White

    vector<std::pair<Vec3i, int>> blocks = getBlocks(level, *centerPos);
    for (const std::pair<Vec3i, int> &blockAndSize : blocks)
    {
        const Vec3i &pos = blockAndSize.first;
        int sizeY = blockAndSize.second;
        
        mc::GlStateManager::pushMatrix();

        mc::GlStateManager::translatef(pos.x, pos.y, pos.z);
        mc::GlStateManager::scalef(1.0f, pos.y - sizeY, 1.0f);
        mc::GlStateManager::translatef(0.0f, -1.0f, 0.0f);
        
        builder->begin(mc::BufferBuilder::DrawMode::LINES);
        rendering::vertex::cubeForLines(builder);
        builder->end();
        
        mc::GlStateManager::popMatrix();
    }

    mc::GlStateManager::enableDepthTest();
    rendering::FinalizeStates();
    mc::GlStateManager::popMatrix();
    
    delete centerPos;
}

} // namespace we

#endif // MICRO_DIAMOND_ENABLED
