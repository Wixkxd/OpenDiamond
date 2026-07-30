#pragma once

#include <OpenDiamondConfig.h>
#include <libs/mc/mc.h>
#include <utils/kernel.hpp>

#include "../../../interfaces/module/OpenDToggleModule.h"

class OpenD;

class MCSwapOffHand : public OpenDToggleModule
{
    bool isOn{false};
    OpenDControlsUI swapOffHandControlsUI;
public:
    inline MCSwapOffHand(OpenD *opend)
        : OpenDToggleModule(opend, ("SwapOffHand"), OPEN_D_MESSAGE_ITEM_SWAP_OFF_HAND, OPEN_D_TEXTURE_NULL)
        , swapOffHandControlsUI(opend, "SwapOffHandUIControls", BUTTON_LEFT | BUTTON_ZR)
    {
    }

    inline void ModuleConfigMenuControlsUI() override
    {
        OpenDToggleModule::ModuleConfigMenuControlsUI();
        
        GHUI::TextUnformatted(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_ITEM_SWAP_OFF_HAND]);
        swapOffHandControlsUI.Update();
        InsertConfig("swap_off_hand_button_code", (int)swapOffHandControlsUI.GetButtonCode());
    }

    inline void SyncConfig(toml::table &config) override
    {
        OpenDToggleModule::SyncConfig(config);
        
        swapOffHandControlsUI.SetButtonCode(GetConfig("swap_off_hand_button_code", (int)swapOffHandControlsUI.GetButtonCode()));
    }

    inline void Main() override
    {
        if (!IsEnable()) return;
        mc::Minecraft *minecraft = mc::Minecraft::GetInstance();
        if (!minecraft) return;
        mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> me = minecraft->thePlayer;
        if (!me) return;

        if (swapOffHandControlsUI.Hold())
        {
            if(!isOn)
            {
                mc::ClientPacketListener *listener = me->packetListener;
                mc_boost::shared_ptr<mc::Packet> packet(mc::ServerboundPlayerActionPacket::__ct(
                    nullptr, mc::ServerboundPlayerActionPacket::Action::swapHeldItems, me->getBlockPos(), mc::Direction::UP, 0));
                listener->send(packet);
                packet->deletePacket();
                isOn = true;
            }
        }
        else isOn = false;
    }
};
