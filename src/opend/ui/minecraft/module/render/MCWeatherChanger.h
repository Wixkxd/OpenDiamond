#pragma once

#include "../../../interfaces/module/OpenDToggleModule.h"

class OpenD;
namespace mc { class Level; }

class MCWeatherChanger : public OpenDToggleModule
{
private:
    bool rainEnabled;
    bool thunderEnabled;
    static float currentRainLevel;
    static float currentThunderLevel;

public:
    MCWeatherChanger(OpenD *opend);

    void ModuleConfigMenu() override;
    void SyncConfig(toml::table &config) override;

    void Main() override;

    void ReplaceFunctions(bool enabled);

    float GetTargetRainLevel();
    float GetTargetThunderLevel();

    static float Level_getRainLevel(mc::Level *this_, float unk_f0);
    static float Level_getThunderLevel(mc::Level *this_, float unk_f0);
};
