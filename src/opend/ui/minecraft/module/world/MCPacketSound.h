#pragma once

#include <OpenDiamondConfig.h>
#include <libs/mc/mc.h>
#include <utils/kernel.hpp>

#include "../../../interfaces/category/OpenDCategory.h"
#include "../../../interfaces/module/OpenDToggleModule.h"

class OpenD;

class MCPacketSound : public OpenDToggleModule
{
    OpenDControlsUI volumeUpControlsUI;
    OpenDControlsUI volumeDownControlsUI;
    OpenDControlsUI picthUpControlsUI;
    OpenDControlsUI pitchDownControlsUI;
    OpenDControlsUI playSoundControlsUI;
    OpenDControlsUI autoModeControlsUI;
    OpenDControlsUI autoModeDelayControlsUI;
    OpenDControlsUI nextSoundControlsUI;
    OpenDControlsUI prevSoundControlsUI;
public:
    inline MCPacketSound(OpenD *opend)
        : OpenDToggleModule(opend, ("PacketSound"), OPEN_D_MESSAGE_WORLD_PACKET_SOUND, OPEN_D_TEXTURE_NULL)
    {
        
    }
    
    void Main() override
    {
        if(!sEnable()) return;

        mc::Minecraft *minecraft = mc::Minecraft::GetInstance();
        if (!minecraft)
            return;
        mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> me = minecraft->thePlayer;
        if (!me)
            return;
        mc::Level *level = me->level;
        if (!level)
            return;
        mc::ClientPacketListener *listener = me->packetListener;
        if (!listener)
            return;
        
        
    }
};