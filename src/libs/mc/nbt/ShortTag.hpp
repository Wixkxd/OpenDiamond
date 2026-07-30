#pragma once

#include <cstdint>

#include "Tag.hpp"

namespace mc
{

class ShortTag;
class DataInput;
class DataOutput;

} // namespace mc

namespace mc_vtbl
{

struct VTable_ShortTag_Functions
{
    MC_VFUNC(void, mc::ShortTag, write__FP10DataOutput);
    MC_VFUNC(void, mc::ShortTag, load__FP9DataInputi);
    MC_VFUNC(void, mc::ShortTag, toString__Fv, const mstd::wstring&);
    MC_VFUNC(int, mc::ShortTag, getId__Fv);
    MC_VFUNC(void, mc::ShortTag, __CPR165__print__FRCQ2_3std78basic_string__tm__58_wQ2_3std20char_traits__tm__2_wQ2_3std18allocator__tm__2_wPcRQ2_3std52basic_ostream__tm__31_wQ2_3stdJ52J, const mstd::wstring&, char*, std::basic_ostream<wchar_t,std::char_traits<wchar_t>>&);
    MC_VFUNC(void, mc::ShortTag, __dt__Fv, bool);
    MC_VFUNC(bool, mc::ShortTag, equals__FP3Tag);
    MC_VFUNC(mc::ShortTag*, mc::ShortTag, copy__Fv);
    MC_VFUNC(void, mc::ShortTag, stripEmptyChildren__Fv);
    MC_VFUNC(bool, mc::ShortTag, isEmpty__CFv);
    MC_VFUNC(void, mc::ShortTag, getAsString__Fv, const mstd::wstring&);
    MC_VFUNC(long, mc::ShortTag, getAsLong__Fv);
    MC_VFUNC(int, mc::ShortTag, getAsInt__Fv);
    MC_VFUNC(short, mc::ShortTag, getAsShort__Fv);
    MC_VFUNC(char, mc::ShortTag, getAsByte__Fv);
    MC_VFUNC(double, mc::ShortTag, getAsDouble__Fv);
    MC_VFUNC(float, mc::ShortTag, getAsFloat__Fv);
    MC_VFUNC(void, mc::ShortTag, copy__Fv_1);
};

struct VTable_ShortTag : public mc_ghs::VTable, public VTable_ShortTag_Functions
{
};

} // namespace mc_vtbl

namespace mc
{

class ShortTag : public Tag
{
public:
    short data;

    mc_vtbl::VTable_ShortTag *getVTable()
    {
        return reinterpret_cast<mc_vtbl::VTable_ShortTag*>(vtable);
    }

    static ShortTag *__ct(ShortTag *ptr)
    {
        return ((ShortTag*(*)(ShortTag*))0x028BBC98)(ptr);
    }
    static ShortTag *__ct(ShortTag *ptr, int arg2)
    {
        return ((ShortTag*(*)(ShortTag*,int))0x028BBD04)(ptr, arg2);
    }
    ShortTag()
    {
        __ct(this);
    }
    ShortTag(int arg1)
    {
        __ct(this, arg1);
    }
    void write(DataOutput *arg1)
    {
        ((void(*)(ShortTag*,DataOutput*))0x028BBD80)(this, arg1);
    }
    void load(DataInput *arg1, int arg2)
    {
        ((void(*)(ShortTag*,DataInput*,int))0x028BBD9C)(this, arg1, arg2);
    }
    static int getId()
    {
        return ((int(*)())0x028BBDDC)();
    }
    void toString(const mstd::wstring &out)
    {
        ((void(*)(ShortTag*,const mstd::wstring&))0x028BBDE4)(this, out);
    }
    ShortTag *copy()
    {
        return ((ShortTag*(*)(ShortTag*))0x028BBEA8)(this);
    }
    bool equals(Tag *arg1)
    {
        return ((bool(*)(ShortTag*,Tag*))0x028BBEC0)(this, arg1);
    }
    long getAsLong()
    {
        return ((long(*)(ShortTag*))0x028BBF3C)(this);
    }
    int getAsInt()
    {
        return ((int(*)(ShortTag*))0x028BBF48)(this);
    }
    short getAsShort()
    {
        return ((short(*)(ShortTag*))0x028BBF50)(this);
    }
    char getAsByte()
    {
        return ((char(*)(ShortTag*))0x028BBF58)(this);
    }
    double getAsDouble()
    {
        return ((double(*)(ShortTag*))0x028BBF64)(this);
    }
    float getAsFloat()
    {
        return ((float(*)(ShortTag*))0x028BBF94)(this);
    }
    void __dt(bool disposing = true)
    {
        ((void(*)(ShortTag*,bool))0x028D1008)(this, disposing);
    }
    ~ShortTag()
    {
        __dt(true);
    }
};
MC_CHECK_SIZE(ShortTag, 0x8);

} // namespace mc
