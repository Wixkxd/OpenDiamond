#pragma once

#include <libs/mc/internal/common.h>

namespace mc
{

class Difficulty
{
public:
    int id;
    int key;

    static const Difficulty *&PEACEFUL;
    static const Difficulty *&EASY;
    static const Difficulty *&NORMAL;
    static const Difficulty *&HARD;

    int getId()
    {
        return ((int(*)(Difficulty*))0x0228DEB8)(this);
    }
    static Difficulty *__ct(Difficulty *ptr, int id, int key)
    {
        return ((Difficulty*(*)(Difficulty*,int,int))0x0229EE28)(ptr, id, key);
    }
    static Difficulty *byId(int id)
    {
        return ((Difficulty*(*)(int))0x0229EE88)(id);
    }
    int getKey()
    {
        return ((int(*)(Difficulty*))0x0229EEB0)(this);
    }
};
MC_CHECK_SIZE(Difficulty, 0x8);

} // namespace mc
