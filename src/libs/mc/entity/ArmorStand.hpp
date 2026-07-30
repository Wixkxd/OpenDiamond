#pragma once

#include "Entity.hpp"


namespace mc
{

class ArmorStand : public Entity
{
public:
    static unsigned long long GetType()
    {
        return ((unsigned long long(*)())0x020B3DBC)();
    }
    static ArmorStand *__ct(ArmorStand *ptr, Level *arg2, double arg3, double arg4, double arg5) {
        return ((ArmorStand*(*)(ArmorStand*,Level*,double,double,double))0x0202F1B8)(ptr, arg2, arg3, arg4, arg5);
    }
};

}