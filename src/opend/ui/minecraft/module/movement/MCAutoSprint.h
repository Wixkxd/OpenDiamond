#pragma once

#include <libs/mc/mc.h>
#include <libs/mc/util/FoodConstants.hpp>
#include "../../../interfaces/module/OpenDToggleModule.h"

class MCAutoSprint : public OpenDToggleModule
{
public:
    MCAutoSprint(OpenD *parent)
        : OpenDToggleModule(parent, ("AutoSprint"), OPEN_D_MESSAGE_MOVEMENT_AUTO_SPRINT, OPEN_D_TEXTURE_NULL)
    {
    }

    bool CanSprint(mc_boost::shared_ptr<mc::Player> player) const
    {
        if (player->isSneaking()) return false;
        if (opend->getToggleModule().at("NoSlow")->IsEnable()) return true;
        if (player->isUsingItem()) return false;
        return player->foodData.getFoodLevel() > mc::FoodConstants::SprintLevel();
    }

    void Main() override
    {
        if (!IsEnable())
            return;
        
        if (operation_prohibited)
            return;
        
        mc::Minecraft *minecraft = mc::Minecraft::GetInstance();
        if (!minecraft)
            return;

        mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> me = minecraft->thePlayer;
        if (!me)
            return;

        if (VPadInputHold() & VPAD_STICK_L_EMULATION_UP && !me->isSprinting())
            me->setSprinting(CanSprint(me.get()));
    }
};
