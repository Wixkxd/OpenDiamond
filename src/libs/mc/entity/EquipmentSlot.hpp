#pragma once

#include <libs/mc/internal/std/string.hpp>

namespace mc
{

class EquipmentSlot
{
public:
    enum class Type
    {
        unk_0,
        unk_1,
    };

    enum class EIndex
    {
        MAINHAND,
        OFFHAND,
        FEET,
        LEGS,
        CHEST,
        HEAD,
    };

    static EquipmentSlot const *&MAINHAND;
    static EquipmentSlot const *&OFFHAND;
    static EquipmentSlot const *&FEET;
    static EquipmentSlot const *&LEGS;
    static EquipmentSlot const *&CHEST;
    static EquipmentSlot const *&HEAD;

    unsigned int index;
    EquipmentSlot::Type type;
    unsigned int field_0x8;
    unsigned int field_0xC;
    unsigned int field_0x10;
    unsigned int field_0x14;
    unsigned int field_0x18;
    unsigned int field_0x1C;
    unsigned int field_0x20;
    unsigned int field_0x24;
    unsigned int field_0x28;
    unsigned int field_0x2C;

    static EquipmentSlot *__ct(EquipmentSlot *ptr, EquipmentSlot::EIndex index, EquipmentSlot::Type arg3, int arg4, int arg5, mstd::wstring &arg6)
    {
        return ((EquipmentSlot*(*)(EquipmentSlot*,EquipmentSlot::EIndex,EquipmentSlot::Type,int,int,mstd::wstring&))0x0237A61C)(ptr, index, arg3, arg4, arg5, arg6);
    }
    static void staticCtor()
    {
        ((void(*)())0x0237A6BC)();
    }
};
MC_CHECK_SIZE(EquipmentSlot, 0x30);

} // namespace mc
