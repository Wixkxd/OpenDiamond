#pragma once

#include <sstream>

#include <libs/mc/internal/ghs/VTable.hpp>
#include <libs/mc/internal/std/string.hpp>

namespace mc
{

class Tag;

} // namespace mc

namespace mc_vtbl
{

struct VTable_Tag_Functions
{
    MC_VFUNC(void, mc::Tag, __pure_virtual_called);
    MC_VFUNC(void, mc::Tag, __pure_virtual_called_1);
    MC_VFUNC(void, mc::Tag, __pure_virtual_called_2);
    MC_VFUNC(void, mc::Tag, __pure_virtual_called_3);
    MC_VFUNC(void, mc::Tag, __CPR165__print__FRCQ2_3std78basic_string__tm__58_wQ2_3std20char_traits__tm__2_wQ2_3std18allocator__tm__2_wPcRQ2_3std52basic_ostream__tm__31_wQ2_3stdJ52J, const mstd::wstring&, char*, std::basic_ostream<wchar_t,std::char_traits<wchar_t>>&);
    MC_VFUNC(void, mc::Tag, __dt__Fv, bool);
    MC_VFUNC(bool, mc::Tag, equals__FP3Tag);
    MC_VFUNC(void, mc::Tag, __pure_virtual_called_4);
    MC_VFUNC(void, mc::Tag, stripEmptyChildren__Fv);
    MC_VFUNC(bool, mc::Tag, isEmpty__CFv);
    MC_VFUNC(void, mc::Tag, getAsString__Fv, const mstd::wstring&);
};

struct VTable_Tag : public mc_ghs::VTable, public VTable_Tag_Functions
{
};

} // namespace mc_vtbl

namespace mc
{

class Tag
{
public:
    mc_ghs::VTable *vtable;

    mc_vtbl::VTable_Tag *getVTable()
    {
        return reinterpret_cast<mc_vtbl::VTable_Tag*>(vtable);
    }

    static Tag *__ct(Tag *ptr)
    {
        return ((Tag*(*)(Tag*))0x02994730)(ptr);
    }
    Tag()
    {
        __ct(this);
    }
    static void getTagTypeName(unsigned char arg1)
    {
        ((void(*)(unsigned char))0x029952E4)(arg1);
    }
    void print(const mstd::wstring &arg1, char *arg2, std::basic_ostream<wchar_t, std::char_traits<wchar_t>> &arg3)
    {
        ((void(*)(Tag*,const mstd::wstring&,char*,std::basic_ostream<wchar_t, std::char_traits<wchar_t>>&))0x02995BB0)(this, arg1, arg2, arg3);
    }
    static void newTag(unsigned char arg1)
    {
        ((void(*)(unsigned char))0x02995DCC)(arg1);
    }
    bool equals(Tag *arg1)
    {
        return ((bool(*)(Tag*,Tag*))0x02996110)(this, arg1);
    }
    void stripEmptyChildren()
    {
        ((void(*)(Tag*))0x02996194)(this);
    }
    bool isEmpty()
    {
        return ((bool(*)(Tag*))0x02996198)(this);
    }
    void getAsString(const mstd::wstring &out)
    {
        ((void(*)(Tag*,const mstd::wstring&))0x029961A0)(this, out);
    }
    void __dt(bool disposing = true)
    {
        ((void(*)(Tag*,bool))0x02A0F3A4)(this, disposing);
    }
    ~Tag()
    {
        __dt(true);
    }
};
MC_CHECK_SIZE(Tag, 0x4);

} // namespace mc
