#pragma once

#include "../../../interfaces/module/OpenDToggleModule.h"
#include "../../MCHookEvent.h"

class OpenD;

class MCCraftEverything
    : public OpenDToggleModule
#if OPEND_EDITION == OPEND_EDITION_DEV
    , public MCHookEvent
#endif
{
private:
    bool bypassFixCraftPacket = false;

public:
    MCCraftEverything(OpenD *opend);
   
#if OPEND_EDITION == OPEND_EDITION_DEV
    void ModuleConfigMenu() override;
    void MultiPlayerGameMode_handleCraftItem_Hook_BeginCall() override;
#endif

    void Main() override;
};
