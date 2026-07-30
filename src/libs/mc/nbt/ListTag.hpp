#pragma once

#include <cstdint>

#include <libs/mc/internal/std/vector.hpp>
#include "Tag.hpp"

namespace mc
{

class ListTag;
class CompoundTag;
class DataInput;
class DataOutput;

} // namespace mc

namespace mc_vtbl
{

struct VTable_ListTag_Functions
{
    MC_VFUNC(void, mc::ListTag, write__FP10DataOutput);
    MC_VFUNC(void, mc::ListTag, load__FP9DataInputi);
    MC_VFUNC(void, mc::ListTag, toString__Fv, const mstd::wstring&);
    MC_VFUNC(int, mc::ListTag, getId__Fv);
    MC_VFUNC(void, mc::ListTag, __CPR165__print__FRCQ2_3std78basic_string__tm__58_wQ2_3std20char_traits__tm__2_wQ2_3std18allocator__tm__2_wPcRQ2_3std52basic_ostream__tm__31_wQ2_3stdJ52J, const mstd::wstring&, char*, std::basic_ostream<wchar_t,std::char_traits<wchar_t>>&);
    MC_VFUNC(void, mc::ListTag, __dt__Fv, bool);
    MC_VFUNC(bool, mc::ListTag, equals__FP3Tag);
    MC_VFUNC(mc::ListTag*, mc::ListTag, copy__Fv);
    MC_VFUNC(void, mc::ListTag, stripEmptyChildren__Fv);
    MC_VFUNC(bool, mc::ListTag, isEmpty__CFv);
    MC_VFUNC(void, mc::ListTag, getAsString__Fv, const mstd::wstring&);
    MC_VFUNC(void, mc::ListTag, copy__Fv_1);
};

struct VTable_ListTag : public mc_ghs::VTable, public VTable_ListTag_Functions
{
};

} // namespace mc_vtbl

namespace mc
{

class ListTag : public Tag
{
public:
    mstd::vector<Tag*> tags;
    int tagId;

    mc_vtbl::VTable_ListTag *getVTable()
    {
        return reinterpret_cast<mc_vtbl::VTable_ListTag*>(vtable);
    }

    static ListTag *__ct(ListTag *ptr, int arg2)
    {
        return ((ListTag*(*)(ListTag*,int))0x02573958)(ptr, arg2);
    }
    ListTag(int arg1)
    {
        __ct(this, arg1);
    }
    void add(Tag *arg1)
    {
        ((void(*)(ListTag*,Tag*))0x02573F8C)(this, arg1);
    }
    CompoundTag *getCompound(int arg1)
    {
        return ((CompoundTag*(*)(ListTag*,int))0x02574E60)(this, arg1);
    }
    int size()
    {
        return ((int(*)(ListTag*))0x02574F24)(this);
    }
    void __dt(bool disposing = true)
    {
        ((void(*)(ListTag*,bool))0x0258E9F4)(this, disposing);
    }
    ~ListTag()
    {
        __dt(true);
    }
    void write(DataOutput *arg1)
    {
        ((void(*)(ListTag*,DataOutput*))0x0258EA7C)(this, arg1);
    }
    void load(DataInput *arg1, int arg2)
    {
        ((void(*)(ListTag*,DataInput*,int))0x0258EBA8)(this, arg1, arg2);
    }
    static int getId()
    {
        return ((int(*)())0x0258EEDC)();
    }
    void toString(const mstd::wstring &out)
    {
        ((void(*)(ListTag*,const mstd::wstring&))0x0258EEE4)(this, out);
    }
    void print(const mstd::wstring &arg1, char *arg2, std::basic_ostream<wchar_t, std::char_traits<wchar_t>> &arg3)
    {
        ((void(*)(ListTag*,const mstd::wstring&,char*,std::basic_ostream<wchar_t, std::char_traits<wchar_t>>&))0x0258FC4C)(this, arg1, arg2, arg3);
    }
    void set(int index, Tag *arg2)
    {
        ((void(*)(ListTag*,int,Tag*))0x0258FF40)(this, index, arg2);
    }
    Tag *get(int index)
    {
        return ((Tag*(*)(ListTag*,int))0x02590080)(this, index);
    }
    void remove(int index)
    {
        ((void(*)(ListTag*,int))0x02590184)(this, index);
    }
    void stripEmptyChildren()
    {
        ((void(*)(ListTag*))0x025901F8)(this);
    }
    bool isEmpty()
    {
        return ((bool(*)(ListTag*))0x025902B4)(this);
    }
    void getInt(int index)
    {
        ((void(*)(ListTag*,int))0x025902D8)(this, index);
    }
    void getIntArray(int index)
    {
        ((void(*)(ListTag*,int))0x02590384)(this, index);
    }
    double getDouble(int index)
    {
        return ((double(*)(ListTag*,int))0x02590434)(this, index);
    }
    float getFloat(int index)
    {
        return ((float(*)(ListTag*,int))0x025904E4)(this, index);
    }
    void getString(int index, const mstd::wstring &out)
    {
        ((void(*)(ListTag*,int,const mstd::wstring&))0x02590594)(this, index, out);
    }
    ListTag *copy()
    {
        return ((ListTag*(*)(ListTag*))0x025906E4)(this);
    }
    bool equals(Tag *arg1)
    {
        return ((bool(*)(ListTag*,Tag*))0x025907A8)(this, arg1);
    }
    int getType()
    {
        return ((int(*)(ListTag*))0x025908F0)(this);
    }
};
MC_CHECK_SIZE(ListTag, 0x18);

} // namespace mc
