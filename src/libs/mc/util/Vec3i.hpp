#pragma once

#include <libs/mc/internal/UseInternalAllocator.hpp>

namespace mc
{

class Vec3i : public UseInternalAllocator
{
public:
    int x, y, z;

    static Vec3i *__ct(Vec3i *ptr, double x, double y, double z)
    {
        return ((Vec3i*(*)(Vec3i*,double,double,double))0x02A1EC10)(ptr, x, y, z);
    }
    void offset(int arg1, int arg2, int arg3)
    {
        ((void(*)(Vec3i*,int,int,int))0x02A1EDE4)(this, arg1, arg2, arg3);
    }
    void offset(Vec3i const &arg1)
    {
        ((void(*)(Vec3i*,Vec3i const&))0x02A1EE0C)(this, arg1);
    }
    void subtract(Vec3i const &arg1)
    {
        ((void(*)(Vec3i*,Vec3i const&))0x02A1EE2C)(this, arg1);
    }
    void multiply(int arg1)
    {
        ((void(*)(Vec3i*,int))0x02A1EE54)(this, arg1);
    }
    void cross(Vec3i const &arg1)
    {
        ((void(*)(Vec3i*,Vec3i const&))0x02A1EE7C)(this, arg1);
    }
    void dist(int arg1, int arg2, int arg3)
    {
        ((void(*)(Vec3i*,int,int,int))0x02A1EEC8)(this, arg1, arg2, arg3);
    }
    void dist(Vec3i const &arg1)
    {
        ((void(*)(Vec3i*,Vec3i const&))0x02A1EF58)(this, arg1);
    }
    void distSqr(double arg1, double arg2, double arg3)
    {
        ((void(*)(Vec3i*,double,double,double))0x02A1EF74)(this, arg1, arg2, arg3);
    }
    void distSqrToCenter(double arg1, double arg2, double arg3)
    {
        ((void(*)(Vec3i*,double,double,double))0x02A1EFE4)(this, arg1, arg2, arg3);
    }
    void distSqr(Vec3i const &arg1)
    {
        ((void(*)(Vec3i*,Vec3i const&))0x02A1F068)(this, arg1);
    }
};
MC_CHECK_SIZE(Vec3i, 0xC);

} // namespace mc
