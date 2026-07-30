#pragma once
#include <libs/mc/client/Minecraft.hpp>
#include <libs/mc/entity/player/MultiplayerLocalPlayer.hpp>
#include <libs/mc/item/Item.hpp>
#include <libs/mc/network/listener/ClientPacketListener.hpp>
#include <libs/mc/network/packet/serverbound/ServerboundSetCarriedItemPacket.hpp>

#include "MCAutoArmorCore.h"

#include "../../../interfaces/module/OpenDToggleModule.h"

class OpenD;

class MCEasyHitArrow : public OpenDToggleModule
{
    bool undoSlotFlag{false};
    OpenDControlsUI easyHitArrowControlsUI;
public:
    inline MCEasyHitArrow(OpenD *opend)
        : OpenDToggleModule(opend, ("EasyHitArrow"), OPEN_D_MESSAGE_COMBAT_EASY_HIT_ARROW, OPEN_D_TEXTURE_NULL)
        , easyHitArrowControlsUI(opend, "EasyHitArrowUIControls", BUTTON_UP | BUTTON_ZR)
    {
        
    }
#ifdef EH_ARROW_ENABLED
    FORCE_INLINE void sendPacket(mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> me, int targetItemSlot){
        mc::ClientPacketListener *listener = me->packetListener;
        if(!listener) return;

        mc::Packet *packets[] = {
            mc::ServerboundSetCarriedItemPacket::__ct(nullptr, targetItemSlot),
            mc::ServerboundMovePlayerRotPacket::__ct(nullptr, me->yaw, -90.0, false, 0),
            mc::ServerboundUseItemPacket::__ct(nullptr, 0),
            mc::ServerboundUseItemPacket::__ct(nullptr, 1),
            mc::ServerboundPlayerActionPacket::__ct(
                nullptr, mc::ServerboundPlayerActionPacket::Action::releaseItem, me->getBlockPos(), mc::Direction::UP, 0x1193D),
            mc::ServerboundMovePlayerRotPacket::__ct(nullptr, me->yaw, me->pitch, false, 0),
        };

        for (mc::Packet *packet : packets) {
            mc_boost::shared_ptr<mc::Packet> boost_packet(packet);
            listener->send(boost_packet);
            boost_packet->deletePacket();
        }
    }
    
#endif

    inline void ModuleConfigMenuControlsUI() override
    {
        OpenDToggleModule::ModuleConfigMenuControlsUI();
        
        GHUI::TextUnformatted(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_COMBAT_EASY_HIT_ARROW]);
        easyHitArrowControlsUI.Update();
        InsertConfig("easy_hit_arrow_button_code", (int)easyHitArrowControlsUI.GetButtonCode());
    }

    inline void SyncConfig(toml::table &config) override
    {
        OpenDToggleModule::SyncConfig(config);
        
        easyHitArrowControlsUI.SetButtonCode(GetConfig("easy_hit_arrow_button_code", (int)easyHitArrowControlsUI.GetButtonCode()));
    }

    inline void Main() override
    {
#ifdef EH_ARROW_ENABLED
        mc::Minecraft *minecraft = mc::Minecraft::GetInstance();
        if (!minecraft) return;
        mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> me = minecraft->thePlayer;
        if (!me) return;
        mc::ClientPacketListener *listener = me->packetListener;
        if (!listener) return;

        if (IsEnable()){
            int targetItemSlot = 0;
            bool isFlag = false;
            if(me->inventory->offHand()->getItem() == mc::Item::byId(261)) isFlag = true;
            for(int slot = 0; slot < 9; slot++){
                if(me->inventory->getItem(slot)->getItem() == mc::Item::byId(261)){
                    targetItemSlot = slot;
                    isFlag = true;
                    break;
                }
            }
            if (!isFlag) return;
            if (easyHitArrowControlsUI.Hold()) {
                if(MCAutoArmorCore::Instance) MCAutoArmorCore::Instance->isEHArrowEnable = true;
                sendPacket(me, targetItemSlot);
                undoSlotFlag = true;
            }
            else if(undoSlotFlag) {
                mc_boost::shared_ptr<mc::Packet> packet6(mc::ServerboundSetCarriedItemPacket::__ct(nullptr, me->inventory->currentItem));
                listener->send(packet6);
                packet6->deletePacket();
                if(MCAutoArmorCore::Instance) MCAutoArmorCore::Instance->isEHArrowEnable = false;
                undoSlotFlag = false;
            }
        }
#else
        if (IsEnable())
        {
            opend->getNoticeUI()->notify(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_NOTICE], opend->getOpenDMsgTable()[OPEN_D_MESSAGE_NON_PURCHASE_ALERT], 5.0f);
            DisableToggle();
        }
#endif
    }
};