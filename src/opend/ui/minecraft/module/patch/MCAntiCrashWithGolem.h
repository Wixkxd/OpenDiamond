#pragma once

#include <OpenDiamondConfig.h>
#include <libs/hook/ReplaceFunc.hpp>
#include <libs/mc/mc.h>
#include <utils/kernel.hpp>

#include "../../../interfaces/module/OpenDToggleModule.h"

class OpenD;

class MCAntiCrashWithGolem : public OpenDToggleModule
{
    static hook::ReplaceFunc<void, void *, mc::Level *, mc::BlockPos &> trySpawnGolemObj;

    static void trySpawnGolem(void *ptr, mc::Level *lvl, mc::BlockPos &pos)
    {
        if (!(lvl->getBlockId(pos.x + 1, pos.y, pos.z) == 23) &&
            !(lvl->getBlockId(pos.x, pos.y, pos.z + 1) == 23))
            trySpawnGolemObj.real(ptr, lvl, pos);
    }

public:
    inline MCAntiCrashWithGolem(OpenD *opend)
        : OpenDToggleModule(opend, ("AntiCrashWithGolem"), OPEN_D_MESSAGE_PATCH_ANTI_CRASH_WITH_GOLEM, OPEN_D_TEXTURE_NULL)
    {
    }

    inline void Main() override
    {
        if (!IsActive())
            return;
        if (IsEnable())
            trySpawnGolemObj.replace(0x027F7C38, trySpawnGolem);
        else
            trySpawnGolemObj.restore();
        DisableActive();
    }
};

hook::ReplaceFunc<void, void *, mc::Level *, mc::BlockPos &> MCAntiCrashWithGolem::trySpawnGolemObj;
