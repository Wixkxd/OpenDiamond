#pragma once

#include "../../../interfaces/module/OpenDToggleModule.h"


class OpenD;

class MCViewDistance : public OpenDToggleModule
{
private:
    int viewDistance;
    
public:
    MCViewDistance(OpenD *opend);

    void ModuleConfigMenu() override;
    void SyncConfig(toml::table &config) override;

    void EnableOverwriteViewDistance(bool enabled);

    void Main() override;
};
