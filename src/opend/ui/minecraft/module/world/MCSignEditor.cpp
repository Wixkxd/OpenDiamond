#include "OpenDiamondConfig.h"
#ifndef MICRO_DIAMOND_ENABLED

#include "MCSignEditor.h"

#include <libs/mc/client/Minecraft.hpp>
#include <libs/mc/entity/player/MultiplayerLocalPlayer.hpp>
#include <libs/mc/block/SignBlockEntity.hpp>
#include <libs/mc/world/level/Level.hpp>
MCSignEditor::MCSignEditor(OpenD *opend)
    : OpenDToggleModule(opend, ("MCSignEditor"), OPEN_D_MESSAGE_WORLD_SIGN_EDITOR, OPEN_D_TEXTURE_NULL)
{
}

void MCSignEditor::ServerboundUseItemOnPacket___ct_Hook_GetArg(
    mc::ServerboundUseItemOnPacket *this_,
    const mc::BlockPos &pos,
    const mc::Direction *direction,
    int arg2, float arg3, float arg4, float arg5)
{
    if (!IsEnable())
        return;
    
    mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> me = mc::Minecraft::GetInstance()->thePlayer;
    if (!me || me->invoke_isSneaking())
        return;
    
    mc_boost::shared_ptr<mc::BlockEntity> blockEntity = me->level->getBlockEntity(pos);
    if (auto sign = mc_boost::dynamic_pointer_cast<mc::SignBlockEntity>(blockEntity))
        me->invoke_openTextEdit(sign);
}

#endif // MICRO_DIAMOND_ENABLED