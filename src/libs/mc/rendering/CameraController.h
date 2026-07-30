#pragma once

#include "../internal/boost/shared_ptr.hpp"

namespace mc
{

class Player;

class CameraController
{
public:
    void attachToPlayer(mc_boost::shared_ptr<mc::Player> player, bool unk = true)
    {
        ((void (*)(CameraController *, mc_boost::shared_ptr<mc::Player>, bool)) 0x02BF129C)(this, player, unk);
    }
};

} // namespace mc
