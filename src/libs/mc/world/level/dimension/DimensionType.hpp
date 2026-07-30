#pragma once

#include <libs/mc/internal/std/string.hpp>

namespace mc
{

class DimensionType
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
    unsigned int field_0x28;
    unsigned int field_0x2C;
    unsigned int field_0x30;
    unsigned int field_0x34;
    unsigned int field_0x38;
    unsigned int field_0x3C;
    unsigned int field_0x40;

    static DimensionType *__ct(DimensionType *ptr, int arg2, const mstd::wstring &arg3, const mstd::wstring &arg4)
    {
        return ((DimensionType*(*)(DimensionType*,int,const mstd::wstring&,const mstd::wstring&))0x0229D490)(ptr, arg2, arg3, arg4);
    }
    char getId()
    {
        return ((char(*)(DimensionType*))0x0229D54C)(this);
    }
    void getName(const mstd::wstring &name)
    {
        ((void(*)(DimensionType*,const mstd::wstring&))0x0229D554)(this, name);
    }
    void getFileSuffix()
    {
        ((void(*)(DimensionType*))0x0229D5CC)(this);
    }
    DimensionType *create()
    {
        return ((DimensionType*(*)(DimensionType*))0x0229D6D8)(this);
    }
    /*
    - `0`: OVERWORLD
    - `-1`: NETHER
    - `1`: THE_END
    */
    static DimensionType *getById(int dimensionId)
    {
        return ((DimensionType*(*)(int))0x0229D7EC)(dimensionId);
    }
    static DimensionType *getByName(const mstd::wstring &arg1)
    {
        return ((DimensionType*(*)(const mstd::wstring&))0x0229D824)(arg1);
    }
};
MC_CHECK_SIZE(DimensionType, 0x44);

} // namespace mc
