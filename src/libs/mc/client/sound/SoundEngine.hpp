#pragma once

#include <libs/mc/internal/std/string.hpp>

#include "ConsoleSoundEngine.hpp"

namespace mc_boost { template <typename T> class shared_ptr; }

namespace mc
{

class SoundEngine;
class AudioInfo;
class Options;
class File;
class Mob;

} // namespace mc

namespace mc_vtbl
{

struct VTable_SoundEngine_Functions
{
    MC_VFUNC(void, mc::SoundEngine, __dt__Fv, bool);
    MC_VFUNC(void, mc::SoundEngine, tick__FPQ2_5boost22shared_ptr__tm__5_3Mobf, mc_boost::shared_ptr<mc::Mob>*, float);
    MC_VFUNC(void, mc::SoundEngine, destroy__Fv);
    MC_VFUNC(void, mc::SoundEngine, shutdown__Fv);
    MC_VFUNC(void, mc::SoundEngine, play__FPC10SoundEventfN42P13SoundInstance, mc::SoundEvent const*, float, float, float, float, float, mc::SoundInstance*);
    MC_VFUNC(void, mc::SoundEngine, playStreaming__FPC10SoundEventfN42bT7Q2_18ConsoleSoundEngine15eAudioDelayType, mc::SoundEvent const*, float, float, float, float, float, bool, bool, mc::ConsoleSoundEngine::eAudioDelayType);
    MC_VFUNC(void, mc::SoundEngine, playUI__FPC10SoundEventfT2, mc::SoundEvent const*, float, float);
    MC_VFUNC(void, mc::SoundEngine, init__FP7Options, mc::Options*);
    MC_VFUNC(void, mc::SoundEngine, add__FRCQ2_3std78basic_string__tm__58_wQ2_3std20char_traits__tm__2_wQ2_3std18allocator__tm__2_wP4File, const mstd::wstring&, mc::File*);
    MC_VFUNC(void, mc::SoundEngine, addMusic__FRCQ2_3std78basic_string__tm__58_wQ2_3std20char_traits__tm__2_wQ2_3std18allocator__tm__2_wP4File, const mstd::wstring&, mc::File*);
    MC_VFUNC(void, mc::SoundEngine, addStreaming__FRCQ2_3std78basic_string__tm__58_wQ2_3std20char_traits__tm__2_wQ2_3std18allocator__tm__2_wP4File, const mstd::wstring&, mc::File*);
    MC_VFUNC(void, mc::SoundEngine, ConvertSoundPathToName__FRCQ2_3std78basic_string__tm__58_wQ2_3std20char_traits__tm__2_wQ2_3std18allocator__tm__2_wb, const mstd::wstring&, bool);
    MC_VFUNC(void, mc::SoundEngine, playMusicTick__Fv);
    MC_VFUNC(bool, mc::SoundEngine, GetIsPlayingStreamingCDMusic__Fv);
    MC_VFUNC(bool, mc::SoundEngine, GetIsPlayingStreamingGameMusic__Fv);
    MC_VFUNC(void, mc::SoundEngine, SetIsPlayingStreamingCDMusic__Fb, bool);
    MC_VFUNC(void, mc::SoundEngine, SetIsPlayingStreamingGameMusic__Fb, bool);
    MC_VFUNC(bool, mc::SoundEngine, GetIsPlayingEndMusic__Fv);
    MC_VFUNC(bool, mc::SoundEngine, GetIsPlayingNetherMusic__Fv);
    MC_VFUNC(void, mc::SoundEngine, SetIsPlayingEndMusic__Fb, bool);
    MC_VFUNC(void, mc::SoundEngine, SetIsPlayingNetherMusic__Fb, bool);
};

struct VTable_SoundEngine : public mc_ghs::VTable, public VTable_SoundEngine_Functions
{
};

} // namespace mc_vtbl

namespace mc
{

class SoundEngine : public ConsoleSoundEngine
{
public:
    enum eMusicType
    {
        MUSIC_TYPE_0,
        MUSIC_TYPE_1,
        MUSIC_TYPE_2,
        MUSIC_TYPE_3,
        MUSIC_TYPE_4,
        MUSIC_TYPE_5,
    };

