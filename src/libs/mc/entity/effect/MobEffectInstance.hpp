#pragma once

#include "MobEffect.hpp"

namespace mc 
{

class MobEffectInstance
{

public:
    MobEffect *effect;
    int duration;
    int amplifier;
    bool field_0xC;
    bool field_0xD;
    bool ambient;
    bool visible;
    unsigned int field_0x10;

    int getDuration()
    {
        return ((int(*)(MobEffectInstance*))0x02691790)(this);
    }
    int getAmplifier()
    {
        return ((int(*)(MobEffectInstance*))0x02692DF0)(this);
    }
    static MobEffectInstance* __ct(MobEffectInstance *ptr, MobEffect *effect)
    {
        return ((MobEffectInstance*(*)(MobEffectInstance*,MobEffect*))0x02692AC4)(ptr, effect);
    }
};

} // namespace mc
