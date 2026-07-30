#include "LevelRenderer.hpp"

#include <libs/mc/client/Minecraft.hpp>
#include <libs/mc/entity/player/MultiplayerLocalPlayer.hpp>

namespace mc
{

void LevelRenderer::allChanged()
{
    if (mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> player = minecraft->thePlayer)
        allChanged(player->field_0x960);
}

} // namespace mc
