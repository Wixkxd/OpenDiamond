#pragma once

#include <OpenDiamondConfig.h>
#include <libs/mc/mc.h>
#include <utils/kernel.hpp>

#include <libs/mc/rendering/Font.hpp>
#include <utils/VPadInput.h>

#include "../../../interfaces/module/OpenDModule.h"

class OpenD;

class MCCreateItem : public OpenDModule
{
    int flag = 0;
    int id = 1;
    int damage = 0;
    int count = 1;

public:
    inline MCCreateItem(OpenD *opend)
        : OpenDModule(opend, ("CreateItem"), OPEN_D_MESSAGE_ITEM_CREATE_ITEM, OPEN_D_TEXTURE_NULL)
    {
    }

    inline void ModuleConfigMenu() override
    {
        OpenDModule::ModuleConfigMenu();
        GHUI::InputInt("id", &id);
        GHUI::InputInt("damage", &damage);
        GHUI::SliderInt("count", &count, 1, 64);

        InsertConfig("id", id);
        InsertConfig("damage", damage);
        InsertConfig("count", count);
    }

    inline void SyncConfig(toml::table &config) override
    {
        id = GetConfig("id", 1);
        damage = GetConfig("damage", 0);
        count = GetConfig("count", 1);
    }

    inline void Main() override
    {
        if (IsActive())
        {
            mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> me = mc::Minecraft::GetInstance()->thePlayer;
            if (!me)
                return;

            mc_boost::shared_ptr<mc::ItemInstance> selectedItem = mc::ItemInstance::__ct(nullptr, mc::Item::byId(id), count);
            selectedItem->damage = damage;

            mc_boost::shared_ptr<mc::Packet> cslot(mc::ServerboundSetCreativeModeSlotPacket::__ct(nullptr, me->inventory->currentItem + 0x24, selectedItem));
            me->packetListener->send(cslot);

            cslot->deletePacket();
        }
        DisableActive();
    }
};
