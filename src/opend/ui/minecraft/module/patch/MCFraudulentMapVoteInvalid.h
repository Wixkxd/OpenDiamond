#pragma once

#include <libs/mc/mc.h>
#include <utils/kernel.hpp>

#include "../../../interfaces/module/OpenDToggleModule.h"
#include "../../MCHookEvent.h"

class OpenD;

class MCFraudulentMapVoteInvalid : public OpenDToggleModule, public MCHookEvent
{
public:
    inline MCFraudulentMapVoteInvalid(OpenD *opend)
        : OpenDToggleModule(opend, ("FraudulentMapVote"), OPEN_D_MESSAGE_MISC_FRAUDULENT_MAP_VOTE, OPEN_D_TEXTURE_NULL)
    {
    }

    inline void Voteable_setVote_Hook_GetArg(void *&this__, int &arg1, int &arg2, char &arg3) override
    {
        if (!IsEnable())
            return;
        if ((arg2 >> 0x10) != 0xFFFF)
        {
            arg2 = (0xFFFF << 0x10) + ((arg2 << 0x10) >> 0x10);
        }
    }
};
