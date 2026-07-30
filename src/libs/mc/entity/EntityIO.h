#pragma once

#include <libs/mc/util/MinecraftColour.hpp>
#include <libs/mc/internal/boost/shared_ptr.hpp>

namespace mc
{

class Level;
class Entity;
class ResourceLocation;

class EntityIO
{
public:
    class SpawnableMobInfo
    {
    public:
        static SpawnableMobInfo *__ct(SpawnableMobInfo *ptr, int arg2, ResourceLocation const &arg3, eMinecraftColour arg4, eMinecraftColour arg5, MC_UNDEFINED_TYPE(eMinecraftIconOverride) arg6)
        {
            return ((SpawnableMobInfo*(*)(SpawnableMobInfo*,int,ResourceLocation const&,eMinecraftColour,eMinecraftColour,MC_UNDEFINED_TYPE(eMinecraftIconOverride)))0x023A9848)(ptr, arg2, arg3, arg4, arg5, arg6);
        }
        static SpawnableMobInfo *__ct(SpawnableMobInfo *ptr, SpawnableMobInfo const &arg2)
        {
            return ((SpawnableMobInfo*(*)(SpawnableMobInfo*,SpawnableMobInfo const&))0x023A9920)(ptr, arg2);
        }
    };

    static void getKey(unsigned long long arg1)
    {
        ((void(*)(unsigned long long))0x02336354)(arg1);
    }
    static void newEntity(unsigned long long arg1, Level *arg2)
    {
        ((void(*)(unsigned long long,Level*))0x02344580)(arg1, arg2);
    }
    static void getKey(mc_boost::shared_ptr<Entity> const &arg1)
    {
        ((void(*)(mc_boost::shared_ptr<Entity> const&))0x023A7A70)(arg1);
    }
    static void getTranslationName(mstd::wstring &result, mc_boost::shared_ptr<Entity> entity)
    {
        ((void(*)(mstd::wstring&,mc_boost::shared_ptr<Entity>))0x023A7B0C)(result, entity);
    }
    static mstd::wstring getTranslationName(mc_boost::shared_ptr<Entity> entity)
    {
        mstd::wstring result;
        getTranslationName(result, entity);
        return result;
    }
    static unsigned long long byId(int id)
    {
        return ((unsigned long long(*)(int))0x023A7CCC)(id);
    }
    static unsigned long long byString(mstd::wstring const &str)
    {
        return ((unsigned long long(*)(mstd::wstring const&))0x023A7D4C)(str);
    }
    static void newEntity(int arg1, Level *arg2)
    {
        ((void(*)(int,Level*))0x023A7E04)(arg1, arg2);
    }
    static void newEntity(ResourceLocation const &arg1, Level *arg2)
    {
        ((void(*)(ResourceLocation const&,Level*))0x023A7E6C)(arg1, arg2);
    }
    static void getAllEntityTypes()
    {
        ((void(*)())0x023A7F50)();
    }
    static bool isValidEntityType(ResourceLocation const &arg1)
    {
        return ((bool(*)(ResourceLocation const&))0x023A8090)(arg1);
    }
    static void newEntity(CompoundTag *arg1, Level *arg2)
    {
        ((void(*)(CompoundTag*,Level*))0x023A8124)(arg1, arg2);
    }
    static bool isEntityOfType(mc_boost::shared_ptr<Entity> arg1, ResourceLocation const &arg2)
    {
        return ((bool(*)(mc_boost::shared_ptr<Entity>,ResourceLocation const&))0x023A88C8)(arg1, arg2);
    }
    static int getNameDisplayId(mstd::wstring const &arg1)
    {
        return ((int(*)(mstd::wstring const&))0x023A8C70)(arg1);
    }
    static void addSpawnInfo(int arg1, mstd::wstring &arg2, eMinecraftColour arg3, eMinecraftColour arg4, MC_UNDEFINED_TYPE(eMinecraftIconOverride) arg5)
    {
        ((void(*)(int,mstd::wstring&,eMinecraftColour,eMinecraftColour,MC_UNDEFINED_TYPE(eMinecraftIconOverride)))0x023A99C0)(arg1, arg2, arg3, arg4, arg5);
    }
    static void Register(Entity **(*arg1)(Level*), int arg2, mstd::wstring const &arg3, unsigned long long arg4, mstd::wstring const &arg5)
    {
        ((void(*)(Entity **(*)(Level*), int, mstd::wstring const&, unsigned long long, mstd::wstring const&))0x023AB1BC)(arg1, arg2, arg3, arg4, arg5);
    }
    static void bootStrap()
    {
        ((void(*)())0x023ABE30)();
    }
};

} // namespace mc
