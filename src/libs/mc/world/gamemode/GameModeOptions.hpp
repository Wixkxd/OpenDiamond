#pragma once

#include <libs/mc/internal/std/string.hpp>

namespace mc
{

enum class eCustomGameModeHostOption
{
    GLIDE_POWERUPS = 6,
    GLIDE_SOLO = 14
};

class GameModeOptions
{
public:
    unsigned int field_0x0;

    // わからん多分これで合ってる
    static GameModeOptions *GetSetting()
    {
        return ((GameModeOptions*(*)())0x02CE336C)();
    }
    int Get(eCustomGameModeHostOption arg1)
    {
        return ((int(*)(GameModeOptions*,eCustomGameModeHostOption))0x02C22580)(this, arg1);
    }
    // 返却型不明
    static unsigned int parse(mstd::wstring &arg1)
    {
        return ((unsigned int (*)(mstd::wstring &))0x02C2D1E4)(arg1);
    }
    static GameModeOptions *__ct(GameModeOptions *ptr)
    {
        return ((GameModeOptions*(*)(GameModeOptions*))0x02C2D338)(ptr);
    }
    static GameModeOptions *__ct(GameModeOptions *ptr, unsigned int arg2)
    {
        return ((GameModeOptions*(*)(GameModeOptions*,unsigned int))0x02C2D380)(ptr, arg2);
    }
    void Set(eCustomGameModeHostOption arg1, unsigned int arg2)
    {
        ((void(*)(GameModeOptions*,eCustomGameModeHostOption,unsigned int))0x02C2D3D0)(this, arg1, arg2);
    }
};
MC_CHECK_SIZE(GameModeOptions, 0x4);

} // namespace mc
