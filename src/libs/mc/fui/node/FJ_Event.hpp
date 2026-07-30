#pragma once

namespace mc
{

enum class eFJEventType
{
    ZERO = 0,
    ONE = 1,
    FOCUS_IN = 2,
    FOCUS_OUT = 3,
    ADDED_TO_STAGE = 7,
    MOUSE_MOVE = 15
};

class FJ_Event
{
public:
    unsigned int field_0x0;
    unsigned int field_0x4;
    unsigned int field_0x8;

    static FJ_Event *__ct(FJ_Event *ptr, eFJEventType arg2, bool arg3, bool arg4)
    {
        return ((FJ_Event*(*)(FJ_Event*,eFJEventType,bool,bool))0x02AFAEF0)(ptr, arg2, arg3, arg4);
    }
};
MC_CHECK_SIZE(FJ_Event, 0xC);

} // namespace mc
