#pragma once

#include <libs/mc/internal/ghs/VTable.hpp>

#include <libs/mc/client/sound/SoundInstance.hpp>
#include <libs/mc/client/sound/SoundSource.hpp>

namespace mc
{

class AbstractSoundInstance;
class SoundEvent;
class TickableSoundInstance;

} // namespace mc

namespace mc_vtbl
{

struct VTable_AbstractSoundInstance_Functions
{
    MC_VFUNC(void, mc::AbstractSoundInstance, __ghs_thunk__xffffffd0____dt__21AbstractSoundInstanceFv);
    MC_VFUNC(void, mc::AbstractSoundInstance, __pure_virtual_called);
    MC_VFUNC(void, mc::AbstractSoundInstance, __ghs_thunk__xffffffd0__getSound__21AbstractSoundInstanceFv);
    MC_VFUNC(void, mc::AbstractSoundInstance, __ghs_thunk__xffffffd0__getSource__21AbstractSoundInstanceFv);
    MC_VFUNC(void, mc::AbstractSoundInstance, __ghs_thunk__xffffffd0__isLooping__21AbstractSoundInstanceFv);
    MC_VFUNC(void, mc::AbstractSoundInstance, __ghs_thunk__xffffffd0__getDelay__21AbstractSoundInstanceFv);
    MC_VFUNC(void, mc::AbstractSoundInstance, __ghs_thunk__xffffffd0__getVolume__21AbstractSoundInstanceFv);
    MC_VFUNC(void, mc::AbstractSoundInstance, __ghs_thunk__xffffffd0__getPitch__21AbstractSoundInstanceFv);
    MC_VFUNC(void, mc::AbstractSoundInstance, __ghs_thunk__xffffffd0__getX__21AbstractSoundInstanceFv);
    MC_VFUNC(void, mc::AbstractSoundInstance, __ghs_thunk__xffffffd0__getY__21AbstractSoundInstanceFv);
    MC_VFUNC(void, mc::AbstractSoundInstance, __ghs_thunk__xffffffd0__getZ__21AbstractSoundInstanceFv);
    MC_VFUNC(void, mc::AbstractSoundInstance, __ghs_thunk__xffffffd0__getAttenuation__21AbstractSoundInstanceFv);
};

struct VTable_AbstractSoundInstance : public mc_ghs::VTable, public VTable_AbstractSoundInstance_Functions
{
};

} // namespace mc_vtbl

namespace mc
{

class AbstractSoundInstance : public SoundInstance
{
public:
    unsigned int field_0x8;
    unsigned int field_0xC;
    unsigned int field_0x10;
    unsigned int field_0x14;
    unsigned int field_0x18;
    unsigned int field_0x1C;
    unsigned int field_0x20;
    unsigned int field_0x24;
    unsigned int field_0x28;
    unsigned int field_0x2C;
    TickableSoundInstance *tickableSoundInstance; // 未検証
    unsigned int field_0x34;
    unsigned int field_0x38;
    mc_ghs::VTable *vtable;

    mc_vtbl::VTable_AbstractSoundInstance *getVTable()
    {
        return reinterpret_cast<mc_vtbl::VTable_AbstractSoundInstance*>(vtable);
    }
    
    static AbstractSoundInstance *__ct(AbstractSoundInstance *ptr, AbstractSoundInstance const &arg2)
    {
        return ((AbstractSoundInstance*(*)(AbstractSoundInstance*,AbstractSoundInstance const&))0x02ADA76C)(ptr, arg2);
    }
    void __dt(bool disposing = true)
    {
        ((void(*)(AbstractSoundInstance*,bool))0x02B228E4)(this, disposing);
    }
    void getSound()
    {
        ((void(*)(AbstractSoundInstance*))0x02F38510)(this);
    }
    void getSource()
    {
        ((void(*)(AbstractSoundInstance*))0x02F3852C)(this);
    }
    bool isLooping()
    {
        return ((bool(*)(AbstractSoundInstance*))0x02F38548)(this);
    }
    int getDelay()
    {
        return ((int(*)(AbstractSoundInstance*))0x02F38564)(this);
    }
    float getVolume()
    {
        return ((float(*)(AbstractSoundInstance*))0x02F38580)(this);
    }
    float getPitch()
    {
        return ((float(*)(AbstractSoundInstance*))0x02F3859C)(this);
    }
    double getX()
    {
        return ((double(*)(AbstractSoundInstance*))0x02F385B8)(this);
    }
    double getY()
    {
        return ((double(*)(AbstractSoundInstance*))0x02F385D4)(this);
    }
    double getZ()
    {
        return ((double(*)(AbstractSoundInstance*))0x02F385F0)(this);
    }
    void getAttenuation()
    {
        ((void(*)(AbstractSoundInstance*))0x02F3860C)(this);
    }
    static AbstractSoundInstance *__ct(AbstractSoundInstance *ptr, SoundEvent const *arg2, SoundSource::ESoundSource arg3)
    {
        return ((AbstractSoundInstance*(*)(AbstractSoundInstance*,SoundEvent const*,SoundSource::ESoundSource))0x02F447C0)(ptr, arg2, arg3);
    }
};
MC_CHECK_SIZE(AbstractSoundInstance, 0x40);

} // namespace mc
