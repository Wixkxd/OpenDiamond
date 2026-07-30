#include "OpenDiamondConfig.h"
#ifndef MICRO_DIAMOND_ENABLED

#include "MCCraftEverything.h"

#include <libs/mc/client/Minecraft.hpp>
#include <libs/mc/entity/player/MultiplayerLocalPlayer.hpp>
#include <libs/mc/network/listener/ClientPacketListener.hpp>
#include <libs/mc/network/packet/CraftItemPacket.hpp>
#include <utils/kernel.hpp>

MCCraftEverything::MCCraftEverything(OpenD *opend)
    : OpenDToggleModule(opend, ("CraftEverything"), OPEN_D_MESSAGE_ITEM_CRAFT_EVERYTHING, OPEN_D_TEXTURE_NULL)
{
}

#if OPEND_EDITION == OPEND_EDITION_DEV
void MCCraftEverything::ModuleConfigMenu()
{
    OpenDModule::ModuleConfigMenu();
    GHUI::ToggleSwitch("Bypass FixCraftPacket", &bypassFixCraftPacket);
}

void MCCraftEverything::MultiPlayerGameMode_handleCraftItem_Hook_BeginCall()
{
    if (!IsEnable() || !bypassFixCraftPacket)
        return;
    
    mc_boost::shared_ptr<mc::Packet> packet(mc::CraftItemPacket::__ct(nullptr, 83639372, 0, 0));
    mc::Minecraft::GetInstance()->thePlayer->packetListener->send(packet);
}
#endif

void MCCraftEverything::Main()
{
    if (IsActive())
    {
        if (IsEnable())
        {
            // CraftEverything
            kernel_write_value(0x02DD0664, 0x48000074); // b 0x74 # 0x02DD06D8
            kernel_write_value(0x02DD24EC, 0x48000074); // b 0x74 # 0x02DD2560
            kernel_write_value(0x02DD6BBC, 0x60000000); // nop
            kernel_write_value(0x02DD7398, 0x60000000); // nop
            kernel_write_value(0x02DE87AC, 0x48000028); // b 0x28 # 0x02DE87D4
            
            // バトミニで開く
            kernel_write_value(0x031A6A40, 0x60000000); // nop
            
            // 3x3craft
            kernel_write_value(0x031A6DD0, 0x398C981C); // subi r12, r12, 0x67E4
        }
        else
        {
            // CraftEverything
            kernel_write_value(0x02DD0664, 0x40820074); // bne 0x74 # 0x02DD06D8
            kernel_write_value(0x02DD24EC, 0x40820074); // bne 0x74 # 0x02DD2560
            kernel_write_value(0x02DD6BBC, 0x41820028); // beq 0x28 # 0x02DD6BE4
            kernel_write_value(0x02DD7398, 0x41820024); // beq 0x24 # 0x02DD73BC
            kernel_write_value(0x02DE87AC, 0x40820028); // bne 0x28 # 0x02DE87D4
            
            // バトミニで開く
            kernel_write_value(0x031A6A40, 0x418204DC); // beq 0x4DC # 0x31A6F1C
            
            // 3x3craft
            kernel_write_value(0x031A6DD0, 0x398C9534); // subi r12, r12, 0x6ACC
        }
    }
    DisableActive();
}

#endif // MICRO_DIAMOND_ENABLED