#include "OpenDiamondConfig.h"
#ifndef MICRO_DIAMOND_ENABLED

#include "WEGoldenPickaxeTool.h"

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

WEGoldenPickaxeTool::WEGoldenPickaxeTool(OpenD *opend, WorldEdit *worldEdit, WEState *state)
    : WETool(opend, worldEdit, state, "GoldenPickaxe", 285)
{
    setOverwriteRendering(true);
    setAutoRepeatEnabled(false);
}

void WEGoldenPickaxeTool::onUse(mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> me)
{   
    mc::Level *level = me->level;
    if (!level)
        return;
    
    mc::ClientPacketListener *packetListener = me->packetListener;
    if (!packetListener)
        return;
    
    WERange *selectionRange = getState()->getRange();

    if (!selectionRange->isRangeSet())
        return;
    
    mc_boost::shared_ptr<mc::ItemInstance> heldItem = me->handHoldItem;
    const bool destroyMode = heldItem->isEmpty();

    if (!destroyMode && !isItemABlock(heldItem->getItem()))
        return;
    
    Vec3i selectionStart = selectionRange->getMinPos();
    Vec3i selectionEnd = selectionRange->getMaxPos();

    Vec3i ellipsoidCenter(
        (selectionStart.x + selectionEnd.x) / 2,
        (selectionStart.y + selectionEnd.y) / 2,
        (selectionStart.z + selectionEnd.z) / 2
    );

    double xRadius = std::abs(selectionEnd.x - selectionStart.x) / 2.0;
    double yRadius = std::abs(selectionEnd.y - selectionStart.y) / 2.0;
    double zRadius = std::abs(selectionEnd.z - selectionStart.z) / 2.0;

    auto ifFunc = [level, destroyMode, ellipsoidCenter, xRadius, yRadius, zRadius](const mc::BlockPos &blockPos) -> bool {
        double dx = blockPos.x - ellipsoidCenter.x;
        double dy = blockPos.y - ellipsoidCenter.y;
        double dz = blockPos.z - ellipsoidCenter.z;

        if ((dx * dx) / (xRadius * xRadius) + 
            (dy * dy) / (yRadius * yRadius) + 
            (dz * dz) / (zRadius * zRadius) >= 1.0)
            return false;
        
        return true;
    };
    auto blockPacketIfFunc = [ifFunc](const mc::BlockPos &blockPos, std::mutex &) -> bool {
        return ifFunc(blockPos);
    };

    getState()->getHistory()->push_back(level, {selectionStart.x, selectionStart.y, selectionStart.z}, {selectionEnd.x, selectionEnd.y, selectionEnd.z}, ifFunc);

    if(destroyMode)
        worldEdit->Break({selectionStart.x, selectionStart.y, selectionStart.z}, {selectionEnd.x, selectionEnd.y, selectionEnd.z}, blockPacketIfFunc);
    else
        worldEdit->Put({selectionStart.x, selectionStart.y, selectionStart.z}, {selectionEnd.x, selectionEnd.y, selectionEnd.z}, blockPacketIfFunc);
}

void WEGoldenPickaxeTool::onRender(mc::Entity *entity, float partialTicks)
{
    mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> &me = mc::Minecraft::GetInstance()->thePlayer;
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

    Vec3i selectionStart = tempRange->getMaxPos();
    Vec3i selectionEnd = tempRange->getMinPos();

    Vec3 ellipsoidCenter(
        (selectionStart.x + selectionEnd.x) / 2.0f + 0.5f,
        (selectionStart.y + selectionEnd.y) / 2.0f + 0.5f,
        (selectionStart.z + selectionEnd.z) / 2.0f + 0.5f
    );

    float xRadius = std::abs(selectionEnd.x - selectionStart.x) / 2.0f;
    float yRadius = std::abs(selectionEnd.y - selectionStart.y) / 2.0f;
    float zRadius = std::abs(selectionEnd.z - selectionStart.z) / 2.0f;

    rendering::SetupStates();
    mc::GlStateManager::pushMatrix();
    rendering::AdjustPositionWithEntity(entity, partialTicks);

    mc::Item *mainHandItem = me->handHoldItem->getItem();

    rendering::Color color = rendering::Color::White();
    if (mainHandItem->getId() == 0 && range->isEndPosSet())
        color = rendering::Color::Red();
    else if (isItemABlock(mainHandItem) && range->isEndPosSet())
        color = rendering::Color::Green();
    color.a = 0.4f;

    mc::BufferBuilder *builder = mc::Tesselator::getInstance()->getBuilder();
    rendering::shapes::drawWireframeEllipsoid(builder, ellipsoidCenter, xRadius, yRadius, zRadius, 34, 16, color);

    mc::GlStateManager::popMatrix();
    rendering::FinalizeStates();
    
    delete tempRange;
}

} // namespace we

#endif // MICRO_DIAMOND_ENABLED
