#pragma once

#include <libs/mc/internal/common.h>

namespace mc
{

class HumanoidArm
{
public:
    static const HumanoidArm *&LEFT;
    static const HumanoidArm *&RIGHT;

    const HumanoidArm *getOpposite()
    {
        return ((const HumanoidArm*(*)(HumanoidArm*))0x0250ADC8)(this);
    }
};
MC_CHECK_SIZE(HumanoidArm, 0x1);

} // namespace mc
