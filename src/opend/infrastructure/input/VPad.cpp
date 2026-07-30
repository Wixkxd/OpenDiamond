#include "VPad.h"

#include <utils/InstanceAddress.h>

bool isVPadTp()
{
    return *(bool *) 0x102F498C_IA;
}

void getVPadTpPos(float &x, float &y)
{
    x = ((*(float *) 0x102F6B40_IA - 100.0f) * 2.4686f) * 0.2f;
    y = ((*(float *) 0x102F6B44_IA - 125.0f) * 2.5776f) * 0.2f;
}