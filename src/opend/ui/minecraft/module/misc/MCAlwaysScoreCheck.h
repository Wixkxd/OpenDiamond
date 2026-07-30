#pragma once
#include <utils/kernel.hpp>

#include <libs/mc/network/server/MinecraftServer.hpp>
#include <libs/mc/world/level/ServerLevel.hpp>

#include "../../../interfaces/module/OpenDToggleModule.h"
#include "../../MCHookEvent.h"

class OpenD;

class MCAlwaysScoreCheck : public OpenDToggleModule, public MCHookEvent
{

public:
    MCAlwaysScoreCheck(OpenD *opend)
        : OpenDToggleModule(opend, ("AlwaysScoreCheck"), OPEN_D_MESSAGE_MISC_ALWAYS_SCORE_CHECK, OPEN_D_TEXTURE_NULL)
    {
    }

    inline void Main() override
    {
        if (IsEnable())
        {
            kernel_write_value(0x02E7187C, 0x38000001);
            kernel_write_value(0x02E718DC, 0x2C0A0000);
        }
        else if (IsActive())
        {
            kernel_write_value(0x02E7187C, 0x801D0004);
            kernel_write_value(0x02E718DC, 0x2C0A0001);
        }
        DisableActive();
    }

    void GameStats_RecordTimeOnLayer_Hook_GetArg(void *this__, void *suid, int arg2, bool arg3) override
    {
        if (!IsEnable())
            return;
        mc::MinecraftServer *minecraftServer = mc::MinecraftServer::GetInstance();
        if (!minecraftServer)
            return;
        mc::ServerLevel *level = minecraftServer->getLevel(0);
        if (!level)
            return;
        void *serverScoreboard = level->GetServerScoreboard();
        if (!serverScoreboard)
            return;
        ((void(*)(void*,void*,int))0x03309380)(serverScoreboard ,suid, arg2);
    }
};
