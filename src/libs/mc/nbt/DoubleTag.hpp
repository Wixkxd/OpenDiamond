#pragma once

#include <cstdint>

#include "Tag.hpp"

namespace mc
{

class DoubleTag;
class DataInput;
class DataOutput;

} // namespace mc

namespace mc_vtbl
{

struct VTable_DoubleTag_Functions
{
    MC_VFUNC(void, mc::DoubleTag, write__FP10DataOutput);
    MC_VFUNC(void, mc::DoubleTag, load__FP9DataInputi);
    MC_VFUNC(void, mc::DoubleTag, toString__Fv, const mstd::wstring&);
    MC_VFUNC(int, mc::DoubleTag, getId__Fv);
    MC_VFUNC(void, mc::DoubleTag, __CPR165__print__FRCQ2_3std78basic_string__tm__58_wQ2_3std20char_traits__tm__2_wQ2_3std18allocator__tm__2_wPcRQ2_3std52basic_ostream__tm__31_wQ2_3stdJ52J, const mstd::wstring&, char*, std::basic_ostream<wchar_t,std::char_traits<wchar_t>>&);
    MC_VFUNC(void, mc::DoubleTag, __dt__Fv, bool);
    MC_VFUNC(bool, mc::DoubleTag, equals__FP3Tag);
    MC_VFUNC(mc::DoubleTag*, mc::DoubleTag, copy__Fv);
    MC_VFUNC(void, mc::DoubleTag, stripEmptyChildren__Fv);
    MC_VFUNC(bool, mc::DoubleTag, isEmpty__CFv);
    MC_VFUNC(void, mc::DoubleTag, getAsString__Fv, const mstd::wstring&);
    MC_VFUNC(long, mc::DoubleTag, getAsLong__Fv);
    MC_VFUNC(int, mc::DoubleTag, getAsInt__Fv);
    MC_VFUNC(short, mc::DoubleTag, getAsShort__Fv);
    MC_VFUNC(char, mc::DoubleTag, getAsByte__Fv);
    MC_VFUNC(double, mc::DoubleTag, getAsDouble__Fv);
    MC_VFUNC(float, mc::DoubleTag, getAsFloat__Fv);
    MC_VFUNC(void, mc::DoubleTag, copy__Fv_1);
};

struct VTable_DoubleTag : public mc_ghs::VTable, public VTable_DoubleTag_Functions
{
};

} // namespace mc_vtbl

namespace mc
{

class DoubleTag : public Tag
{
public:
    unsigned int field_0x4;
    double data;

    mc_vtbl::VTable_DoubleTag *getVTable()
    {
        return reinterpret_cast<mc_vtbl::VTable_DoubleTag*>(vtable);
    }

    static DoubleTag *__ct(DoubleTag *ptr)
    {
        return ((DoubleTag*(*)(DoubleTag*))0x022E59E8)(ptr);
    }
    static DoubleTag *__ct(DoubleTag *ptr, double arg2)
    {
        return ((DoubleTag*(*)(DoubleTag*,double))0x022E5A54)(ptr, arg2);
    }
    DoubleTag()
    {
        __ct(this);
    }
    DoubleTag(double arg1)
    {
        __ct(this, arg1);
    }
    void write(DataOutput *arg1)
    {
        ((void(*)(DoubleTag*,DataOutput*))0x022E5AE0)(this, arg1);
    }
    void load(DataInput *arg1, int arg2)
    {
        ((void(*)(DoubleTag*,DataInput*,int))0x022E5AFC)(this, arg1, arg2);
    }
    static int getId()
    {
        return ((int(*)())0x022E5B3C)();
    }
    void toString(const mstd::wstring &out)
    {
        ((void(*)(DoubleTag*,const mstd::wstring&))0x022E5B44)(this, out);
    }
    DoubleTag *copy()
    {
        return ((DoubleTag*(*)(DoubleTag*))0x022E5C08)(this);
    }
    bool equals(Tag *arg1)
    {
        return ((bool(*)(DoubleTag*,Tag*))0x022E5C20)(this, arg1);
    }
    long getAsLong()
    {
        return ((long(*)(DoubleTag*))0x022E5C9C)(this);
    }
    int getAsInt()
    {
        return ((int(*)(DoubleTag*))0x022E5CDC)(this);
    }
    short getAsShort()
    {
        return ((short(*)(DoubleTag*))0x022E5D28)(this);
    }
    char getAsByte()
    {
        return ((char(*)(DoubleTag*))0x022E5D78)(this);
    }
    double getAsDouble()
    {
        return ((double(*)(DoubleTag*))0x022E5DC8)(this);
    }
    float getAsFloat()
    {
        return ((float(*)(DoubleTag*))0x022E5DD0)(this);
    }
    void __dt(bool disposing = true)
    {
        ((void(*)(DoubleTag*,bool))0x02306B9C)(this, disposing);
    }
    ~DoubleTag()
    {
        __dt(true);
    }
};
MC_CHECK_SIZE(DoubleTag, 0x10);

} // namespace mc
