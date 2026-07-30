#pragma once

namespace mc
{

class LevelSource
{
public:
    void __dt(bool disposing = true)
    {
        ((void(*)(LevelSource*,bool))0x02602534)(this, disposing);
    }
};

} // namespace mc
