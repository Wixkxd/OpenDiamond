#pragma once

#include "../../../interfaces/module/OpenDToggleModule.h"
#include "../../MCHookEvent.h"

class OpenD;
namespace mc { class Level; }

class MCTimeChanger : public OpenDToggleModule, public MCHookEvent
{
private:
    float timeOfDay;
    static float currentTimeOfDay;
    int moonPhase;

public:
    MCTimeChanger(OpenD *opend);

    void ModuleConfigMenu() override;
    void SyncConfig(toml::table &config) override;

    void Main() override;

    void ReplaceFunctions(bool enabled);

    float GetTargetTimeOfDay();

    void Level_getMoonPhase_Hook_GetResult(int &result) override;
    static float Level_getTimeOfDay(mc::Level *level, float unk_f0);
};
