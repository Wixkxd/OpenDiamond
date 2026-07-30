#pragma once

#include "../../../interfaces/module/OpenDToggleModule.h"

namespace mc_boost { template<typename T> class shared_ptr; }
namespace mc { class Entity; class MultiplayerLocalPlayer; }

class MCKillAura : public OpenDToggleModule
{
private:
    enum KillAuraType
    {
        KillAuraType_PACKET = 0
    };

    int interval;
    bool prioritizeAngle = false;
    float range;
    float angle;
    float speed;
    float heightOffset;
    bool attackPlayers;
    bool attackMobs;
    bool attackMonsters;
    bool attackNonLivingEntities;

    int64_t lastAttackTime = 0;

public:
    MCKillAura(OpenD *opend);

    void ModuleConfigMenu() override;
    void SyncConfig(toml::table &config) override;

    bool IsValidTarget(mc_boost::shared_ptr<mc::Entity> entity, mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> me);

    void Main() override;
};
