#pragma once

#include <vector>

#include "../../../interfaces/module/OpenDToggleModule.h"
#include "../../MCHookEvent.h"

class OpenD;
namespace mc { class Block; class Item; }

class MCHarvestWithEase : public OpenDToggleModule, public MCHookEvent
{
private:
    struct CropInfo
    {
        mc::Block *crop;
        mc::Item *seed;
    };

    const std::vector<CropInfo> crops;

public:
    MCHarvestWithEase(OpenD *opend);

    void Main() override;

    void Update();
    
    bool IsFastUseModuleEnabled() const;
    void LocalPlayer_handleMouseClick_Hook_BeginCall() override;
};
