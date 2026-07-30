#pragma once

#include "../../../interfaces/module/OpenDOverlayModule.h"

class OpenD;
namespace mc_boost { template <typename T> class shared_ptr; }
namespace mc { class Entity; class MultiplayerLocalPlayer; }

class MCRader : public OpenDOverlayModule
{
private:
    float backgroundColor[4];
    float rounding;
    
    float radarSize;
    float radarScale;
    float compressionFactor;
    bool enableVerticalFade;

    bool includeNonLivingEntities; float nonLivingEntitiesColor[4]; float nonLivingEntitiesScale;
    bool includePlayers; float playersColor[4]; float playersScale;
    bool includeMonsters; float monstersColor[4]; float monstersScale;
    bool includeMobs; float mobsColor[4]; float mobsScale;

public:
    MCRader(OpenD *opend);

    void ModuleConfigMenu() override;
    void SyncConfig(toml::table &config) override;

    bool IsValidTarget(const mc_boost::shared_ptr<mc::Entity> &entity, mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> &me);
    void GetEntityParam(const mc_boost::shared_ptr<mc::Entity> &entity, float *color, float &scale);

    void Main() override;
};
