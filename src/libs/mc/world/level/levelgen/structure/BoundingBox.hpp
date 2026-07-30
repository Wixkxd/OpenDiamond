#pragma once

#include <libs/mc/util/Vec3i.hpp>

namespace mc
{

class Direction;
class DataOutputStream;
class DataInputStream;

class BoundingBox
{
public:
    Vec3i min;
    Vec3i max;

    static BoundingBox *__ct(BoundingBox *ptr)
    {
        return ((BoundingBox*(*)(BoundingBox*))0x0215C610)(ptr);
    }
    static BoundingBox *__ct(BoundingBox *ptr, int arg2, int arg3, int arg4, int arg5, int arg6, int arg7)
    {
        return ((BoundingBox*(*)(BoundingBox*,int,int,int,int,int,int))0x0215C66C)(ptr, arg2, arg3, arg4, arg5, arg6, arg7);
    }
    static void getUnknownBox()
    {
        ((void(*)())0x0215C6E4)();
    }
    static void orientBox(int arg1, int arg2, int arg3, int arg4, int arg5, int arg6, int arg7, int arg8, int arg9, Direction const *arg10)
    {
        ((void(*)(int,int,int,int,int,int,int,int,int,Direction const*))0x0215C714)(arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9, arg10);
    }
    static void createProper(int arg1, int arg2, int arg3, int arg4, int arg5, int arg6)
    {
        ((void(*)(int,int,int,int,int,int))0x0215C8D4)(arg1, arg2, arg3, arg4, arg5, arg6);
    }
    static BoundingBox *__ct(BoundingBox *ptr, BoundingBox *arg2)
    {
        return ((BoundingBox*(*)(BoundingBox*,BoundingBox*))0x0215C958)(ptr, arg2);
    }
    static BoundingBox *__ct(BoundingBox *ptr, int arg2, int arg3, int arg4, int arg5)
    {
        return ((BoundingBox*(*)(BoundingBox*,int,int,int,int))0x0215C9D4)(ptr, arg2, arg3, arg4, arg5);
    }
    void intersects(BoundingBox *arg1)
    {
        ((void(*)(BoundingBox*,BoundingBox*))0x0215CA64)(this, arg1);
    }
    void intersects(Vec3i arg1, Vec3i arg2)
    {
        ((void(*)(BoundingBox*,Vec3i,Vec3i))0x0215CAD8)(this, arg1, arg2);
    }
    void intersects(int arg1, int arg2, int arg3, int arg4)
    {
        ((void(*)(BoundingBox*,int,int,int,int))0x0215CB4C)(this, arg1, arg2, arg3, arg4);
    }
    void expand(BoundingBox *arg1)
    {
        ((void(*)(BoundingBox*,BoundingBox*))0x0215CB90)(this, arg1);
    }
    void move(int arg1, int arg2, int arg3)
    {
        ((void(*)(BoundingBox*,int,int,int))0x0215CC6C)(this, arg1, arg2, arg3);
    }
    bool isInside(Vec3i arg1)
    {
        return ((bool(*)(BoundingBox*,Vec3i))0x0215CCB8)(this, arg1);
    }
    void getXSpan()
    {
        ((void(*)(BoundingBox*))0x0215CD1C)(this);
    }
    void getYSpan()
    {
        ((void(*)(BoundingBox*))0x0215CD30)(this);
    }
    void getZSpan()
    {
        ((void(*)(BoundingBox*))0x0215CD44)(this);
    }
    void getCenter()
    {
        ((void(*)(BoundingBox*))0x0215CD58)(this);
    }
    void write(DataOutputStream *arg1)
    {
        ((void(*)(BoundingBox*,DataOutputStream*))0x0215CE04)(this, arg1);
    }
    void read(DataInputStream *arg1)
    {
        ((void(*)(BoundingBox*,DataInputStream*))0x0215CEC8)(this, arg1);
    }
};
MC_CHECK_SIZE(BoundingBox, 0x18);

} // namespace
