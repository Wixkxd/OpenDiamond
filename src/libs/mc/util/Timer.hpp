#pragma once

#include <libs/mc/internal/common.h>

namespace mc
{

class Timer
{
public:
    float ticksPerSecond;
    char padding_0x4[0x4];
    double lastTimeSeconds;
    long elapsedTicks;
    float partialTicks;
    float timerSpeed;
    float tickFraction;
    long long lastSyncTime;
    long long lastSyncTime2;
    long long timeAccum;
    double timeScale;

    static Timer *__ct(Timer *ptr, float arg2)
    {
        return ((Timer*(*)(Timer*,float))0x033A1538)(ptr, arg2);
    }
    void advanceTime()
    {
        ((void(*)(Timer*))0x033A1618)(this);
    }
};
MC_CHECK_SIZE(Timer, 0x40);

} // namespace mc
