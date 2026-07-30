#include "OpenDiamondConfig.h"
#ifndef MICRO_DIAMOND_ENABLED

#include "WEIronPickaxeTool.h"

#include "../WorldEdit.h"
#include "../WEState.h"
#include "../utils/rendering.h"

#include <libs/mc/entity/Entity.hpp>
#include <libs/mc/entity/player/MultiplayerLocalPlayer.hpp>
#include <libs/mc/item/Item.hpp>
#include <libs/mc/rendering/GlStateManager.hpp>
#include <libs/mc/rendering/BufferBuilder.hpp>
#include <libs/mc/rendering/Tesselator.hpp>

namespace we
{

WEIronPickaxeTool::WEIronPickaxeTool(OpenD *opend, WorldEdit *worldEdit, WEState *state)
    : WETool(opend, worldEdit, state, "IronPickaxe", 257)
{
    setOverwriteRendering(true);
    setAutoRepeatEnabled(false);
}

void WEIronPickaxeTool::onUse(mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> me)
{   
    mc::Level *level = me->level;
    if (!level)
        return;
    
    mc::ClientPacketListener *listener = me->packetListener;
    if (!listener)
        return;
    
    WERange *range = getState()->getRange();

    if (!range->isRangeSet())
        return;
    
    mc_boost::shared_ptr<mc::ItemInstance> &item = me->handHoldItem;
    const bool destroyMode = item->isEmpty();

    if (!destroyMode && !isItemABlock(item->getItem()))
        return;
    
    Vec3i startPos = range->getMinPos();
    Vec3i endPos = range->getMaxPos();

    auto ifFunc = [startPos, endPos](const mc::BlockPos& blockPos) -> bool {
        return blockPos.x == startPos.x || blockPos.x == endPos.x || blockPos.z == startPos.z || blockPos.z == endPos.z;
    };
    auto blockPacketIfFunc = [ifFunc](const mc::BlockPos &blockPos, std::mutex &) -> bool {
        return ifFunc(blockPos);
    };

    getState()->getHistory()->push_back(level, {startPos.x, startPos.y, startPos.z}, {endPos.x, endPos.y, endPos.z}, ifFunc);

    if(destroyMode)
        worldEdit->Break(mc::BlockPos(startPos.x, startPos.y, startPos.z), mc::BlockPos(endPos.x, endPos.y, endPos.z), blockPacketIfFunc);
    else
        worldEdit->Put(mc::BlockPos(startPos.x, startPos.y, startPos.z), mc::BlockPos(endPos.x, endPos.y, endPos.z), blockPacketIfFunc);
}

void WEIronPickaxeTool::onRender(mc::Entity *entity, float partialTicks)
{
    mc::Minecraft *minecraft = mc::Minecraft::GetInstance();
    if (!minecraft)
        return;
    
    mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> me = minecraft->thePlayer;
    if (!me)
        return;
    
    WERange *range = getState()->getRange();

    if (!range->isEndPosSet() && !range->isStartPosSet())
        return;

    WERange *tempRange = new WERange();
    tempRange->setStartPos(range->getStartPos());
    tempRange->setEndPos(range->getEndPos());

    if (!range->isEndPosSet())
    {
        Vec3i pos(me.get());
        tempRange->setEndPos(pos);
    }

    Vec3i maxPos = tempRange->getMaxPos();
    Vec3i minPos = tempRange->getMinPos();

    maxPos++;

    delete tempRange;

    mc::BufferBuilder *builder = mc::Tesselator::getInstance()->getBuilder();

    mc::GlStateManager::pushMatrix();
    rendering::SetupStates();
    mc::GlStateManager::disableDepthTest();

    rendering::AdjustPositionWithEntity(entity, partialTicks);
            
    mc::GlStateManager::translatef(minPos.x, minPos.y, minPos.z);
    mc::GlStateManager::scalef(maxPos.x - minPos.x, maxPos.y - minPos.y, maxPos.z - minPos.z);


    builder->begin(mc::BufferBuilder::DrawMode::LINES);

    mc::Item *mainHandItem = me->handHoldItem->getItem();

    if (mc::Item::getId(mainHandItem) == 0 && range->isEndPosSet())
        mc::GlStateManager::color4f(1.0f, 0.0f, 0.0f, 1.0f); // Red
    else if (isItemABlock(mainHandItem) && range->isEndPosSet())
        mc::GlStateManager::color4f(0.0f, 1.0f, 0.0f, 1.0f); // Green
    else
        mc::GlStateManager::color4f(1.0f, 1.0f, 1.0f, 1.0f); // White
    
    rendering::vertex::cubeForLines(builder);
    builder->end();


    mc::GlStateManager::enableDepthTest();
    rendering::FinalizeStates();
    mc::GlStateManager::popMatrix();
}

} // namespace we

#endif // MICRO_DIAMOND_ENABLED
