#pragma once

#include <OpenDiamondConfig.h>
#include <libs/hook/ReplaceFunc.hpp>
#include <libs/mc/mc.h>
#include <utils/kernel.hpp>

#include "../../../interfaces/module/OpenDToggleModule.h"

class OpenD;

class MCAntiCrashDispenserBug : public OpenDToggleModule
{
    static hook::ReplaceFunc<void, void *, mc::CompoundTag *> loadFromTagObj;

    static void loadFromTag(void *ptr, mc::CompoundTag *compoundTag)
    {
        if (ptr != nullptr)
            loadFromTagObj.real(ptr, compoundTag);
    }

public:
    inline MCAntiCrashDispenserBug(OpenD *opend)
        : OpenDToggleModule(opend, ("AntiCrashDispenserBug"), OPEN_D_MESSAGE_PATCH_ANTI_CRASH_DISPENSER_BUG, OPEN_D_TEXTURE_NULL)
    {
    }

    inline void Main() override
    {
        if (!IsActive())
            return;
        if (IsEnable())
            loadFromTagObj.replace(0x028C6EB4, loadFromTag);
        else
            loadFromTagObj.restore();
        DisableActive();
    }
};

hook::ReplaceFunc<void, void *, mc::CompoundTag *> MCAntiCrashDispenserBug::loadFromTagObj;