    unsigned int field_0xB0;
    unsigned int field_0xB4;
    unsigned int field_0xB8;
    unsigned int field_0xBC;
    unsigned int field_0xC0;
    unsigned int field_0xC4;
    unsigned int field_0xC8;
    unsigned int field_0xCC;
    unsigned int field_0xD0;
    unsigned int field_0xD4;
    unsigned int field_0xD8;
    unsigned int field_0xDC;
    unsigned int field_0xE0;
    unsigned int field_0xE4;
    unsigned int field_0xE8;
    unsigned int field_0xEC;
    unsigned int field_0xF0;
    unsigned int field_0xF4;
    unsigned int field_0xF8;
    unsigned int field_0xFC;
    unsigned int field_0x100;
    unsigned int field_0x104;
    unsigned int field_0x108;
    unsigned int field_0x10C;
    unsigned int field_0x110;
    unsigned int field_0x114;
    unsigned int field_0x118;
    unsigned int field_0x11C;
    unsigned int field_0x120;
    unsigned int field_0x124;
    unsigned int field_0x128;
    unsigned int field_0x12C;
    unsigned int field_0x130;
    unsigned int field_0x134;
    unsigned int field_0x138;
    unsigned int field_0x13C;
    unsigned int field_0x140;
    unsigned int field_0x144;
    unsigned int field_0x148;
    unsigned int field_0x14C;
    unsigned int field_0x150;
    unsigned int field_0x154;
    unsigned int field_0x158;
    unsigned int field_0x15C;
    unsigned int field_0x160;
    unsigned int field_0x164;
    unsigned int field_0x168;
    unsigned int field_0x16C;
    unsigned int field_0x170;
    unsigned int field_0x174;
    unsigned int field_0x178;
    unsigned int field_0x17C;
    unsigned int field_0x180;
    unsigned int field_0x184;
    unsigned int field_0x188;
    unsigned int field_0x18C;
    unsigned int field_0x190;
    unsigned int field_0x194;
    unsigned int field_0x198;
    unsigned int field_0x19C;
    unsigned int field_0x1A0;
    unsigned int field_0x1A4;
    unsigned int field_0x1A8;
    unsigned int field_0x1AC;
    unsigned int field_0x1B0;
    unsigned int field_0x1B4;
    unsigned int field_0x1B8;
    unsigned int field_0x1BC;
    unsigned int field_0x1C0;
    unsigned int field_0x1C4;
    unsigned int field_0x1C8;
    unsigned int field_0x1CC;
    unsigned int field_0x1D0;
    unsigned int field_0x1D4;
    unsigned int field_0x1D8;
    unsigned int field_0x1DC;
    unsigned int field_0x1E0;
    unsigned int field_0x1E4;
    unsigned int field_0x1E8;
    unsigned int field_0x1EC;
    unsigned int field_0x1F0;
    unsigned int field_0x1F4;
    unsigned int field_0x1F8;
    unsigned int field_0x1FC;
    unsigned int field_0x200;
    unsigned int field_0x204;
    unsigned int field_0x208;
    unsigned int field_0x20C;
    unsigned int field_0x210;
    unsigned int field_0x214;
    unsigned int field_0x218;
    unsigned int field_0x21C;
    unsigned int field_0x220;
    unsigned int field_0x224;
    unsigned int field_0x228;
    unsigned int field_0x22C;
    unsigned int field_0x230;
    unsigned int field_0x234;
    unsigned int field_0x238;
    unsigned int field_0x23C;
    unsigned int field_0x240;
    unsigned int field_0x244;
    unsigned int field_0x248;
    unsigned int field_0x24C;
    unsigned int field_0x250;
    unsigned int field_0x254;
    unsigned int field_0x258;
    unsigned int field_0x25C;
    unsigned int field_0x260;
    unsigned int field_0x264;
    unsigned int field_0x268;
    unsigned int field_0x26C;
    unsigned int field_0x270;
    unsigned int field_0x274;
    unsigned int field_0x278;
    unsigned int field_0x27C;
    unsigned int field_0x280;
    unsigned int field_0x284;
    unsigned int field_0x288;
    unsigned int field_0x28C;
    unsigned int field_0x290;
    unsigned int field_0x294;
    unsigned int field_0x298;
    unsigned int field_0x29C;
    unsigned int field_0x2A0;
    unsigned int field_0x2A4;
    unsigned int field_0x2A8;
    unsigned int field_0x2AC;
    unsigned int field_0x2B0;
    unsigned int field_0x2B4;
    unsigned int field_0x2B8;
    unsigned int field_0x2BC;
    unsigned int field_0x2C0;
    unsigned int field_0x2C4;
    unsigned int field_0x2C8;
    unsigned int field_0x2CC;
    unsigned int field_0x2D0;
    unsigned int field_0x2D4;
    unsigned int field_0x2D8;
    unsigned int field_0x2DC;

