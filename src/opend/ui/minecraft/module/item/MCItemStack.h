#pragma once

#include <OpenDiamondConfig.h>
#include <libs/mc/mc.h>
#include <utils/kernel.hpp>

#include <libs/mc/rendering/Font.hpp>
#include <utils/VPadInput.h>

#include "../../../interfaces/module/OpenDModule.h"

class OpenD;

class MCItemStack : public OpenDModule
{
    int count = 64;

public:
    inline MCItemStack(OpenD *opend)
        : OpenDModule(opend, ("ItemStack"), OPEN_D_MESSAGE_ITEM_ITEM_STACK, OPEN_D_TEXTURE_NULL)
    {
    }

    inline void ModuleConfigMenu() override
    {
        OpenDModule::ModuleConfigMenu();
        GHUI::SliderInt("count", &count, 1, 64);

        InsertConfig("count", count);
    }

    inline void SyncConfig(toml::table &config) override
    {
        count = GetConfig("count", 64);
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

            selectedItem->count = count;

            mc_boost::shared_ptr<mc::Packet> cslot(mc::ServerboundSetCreativeModeSlotPacket::__ct(nullptr, me->inventory->currentItem + 0x24, selectedItem));
            me->packetListener->send(cslot);

            cslot->deletePacket();
        }
        DisableActive();
    }
};
