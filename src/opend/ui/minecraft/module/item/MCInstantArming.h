#pragma once

#include <OpenDiamondConfig.h>
#include <libs/mc/mc.h>
#include <utils/kernel.hpp>

#include <libs/mc/rendering/Font.hpp>
#include <utils/VPadInput.h>

#include "../../../interfaces/module/OpenDModule.h"

class OpenD;

class MCInstantArming : public OpenDModule
{
public:
    inline MCInstantArming(OpenD *opend)
        : OpenDModule(opend, ("InstantArming"), OPEN_D_MESSAGE_ITEM_INSTANT_ARMING, OPEN_D_TEXTURE_NULL)
    {
    }

    void craft(mc::ClientPacketListener *listener, int craftId)
    {
        mc_boost::shared_ptr<mc::Packet> craftPacket(mc::CraftItemPacket::__ct(nullptr, craftId, 0, 0));
        listener->send(craftPacket);
        craftPacket->deletePacket();
    }

    void fastCraft(mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> me, bool tmp)
    {
        mc::ClientPacketListener *listener = me->packetListener;
        mc::not_null_ptr<mc::ItemInstance> item;
        mc::BlockPos pos(me.get());
        if (!listener)
            return;
        craft(listener, 0x19C);
        mc::not_null_ptr<mc::ItemInstance> item2(mc::ItemInstance::__ct(nullptr, mc::Item::byId(276), 1));
        me->inventory->add(item2);
        craft(listener, 0x170);
        item2 = mc::not_null_ptr<mc::ItemInstance>(mc::ItemInstance::__ct(nullptr, mc::Item::byId(261), 1));
        me->inventory->add(item2);
        for (int i = 0; i < 8; i++)
        {
            craft(listener, 0x197);
        }
        item2 = mc::not_null_ptr<mc::ItemInstance>(mc::ItemInstance::__ct(nullptr, mc::Item::byId(440), 64));
        me->inventory->add(item2);
        for (int i = 0; i < 64; i++)
        {
            craft(listener, 0x2A);
        }
        item2 = mc::not_null_ptr<mc::ItemInstance>(mc::ItemInstance::__ct(nullptr, mc::Item::byId(322), 64));
        me->inventory->add(item2);
        if (!tmp)
        {
            for (int armorSlot = 0; armorSlot < 4; armorSlot++)
            {
                me->inventory->getArmor(item, armorSlot);
                if (item->isEmpty())
                {
                    craft(listener, 0xAF - armorSlot);
                    mc::not_null_ptr<mc::ItemInstance> item2(mc::ItemInstance::__ct(nullptr, mc::Item::byId(313 - armorSlot), 1));
                    me->inventory->add(item2);
                }
            }
        }
        item2->__dt();
    }

    inline void Main() override
    {
        if (IsActive())
        {
            mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> me = mc::Minecraft::GetInstance()->thePlayer;
            if (!me)
                return;

            fastCraft(me, false);
        }
        DisableActive();
    }
};
