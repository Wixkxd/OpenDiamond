#pragma once

#include "../../../interfaces/module/OpenDToggleModule.h"
#include "../../MCHookEvent.h"

namespace mc_boost { template<typename T> class shared_ptr; }
namespace mc { class Entity; class MultiplayerLocalPlayer; }

class MCMultiAura : public OpenDToggleModule, public MCHookEvent
{
private:
    int interval;
    double maxDistance;

    bool attackPlayers;
    bool attackMobs;
    bool attackMonsters;
    bool attackNonLivingEntities;

    mc_boost::shared_ptr<mc::Entity> LevelRenderer_renderEntities_Hook_entity;
    float LevelRenderer_renderEntities_Hook_partialTicks;

    bool maxDistanceSliderActive = false;

    int64_t lastAttackTime = 0;

public:
    MCMultiAura(OpenD *opend);

    void ModuleConfigMenu() override;
    void SyncConfig(toml::table &config) override;

    void LevelRenderer_renderEntities_Hook_EndCall() override;
    void LevelRenderer_renderEntities_Hook_GetArg(mc::LevelRenderer *this__, mc_boost::shared_ptr<mc::Entity> *entity, mc::Culler *culler, float partialTicks) override;

    bool IsValidTarget(mc_boost::shared_ptr<mc::Entity> entity, mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> me);

    void Render(mc_boost::shared_ptr<mc::Entity> &entity, float partialTicks);
    void Main() override;
};
