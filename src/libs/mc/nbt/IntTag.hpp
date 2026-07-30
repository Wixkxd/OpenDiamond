#pragma once

#include <cstdint>

#include "Tag.hpp"

namespace mc
{

class IntTag;
class DataInput;
class DataOutput;

} // namespace mc

namespace mc_vtbl
{

struct VTable_IntTag_Functions
{
    MC_VFUNC(void, mc::IntTag, write__FP10DataOutput);
    MC_VFUNC(void, mc::IntTag, load__FP9DataInputi);
    MC_VFUNC(void, mc::IntTag, toString__Fv, const mstd::wstring&);
    MC_VFUNC(int, mc::IntTag, getId__Fv);
    MC_VFUNC(void, mc::IntTag, __CPR165__print__FRCQ2_3std78basic_string__tm__58_wQ2_3std20char_traits__tm__2_wQ2_3std18allocator__tm__2_wPcRQ2_3std52basic_ostream__tm__31_wQ2_3stdJ52J, const mstd::wstring&, char*, std::basic_ostream<wchar_t,std::char_traits<wchar_t>>&);
    MC_VFUNC(void, mc::IntTag, __dt__Fv, bool);
    MC_VFUNC(bool, mc::IntTag, equals__FP3Tag);
    MC_VFUNC(mc::IntTag*, mc::IntTag, copy__Fv);
    MC_VFUNC(void, mc::IntTag, stripEmptyChildren__Fv);
    MC_VFUNC(bool, mc::IntTag, isEmpty__CFv);
    MC_VFUNC(void, mc::IntTag, getAsString__Fv, const mstd::wstring&);
    MC_VFUNC(long, mc::IntTag, getAsLong__Fv);
    MC_VFUNC(int, mc::IntTag, getAsInt__Fv);
    MC_VFUNC(short, mc::IntTag, getAsShort__Fv);
    MC_VFUNC(char, mc::IntTag, getAsByte__Fv);
    MC_VFUNC(double, mc::IntTag, getAsDouble__Fv);
    MC_VFUNC(float, mc::IntTag, getAsFloat__Fv);
    MC_VFUNC(void, mc::IntTag, copy__Fv_1);
};

struct VTable_IntTag : public mc_ghs::VTable, public VTable_IntTag_Functions
{
};

} // namespace mc_vtbl

namespace mc
{

class IntTag : public Tag
{
public:
    int data;

    mc_vtbl::VTable_IntTag *getVTable()
    {
        return reinterpret_cast<mc_vtbl::VTable_IntTag*>(vtable);
    }

    static IntTag *__ct(IntTag *ptr, int arg2)
    {
        return ((IntTag*(*)(IntTag*,int))0x02496B5C)(ptr, arg2);
    }
    static IntTag *__ct(IntTag *ptr)
    {
        return ((IntTag*(*)(IntTag*))0x0251775C)(ptr);
    }
    IntTag(int arg1)
    {
        __ct(this, arg1);
    }
    IntTag()
    {
        __ct(this);
    }
    void write(DataOutput *arg1)
    {
        ((void(*)(IntTag*,DataOutput*))0x025177C8)(this, arg1);
    }
    void load(DataInput *arg1, int arg2)
    {
        ((void(*)(IntTag*,DataInput*,int))0x025177E4)(this, arg1, arg2);
    }
    static int getId()
    {
        return ((int(*)())0x02517824)();
    }
    void toString(const mstd::wstring &out)
    {
        ((void(*)(IntTag*,const mstd::wstring&))0x0251782C)(this, out);
    }
    IntTag *copy()
    {
        return ((IntTag*(*)(IntTag*))0x025178F0)(this);
    }
    bool equals(Tag *arg1)
    {
        return ((bool(*)(IntTag*,Tag*))0x02517908)(this, arg1);
    }
    long getAsLong()
    {
        return ((long(*)(IntTag*))0x02517984)(this);
    }
    int getAsInt()
    {
        return ((int(*)(IntTag*))0x02517990)(this);
    }
    short getAsShort()
    {
        return ((short(*)(IntTag*))0x02517998)(this);
    }
    char getAsByte()
    {
        return ((char(*)(IntTag*))0x025179A4)(this);
    }
    double getAsDouble()
    {
        return ((double(*)(IntTag*))0x025179B0)(this);
    }
    float getAsFloat()
    {
        return ((float(*)(IntTag*))0x025179E0)(this);
    }
    void __dt(bool disposing = true)
    {
        ((void(*)(IntTag*,bool))0x0252FF30)(this, disposing);
    }
    ~IntTag()
    {
        __dt(true);
    }
};
MC_CHECK_SIZE(IntTag, 0x8);

} // namespace mc
