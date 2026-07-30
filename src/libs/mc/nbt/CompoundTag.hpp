#pragma once

#include <cstdint>
#include <vector>

#include <libs/mc/util/ArrayWithLength.hpp>
#include <libs/mc/internal/std/vector.hpp>
#include "Tag.hpp"

namespace mc
{

class CompoundTagTag;
class ListTag;
class DataInput;
class DataOutput;

} // namespace mc

namespace mc_vtbl
{

struct VTable_CompoundTag_Functions
{
    MC_VFUNC(void, mc::CompoundTag, write__FP10DataOutput);
    MC_VFUNC(void, mc::CompoundTag, load__FP9DataInputi);
    MC_VFUNC(void, mc::CompoundTag, toString__Fv, const mstd::wstring&);
    MC_VFUNC(int, mc::CompoundTag, getId__Fv);
    MC_VFUNC(void, mc::CompoundTag, __CPR174__print__FRCQ2_3std78basic_string__tm__58_wQ2_3std20char_traits__tm__2_wQ2_3std18allocator__tm__2_wPcRQ2_3std52basic_ostream__tm__31_wQ2_3stdJ61J, const mstd::wstring&, char*, std::basic_ostream<wchar_t,std::char_traits<wchar_t>>&);
    MC_VFUNC(void, mc::CompoundTag, __dt__Fv, bool);
    MC_VFUNC(bool, mc::CompoundTag, equals__FP3Tag);
    MC_VFUNC(mc::CompoundTag*, mc::CompoundTag, copy__Fv);
    MC_VFUNC(void, mc::CompoundTag, stripEmptyChildren__Fv);
    MC_VFUNC(bool, mc::CompoundTag, isEmpty__CFv);
    MC_VFUNC(void, mc::CompoundTag, getAsString__Fv, const mstd::wstring&);
    MC_VFUNC(void, mc::CompoundTag, copy__Fv_1);
};

struct VTable_CompoundTag : public mc_ghs::VTable, public VTable_CompoundTag_Functions
{
};

} // namespace mc_vtbl

namespace mc
{

class CompoundTag : public Tag
{
public:
    unsigned int field_0x4;
    unsigned int field_0x8;
    unsigned int field_0xC;
    unsigned int field_0x10;
    unsigned int field_0x14;
    unsigned int field_0x18;

    mc_vtbl::VTable_CompoundTag *getVTable()
    {
        return reinterpret_cast<mc_vtbl::VTable_CompoundTag*>(vtable);
    }

