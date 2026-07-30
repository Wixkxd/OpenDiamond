#ifndef __FISHING_HOOK_H__
#define __FISHING_HOOK_H__

#include <cstdint>
#include <libs/mc/entity/Entity.hpp>

namespace mc_link {
    static const uint32_t getOwner__11FishingHookFv = 0x0241F684;
    static const uint32_t GetType__11FishingHookFv  = 0x0246D1A0;
}

namespace mc_boost { template <typename T> class shared_ptr; }

namespace mc {

class Player;

class FishingHook : public Entity {
public:

    mc_boost::shared_ptr<Player> getOwner() {
        mc_boost::shared_ptr<Player> player;
        ((void(*)(FishingHook*, mc_boost::shared_ptr<Player>*))mc_link::getOwner__11FishingHookFv)
        (this, &player);
        return player;
    }

    static uint64_t GetType() {
        return ((uint64_t(*)())mc_link::GetType__11FishingHookFv)
        ();
    }

};

}

#endif