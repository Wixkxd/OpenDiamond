#pragma once

#include <libs/mc/internal/common.h>

namespace mc
{

struct SKIN_BOX
{
    short field_0x0;
    short field_0x2;
    float field_0x4;
    float field_0x8;
    float field_0xC;
    float field_0x10;
    float field_0x14;
    float field_0x18;
    float field_0x1C;
    float field_0x20;
    int field_0x24;
    int field_0x28;
    short field_0x2C;
    short field_0x2E;
};
MC_CHECK_SIZE(SKIN_BOX, 0x30);

} // namespace mc
