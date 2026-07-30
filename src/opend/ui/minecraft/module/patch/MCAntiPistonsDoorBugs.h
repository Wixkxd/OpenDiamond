#pragma once

#include <OpenDiamondConfig.h>
#include <libs/mc/mc.h>
#include <utils/kernel.hpp>

#include "../../../interfaces/module/OpenDToggleModule.h"

class OpenD;

class MCAntiPistonsDoorBugs : public OpenDToggleModule
{
    static constexpr unsigned int targetAddr = 0x022B4DFC;

    unsigned int originValue;
    unsigned int newValue;

public:
    inline MCAntiPistonsDoorBugs(OpenD *opend)
        : OpenDToggleModule(opend, ("AntiPistonsDoorBugs"), OPEN_D_MESSAGE_PATCH_ANTI_PISTONS_DOOR_BUGS, OPEN_D_TEXTURE_NULL)
    {
        originValue = *(unsigned int *) targetAddr;

        static unsigned int DoorBlock_neighborChanged[] = {
                0x28030000UL,
                0x40A20018UL,
                0xBAC10050UL,
                0x8001007CUL,
                0x7C0803A6UL,
                0x38210078UL,
                0x4E800020UL};

        hook::Patch::injectInstruction((void *) targetAddr, DoorBlock_neighborChanged, sizeof(DoorBlock_neighborChanged));
        newValue = *(unsigned int *) targetAddr;

        kernel_write_value(targetAddr, originValue);
    }

    inline void Main() override
    {
        if (!IsActive())
            return;
        if (IsEnable())
            kernel_write_value(targetAddr, newValue);
        else
            kernel_write_value(targetAddr, originValue);
        DisableActive();
    }
};