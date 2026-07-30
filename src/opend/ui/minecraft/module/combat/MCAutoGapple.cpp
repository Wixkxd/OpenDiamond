#include "OpenDiamondConfig.h"
#ifndef MICRO_DIAMOND_ENABLED

#include "MCAutoGapple.h"

#include <libs/mc/client/Minecraft.hpp>
#include <libs/mc/item/Item.hpp>
#include <libs/mc/item/ItemInstance.hpp>
#include <libs/mc/entity/player/MultiplayerLocalPlayer.hpp>
#include <libs/mc/container/Inventory.hpp>
#include <libs/mc/network/packet/CraftItemPacket.hpp>
#include <libs/mc/network/listener/ClientPacketListener.hpp>
#include "MCAutoArmorCore.h"

MCAutoGapple::MCAutoGapple(OpenD *opend)
    : OpenDToggleModule(opend, ("AutoGapple"), OPEN_D_MESSAGE_COMBAT_AUTO_GAPPLE, OPEN_D_TEXTURE_NULL)
{
    if(!MCAutoArmorCore::Instance) MCAutoArmorCore::Instance = new MCAutoArmorCore::AutoArmor_OB;
}

void MCAutoGapple::Main()
{
    if (IsEnable())
    {
        mc::Minecraft *minecraft = mc::Minecraft::GetInstance();
        if (!minecraft) return;
        mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> me = minecraft->thePlayer;
        if (!me) return;
        if(IsActive() || oldPlayer != me.get())
        {
            mc::ClientPacketListener *listener = me->packetListener;
            mc_boost::shared_ptr<mc::Packet> craftPacket(mc::CraftItemPacket::__ct(nullptr, 0x2A, 0, 0));
            mc::not_null_ptr<mc::ItemInstance> item(mc::ItemInstance::__ct(nullptr, mc::Item::byId(322), 1));

            item->setAuxValue(1);
            me->inventory->add(item);
            item->__dt();

            listener->send(craftPacket);
            craftPacket->deletePacket();
            oldPlayer = me.get();
            DisableActive();
        }
        MCAutoArmorCore::Instance->enableAutoGapple();
    }
    DisableActive();
}

#endif // MICRO_DIAMOND_ENABLED