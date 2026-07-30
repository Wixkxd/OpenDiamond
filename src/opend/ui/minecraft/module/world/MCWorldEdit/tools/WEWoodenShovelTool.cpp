#include "OpenDiamondConfig.h"
#ifndef MICRO_DIAMOND_ENABLED

#include "WEWoodenShovelTool.h"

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

WEWoodenShovelTool::WEWoodenShovelTool(OpenD *opend, WorldEdit *worldEdit, WEState *state)
    : WETool(opend, worldEdit, state, "WoodenShovel", 269),
        lastCacheClearTime(mc::Minecraft::currentTimeMillis()),
        lastRadius(state->getRadius()),
        lastThreshold(state->getThreshold())
{
}

vector<Vec3i> WEWoodenShovelTool::getBlocks(mc::Level *level, const Vec3i &centerPos)
{
    if (blockCache.find(centerPos) != blockCache.end())
        return blockCache[centerPos];

    const int radius = getState()->getRadius();
    const int threshold = 6 - getState()->getThreshold();
    
    const int directions[6][3] = {
        { 1,  0,  0  },
        { -1, 0,  0  },
        { 0,  1,  0  },
        { 0,  -1, 0  },
        { 0,  0,  1  },
        { 0,  0,  -1 }
    };

    vector<Vec3i> blocks;
    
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

        if (!level->getBlockId(x, y, z))
            continue;
        
        Vec3i pos(x, y, z);
        if (modifiedBlockCache.find(pos) != modifiedBlockCache.end())
            continue;

        int airBlockCount = 0;
        
        for (int i = 0; i < 6; i++)
        {
            const int *dir = directions[i];

            Vec3i pos(x + dir[0], y + dir[1], z + dir[2]);

            if (pos.y < 0)
                continue;

            if (
                !level->getBlockId(pos.x, pos.y, pos.z) ||
                modifiedBlockCache.find(pos) != modifiedBlockCache.end()
            )
            {
                airBlockCount++;
                if (airBlockCount >= threshold)
                {
                    blocks.push_back({x, y, z});
                    break;
                }
            }
        }
    }

    if (blockCache.size() > 10000)
        blockCache.clear();

    blockCache[centerPos] = blocks;

    return blocks;
}

void WEWoodenShovelTool::onUse(mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> me, const Vec3i &pos)
{
    mc::Level *level = me->level;
    if (!level)
        return;
    
    mc::ClientPacketListener *listener = me->packetListener;
    if (!listener)
        return;
    
    vector<Vec3i> blocks = getBlocks(level, pos);

    auto ifFunc = [level, blocks](const mc::BlockPos& blockPos) -> bool {
        if (level->getBlockId(blockPos.x, blockPos.y, blockPos.z) == 0)
            return false;
        return std::find(blocks.begin(), blocks.end(), Vec3i(blockPos.x, blockPos.y, blockPos.z)) != blocks.end();
    };
    auto blockPacketIfFunc = [ifFunc](const mc::BlockPos &blockPos, std::mutex &mtx) -> bool {
        mtx.unlock();
        bool result = ifFunc(blockPos);
        mtx.lock();
        return result;
    };

    getState()->getHistory()->push_back(level, blocks, ifFunc);

    worldEdit->Break({pos.x, pos.y, pos.z}, getState()->getRadius(), blockPacketIfFunc);

    modifiedBlockCache.insert(blocks.begin(), blocks.end());
    blockCache.clear();

    lastCacheClearTime = mc::Minecraft::currentTimeMillis();
}

void WEWoodenShovelTool::onUpdate()
{
    int radius = getState()->getRadius();
    int threshold = getState()->getThreshold();

    getState()->setThreshold(std::min(threshold, 5));
    
    int64_t currentTime = mc::Minecraft::currentTimeMillis();
    
    if (currentTime - lastCacheClearTime >= 1000)
    {
        blockCache.clear();
        modifiedBlockCache.clear();
        lastCacheClearTime = currentTime;
    }

    if (lastRadius != radius)
    {
        blockCache.clear();
        lastRadius = radius;
    }

    if (lastThreshold != threshold)
    {
        blockCache.clear();
        lastThreshold = threshold;
    }
}

void WEWoodenShovelTool::onRender(mc::Entity *entity, float partialTicks)
{
    mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> &me = mc::Minecraft::GetInstance()->thePlayer;
    if (!me)
        return;
    
    mc::Level *level = me->level;
    if (!level)
        return;
    
    mc::ClientPacketListener *listener = me->packetListener;
    if (!listener)
        return;
    
    Vec3i *centerPos = getLookAt(entity, partialTicks);
    if (!centerPos)
        return;
    
    mc::BufferBuilder *builder = mc::Tesselator::getInstance()->getBuilder();

    mc::GlStateManager::pushMatrix();
    rendering::SetupStates();
    mc::GlStateManager::disableDepthTest();

    rendering::AdjustPositionWithEntity(entity, partialTicks);

    rendering::Color color = rendering::Color::Red();

    mc::GlStateManager::color4f(color.r, color.g, color.b, color.a);

    vector<Vec3i> blocks = getBlocks(level, *centerPos);
    for (const Vec3i &pos : blocks)
    {
        mc::GlStateManager::pushMatrix();
        mc::GlStateManager::translatef(pos.x, pos.y, pos.z);
        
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
