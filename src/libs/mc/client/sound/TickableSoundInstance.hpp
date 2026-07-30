#pragma once

namespace mc
{

class TickableSoundInstance
{
public:
    unsigned int field_0x0;
    unsigned int field_0x4;
    unsigned int field_0x8;
    unsigned int field_0xC;
    unsigned int field_0x10;
    unsigned int field_0x14;

    static TickableSoundInstance *__ct(TickableSoundInstance *ptr)
    {
        return ((TickableSoundInstance*(*)(TickableSoundInstance*))0x02F448FC)(ptr);
    }
    void __dt(bool disposing = true)
    {
        ((void(*)(TickableSoundInstance*,bool))0x02FC78A4)(this, disposing);
    }
    static TickableSoundInstance *__ct(TickableSoundInstance *ptr, TickableSoundInstance const &arg2)
    {
        return ((TickableSoundInstance*(*)(TickableSoundInstance*,TickableSoundInstance const&))0x030953AC)(ptr, arg2);
    }
};
MC_CHECK_SIZE(TickableSoundInstance, 0x18);

} // namespace mc
