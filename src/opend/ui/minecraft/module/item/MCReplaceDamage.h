#pragma once

#include <OpenDiamondConfig.h>
#include <libs/mc/mc.h>
#include <utils/kernel.hpp>

#include <libs/mc/rendering/Font.hpp>
#include <utils/VPadInput.h>

#include "../../../interfaces/module/OpenDModule.h"

class OpenD;

class MCReplaceDamage : public OpenDModule
{
    int flag = 0;
    int damage = 0;

public:
    inline MCReplaceDamage(OpenD *opend)
        : OpenDModule(opend, ("ReplaceDamage"), OPEN_D_MESSAGE_ITEM_REPLACE_DAMAGE, OPEN_D_TEXTURE_NULL)
    {
    }

    inline void ModuleConfigMenu() override
    {
        OpenDModule::ModuleConfigMenu();
        GHUI::InputInt("damage", &damage);

        InsertConfig("damage", damage);
    }

    inline void SyncConfig(toml::table &config) override
    {
        damage = GetConfig("damage", 0);
    }

    inline void Main() override
    {
        if (IsActive())
        {
            mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> me = mc::Minecraft::GetInstance()->thePlayer;
            if (!me)
                return;

            mc_boost::shared_ptr<mc::ItemInstance> selectedItem;
            me->getCarriedItem(selectedItem);

            selectedItem->damage = damage;

            mc_boost::shared_ptr<mc::Packet> cslot(mc::ServerboundSetCreativeModeSlotPacket::__ct(nullptr, me->inventory->currentItem + 0x24, selectedItem));
            me->packetListener->send(cslot);

            cslot->deletePacket();
        }
        DisableActive();
    }
};
