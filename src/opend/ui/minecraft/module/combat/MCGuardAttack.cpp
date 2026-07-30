#include "OpenDiamondConfig.h"
#ifndef MICRO_DIAMOND_ENABLED

#include "MCGuardAttack.h"

#include <libs/mc/client/Minecraft.hpp>
#include <libs/mc/world/gamemode/MultiPlayerGameMode.hpp>
#include <libs/mc/entity/player/MultiplayerLocalPlayer.hpp>
#include <libs/mc/rendering/GlStateManager.hpp>
#include <libs/mc/rendering/ItemInHandRenderer.hpp>
#include <libs/mc/util/HumanoidArm.hpp>
#include <utils/kernel.hpp>

MCGuardAttack::MCGuardAttack(OpenD *opend)
    : OpenDToggleModule(opend, ("GuardAttack"), OPEN_D_MESSAGE_COMBAT_GUARD_ATTACK, OPEN_D_TEXTURE_NULL)
{
}

void MCGuardAttack::ApplyItemArmAttackTransform()
{
    if (!IsEnable())
        return;
    
    register mc::ItemInHandRenderer *renderer asm("r30");
    register float partialTicks asm("f26");

    mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> me = mc::Minecraft::GetInstance()->thePlayer;

    mc::GlStateManager::translatef(0.0f, 0.08f, 0.0f);
    renderer->applyItemArmAttackTransform(
        me->invoke_getMainArm(), me->invoke_getAttackAnim(partialTicks));
    mc::GlStateManager::translatef(0.0f, -0.08f, 0.0f);
}

void MCGuardAttack::ItemInHandRenderer_renderArmWithItem_0x7a0_Hook_Call() { ApplyItemArmAttackTransform(); }
void MCGuardAttack::ItemInHandRenderer_renderArmWithItem_0x880_Hook_Call() { ApplyItemArmAttackTransform(); }
void MCGuardAttack::ItemInHandRenderer_renderArmWithItem_0x8a0_Hook_Call()
{
    mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> me = mc::Minecraft::GetInstance()->thePlayer;
    
    bool isRightArm = me->invoke_getMainArm() == mc::HumanoidArm::RIGHT;
    mc::GlStateManager::translatef(isRightArm ? -0.3f : 0.3f, 0.0f, 0.0f);
    ApplyItemArmAttackTransform();
    mc::GlStateManager::translatef(isRightArm ? 0.3f : -0.3f, 0.0f, 0.0f);
}
void MCGuardAttack::ItemInHandRenderer_renderArmWithItem_0xb28_Hook_Call() { ApplyItemArmAttackTransform(); }
void MCGuardAttack::ItemInHandRenderer_renderArmWithItem_0xe60_Hook_Call() { ApplyItemArmAttackTransform(); }

void MCGuardAttack::Main()
{
    if (IsActive())
    {
        if (IsEnable())
        {
            kernel_write_value(0x0319B168, 0x60000000); // nop # ガード中に攻撃できるようにあなる
            kernel_write_value(0x0258BE38, 0x60000000); // nop # 攻撃した後にガードが解除されなくなる
        }
        else
        {
            kernel_write_value(0x0319B168, 0x40822920); // bne 0x2920
            kernel_write_value(0x0258BE38, 0x4E800421); // bctrl
        }
    }
    DisableActive();
}

#endif // MICRO_DIAMOND_ENABLED