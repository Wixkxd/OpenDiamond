#pragma once


namespace mc
{

class Material;

class MobCategory
{
public:
    static MobCategory *__ct(void *ptr, int arg1, Material *arg2, bool arg3, bool arg4, unsigned long long arg5, bool arg6)
    {
        return ((MobCategory*(*)(void*,int,Material*,bool,bool,unsigned long long,bool))0x02610070)(ptr, arg1, arg2, arg3, arg4, arg5, arg6);
    }
    MobCategory(int arg1, Material *arg2, bool arg3, bool arg4, unsigned long long arg5, bool arg6)
    {
        ((void(*)(MobCategory*,int,Material*,bool,bool,unsigned long long,bool))0x02610070)(this, arg1, arg2, arg3, arg4, arg5, arg6);
    }
    void getMaxInstancesPerLevelWithSpawnEgg()
    {
        ((void(*)(MobCategory*))0x02610254)(this);
    }
    static void staticCtor()
    {
        ((void(*)())0x0261025C)();
    }
    static MobCategory *getCategory(unsigned long long arg1)
    {
        return ((MobCategory*(*)(unsigned long long))0x026522A0)(arg1);
    }
    void getEnumBaseClass()
    {
        ((void(*)(MobCategory*))0x02652544)(this);
    }
    void getMaxInstancesPerLevel()
    {
        ((void(*)(MobCategory*))0x02652550)(this);
    }
    void getMaxInstancesPerLevelWithBreeding()
    {
        ((void(*)(MobCategory*))0x02652558)(this);
    }
    bool isFriendly()
    {
        return ((bool(*)(MobCategory*))0x02652560)(this);
    }
    bool isSingleType()
    {
        return ((bool(*)(MobCategory*))0x02652568)(this);
    }
    bool isPersistent()
    {
        return ((bool(*)(MobCategory*))0x02652570)(this);
    }
};

}
