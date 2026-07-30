#pragma once

#include <libs/mc/rendering/TextureName.hpp>
#include <libs/mc/util/ArrayWithLength.hpp>
#include <libs/mc/internal/std/string.hpp>
#include <libs/mc/internal/ghs/VTable.hpp>
#include <libs/mc/internal/UseInternalAllocator.hpp>

namespace mc
{

class ResourceLocation;

} // namespace mc

namespace mc_vtbl
{

class VTable_ResourceLocation_Functions
{
    MC_VFUNC(void, mc::ResourceLocation, __dt__Fv, bool);
    MC_VFUNC(void, mc::ResourceLocation, toString__CFv, const mstd::wstring&);
};

class VTable_ResourceLocation : public mc_ghs::VTable, public VTable_ResourceLocation_Functions
{
};
    
} // namespace mc_vtbl

namespace mc
{

class ResourceLocation : public UseInternalAllocator
{
public:
    arrayWithLength<int> textures;
    mstd::wstring path;
    mstd::wstring domain;
    unsigned int field_0x48;
    mc_vtbl::VTable_ResourceLocation *vtable;

    ResourceLocation(const mstd::wstring &domain, const mstd::wstring &path)
    {
        __ct(this, domain, path);
    }
    void _init(ResourceLocation const &arg1)
    {
        ((void(*)(ResourceLocation*,ResourceLocation const&))0x0325027C)(this, arg1);
    }
    static ResourceLocation *__ct(ResourceLocation *ptr, ResourceLocation const &arg2)
    {
        return ((ResourceLocation*(*)(ResourceLocation*,ResourceLocation const&))0x0325041C)(ptr, arg2);
    }
    ResourceLocation &operator=(ResourceLocation const &arg1)
    {
        return ((ResourceLocation&(*)(ResourceLocation*,ResourceLocation const&))0x032504C0)(this, arg1);
    }
    static ResourceLocation *__ct(ResourceLocation *ptr)
    {
        return ((ResourceLocation*(*)(ResourceLocation*))0x032504FC)(ptr);
    }
    static ResourceLocation *__ct(ResourceLocation *ptr, _TEXTURE_NAME arg2)
    {
        return ((ResourceLocation*(*)(ResourceLocation*,_TEXTURE_NAME))0x032505FC)(ptr, arg2);
    }
    static void decompose(const mstd::wstring &arg1)
    {
        ((void(*)(const mstd::wstring&))0x0325087C)(arg1);
    }
    static ResourceLocation *__ct(ResourceLocation *ptr, const mstd::wstring &arg2)
    {
        return ((ResourceLocation*(*)(ResourceLocation*,const mstd::wstring&))0x03250B1C)(ptr, arg2);
    }
    static ResourceLocation *__ct(ResourceLocation *ptr, const mstd::wstring &arg2, const mstd::wstring &arg3)
    {
        return ((ResourceLocation*(*)(ResourceLocation*,const mstd::wstring&,const mstd::wstring&))0x03250D30)(ptr, arg2, arg3);
    }
    static ResourceLocation *__ct(ResourceLocation *ptr, arrayWithLength<int> arg2)
    {
        return ((ResourceLocation*(*)(ResourceLocation*,arrayWithLength<int>))0x03250E48)(ptr, arg2);
    }
    void __dt(bool disposing = true)
    {
        ((void(*)(ResourceLocation*,bool))0x03251020)(this, disposing);
    }
    mstd::wstring &getNamespace()
    {
        return ((mstd::wstring&(*)(ResourceLocation*))0x03251110)(this);
    }
    mstd::wstring &getPath()
    {
        return ((mstd::wstring&(*)(ResourceLocation*))0x03251224)(this);
    }
    bool isDefault()
    {
        return ((bool(*)(ResourceLocation*))0x0325122C)(this);
    }
    int getTexture()
    {
        return ((int(*)(ResourceLocation*))0x0325132C)(this);
    }
    int getTexture(int index)
    {
        return ((int(*)(ResourceLocation*,int))0x03251338)(this, index);
    }
    unsigned int getTextureCount()
    {
        return ((unsigned int(*)(ResourceLocation*))0x03251348)(this);
    }
    bool isPreloaded()
    {
        return ((bool(*)(ResourceLocation*))0x03251350)(this);
    }
    void toString(mstd::wstring &result)
    {
        ((void(*)(ResourceLocation*,mstd::wstring&))0x03251548)(this, result);
    }
    mstd::wstring toString()
    {
        mstd::wstring result;
        toString(result);
        return result;
    }
    int hashCode()
    {
        return ((int(*)(ResourceLocation*))0x0325179C)(this);
    }
    bool equals(ResourceLocation const *arg1)
    {
        return ((bool(*)(ResourceLocation*,ResourceLocation const*))0x03251818)(this, arg1);
    }

    void invoke___dt(bool arg1) { getVTable()->__dt__Fv(this, arg1); }
    void invoke_toString(mstd::wstring &result) { getVTable()->toString__CFv(this, result); }
    mstd::wstring invoke_toString() { mstd::wstring result; invoke_toString(result); return result; }
};
MC_CHECK_SIZE(ResourceLocation, 0x50);

} // namespace mc
