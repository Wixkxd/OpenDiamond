#pragma once

#include <OpenDiamondConfig.h>
#include <libs/hook/ReplaceFunc.hpp>
#include <libs/mc/mc.h>
#include <utils/kernel.hpp>

#include "../../../interfaces/module/OpenDToggleModule.h"

class OpenD;

class MCAntiCrashArrow : public OpenDToggleModule
{
    static hook::ReplaceFunc<void, int, int, int, bool, float> updateStatusEffectTileObj;

    static void updateStatusEffectTile(int arg0, int arg1, int arg2, bool arg3, float arg4)
    {
        arg1 = std::min(arg1, 27);
        updateStatusEffectTileObj.real(arg0, arg1, arg2, arg3, arg4);
    }

public:
    inline MCAntiCrashArrow(OpenD *opend)
        : OpenDToggleModule(opend, ("AntiCrashArrow"), OPEN_D_MESSAGE_PATCH_ANTI_CRASH_ARROW, OPEN_D_TEXTURE_NULL)
    {
    }

    inline void Main() override
    {
        if (!IsActive())
            return;
        if (IsEnable())
            updateStatusEffectTileObj.replace(0x02B563FC, updateStatusEffectTile);
        else
            updateStatusEffectTileObj.restore();
        DisableActive();
    }
};

hook::ReplaceFunc<void, int, int, int, bool, float> MCAntiCrashArrow::updateStatusEffectTileObj;