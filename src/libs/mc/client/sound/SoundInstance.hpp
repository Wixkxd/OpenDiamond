#pragma once

#include <libs/mc/internal/common.h>

namespace mc
{

class SoundInstance
{
public:
    unsigned int field_0x0;
    unsigned int field_0x4;

    enum eSoundState
    {
    };

    void setSIState(SoundInstance::eSoundState arg1)
    {
        ((void(*)(SoundInstance*,SoundInstance::eSoundState))0x03342050)(this, arg1);
    }
    bool isPending()
    {
        return ((bool(*)(SoundInstance*))0x03342058)(this);
    }
    bool isComplete()
    {
        return ((bool(*)(SoundInstance*))0x0334206C)(this);
    }
};
MC_CHECK_SIZE(SoundInstance, 0x8); // サイズ不明 多分0x8ぐらい

} // namespace mc
