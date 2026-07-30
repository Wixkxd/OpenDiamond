#pragma once

#include <libs/mc/item/crafting/Recipes.hpp>
#include "Packet.hpp"

#include <algorithm>

namespace mc
{

class CraftItemPacket : public Packet
{
public:
    unsigned int field_0x10;
    unsigned int field_0x14;
    mstd::vector<std::pair<int, int>> field_0x18;
    unsigned int field_0x28;
    unsigned int field_0x2C;
    unsigned int field_0x30;
    unsigned int field_0x34;
    unsigned char field_0x38;
    unsigned char field_0x39;
    unsigned char category;
    unsigned char field_0x3B;
    unsigned int field_0x3C;

    int getRecipeId()
    {
        return field_0x18[field_0x18.size() - 1].first;
    }

    Recipes::ERecipeCategory getRecipeCategory()
    {
        return static_cast<Recipes::ERecipeCategory>(category);
    }

    static CraftItemPacket *__ct(void *ptr, int id, int8_t unk_c0, int16_t unk_s0)
    {
        return ((CraftItemPacket*(*)(void*,int,int8_t,int16_t))0x0222DD24)(ptr, id, unk_c0, unk_s0);
    }
    void __dt(bool disposing = false)
    {
        return ((void(*)(CraftItemPacket*,bool))0x0222D614)(this, disposing);
    }



};
MC_CHECK_SIZE(CraftItemPacket, 0x40);

} // namespace mc
