#pragma once

#include <libs/mc/internal/common.h>

namespace mstd { template <typename T> class vector; }

namespace mc
{

class Random;

class Mth
{
public:
    template <typename T>
    static void shuffle(mstd::vector<char> *arg1, Random &arg2);

    static void cached_atan_index(int arg1, int arg2)
    {
        ((void(*)(int,int))0x026227B4)(arg1, arg2);
    }
    static void init()
    {
        ((void(*)())0x026227C0)();
    }
    static void abs(int arg1)
    {
        ((void(*)(int))0x02622EA8)(arg1);
    }
    static void cached_atan(int arg1, int arg2)
    {
        ((void(*)(int,int))0x02622EB8)(arg1, arg2);
    }
    static void sin(float arg1)
    {
        ((void(*)(float))0x02622FC8)(arg1);
    }
    static void cos(float arg1)
    {
        ((void(*)(float))0x02623050)(arg1);
    }
    static void atan2(int arg1, int arg2)
    {
        ((void(*)(int,int))0x026230E0)(arg1, arg2);
    }
    static void fastInvSqrt(double arg1)
    {
        ((void(*)(double))0x026232D0)(arg1);
    }
    static void sqrt(float arg1)
    {
        ((void(*)(float))0x02623338)(arg1);
    }
    static void sqrt(double arg1)
    {
        ((void(*)(double))0x02623348)(arg1);
    }
    static void lfloor(double arg1)
    {
        ((void(*)(double))0x02623378)(arg1);
    }
    static void fastFloor(double arg1)
    {
        ((void(*)(double))0x02623424)(arg1);
    }
    static void abs(float arg1)
    {
        ((void(*)(float))0x02623450)(arg1);
    }
    static void abs(double arg1)
    {
        ((void(*)(double))0x02623458)(arg1);
    }
    static int clamp(int arg1, int arg2, int arg3)
    {
        return ((int(*)(int,int,int))0x02623460)(arg1, arg2, arg3);
    }
    static float clamp(float arg1, float arg2, float arg3)
    {
        return ((float(*)(float,float,float))0x02623484)(arg1, arg2, arg3);
    }
    static double clamp(double arg1, double arg2, double arg3)
    {
        return ((double(*)(double,double,double))0x026234A0)(arg1, arg2, arg3);
    }
    static float Lerp(float arg1, float arg2, float arg3)
    {
        return ((float(*)(float,float,float))0x026234B8)(arg1, arg2, arg3);
    }
    static double Lerp(double arg1, double arg2, double arg3)
    {
        return ((double(*)(double,double,double))0x026234D0)(arg1, arg2, arg3);
    }
    static double clampedLerp(double arg1, double arg2, double arg3)
    {
        return ((double(*)(double,double,double))0x026234E8)(arg1, arg2, arg3);
    }
    static void asbMax(double arg1, double arg2)
    {
        ((void(*)(double,double))0x0262351C)(arg1, arg2);
    }
    static void intFloorDiv(int arg1, int arg2)
    {
        ((void(*)(int,int))0x02623548)(arg1, arg2);
    }
    static void nextInt(Random *arg1, int arg2, int arg3)
    {
        ((void(*)(Random*,int,int))0x02623570)(arg1, arg2, arg3);
    }
    static void nextFloat(Random *arg1, float arg2, float arg3)
    {
        ((void(*)(Random*,float,float))0x026235C0)(arg1, arg2, arg3);
    }
    static void nextDouble(Random *arg1, double arg2, double arg3)
    {
        ((void(*)(Random*,double,double))0x02623634)(arg1, arg2, arg3);
    }
    static void equal(float arg1, float arg2)
    {
        ((void(*)(float,float))0x026236A8)(arg1, arg2);
    }
    static void positiveModulo(float arg1, float arg2)
    {
        ((void(*)(float,float))0x026236EC)(arg1, arg2);
    }
    static void positiveModulo(double arg1, double arg2)
    {
        ((void(*)(double,double))0x0262374C)(arg1, arg2);
    }
    static void smallestEncompassingPowerOfTwo(int arg1)
    {
        ((void(*)(int))0x026237AC)(arg1);
    }
    static void countTrailingZeros(int arg1)
    {
        ((void(*)(int))0x026237E0)(arg1);
    }
    static void wrapDegrees(float arg1)
    {
        ((void(*)(float))0x02623808)(arg1);
    }
    static void wrapDegrees(double arg1)
    {
        ((void(*)(double))0x02623880)(arg1);
    }
    static void wrapDegrees(int arg1)
    {
        ((void(*)(int))0x026238F8)(arg1);
    }
    static void clampRotateDegrees(float arg1, float arg2, float arg3)
    {
        ((void(*)(float,float,float))0x02623938)(arg1, arg2, arg3);
    }
    static void lerpRotateDegrees(float arg1, float arg2, float arg3)
    {
        ((void(*)(float,float,float))0x026239EC)(arg1, arg2, arg3);
    }
    static void createInsecureUUID(Random *arg1)
    {
        ((void(*)(Random*))0x02623A54)(arg1);
    }
    static void createInsecureUUID()
    {
        ((void(*)())0x02623C9C)();
    }
    static void pct(double arg1, double arg2, double arg3)
    {
        ((void(*)(double,double,double))0x02623CB4)(arg1, arg2, arg3);
    }
    static bool isPowerOfTwo(int arg1)
    {
        return ((bool(*)(int))0x02623CC4)(arg1);
    }
    static void ceillog2(int arg1)
    {
        ((void(*)(int))0x02623CE8)(arg1);
    }
    static void log2(int arg1)
    {
        ((void(*)(int))0x02623D5C)(arg1);
    }
    static void roundUp(int arg1, int arg2)
    {
        ((void(*)(int,int))0x02623DBC)(arg1, arg2);
    }
    static void frac(double arg1)
    {
        ((void(*)(double))0x02623DF8)(arg1);
    }
    static void getSeed(int arg1, int arg2, int arg3)
    {
        ((void(*)(int,int,int))0x02623E64)(arg1, arg2, arg3);
    }
    static void ceil(double arg1, double arg2)
    {
        ((void(*)(double,double))0x02623ED4)(arg1, arg2);
    }
    static void subtractFromLarger(float arg1, float arg2)
    {
        ((void(*)(float,float))0x02623F30)(arg1, arg2);
    }
    static void degreesDifference(float arg1, float arg2)
    {
        ((void(*)(float,float))0x02623F44)(arg1, arg2);
    }
    static void approach(float arg1, float arg2, float arg3)
    {
        ((void(*)(float,float,float))0x02623F90)(arg1, arg2, arg3);
    }
    static void approachDegrees(float arg1, float arg2, float arg3)
    {
        ((void(*)(float,float,float))0x0262405C)(arg1, arg2, arg3);
    }
    static void degreesDifferenceAbs(float arg1, float arg2)
    {
        ((void(*)(float,float))0x026240E0)(arg1, arg2);
    }
    static void almostEquals(double arg1, double arg2, double arg3)
    {
        ((void(*)(double,double,double))0x0262415C)(arg1, arg2, arg3);
    }
    static void hsvToRgb(float arg1, float arg2, float arg3)
    {
        ((void(*)(float,float,float))0x02624178)(arg1, arg2, arg3);
    }
};

// template <>
// inline void Mth::shuffle<mc_boost::shared_ptr<OceanMonumentPieces::RoomDefinition>>(mstd::vector<char> *arg1, Random &arg2)
// {
//     ((void(*)(mstd::vector<char>*,Random&))0x026D9C10)(arg1, arg2);
// }
template<>
inline void Mth::shuffle<int>(mstd::vector<char> *arg1, Random &arg2)
{
    ((void(*)(mstd::vector<char>*,Random&))0x02324EE8)(arg1, arg2);
}
// template <>
// inline void Mth::shuffle<int>(std::vector<char, std::allocator<char>> *arg1, Random &arg2)
// {
//     ((void(*)(std::vector<char, std::allocator<char>>*,Random&))0x0253FC7C)(arg1, arg2);
// }

} // namespace mc
