#include "OpenDiamondConfig.h"
#ifndef MICRO_DIAMOND_ENABLED

#include "WEStickTool.h"

#include "../WEState.h"
#include "../utils/rendering.h"

#include <libs/mc/client/Minecraft.hpp>
#include <libs/mc/client/ui/ConsoleUIController.hpp>
#include <libs/mc/entity/Entity.hpp>
#include <libs/mc/entity/player/MultiplayerLocalPlayer.hpp>
#include <libs/mc/rendering/GlStateManager.hpp>
#include <libs/mc/rendering/BufferBuilder.hpp>
#include <libs/mc/rendering/Tesselator.hpp>

namespace we
{

WEStickTool::WEStickTool(OpenD *opend, WorldEdit *worldEdit, WEState *state)
    : WETool(opend, worldEdit, state, "Stick", 280)
{
    setOverwriteRendering(true);
    setAutoRepeatEnabled(false);
}

void WEStickTool::onUse(mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> me, const Vec3i &pos)
{
    WERange *range = getState()->getRange();

    if (!range->isStartPosSet())
    {
        range->setStartPos(pos);
        mc::ConsoleUIController::GetUIController()->PlayUISFX(*(mc::SoundEvent **) 0x109C6260_IA);
    }
    else if (!range->isEndPosSet())
    {
        range->setEndPos(pos);
        mc::ConsoleUIController::GetUIController()->PlayUISFX(*(mc::SoundEvent **) 0x109C6260_IA);
    }
    else
    {
        range->clear();
        mc::ConsoleUIController::GetUIController()->PlayUISFX(*(mc::SoundEvent **) 0x109C61A8_IA);
    }
}

void WEStickTool::onRender(mc::Entity *entity, float partialTicks)
{
    WERange *tempRange = new WERange();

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

        tempRange->setStartPos(range->getStartPos());
        tempRange->setEndPos(range->getEndPos());

        if (!range->isEndPosSet())
        {
            const Vec3i *pos = getLookAt(entity, partialTicks);
            if (!pos)
                goto RENDERING_END;
            tempRange->setEndPos(*pos);
            delete pos;
        }

        Vec3i maxPos = tempRange->getMaxPos();
        Vec3i minPos = tempRange->getMinPos();

        maxPos++;

        mc::BufferBuilder *builder = mc::Tesselator::getInstance()->getBuilder();

        mc::GlStateManager::pushMatrix();
        rendering::SetupStates();
        mc::GlStateManager::disableDepthTest();

        rendering::AdjustPositionWithEntity(entity, partialTicks);

        mc::GlStateManager::translatef(minPos.x, minPos.y, minPos.z);
        mc::GlStateManager::scalef(maxPos.x - minPos.x, maxPos.y - minPos.y, maxPos.z - minPos.z);


        builder->begin(mc::BufferBuilder::DrawMode::LINES);
        mc::GlStateManager::color4f(1.0f, 1.0f, 1.0f, 1.0f);
        rendering::vertex::cubeForLines(builder);
        builder->end();


        mc::GlStateManager::enableDepthTest();
        rendering::FinalizeStates();
        mc::GlStateManager::popMatrix();
    }

RENDERING_END:
    delete tempRange;
}

} // namespace we

#endif // MICRO_DIAMOND_ENABLED