    int getTagType(const mstd::wstring &arg1)
    {
        return ((int(*)(CompoundTag*,const mstd::wstring&))0x02217308)(this, arg1);
    }
    bool contains(const mstd::wstring &arg1, int arg2)
    {
        return ((bool(*)(CompoundTag*,const mstd::wstring&,int))0x02217368)(this, arg1, arg2);
    }
    static CompoundTag *__ct(CompoundTag *ptr)
    {
        return ((CompoundTag*(*)(CompoundTag*))0x022182C0)(ptr);
    }
    CompoundTag()
    {
        __ct(this);
    }
    CompoundTag *getCompound(const mstd::wstring &arg1)
    {
        return ((CompoundTag*(*)(CompoundTag*,const mstd::wstring&))0x02218350)(this, arg1);
    }
    bool contains(const mstd::wstring &arg1)
    {
        return ((bool(*)(CompoundTag*,const mstd::wstring&))0x02218400)(this, arg1);
    }
    void getString(const mstd::wstring &ret, const mstd::wstring &str)
    {
        ((void(*)(CompoundTag*,const mstd::wstring&,const mstd::wstring&))0x02218874)(this, ret, str);
    }
    void get(const mstd::wstring &arg1)
    {
        ((void(*)(CompoundTag*,const mstd::wstring&))0x0221898C)(this, arg1);
    }
    void putString(const mstd::wstring &arg1, const mstd::wstring &arg2)
    {
        ((void(*)(CompoundTag*,const mstd::wstring&,const mstd::wstring&))0x022189DC)(this, arg1, arg2);
    }
    void put(const mstd::wstring &arg1, Tag *arg2)
    {
        ((void(*)(CompoundTag*,const mstd::wstring&,Tag*))0x02218A80)(this, arg1, arg2);
    }
    void __dt(bool disposing = true)
    {
        ((void(*)(CompoundTag*,bool))0x0221A6BC)(this, disposing);
    }
    ~CompoundTag()
    {
        __dt(true);
    }
    static void writeNamedTag(const mstd::wstring &arg1, Tag *arg2, DataOutput *arg3)
    {
        ((void(*)(const mstd::wstring&,Tag*,DataOutput*))0x0221A748)(arg1, arg2, arg3);
    }
    void write(DataOutput *arg1)
    {
        ((void(*)(CompoundTag*,DataOutput*))0x0221A808)(this, arg1);
    }
    static void readNamedTagData(unsigned char arg1, const mstd::wstring &arg2, DataInput *arg3, int arg4)
    {
        ((void(*)(unsigned char,const mstd::wstring&,DataInput*,int))0x0221A934)(arg1, arg2, arg3, arg4);
    }
    static void readNamedTagType(DataInput *arg1)
    {
        ((void(*)(DataInput*))0x0221AA2C)(arg1);
    }
    static void readNamedTagName(DataInput *arg1)
    {
        ((void(*)(DataInput*))0x0221AA3C)(arg1);
    }
    void load(DataInput *arg1, int arg2)
    {
        ((void(*)(CompoundTag*,DataInput*,int))0x0221AA58)(this, arg1, arg2);
    }
    mstd::vector<mstd::wstring> *getAllKeys()
    {
        return ((mstd::vector<mstd::wstring>*(*)(CompoundTag*))0x0221AB80)(this);
    }
    void getAllTagsMap()
    {
        ((void(*)(CompoundTag*))0x0221ACB0)(this);
    }
    static int getId()
    {
        return ((int(*)())0x0221ACB8)();
    }
    int size()
    {
        return ((int(*)(CompoundTag*))0x0221ACC0)(this);
    }
    void putByte(const mstd::wstring &arg1, unsigned char arg2)
    {
        ((void(*)(CompoundTag*,const mstd::wstring&,unsigned char))0x0221ACC8)(this, arg1, arg2);
    }
    void putShort(const mstd::wstring &arg1, short arg2)
    {
        ((void(*)(CompoundTag*,const mstd::wstring&,short))0x0221AD6C)(this, arg1, arg2);
    }
    void putInt(const mstd::wstring &arg1, int arg2)
    {
        ((void(*)(CompoundTag*,const mstd::wstring&,int))0x0221AE10)(this, arg1, arg2);
    }
    void putLong(const mstd::wstring &arg1, long long arg2)
    {
        ((void(*)(CompoundTag*,const mstd::wstring&,long long))0x0221AEB4)(this, arg1, arg2);
    }
    void putFloat(const mstd::wstring &arg1, float arg2)
    {
        ((void(*)(CompoundTag*,const mstd::wstring&,float))0x0221AF68)(this, arg1, arg2);
    }
    void putDouble(const mstd::wstring &arg1, double arg2)
    {
        ((void(*)(CompoundTag*,const mstd::wstring&,double))0x0221B01C)(this, arg1, arg2);
    }
    void putByteArray(const mstd::wstring &arg1, arrayWithLength<unsigned char> arg2)
    {
        ((void(*)(CompoundTag*,const mstd::wstring&,arrayWithLength<unsigned char>))0x0221B0D0)(this, arg1, arg2);
    }
    void putIntArray(const mstd::wstring &arg1, arrayWithLength<int> arg2)
    {
        ((void(*)(CompoundTag*,const mstd::wstring&,arrayWithLength<int>))0x0221B188)(this, arg1, arg2);
    }
    void putBoolean(const mstd::wstring &arg1, bool arg2)
    {
        ((void(*)(CompoundTag*,const mstd::wstring&,bool))0x0221B23C)(this, arg1, arg2);
    }
    char getByte(const mstd::wstring &arg1)
    {
        return ((char(*)(CompoundTag*,const mstd::wstring&))0x0221B24C)(this, arg1);
    }
    short getShort(const mstd::wstring &arg1)
    {
        return ((short(*)(CompoundTag*,const mstd::wstring&))0x0221B2E4)(this, arg1);
    }
    int getInt(const mstd::wstring &arg1)
    {
        return ((int(*)(CompoundTag*,const mstd::wstring&))0x0221B37C)(this, arg1);
    }
    long getLong(const mstd::wstring &arg1)
    {
        return ((long(*)(CompoundTag*,const mstd::wstring&))0x0221B414)(this, arg1);
    }
    float getFloat(const mstd::wstring &arg1)
    {
        return ((float(*)(CompoundTag*,const mstd::wstring&))0x0221B4B0)(this, arg1);
    }
    double getDouble(const mstd::wstring &arg1)
    {
        return ((double(*)(CompoundTag*,const mstd::wstring&))0x0221B54C)(this, arg1);
    }
    void getByteArray(const mstd::wstring &arg1)
    {
        ((void(*)(CompoundTag*,const mstd::wstring&))0x0221B5E8)(this, arg1);
    }
    void getIntArray(const mstd::wstring &arg1)
    {
        ((void(*)(CompoundTag*,const mstd::wstring&))0x0221B684)(this, arg1);
    }
    void fjSafeGetCompoundTag(const mstd::wstring &arg1)
    {
        ((void(*)(CompoundTag*,const mstd::wstring&))0x0221B91C)(this, arg1);
    }
    ListTag *getList(const mstd::wstring &arg1, int arg2)
    {
        return ((ListTag*(*)(CompoundTag*,const mstd::wstring&,int))0x0221B99C)(this, arg1, arg2);
    }
    void fjSafeGetListTag(const mstd::wstring &arg1, int arg2)
    {
        ((void(*)(CompoundTag*,const mstd::wstring&,int))0x0221BB04)(this, arg1, arg2);
    }
    bool getBoolean(const mstd::wstring &arg1)
    {
        return ((bool(*)(CompoundTag*,const mstd::wstring&))0x0221BBD8)(this, arg1);
    }
    void remove(const mstd::wstring &arg1)
    {
        ((void(*)(CompoundTag*,const mstd::wstring&))0x0221BE6C)(this, arg1);
    }
    void stripEmptyChildren()
    {
        ((void(*)(CompoundTag*))0x0221BECC)(this);
    }
    void toString(const mstd::wstring &out)
    {
        ((void(*)(CompoundTag*,const mstd::wstring&))0x0221C024)(this, out);
    }
    void print(const mstd::wstring &arg1, char *arg2, std::basic_ostream<wchar_t, std::char_traits<wchar_t>> &arg3)
    {
        ((void(*)(CompoundTag*,const mstd::wstring&,char*,std::basic_ostream<wchar_t, std::char_traits<wchar_t>>&))0x0221C048)(this, arg1, arg2, arg3);
    }
    bool isEmpty()
    {
        return ((bool(*)(CompoundTag*))0x0221C04C)(this);
    }
    CompoundTag *copy()
    {
        return ((CompoundTag*(*)(CompoundTag*))0x0221C05C)(this);
    }
    bool equals(Tag *arg1)
    {
        return ((bool(*)(CompoundTag*,Tag*))0x0221C284)(this, arg1);
    }
    bool equalsWithException(Tag *arg1, std::vector<std::basic_string<wchar_t, std::char_traits<wchar_t>, std::allocator<wchar_t>>, std::allocator<std::basic_string<wchar_t, std::char_traits<wchar_t>, std::allocator<wchar_t>>>> *arg2)
    {
        return ((bool(*)(CompoundTag*,Tag*,std::vector<std::basic_string<wchar_t, std::char_traits<wchar_t>, std::allocator<wchar_t>>, std::allocator<std::basic_string<wchar_t, std::char_traits<wchar_t>, std::allocator<wchar_t>>>>*))0x0221C428)(this, arg1, arg2);
    }
    void GetNumValidTagsAfterException(std::vector<std::basic_string<wchar_t, std::char_traits<wchar_t>, std::allocator<wchar_t>>, std::allocator<std::basic_string<wchar_t, std::char_traits<wchar_t>, std::allocator<wchar_t>>>> *arg1)
    {
        ((void(*)(CompoundTag*,std::vector<std::basic_string<wchar_t, std::char_traits<wchar_t>, std::allocator<wchar_t>>, std::allocator<std::basic_string<wchar_t, std::char_traits<wchar_t>, std::allocator<wchar_t>>>>*))0x0221C718)(this, arg1);
    }
    void merge(CompoundTag *arg1)
    {
        ((void(*)(CompoundTag*,CompoundTag*))0x0221C924)(this, arg1);
    }
};
MC_CHECK_SIZE(CompoundTag, 0x1C);

} // namespace mc
