#pragma once

#include <libs/mc/internal/ghs/VTable.hpp>

#include "SoundSource.hpp"

namespace mc
{

class ConsoleSoundEngine;
class SoundEvent;
class SoundInstance;

} // namespace mc

namespace mc_vtbl
{

struct VTable_ConsoleSoundEngine_Functions
{
    MC_VFUNC(void, mc::ConsoleSoundEngine, __dt__Fv, bool);
    MC_VFUNC(void, mc::ConsoleSoundEngine, __pure_virtual_called);
    MC_VFUNC(void, mc::ConsoleSoundEngine, __pure_virtual_called_1);
    MC_VFUNC(void, mc::ConsoleSoundEngine, __pure_virtual_called_2);
    MC_VFUNC(void, mc::ConsoleSoundEngine, __pure_virtual_called_3);
    MC_VFUNC(void, mc::ConsoleSoundEngine, __pure_virtual_called_4);
    MC_VFUNC(void, mc::ConsoleSoundEngine, __pure_virtual_called_5);
    MC_VFUNC(void, mc::ConsoleSoundEngine, __pure_virtual_called_6);
    MC_VFUNC(void, mc::ConsoleSoundEngine, __pure_virtual_called_7);
    MC_VFUNC(void, mc::ConsoleSoundEngine, __pure_virtual_called_8);
    MC_VFUNC(void, mc::ConsoleSoundEngine, __pure_virtual_called_9);
    MC_VFUNC(void, mc::ConsoleSoundEngine, __pure_virtual_called_10);
    MC_VFUNC(void, mc::ConsoleSoundEngine, __pure_virtual_called_11);
    MC_VFUNC(bool, mc::ConsoleSoundEngine, GetIsPlayingStreamingCDMusic__Fv);
    MC_VFUNC(bool, mc::ConsoleSoundEngine, GetIsPlayingStreamingGameMusic__Fv);
    MC_VFUNC(void, mc::ConsoleSoundEngine, SetIsPlayingStreamingCDMusic__Fb, bool);
    MC_VFUNC(void, mc::ConsoleSoundEngine, SetIsPlayingStreamingGameMusic__Fb, bool);
    MC_VFUNC(bool, mc::ConsoleSoundEngine, GetIsPlayingEndMusic__Fv);
    MC_VFUNC(bool, mc::ConsoleSoundEngine, GetIsPlayingNetherMusic__Fv);
    MC_VFUNC(void, mc::ConsoleSoundEngine, SetIsPlayingEndMusic__Fb, bool);
    MC_VFUNC(void, mc::ConsoleSoundEngine, SetIsPlayingNetherMusic__Fb, bool);
};

struct VTable_ConsoleSoundEngine : public mc_ghs::VTable, public VTable_ConsoleSoundEngine_Functions
{
};

} // namespace mc_vtbl

namespace mc
{

class ConsoleSoundEngine
{
public:
    enum eAudioDelayType
    {
        AUDIO_DELAY_TYPE_0,
        AUDIO_DELAY_TYPE_1,
    };

    class ScheduledSound
    {
    public:
        void __dt(bool disposing = true)
        {
            ((void(*)(ScheduledSound*,bool))0x02ADA704)(this, disposing);
        }
        static ScheduledSound *__ct(ScheduledSound *ptr, ScheduledSound const &arg2)
        {
            return ((ScheduledSound*(*)(ScheduledSound*,ScheduledSound const&))0x02ADA8F8)(ptr, arg2);
        }
        void getDRCClone()
        {
            ((void(*)(ScheduledSound*))0x02ADAA1C)(this);
        }
        static ScheduledSound *__ct(ScheduledSound *ptr, SoundEvent const *arg2, SoundSource::ESoundSource arg3, float arg4, float arg5, float arg6, float arg7, float arg8, int arg9)
        {
            return ((ScheduledSound*(*)(ScheduledSound*,SoundEvent const*,SoundSource::ESoundSource,float,float,float,float,float,int))0x02ADEBD8)(ptr, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9);
        }
    };

    unsigned int field_0x0;
    unsigned int field_0x4;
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
    unsigned int field_0x30;
    unsigned int field_0x34;
    unsigned int field_0x38;
    unsigned int field_0x3C;
    unsigned int field_0x40;
    unsigned int field_0x44;
    unsigned int field_0x48;
    unsigned int field_0x4C;
    unsigned int field_0x50;
    unsigned int field_0x54;
    unsigned int field_0x58;
    unsigned int field_0x5C;
    unsigned int field_0x60;
    unsigned int field_0x64;
    unsigned int field_0x68;
    unsigned int field_0x6C;
    unsigned int field_0x70;
    unsigned int field_0x74;
    unsigned int field_0x78;
    unsigned int field_0x7C;
    unsigned int field_0x80;
    unsigned int field_0x84;
    unsigned int field_0x88;
    unsigned int field_0x8C;
    unsigned int field_0x90;
    unsigned int field_0x94;
    unsigned int field_0x98;
    unsigned int field_0x9C;
    unsigned int field_0xA0;
    unsigned int field_0xA4;
    unsigned int field_0xA8;
    mc_ghs::VTable *vtable;

