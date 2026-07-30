#pragma once

#include <OpenDiamondConfig.h>
#include <libs/hook/ReplaceFunc.hpp>
#include <libs/mc/mc.h>
#include <utils/kernel.hpp>

#include "../../../interfaces/module/OpenDToggleModule.h"

class OpenD;

class MCAntiCrashSkull : public OpenDToggleModule
{
    static hook::ReplaceFunc<void, void *, float, float, float, mc::Direction const *, float, float, int, int, float, bool> renderSkullObj;

    static void renderSkull(void *this__, float f0, float f1, float f2, mc::Direction const *direction, float f3, float f4, int skullType, int i0, float f5, bool b0)
    {
        if ((skullType > 5 || skullType < 0) && skullType != 38)
        {
            skullType = 0;
        }
        renderSkullObj.real(this__, f0, f1, f2, direction, f3, f4, skullType, i0, f5, b0);
    }

public:
    inline MCAntiCrashSkull(OpenD *opend)
        : OpenDToggleModule(opend, ("AntiCrashSkull"), OPEN_D_MESSAGE_PATCH_ANTI_CRASH_SKULL, OPEN_D_TEXTURE_NULL)
    {
    }

    inline void Main() override
    {
        if (!IsActive())
            return;
        if (IsEnable())
            renderSkullObj.replace(0x0334DC70, renderSkull);
        else
            renderSkullObj.restore();
        DisableActive();
    }
};

hook::ReplaceFunc<void, void *, float, float, float, mc::Direction const *, float, float, int, int, float, bool> MCAntiCrashSkull::renderSkullObj;