#include "MCNoHurtCam.h"
#include <utils/kernel.hpp>


MCNoHurtCam::MCNoHurtCam(OpenD *opend)
    : OpenDToggleModule(opend, ("NoHurtCam"), OPEN_D_MESSAGE_RENDER_NO_HURT_CAM, OPEN_D_TEXTURE_NULL)
{
}

void MCNoHurtCam::Main()
{
    if (IsEnable())
        kernel_write_value(0x031006D4, 0x38000000); // li r0, 0
    else if (IsActive())
        kernel_write_value(0x031006D4, 0x6C008000); // xoris r0, r0, 0x8000
    DisableActive();
}
