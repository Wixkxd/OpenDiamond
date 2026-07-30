#pragma once

#include <OpenDiamondConfig.h>
#include <libs/mc/mc.h>
#include <libs/mc/container/Inventory.hpp>
#include <utils/kernel.hpp>

#include "../../../interfaces/category/OpenDCategory.h"
#include "../../../interfaces/module/OpenDToggleModule.h"
#include "../../MCHookEvent.h"

class OpenD;

class MCAutoWeapon : public OpenDToggleModule, public MCHookEvent
{
public:
    inline MCAutoWeapon(OpenD *opend)
        : OpenDToggleModule(opend, ("AutoWeapon"), OPEN_D_MESSAGE_COMBAT_AUTO_WEAPON, OPEN_D_TEXTURE_NULL)
    {
        
    }

    inline void Main() override
    {
        
    }

    inline void Player_attack_Hook_GetArg(mc::Player *this__, mc_boost::shared_ptr<mc::Entity> *entity) override
    {
        mc::Minecraft *minecraft = mc::Minecraft::GetInstance();
        mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> me = minecraft->thePlayer;

        if (!me || me.get() != this__ || !IsEnable()) return;

        auto inventory = me->inventory;

        for(int id : {276, 267, 272, 283, 268})
            for(int i = 0; i < 9; i++)
            {
                mc::not_null_ptr<mc::ItemInstance> item(inventory->getItem(i));
                if(item->getItemId() == id)
                {
                    inventory->setPickedItem(item);
                    return;
                }
            }
    }
};