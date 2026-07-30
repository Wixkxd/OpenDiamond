#include "utils/VPadInput.h"

auto VPadInput_mapValue = [](float value, float fromMin, float fromMax, float toMin, float toMax) {
    float normalizedValue = (value - fromMin) / (fromMax - fromMin);
    return normalizedValue * (toMax - toMin) + toMin;
};

void VPadInputRead()
{
}

unsigned int VPadInputHold()
{
    return *(unsigned int *) 0x102F48A8;
}

float VPadInputLeftStickX()
{
    return *(float *) 0x102F48B4;
}

float VPadInputLeftStickY()
{
    return *(float *) 0x102F48B8;
}

float VPadInputRightStickX()
{
    return *(float *) 0x102F48BC;
}

float VPadInputRightStickY()
{
    return *(float *) 0x102F48C0;
}

float VPadInputTouchPosX()
{
    return VPadInput_mapValue(*(float *) 0x102F6B40, 105, 3975, 0, 1280);
}

float VPadInputTouchPosY()
{
    return VPadInput_mapValue(*(float *) 0x102F6B44, 125, 2200, 0, 720);
}

bool VPadInputTouched()
{
    return *(bool *) 0x102F498C;
}
