#pragma once

#include "TickableSoundInstance.hpp"

#include <libs/mc/client/sound/SoundSource.hpp>

namespace mc
{

class AbstractTickableSoundInstance;
class SoundEvent;

} // namespace mc

namespace mc_vtbl
{

struct VTable_AbstractTickableSoundInstance_Functions
{
    MC_VFUNC(void, mc::AbstractTickableSoundInstance, __ghs_thunk__xffffffd0__isStopped__29AbstractTickableSoundInstanceFv);
    MC_VFUNC(void, mc::AbstractTickableSoundInstance, __ghs_thunk__xffffffd0__stop__29AbstractTickableSoundInstanceFv);
    MC_VFUNC(void, mc::AbstractTickableSoundInstance, __pure_virtual_called);
    MC_VFUNC(void, mc::AbstractTickableSoundInstance, __ghs_thunk__xffffffd0____dt__29AbstractTickableSoundInstanceFv);
};

struct VTable_AbstractTickableSoundInstance : public mc_ghs::VTable, public VTable_AbstractTickableSoundInstance_Functions
{
};

} // namespace mc_vtbl

namespace mc
{

class AbstractTickableSoundInstance : public TickableSoundInstance
{
public:
    unsigned int field_0x18;
    unsigned int field_0x1C;
    unsigned int field_0x20;
    unsigned int field_0x24;
    unsigned int field_0x28;
    unsigned int field_0x2C;
    mc_ghs::VTable *vtable;
    unsigned int field_0x34;
    unsigned int field_0x38;
    unsigned int field_0x3C;
    unsigned int field_0x40;
    unsigned int field_0x44;
    unsigned int field_0x48;

    mc_vtbl::VTable_AbstractTickableSoundInstance *getVTable()
    {
        return reinterpret_cast<mc_vtbl::VTable_AbstractTickableSoundInstance*>(vtable);
    }

    void __dt(bool disposing = true)
    {
        ((void(*)(AbstractTickableSoundInstance*,bool))0x02F3863C)(this, disposing);
    }
    void getSound()
    {
        ((void(*)(AbstractTickableSoundInstance*))0x02F386C0)(this);
    }
    void getSource()
    {
        ((void(*)(AbstractTickableSoundInstance*))0x02F386E4)(this);
    }
    bool isLooping()
    {
        return ((bool(*)(AbstractTickableSoundInstance*))0x02F38700)(this);
    }
    void getDelay()
    {
        ((void(*)(AbstractTickableSoundInstance*))0x02F38724)(this);
    }
    void getVolume()
    {
        ((void(*)(AbstractTickableSoundInstance*))0x02F38748)(this);
    }
    void getPitch()
    {
        ((void(*)(AbstractTickableSoundInstance*))0x02F3876C)(this);
    }
    void getX()
    {
        ((void(*)(AbstractTickableSoundInstance*))0x02F38790)(this);
    }
    void getY()
    {
        ((void(*)(AbstractTickableSoundInstance*))0x02F387B4)(this);
    }
    void getZ()
    {
        ((void(*)(AbstractTickableSoundInstance*))0x02F387D8)(this);
    }
    void getAttenuation()
    {
        ((void(*)(AbstractTickableSoundInstance*))0x02F387FC)(this);
    }
    bool isStopped()
    {
        return ((bool(*)(AbstractTickableSoundInstance*))0x02F38820)(this);
    }
    void stop()
    {
        ((void(*)(AbstractTickableSoundInstance*))0x02F3883C)(this);
    }
    static AbstractTickableSoundInstance *__ct(AbstractTickableSoundInstance *ptr, SoundEvent const *arg2, SoundSource::ESoundSource arg3)
    {
        return ((AbstractTickableSoundInstance*(*)(AbstractTickableSoundInstance*,SoundEvent const*,SoundSource::ESoundSource))0x02F449E8)(ptr, arg2, arg3);
    }
    static AbstractTickableSoundInstance *__ct(AbstractTickableSoundInstance *ptr, AbstractTickableSoundInstance const &arg2)
    {
        return ((AbstractTickableSoundInstance*(*)(AbstractTickableSoundInstance*,AbstractTickableSoundInstance const&))0x030954B0)(ptr, arg2);
    }
};
MC_CHECK_SIZE(AbstractTickableSoundInstance, 0x4C);

} // namespace mc
