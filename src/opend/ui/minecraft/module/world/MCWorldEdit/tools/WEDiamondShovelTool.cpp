#include "OpenDiamondConfig.h"
#ifndef MICRO_DIAMOND_ENABLED

#include "WEDiamondShovelTool.h"

#include "../WorldEdit.h"
#include "../WEState.h"
#include "../utils/color.h"
#include "../utils/rendering.h"
#include "../utils/allocator.h"

#include <libs/mc/entity/Entity.hpp>
#include <libs/mc/entity/player/MultiplayerLocalPlayer.hpp>
#include <libs/mc/rendering/GlStateManager.hpp>
#include <libs/mc/rendering/BufferBuilder.hpp>
#include <libs/mc/rendering/Tesselator.hpp>

namespace we
{

WEDiamondShovelTool::WEDiamondShovelTool(OpenD *opend, WorldEdit *worldEdit, WEState *state)
    : WETool(opend, worldEdit, state, "DiamondShovel", 277),
        lastCacheClearTime(mc::Minecraft::currentTimeMillis()),
        lastRadius(state->getRadius()),
        lastThreshold(state->getThreshold())
{
}

vector<Vec3i> WEDiamondShovelTool::getBlocks(mc::Level *level, const Vec3i &centerPos)
{
    if (blockCache.find(centerPos) != blockCache.end())
        return blockCache[centerPos];

    const int radius = getState()->getRadius();
    const int threshold = 6 - getState()->getThreshold();
    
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

        if (level->getBlockId(x, y, z))
            continue;

        Vec3i pos(x, y, z);
        if (modifiedBlockCache.find(pos) != modifiedBlockCache.end())
            continue;

        int numAdjacentBlocks = 0;
        for (int ai = -3; ai <= 3; ai++)
        for (int aj = -3; aj <= 3; aj++)
        for (int ak = -3; ak <= 3; ak++)
        {
            if (ai * ai + aj * aj + ak * ak >= 9)
                continue;
            
            int nx = x + ai;
            int ny = y + aj;
            int nz = z + ak;

            if (ny < 0)
                continue;
            
            if (level->getBlockId(nx, ny, nz))
                numAdjacentBlocks++;
        }

        if (numAdjacentBlocks < threshold * 16)
            continue;

        blocks.emplace_back(x, y, z);
    }

    if (blockCache.size() > 10000)
        blockCache.clear();

    blockCache[centerPos] = blocks;

    return blocks;
}

void WEDiamondShovelTool::onUse(mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> me, const Vec3i &pos)
{
    mc::Level *level = me->level;
    if (!level)
        return;
    
    mc::ClientPacketListener *listener = me->packetListener;
    if (!listener)
        return;

    if (me->handHoldItem->isEmpty() || !isItemABlock(me->handHoldItem->getItem()))
        return;
    
    vector<Vec3i> blocks = getBlocks(level, pos);

    getState()->getHistory()->push_back(level, blocks);

    worldEdit->Put({pos.x, pos.y, pos.z}, getState()->getRadius(),
        [level, blocks](const mc::BlockPos& blockPos, std::mutex &mtx) -> bool {
            mtx.unlock();
            bool isEmpty = level->getBlockId(blockPos.x, blockPos.y, blockPos.z) == 0;
            mtx.lock();
            if (!isEmpty)
                return false;
            return std::find(blocks.begin(), blocks.end(), Vec3i(blockPos.x, blockPos.y, blockPos.z)) != blocks.end();
        }
    );

    modifiedBlockCache.insert(blocks.begin(), blocks.end());
    blockCache.clear();

    lastCacheClearTime = mc::Minecraft::currentTimeMillis();
}

void WEDiamondShovelTool::onUpdate()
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

void WEDiamondShovelTool::onRender(mc::Entity *entity, float partialTicks)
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

    rendering::Color color = rendering::Color::White();
    if (isItemABlock(me->handHoldItem->getItem()))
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
