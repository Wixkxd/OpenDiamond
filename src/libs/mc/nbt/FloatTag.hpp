#pragma once

#include <cstdint>

#include "Tag.hpp"

namespace mc
{

class FloatTag;
class DataInput;
class DataOutput;

} // namespace mc

namespace mc_vtbl
{

struct VTable_FloatTag_Functions
{
    MC_VFUNC(void, mc::FloatTag, write__FP10DataOutput);
    MC_VFUNC(void, mc::FloatTag, load__FP9DataInputi);
    MC_VFUNC(void, mc::FloatTag, toString__Fv, const mstd::wstring&);
    MC_VFUNC(int, mc::FloatTag, getId__Fv);
    MC_VFUNC(void, mc::FloatTag, __CPR165__print__FRCQ2_3std78basic_string__tm__58_wQ2_3std20char_traits__tm__2_wQ2_3std18allocator__tm__2_wPcRQ2_3std52basic_ostream__tm__31_wQ2_3stdJ52J, const mstd::wstring&, char*, std::basic_ostream<wchar_t,std::char_traits<wchar_t>>&);
    MC_VFUNC(void, mc::FloatTag, __dt__Fv, bool);
    MC_VFUNC(bool, mc::FloatTag, equals__FP3Tag);
    MC_VFUNC(mc::FloatTag*, mc::FloatTag, copy__Fv);
    MC_VFUNC(void, mc::FloatTag, stripEmptyChildren__Fv);
    MC_VFUNC(bool, mc::FloatTag, isEmpty__CFv);
    MC_VFUNC(void, mc::FloatTag, getAsString__Fv, const mstd::wstring&);
    MC_VFUNC(long, mc::FloatTag, getAsLong__Fv);
    MC_VFUNC(int, mc::FloatTag, getAsInt__Fv);
    MC_VFUNC(short, mc::FloatTag, getAsShort__Fv);
    MC_VFUNC(char, mc::FloatTag, getAsByte__Fv);
    MC_VFUNC(double, mc::FloatTag, getAsDouble__Fv);
    MC_VFUNC(float, mc::FloatTag, getAsFloat__Fv);
    MC_VFUNC(void, mc::FloatTag, copy__Fv_1);
};

struct VTable_FloatTag : public mc_ghs::VTable, public VTable_FloatTag_Functions
{
};

} // namespace mc_vtbl

namespace mc
{

class FloatTag : public Tag
{
public:
    float data;

    mc_vtbl::VTable_FloatTag *getVTable()
    {
        return reinterpret_cast<mc_vtbl::VTable_FloatTag*>(vtable);
    }

    static FloatTag *__ct(FloatTag *ptr)
    {
        return ((FloatTag*(*)(FloatTag*))0x0243E640)(ptr);
    }
    static FloatTag *__ct(FloatTag *ptr, float arg2)
    {
        return ((FloatTag*(*)(FloatTag*,float))0x0243E6B8)(ptr, arg2);
    }
    FloatTag()
    {
        __ct(this);
    }
    FloatTag(float arg1)
    {
        __ct(this, arg1);
    }
    void write(DataOutput *arg1)
    {
        ((void(*)(FloatTag*,DataOutput*))0x0243E744)(this, arg1);
    }
    void load(DataInput *arg1, int arg2)
    {
        ((void(*)(FloatTag*,DataInput*,int))0x0243E760)(this, arg1, arg2);
    }
    static int getId()
    {
        return ((int(*)())0x0243E7A0)();
    }
    void toString(const mstd::wstring &out)
    {
        ((void(*)(FloatTag*,const mstd::wstring&))0x0243E7A8)(this, out);
    }
    FloatTag *copy()
    {
        return ((FloatTag*(*)(FloatTag*))0x0243E86C)(this);
    }
    bool equals(Tag *arg1)
    {
        return ((bool(*)(FloatTag*,Tag*))0x0243E884)(this, arg1);
    }
    long getAsLong()
    {
        return ((long(*)(FloatTag*))0x0243E900)(this);
    }
    int getAsInt()
    {
        return ((int(*)(FloatTag*))0x0243E924)(this);
    }
    short getAsShort()
    {
        return ((short(*)(FloatTag*))0x0243E974)(this);
    }
    char getAsByte()
    {
        return ((char(*)(FloatTag*))0x0243E9C8)(this);
    }
    double getAsDouble()
    {
        return ((double(*)(FloatTag*))0x0243EA1C)(this);
    }
    float getAsFloat()
    {
        return ((float(*)(FloatTag*))0x0243EA24)(this);
    }
    void __dt(bool disposing = true)
    {
        ((void(*)(FloatTag*,bool))0x0246DFF4)(this, disposing);
    }
    ~FloatTag()
    {
        __dt(true);
    }
};
MC_CHECK_SIZE(FloatTag, 0x8);

} // namespace mc