    mc_vtbl::VTable_SoundEngine *getVTable()
    {
        return reinterpret_cast<mc_vtbl::VTable_SoundEngine*>(vtable);
    }

    static void TracksSortFunction(void const *arg1, void const *arg2)
    {
        ((void(*)(void const*,void const*))0x02ADEF64)(arg1, arg2);
    }
    void BuildTrackList(int arg1, int arg2, bool arg3)
    {
        ((void(*)(SoundEngine*,int,int,bool))0x02ADEF74)(this, arg1, arg2, arg3);
    }
    void SetStreamingSounds(int arg1, int arg2, int arg3, int arg4, int arg5, int arg6, int arg7, int arg8, int arg9, int arg10, int arg11, int arg12, int arg13, int arg14, int arg15, int arg16, int arg17, int arg18, int arg19)
    {
        ((void(*)(SoundEngine*,int,int,int,int,int,int,int,int,int,int,int,int,int,int,int,int,int,int,int))0x02ADF298)(this, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9, arg10, arg11, arg12, arg13, arg14, arg15, arg16, arg17, arg18, arg19);
    }
    void GetNextTrack(int arg1, int arg2)
    {
        ((void(*)(SoundEngine*,int,int))0x02ADF528)(this, arg1, arg2);
    }
    void SetMusicID(SoundEngine::eMusicType arg1)
    {
        ((void(*)(SoundEngine*,SoundEngine::eMusicType))0x02ADF8C0)(this, arg1);
    }
    static SoundEngine *__ct(SoundEngine *ptr)
    {
        return ((SoundEngine*(*)(SoundEngine*))0x02ADFBA0)(ptr);
    }
    void destroy()
    {
        ((void(*)(SoundEngine*))0x02ADFD94)(this);
    }
    void shutdown()
    {
        ((void(*)(SoundEngine*))0x02ADFD98)(this);
    }
    void play(SoundEvent const *arg1, float arg2, float arg3, float arg4, float arg5, float arg6, SoundInstance *arg7)
    {
        ((void(*)(SoundEngine*,SoundEvent const*,float,float,float,float,float,SoundInstance*))0x02ADFDAC)(this, arg1, arg2, arg3, arg4, arg5, arg6, arg7);
    }
    void GetMusicToPlay()
    {
        ((void(*)(SoundEngine*))0x02ADFFEC)(this);
    }
    void SetMusicID(const mstd::wstring &arg1)
    {
        ((void(*)(SoundEngine*,const mstd::wstring&))0x02AE0480)(this, arg1);
    }
    void playStreaming(
        SoundEvent const *arg1,
        float arg2 = -158.0f, float arg3 = 4.0f, float arg4 = -82.0f, float arg5 = 1.0f, float arg6 = 1.0f,
        bool arg7 = 1, bool arg8 = 0, ConsoleSoundEngine::eAudioDelayType arg9 = AUDIO_DELAY_TYPE_1)
    {
        /*  r0: 031C697C  r1: 11B0ED60  r2: 1050A200  r3: 19304948
            r4: 18CE75B0  r5: 00000001  r6: 00000000  r7: 00000001
            r8: 192FD048  r9: 107EFC04 r10: 109D5C6B r11: 108E0000
           r12: FFFFFF62 r13: 11308A40 r14: 00000001 r15: 10AD1C58
           r16: 192FD08C r17: 108E9128 r18: 11B0F124 r19: 00000000
           r20: 000003F2 r21: 1A53C778 r22: 000008D1 r23: 00000000
           r24: 108E9120 r25: FFFFFF62 r26: 10025000 r27: 00000001
           r28: 18CE75B0 r29: 11B0EF30 r30: 00000000 r31: 1A53C700
           
            f0: 59800004  f1: C31E0000  f2: 40800000  f3: C2A40000
            f4: 3F800000  f5: 3F800000  f6: 59800003  f7: C0A68C1F
            f8: FFC00007  f9: 3F800000 f10: 59800003 f11: 59800003
           f12: 40800000 f13: C2A40000 f14: 44009000 f15: 3F000000
           f16: 59800004 f17: 3F800000 f18: 3B000000 f19: 42D00000
           f20: 00000000 f21: 41200000 f22: 43520000 f23: 00000000
           f24: 41280000 f25: 44318000 f26: BF7BE8B7 f27: 3F800000
           f28: 00000000 f29: 3F000000 f30: 3F000000 f31: 41800000 */
        ((void(*)(SoundEngine*,SoundEvent const*,float,float,float,float,float,bool,bool,ConsoleSoundEngine::eAudioDelayType))0x02AE0644)(this, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9);
    }
    void playUI(SoundEvent const *arg1, float arg2, float arg3)
    {
        ((void(*)(SoundEngine*,SoundEvent const*,float,float))0x02AE0850)(this, arg1, arg2, arg3);
    }
    void updateMusicVolume(float arg1)
    {
        ((void(*)(SoundEngine*,float))0x02AE0ED8)(this, arg1);
    }
    static void OpenStreamThreadProc(void *arg1)
    {
        ((void(*)(void*))0x02AE1304)(arg1);
    }
    void getDistanceScaler(AudioInfo *arg1)
    {
        ((void(*)(SoundEngine*,AudioInfo*))0x02AE1364)(this, arg1);
    }
    static void UpdateSound(void *arg1, void *arg2, bool *arg3, int arg4, float *arg5, float *arg6, float *arg7, float *arg8)
    {
        ((void(*)(void*,void*,bool*,int,float*,float*,float*,float*))0x02AE13B8)(arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8);
    }
    static void ConfigureSound(void *arg1, void *arg2, bool *arg3, float *arg4, float *arg5, float *arg6, float *arg7, float *arg8, float *arg9)
    {
        ((void(*)(void*,void*,bool*,float*,float*,float*,float*,float*,float*))0x02AE17A0)(arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9);
    }
    void playMusicUpdate()
    {
        ((void(*)(SoundEngine*))0x02AE18D4)(this);
    }
    void playMusicTick()
    {
        ((void(*)(SoundEngine*))0x02AE3A48)(this);
    }
    void init(Options *arg1)
    {
        ((void(*)(SoundEngine*,Options*))0x02AE3A58)(this, arg1);
    }
    static void RouteToDRC(void *arg1, void *arg2)
    {
        ((void(*)(void*,void*))0x02AE3AA4)(arg1, arg2);
    }
    void updateMiles()
    {
        ((void(*)(SoundEngine*))0x02AE3AAC)(this);
    }
    void tick(mc_boost::shared_ptr<Mob> *arg1, float arg2)
    {
        ((void(*)(SoundEngine*,mc_boost::shared_ptr<Mob>*,float))0x02AE3CEC)(this, arg1, arg2);
    }
    void add(const mstd::wstring &arg1, File *arg2)
    {
        ((void(*)(SoundEngine*,const mstd::wstring&,File*))0x02AE41D4)(this, arg1, arg2);
    }
    void addMusic(const mstd::wstring &arg1, File *arg2)
    {
        ((void(*)(SoundEngine*,const mstd::wstring&,File*))0x02AE41D8)(this, arg1, arg2);
    }
    void addStreaming(const mstd::wstring &arg1, File *arg2)
    {
        ((void(*)(SoundEngine*,const mstd::wstring&,File*))0x02AE41DC)(this, arg1, arg2);
    }
    void ConvertSoundPathToName(const mstd::wstring &arg1, bool arg2)
    {
        ((void(*)(SoundEngine*,const mstd::wstring&,bool))0x02AE41E0)(this, arg1, arg2);
    }
    void FlagMusicEventStart()
    {
        ((void(*)(SoundEngine*))0x02AE45AC)(this);
    }
    void updateSoundEffectVolume(float arg1)
    {
        ((void(*)(SoundEngine*,float))0x02AE45B8)(this, arg1);
    }
    void __dt(bool disposing = true)
    {
        ((void(*)(SoundEngine*,bool))0x02B22B80)(this, disposing);
    }
};
MC_CHECK_SIZE(SoundEngine, 0x2E0);

} // namespace mc
