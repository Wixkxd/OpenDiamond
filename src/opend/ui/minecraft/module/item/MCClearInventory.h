#pragma once

#include <OpenDiamondConfig.h>
#include <libs/mc/mc.h>
#include <utils/kernel.hpp>

#include <libs/mc/rendering/Font.hpp>
#include <utils/VPadInput.h>

#include "../../../interfaces/module/OpenDModule.h"

class OpenD;

class MCClearInventory : public OpenDModule
{
    bool armor = true;
    bool offhand = true;
    bool inventory = true;
    bool hotbar = true;

public:
    inline MCClearInventory(OpenD *opend)
        : OpenDModule(opend, ("ClearInventory"), OPEN_D_MESSAGE_ITEM_CLEAR_INVENTORY, OPEN_D_TEXTURE_NULL)
    {
    }

    inline void ModuleConfigMenu() override
    {
        OpenDModule::ModuleConfigMenu();
        GHUI::ToggleSwitch("Armor", &armor);
        GHUI::ToggleSwitch("Offhand", &offhand);
        GHUI::ToggleSwitch("Inventory", &inventory);
        GHUI::ToggleSwitch("Hotbar", &hotbar);

        InsertConfig("armor", armor);
        InsertConfig("offhand", offhand);
        InsertConfig("inventory", inventory);
        InsertConfig("hotbar", hotbar);
    }

    inline void SyncConfig(toml::table &config) override
    {
        OpenDModule::SyncConfig(config);
        
        armor = GetConfig("armor", true);
        offhand = GetConfig("offhand", true);
        inventory = GetConfig("inventory", true);
        hotbar = GetConfig("hotbar", true);
    }

    inline void Main() override
    {
        if (IsActive())
        {
            mc::Minecraft *minecraft = mc::Minecraft::GetInstance();
            if (!minecraft)
                return;
            
            mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> me = minecraft->thePlayer;
            if (!me)
                return;
            
            mc::ClientPacketListener *listener = me->packetListener;
            if (!listener)
                return;
            
            for (int i = 5; i < 46; i++)
            {
                if (i < 9 && !armor)
                    continue;
                if (i == 45 && !offhand)
                    continue;
                if (i >= 9 && i < 36 && !inventory)
                    continue;
                if (i >= 36 && i < 45 && !hotbar)
                    continue;
                mc_boost::shared_ptr<mc::ItemInstance> selectedItem = mc::ItemInstance::__ct(nullptr, mc::Item::byId(0), 0);
                mc_boost::shared_ptr<mc::Packet> cslot(mc::ServerboundSetCreativeModeSlotPacket::__ct(nullptr, i, selectedItem));
                listener->send(cslot);
                selectedItem->__dt();
            }
        }
        DisableActive();
    }
};