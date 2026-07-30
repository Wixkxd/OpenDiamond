#pragma once

#include <libs/mc/internal/std/string.hpp>
#include <libs/mc/util/MinecraftColour.hpp>

namespace mc
{

class Rarity
{
public:
    unsigned int field_0x0;
    unsigned int field_0x4;
    unsigned int field_0x8;
    unsigned int field_0xC;
    unsigned int field_0x10;
    unsigned int field_0x14;
    unsigned int field_0x18;
    unsigned int field_0x1C;
    unsigned int field_0x20;
    unsigned int field_0x24;

    static Rarity *__ct(Rarity *ptr, eMinecraftColour color, mstd::wstring const &name, int weight)
    {
        return ((Rarity*(*)(Rarity*,eMinecraftColour,mstd::wstring const&,int))0x02820E78)(ptr, color, name, weight);
    }
    int getWeight()
    {
        return ((int(*)(Rarity*))0x02820F20)(this);
    }
};
MC_CHECK_SIZE(Rarity, 0x28);

} // namespace mc
