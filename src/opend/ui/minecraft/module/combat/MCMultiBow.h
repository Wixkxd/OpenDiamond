#pragma once

#include <memory.h>
#include <utils/InstanceAddress.h>

#include <libs/mc/client/Minecraft.hpp>
#include <libs/mc/item/ItemInstance.hpp>
#include <libs/mc/item/BowItem.hpp>
#include <libs/mc/entity/player/MultiplayerLocalPlayer.hpp>
#include <libs/mc/network/listener/ClientPacketListener.hpp>
#include <libs/mc/network/packet/serverbound/ServerboundUseItemPacket.hpp>
#include <libs/mc/util/GameSettings.hpp>

#include "../../../ghui/ghui.h"
#include "../../../interfaces/module/OpenDToggleModule.h"

class OpenD;

class MCMultiBow : public OpenDToggleModule
{
    bool autoRefill = false;
    
public:
    inline MCMultiBow(OpenD *opend)
        : OpenDToggleModule(opend, ("MultiBow"), OPEN_D_MESSAGE_COMBAT_MULTI_BOW, OPEN_D_TEXTURE_NULL)
    {
    }

    inline void ModuleConfigMenu() override
    {
        OpenDModule::ModuleConfigMenu();
        GHUI::ToggleSwitch(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_COMBAT_MULTI_BOW_AUTO_REFILL], &autoRefill);

        InsertConfig("auto_refill", autoRefill);
    }

    inline void SyncConfig(toml::table &config) override
    {
        OpenDToggleModule::SyncConfig(config);
        
        autoRefill = GetConfig("auto_refill", false);
    }

    inline void Main() override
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
        
        if (IsEnable())
        {
            if (!mc::GameSettings::IsKeyDown(mc::GameSettings::KEY_USE) || operation_prohibited)
                return;
            
            if (me->handHoldItem->getItemId() != 261)
                return;
            
            for (int i = 0; i < 10; i++)
            {
                if (autoRefill && !me->isCreative())
                {
                    mc::BowItem *bowItem = (mc::BowItem *) me->handHoldItem->getItem();

                    int arrowCount = 0;
                    
                    // NOTE: ホットバー + インベントリ + アーマー + オフハンドのアイテムスロットをチェック
                    for (int i = 0; i < 41; i++) {
                        mc::not_null_ptr<mc::ItemInstance> item = me->inventory->getItem(i);

                        if (bowItem->isValidProjectile(item)) {
                            arrowCount += item->getCount();
                        }
                    }

                    if (arrowCount < 32)
                    {
                        mc_boost::shared_ptr<mc::Packet> craftitem(mc::CraftItemPacket::__ct(nullptr, 369, 0, 0));
                        listener->send(craftitem);
                        craftitem->deletePacket();

                        mc::not_null_ptr<mc::ItemInstance> item(mc::ItemInstance::__ct(nullptr, mc::Item::byId(262), 4));
                        me->inventory->add(item);
                    }
                }

                mc_boost::shared_ptr<mc::Packet> rotatePacket(mc::ServerboundMovePlayerRotPacket::__ct(
                    nullptr,
                    me->yaw + int((rand() % 10000) - 5000) * 0.005f,
                    me->pitch + int((rand() % 10000) - 5000) * 0.001f,
                    false,
                    0
                ));
                listener->send(rotatePacket);

                mc_boost::shared_ptr<mc::Packet> useitem(mc::ServerboundUseItemPacket::__ct(nullptr, 0));
                listener->send(useitem);
                useitem->deletePacket();

                mc_boost::shared_ptr<mc::Packet> action(mc::ServerboundPlayerActionPacket::__ct(
                    nullptr,
                    mc::ServerboundPlayerActionPacket::Action::releaseItem,
                    me->getBlockPos(),
                    mc::Direction::UP,
                    0
                ));
                listener->send(action);
                action->deletePacket();

                listener->send(rotatePacket);
                rotatePacket->deletePacket();
            }
        }
    }
};
