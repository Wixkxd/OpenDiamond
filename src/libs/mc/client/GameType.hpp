#pragma once

#include <libs/mc/internal/std/string.hpp>

namespace mc
{

class Abilities;

class GameType
{
public:
    int id;
    mstd::wstring labelString;
    mstd::wstring sliderLabelString;
    int label;
    int sliderLabel;

    static const GameType *&NONE;
    static const GameType *&SURVIVAL;
    static const GameType *&CREATIVE;
    static const GameType *&ADVENTURE;
    static const GameType *&SPECTATOR;
    static const GameType *&LOBBY;

    static GameType *__ct(GameType *ptr, int id, const mstd::wstring &label, const mstd::wstring &sliderLabel, int arg5, int arg6)
    {
        return ((GameType*(*)(GameType*,int,const mstd::wstring&,const mstd::wstring&,int,int))0x02456638)(ptr, id, label, sliderLabel, arg5, arg6);
    }
    static void staticCtor()
    {
        ((void(*)())0x02456704)();
    }
    int getId()
    {
        return ((unsigned int(*)(GameType*))0x02456DCC)(this);
    }
    int getLabel()
    {
        return ((int(*)(GameType*))0x02456DD4)(this);
    }
    int getSliderLabel()
    {
        return ((int(*)(GameType*))0x02456DDC)(this);
    }
    bool isBlockPlacingRestricted()
    {
        return ((bool(*)(GameType*))0x02456DE4)(this);
    }
    void updatePlayerAbilities(Abilities *abilities)
    {
        ((void(*)(GameType*,Abilities*))0x02456E24)(this, abilities);
    }
    bool isCreative()
    {
        return ((bool(*)(GameType*))0x02456F24)(this);
    }
    bool isSurvival()
    {
        return ((bool(*)(GameType*))0x02456F54)(this);
    }
    static const GameType *byId(int id, const GameType *gameType)
    {
        return ((const GameType*(*)(int,const GameType*))0x02456F84)(id, gameType);
    }
    static const GameType *byId(int id)
    {
        return ((const GameType*(*)(int))0x02457008)(id);
    }
};
MC_CHECK_SIZE(GameType, 0x4C);

} // namespace mc
