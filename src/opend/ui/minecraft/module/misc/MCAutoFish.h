#pragma once

#include "../../../interfaces/module/OpenDToggleModule.h"
#include "../../MCHookEvent.h"


namespace mc_boost { template<typename T> class shared_ptr; }
namespace mc { class Entity; class MultiplayerLocalPlayer; class BlockPos; }

class OpenD;

class MCAutoFish : public OpenDToggleModule, public MCHookEvent
{
private:
    bool catched = false;
    uint64_t lastCatchedTime = 0;
    bool retrieved = false;
    uint64_t lastRetrievedTime = 0;

    int catchDelay;
    int retryDelay;
    bool autoStop;

public:
    MCAutoFish(OpenD *opend);

    void ModuleConfigMenu() override;
    void SyncConfig(toml::table &config) override;

    void MultiPlayerLevel_playSound_Hook_GetArg(mc::MultiPlayerLevel *this__, mc_boost::shared_ptr<mc::Player> player, double unk_d0, double unk_d1, double unk_d2, mc::SoundEvent const *soundEvent, mc::SoundSource::ESoundSource soundSource, float unk_f0, float unk_f1, float unk_f2) override;

    void throwHook(mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> &me);
    void retrieveHook(mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> &me);

    void OnBite();
    
    void Main() override;
};
