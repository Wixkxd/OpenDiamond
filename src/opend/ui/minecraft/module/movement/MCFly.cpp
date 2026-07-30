#include "OpenDiamondConfig.h"
#ifndef MICRO_DIAMOND_ENABLED

#include "MCFly.h"
#include <libs/mc/internal/boost/shared_ptr.hpp>
#include <libs/mc/client/Minecraft.hpp>
#include <libs/mc/client/GameType.hpp>
#include <libs/mc/entity/player/MultiplayerLocalPlayer.hpp>


MCFly::MCFly(OpenD *opend)
    : OpenDToggleModule(opend, ("Fly"), OPEN_D_MESSAGE_MOVEMENT_FLY, OPEN_D_TEXTURE_NULL)
{
}

void MCFly::Main()
{
    mc::Minecraft *minecraft = mc::Minecraft::GetInstance();
    if (!minecraft)
        return;
    
    mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> me = minecraft->thePlayer;
    if (!me)
        return;
    
    if (IsEnable())
        me->abilities.isEnableFly = true;
    else if (IsActive())
    {
        mc::GameType *gameType = me->GetGameType();

        bool allowedToFly = me->isAllowedToFly();

        if (gameType == mc::GameType::byId(1) || gameType == mc::GameType::byId(3))
            allowedToFly = true;
        
        me->abilities.isEnableFly = allowedToFly;
    }

    DisableActive();
}

#endif // MICRO_DIAMOND_ENABLED