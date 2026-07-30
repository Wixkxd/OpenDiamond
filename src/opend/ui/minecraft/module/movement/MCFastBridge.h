#pragma once

#include <OpenDiamondConfig.h>
#include <libs/mc/mc.h>
#include <utils/kernel.hpp>

#include "../../../interfaces/module/OpenDToggleModule.h"

class MCFastBridge : public OpenDToggleModule
{

public:
    MCFastBridge(OpenD *parent)
        : OpenDToggleModule(parent, ("FastBridge"), OPEN_D_MESSAGE_MOVEMENT_FAST_BRIDGE, OPEN_D_TEXTURE_NULL)
    {
    }

    inline void Main() override
    {
        if (IsEnable())
        {
            mc::Minecraft *minecraft = mc::Minecraft::GetInstance();

            if (!minecraft)
                return;

            mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> me = minecraft->thePlayer;

            if (!me || me->isSprinting() || me->abilities.isFlying)
                return;

            mc::Level *level = me->level;

            if (!level)
                return;

            static bool undo = false;
            int adjustedX = me->position.x;
            int adjustedZ = me->position.z;

            if (adjustedX < -1) adjustedX -= 1;
            if (adjustedZ < -1) adjustedZ -= 1;

            if (level->getBlockId(adjustedX, me->position.y - 1, adjustedZ))
            {
                if (me->isSneaking() && undo)
                {
                    me->repeatedHits = 0x90;
                    undo = false;
                }
            }
            else if (me->onGround)
            {
                if (!me->isSneaking())
                {
                    me->repeatedHits = 0x90;
                    undo = true;
                }
            }
        }
    }
};