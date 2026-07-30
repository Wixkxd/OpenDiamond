#pragma once

#include <libs/mc/client/Minecraft.hpp>
#include <libs/mc/entity/player/MultiplayerLocalPlayer.hpp>
#include <utils/kernel.hpp>

#include "../../../interfaces/module/OpenDToggleModule.h"

class MCParkour : public OpenDToggleModule
{
private:
    bool parkourEnabled = false;

public:
    MCParkour(OpenD *parent)
        : OpenDToggleModule(parent, ("Parkour"), OPEN_D_MESSAGE_MOVEMENT_PARKOUR, OPEN_D_TEXTURE_NULL)
    {
    }

    void EnableParkour(bool enabled)
    {
        if (parkourEnabled == enabled)
            return;
        
        kernel_write_value(0x0232DD04,
            enabled ? 0x60000000 : 0x418207DC);
        parkourEnabled = enabled;
    }

    void Main() override
    {
        if (IsActive())
        {
            EnableParkour(IsEnable());
            DisableActive();
        }
        else if (IsEnable())
        {
            if (auto player = mc::Minecraft::GetInstance()->thePlayer)
                EnableParkour(!player->abilities.isFlying);
        }
    }
};
