#pragma once

#include <libs/mc/mc.h>
#include <utils/kernel.hpp>

#include "../../../interfaces/module/OpenDToggleModule.h"
#include "../../MCHookEvent.h"


class OpenD;

class MCVoteIncreaseModule : public OpenDToggleModule, public MCHookEvent
{
    int voteCount;
public:

    inline MCVoteIncreaseModule(OpenD *opend)
        : OpenDToggleModule(opend, ("VoteIncrease"), OPEN_D_MESSAGE_MISC_VOTE_INCREASE, OPEN_D_TEXTURE_NULL),
          voteCount(99)
    {
    }

    void ModuleConfigMenu() override
    {
        OpenDModule::ModuleConfigMenu();

        GHUI::SliderInt(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_MISC_VOTE_INCREASE_COUNT], &voteCount, -128, 127);
        InsertConfig("vote_count", voteCount);
    }

    void SyncConfig(toml::table &config) override
    {
        OpenDToggleModule::SyncConfig(config);

        voteCount = GetConfig("vote_count", 99);
    }

    inline void VotePacket_ct_Hook_GetResult(void *&this__) override
    {
        
        if (!IsEnable())
            return;
        signed char& currentVote = *(signed char*)((char*)this__ + 0x1C);
        if(currentVote >= 1) currentVote = voteCount;
        else if(currentVote <= -1) currentVote = -voteCount;
    }
};