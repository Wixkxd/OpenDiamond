#pragma once

#include <OpenDiamondConfig.h>
#include <libs/mc/mc.h>
#include <utils/kernel.hpp>

#include "../../../interfaces/category/OpenDCategory.h"
#include "../../../interfaces/module/OpenDToggleModule.h"
#include "../../MCHookEvent.h"

class OpenD;

class MCPlayerHijack : public OpenDToggleModule, public MCHookEvent
{
    bool isDisconnectDisable{false};
    uint pid{0};
public:
    inline MCPlayerHijack(OpenD *opend)
        : OpenDToggleModule(opend, ("PlayerHijack"), OPEN_D_MESSAGE_NULL, OPEN_D_TEXTURE_NULL)
    {
        SetModuleMsgStr(("プレイヤー乗っ取り"));
    }

    inline void ModuleConfigMenu() override
    {
        OpenDModule::ModuleConfigMenu();
        GHUI::InputInt("pid", (int *) &pid, 0, 0xFFFFFFFF);
    }

    inline void nn_nex_NgsBridgeImp_GetPrincipalID_Hook_GetResult(uint &pid_) override
    {
        if(IsEnable()) pid_ = pid;
    }
};