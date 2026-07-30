#pragma once

#include <cstdint>

#include "Tag.hpp"

namespace mc
{

class ByteTag;
class DataInput;
class DataOutput;

} // namespace mc

namespace mc_vtbl
{

struct VTable_ByteTag_Functions
{
    MC_VFUNC(void, mc::ByteTag, write__FP10DataOutput);
    MC_VFUNC(void, mc::ByteTag, load__FP9DataInputi);
    MC_VFUNC(void, mc::ByteTag, toString__Fv, const mstd::wstring&);
    MC_VFUNC(int, mc::ByteTag, getId__Fv);
    MC_VFUNC(void, mc::ByteTag, __CPR165__print__FRCQ2_3std78basic_string__tm__58_wQ2_3std20char_traits__tm__2_wQ2_3std18allocator__tm__2_wPcRQ2_3std52basic_ostream__tm__31_wQ2_3stdJ52J, const mstd::wstring&, char*, std::basic_ostream<wchar_t,std::char_traits<wchar_t>>&);
    MC_VFUNC(void, mc::ByteTag, __dt__Fv, bool);
    MC_VFUNC(bool, mc::ByteTag, equals__FP3Tag);
    MC_VFUNC(mc::ByteTag*, mc::ByteTag, copy__Fv);
    MC_VFUNC(void, mc::ByteTag, stripEmptyChildren__Fv);
    MC_VFUNC(bool, mc::ByteTag, isEmpty__CFv);
    MC_VFUNC(void, mc::ByteTag, getAsString__Fv, const mstd::wstring&);
    MC_VFUNC(long, mc::ByteTag, getAsLong__Fv);
    MC_VFUNC(int, mc::ByteTag, getAsInt__Fv);
    MC_VFUNC(short, mc::ByteTag, getAsShort__Fv);
    MC_VFUNC(char, mc::ByteTag, getAsByte__Fv);
    MC_VFUNC(double, mc::ByteTag, getAsDouble__Fv);
    MC_VFUNC(float, mc::ByteTag, getAsFloat__Fv);
    MC_VFUNC(void, mc::ByteTag, copy__Fv_1);
};

struct VTable_ByteTag : public mc_ghs::VTable, public VTable_ByteTag_Functions
{
};

} // namespace mc_vtbl

namespace mc
{

class ByteTag : public Tag
{
public:
    char data;

    mc_vtbl::VTable_ByteTag *getVTable()
    {
        return reinterpret_cast<mc_vtbl::VTable_ByteTag*>(vtable);
    }

    static ByteTag *__ct(ByteTag *ptr)
    {
        return ((ByteTag*(*)(ByteTag*))0x02191C50)(ptr);
    }
    static ByteTag *__ct(ByteTag *ptr, unsigned char arg2)
    {
        return ((ByteTag*(*)(ByteTag*,unsigned char))0x02191CBC)(ptr, arg2);
    }
    ByteTag()
    {
        __ct(this);
    }
    ByteTag(unsigned char arg1)
    {
        __ct(this, arg1);
    }
    void write(DataOutput *arg1)
    {
        ((void(*)(ByteTag*,DataOutput*))0x02191D38)(this, arg1);
    }
    void load(DataInput *arg1, int arg2)
    {
        ((void(*)(ByteTag*,DataInput*,int))0x02191D54)(this, arg1, arg2);
    }
    static int getId()
    {
        return ((int(*)())0x02191D94)();
    }
    void toString(const mstd::wstring &out)
    {
        ((void(*)(ByteTag*,const mstd::wstring&))0x02191D9C)(this, out);
    }
    bool equals(Tag *arg1)
    {
        return ((bool(*)(ByteTag*,Tag*))0x02191E60)(this, arg1);
    }
    ByteTag *copy()
    {
        return ((ByteTag*(*)(ByteTag*))0x02191EDC)(this);
    }
    long getAsLong()
    {
        return ((long(*)(ByteTag*))0x02191EF4)(this);
    }
    int getAsInt()
    {
        return ((int(*)(ByteTag*))0x02191F00)(this);
    }
    short getAsShort()
    {
        return ((short(*)(ByteTag*))0x02191F08)(this);
    }
    char getAsByte()
    {
        return ((char(*)(ByteTag*))0x02191F10)(this);
    }
    double getAsDouble()
    {
        return ((double(*)(ByteTag*))0x02191F18)(this);
    }
    float getAsFloat()
    {
        return ((float(*)(ByteTag*))0x02191F44)(this);
    }
    void __dt(bool disposing = true)
    {
        ((void(*)(ByteTag*,bool))0x021A8950)(this, disposing);
    }
    ~ByteTag()
    {
        __dt(true);
    }
};
MC_CHECK_SIZE(ByteTag, 0x8);

} // namespace mc
