#pragma once

#include "../../../OpenD.h"
#include "../../../interfaces/module/OpenDToggleModule.h"

class OpenD;
namespace mc { class MultiplayerLocalPlayer; }

class MCAutoGapple : public OpenDToggleModule
{
private:
    mc::MultiplayerLocalPlayer *oldPlayer{nullptr};

public:
    MCAutoGapple(OpenD *opend);

    inline void Main() override;
};
