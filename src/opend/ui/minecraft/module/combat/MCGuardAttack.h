#pragma once

#include "../../../interfaces/module/OpenDToggleModule.h"
#include "../../MChookEvent.h"

class OpenD;

class MCGuardAttack : public OpenDToggleModule, public MCHookEvent
{
public:
    MCGuardAttack(OpenD *opend);

    void ApplyItemArmAttackTransform();

    void ItemInHandRenderer_renderArmWithItem_0x7a0_Hook_Call() override;
    void ItemInHandRenderer_renderArmWithItem_0x880_Hook_Call() override;
    void ItemInHandRenderer_renderArmWithItem_0x8a0_Hook_Call() override;
    void ItemInHandRenderer_renderArmWithItem_0xb28_Hook_Call() override;
    void ItemInHandRenderer_renderArmWithItem_0xe60_Hook_Call() override;

    void Main() override;
};