    mc_vtbl::VTable_ConsoleSoundEngine *getVTable()
    {
        return reinterpret_cast<mc_vtbl::VTable_ConsoleSoundEngine*>(vtable);
    }

    static ConsoleSoundEngine *__ct(ConsoleSoundEngine *ptr)
    {
        return ((ConsoleSoundEngine*(*)(ConsoleSoundEngine*))0x02ADB550)(ptr);
    }
    void __dt(bool disposing = true)
    {
        ((void(*)(ConsoleSoundEngine*,bool))0x02ADBAD8)(this, disposing);
    }
    void updateSystemMusicPlaying(bool arg1)
    {
        ((void(*)(ConsoleSoundEngine*,bool))0x02ADBBA8)(this, arg1);
    }
    void getMasterMusicVolume()
    {
        ((void(*)(ConsoleSoundEngine*))0x02ADBBB0)(this);
    }
    void setMasterMusicVolume(float arg1)
    {
        ((void(*)(ConsoleSoundEngine*,float))0x02ADBBD0)(this, arg1);
    }
    void getMasterSoundEffectVolume()
    {
        ((void(*)(ConsoleSoundEngine*))0x02ADBBD8)(this);
    }
    void setMasterSoundEffectVolume(float arg1)
    {
        ((void(*)(ConsoleSoundEngine*,float))0x02ADBBE0)(this, arg1);
    }
    void LimitMusicVolume()
    {
        ((void(*)(ConsoleSoundEngine*))0x02ADBBE8)(this);
    }
    void RemoveMusicVolumeLimit()
    {
        ((void(*)(ConsoleSoundEngine*))0x02ADBCB8)(this);
    }
    void GetIsPlayingStreamingCDMusic()
    {
        ((void(*)(ConsoleSoundEngine*))0x02ADBDAC)(this);
    }
    void GetIsPlayingStreamingGameMusic()
    {
        ((void(*)(ConsoleSoundEngine*))0x02ADBDB4)(this);
    }
    void SetIsPlayingStreamingCDMusic(bool arg1)
    {
        ((void(*)(ConsoleSoundEngine*,bool))0x02ADBDBC)(this, arg1);
    }
    void SetIsPlayingStreamingGameMusic(bool arg1)
    {
        ((void(*)(ConsoleSoundEngine*,bool))0x02ADBDC4)(this, arg1);
    }
    void GetIsPlayingEndMusic()
    {
        ((void(*)(ConsoleSoundEngine*))0x02ADBDCC)(this);
    }
    void GetIsPlayingNetherMusic()
    {
        ((void(*)(ConsoleSoundEngine*))0x02ADBDD4)(this);
    }
    void SetIsPlayingEndMusic(bool arg1)
    {
        ((void(*)(ConsoleSoundEngine*,bool))0x02ADBDDC)(this, arg1);
    }
    void SetIsPlayingNetherMusic(bool arg1)
    {
        ((void(*)(ConsoleSoundEngine*,bool))0x02ADBDE4)(this, arg1);
    }
    void playInstance(SoundInstance *arg1)
    {
        ((void(*)(ConsoleSoundEngine*,SoundInstance*))0x02ADDD00)(this, arg1);
    }
    void play(SoundInstance *arg1)
    {
        ((void(*)(ConsoleSoundEngine*,SoundInstance*))0x02ADDEFC)(this, arg1);
    }
    void stopAll()
    {
        ((void(*)(ConsoleSoundEngine*))0x02ADDF6C)(this);
    }
    void tick()
    {
        ((void(*)(ConsoleSoundEngine*))0x02ADE454)(this);
    }
    void schedule(SoundEvent const *arg1, SoundSource::ESoundSource arg2, float arg3, float arg4, float arg5, float arg6, float arg7, int arg8)
    {
        ((void(*)(ConsoleSoundEngine*,SoundEvent const*,SoundSource::ESoundSource,float,float,float,float,float,int))0x02ADEDAC)(this, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8);
    }
};
MC_CHECK_SIZE(ConsoleSoundEngine, 0xB0);

} // namespace mc
