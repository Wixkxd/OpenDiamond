#pragma once

#include <utils/kernel.hpp>

enum EMCControllerDisabled
{
    MC_CONTROLLER_DISABLED_NONE = 1 << 0,
    MC_CONTROLLER_DISABLED_PAD = 1 << 1,
    MC_CONTROLLER_DISABLED_TOUCH_PAD = 1 << 2,
};

void MCControllerDisabledPatch(int disableFlags);