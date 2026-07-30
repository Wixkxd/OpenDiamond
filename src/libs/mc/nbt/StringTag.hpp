#pragma once

#include <cstdint>

#include "Tag.hpp"

namespace mc
{

class StringTag;
class DataInput;
class DataOutput;
class ShortTag;

} // namespace mc

namespace mc_vtbl
{

struct VTable_StringTag_Functions
{
    MC_VFUNC(void, mc::StringTag, write__FP10DataOutput);
    MC_VFUNC(void, mc::StringTag, load__FP9DataInputi);
    MC_VFUNC(void, mc::StringTag, toString__Fv, const mstd::wstring&);
    MC_VFUNC(int, mc::StringTag, getId__Fv);
    MC_VFUNC(void, mc::StringTag, __CPR165__print__FRCQ2_3std78basic_string__tm__58_wQ2_3std20char_traits__tm__2_wQ2_3std18allocator__tm__2_wPcRQ2_3std52basic_ostream__tm__31_wQ2_3stdJ52J, const mstd::wstring&, char*, std::basic_ostream<wchar_t,std::char_traits<wchar_t>>&);
    MC_VFUNC(void, mc::StringTag, __dt__Fv, bool);
    MC_VFUNC(bool, mc::StringTag, equals__FP3Tag);
    MC_VFUNC(mc::StringTag*, mc::StringTag, copy__Fv);
    MC_VFUNC(void, mc::StringTag, stripEmptyChildren__Fv);
    MC_VFUNC(bool, mc::StringTag, isEmpty__CFv);
    MC_VFUNC(void, mc::StringTag, getAsString__Fv, const mstd::wstring&);
    MC_VFUNC(long, mc::StringTag, getAsLong__Fv);
    MC_VFUNC(int, mc::StringTag, getAsInt__Fv);
    MC_VFUNC(short, mc::StringTag, getAsShort__Fv);
    MC_VFUNC(char, mc::StringTag, getAsByte__Fv);
    MC_VFUNC(double, mc::StringTag, getAsDouble__Fv);
    MC_VFUNC(float, mc::StringTag, getAsFloat__Fv);
    MC_VFUNC(void, mc::StringTag, copy__Fv_1);
};

struct VTable_StringTag : public mc_ghs::VTable, public VTable_StringTag_Functions
{
};

} // namespace mc_vtbl

namespace mc
{

class StringTag : public Tag
{
public:
    mstd::wstring data;

    mc_vtbl::VTable_StringTag *getVTable()
    {
        return reinterpret_cast<mc_vtbl::VTable_StringTag*>(vtable);
    }

    static StringTag *__ct(StringTag *ptr)
    {
        return ((StringTag*(*)(StringTag*))0x02954944)(ptr);
    }
    static StringTag *__ct(StringTag *ptr, const mstd::wstring &arg2)
    {
        return ((StringTag*(*)(StringTag*,const mstd::wstring&))0x02954A0C)(ptr, arg2);
    }
    StringTag()
    {
        __ct(this);
    }
    StringTag(const mstd::wstring &arg1)
    {
        __ct(this, arg1);
    }
    void write(DataOutput *arg1)
    {
        ((void(*)(StringTag*,DataOutput*))0x02954AB4)(this, arg1);
    }
    void load(DataInput *arg1, int arg2)
    {
        ((void(*)(StringTag*,DataInput*,int))0x02954AD0)(this, arg1, arg2);
    }
    static int getId()
    {
        return ((int(*)())0x02954B50)();
    }
    void toString(const mstd::wstring &out)
    {
        ((void(*)(StringTag*,const mstd::wstring&))0x02954B58)(this, out);
    }
    StringTag *copy()
    {
        return ((StringTag*(*)(StringTag*))0x02954BD0)(this);
    }
    bool isEmpty()
    {
        return ((bool(*)(StringTag*))0x02954BE8)(this);
    }
    bool equals(Tag *arg1)
    {
        return ((bool(*)(StringTag*,Tag*))0x02954BF8)(this, arg1);
    }
    void getAsString(const mstd::wstring &out)
    {
        ((void(*)(StringTag*,const mstd::wstring&))0x02954CF4)(this, out);
    }
    void __dt(bool disposing = true)
    {
        ((void(*)(StringTag*,bool))0x0297DBE0)(this, disposing);
    }
    ~StringTag()
    {
        __dt(true);
    }
};
MC_CHECK_SIZE(StringTag, 0x24);

} // namespace mc
