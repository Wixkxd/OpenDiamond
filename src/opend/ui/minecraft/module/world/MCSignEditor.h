#pragma once

#include "../../../interfaces/module/OpenDToggleModule.h"
#include "../../MCHookEvent.h"

class OpenD;

class MCSignEditor : public OpenDToggleModule, public MCHookEvent
{
public:
    MCSignEditor(OpenD*);

    void ServerboundUseItemOnPacket___ct_Hook_GetArg(
        mc::ServerboundUseItemOnPacket*,
        const mc::BlockPos&,
        const mc::Direction*,
        int, float, float, float) override;
};
