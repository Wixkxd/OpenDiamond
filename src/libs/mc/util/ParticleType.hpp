#pragma once

#include "ePARTICLE_TYPE.hpp"
#include <libs/mc/internal/std/string.hpp>

namespace mc
{

class ParticleType
{
public:
    mstd::wstring name;
    ePARTICLE_TYPE id;
    bool overrideLimiter;
    int paramCount;

    ePARTICLE_TYPE getId()
    {
        return ((ePARTICLE_TYPE(*)(ParticleType*))0x026D8C90)(this);
    }
    static void staticCtor()
    {
        ((void(*)())0x026D8C98)();
    }
    static ParticleType *__ct(ParticleType *ptr, mstd::string const &arg2, ePARTICLE_TYPE arg3, bool arg4, int arg5)
    {
        return ((ParticleType*(*)(ParticleType*,mstd::string const&,ePARTICLE_TYPE,bool,int))0x026D99AC)(ptr, arg2, arg3, arg4, arg5);
    }
    int getParamCount()
    {
        return ((int(*)(ParticleType*))0x026D9A44)(this);
    }
    void getOverrideLimiter()
    {
        ((void(*)(ParticleType*))0x026D9A4C)(this);
    }
    static ParticleType *byId(ePARTICLE_TYPE particleType)
    {
        return ((ParticleType*(*)(ePARTICLE_TYPE))0x026D9A54)(particleType);
    }
};
MC_CHECK_SIZE(ParticleType, 0x2C);

} // namespace mc
