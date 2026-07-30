#pragma once

#include "Vec3i.hpp"

namespace mc_boost { template <typename T> class shared_ptr; }

namespace mc
{

class Direction;
class Entity;
class Rotation;
class Vec3;
class Vec3i;

class BlockPos : public Vec3i
{
public:
    static BlockPos *__ct(BlockPos *ptr)
    {
        return ((BlockPos*(*)(BlockPos*))0x020C3A54)(ptr);
    }
    static BlockPos *__ct(BlockPos *ptr, int arg2, int arg3, int arg4)
    {
        return ((BlockPos*(*)(BlockPos*,int,int,int))0x020C3AD4)(ptr, arg2, arg3, arg4);
    }
    static BlockPos *__ct(BlockPos *ptr, double arg2, double arg3, double arg4)
    {
        return ((BlockPos*(*)(BlockPos*,double,double,double))0x020C3B74)(ptr, arg2, arg3, arg4);
    }
    static BlockPos *__ct(BlockPos *ptr, mc_boost::shared_ptr<Entity> const &arg2)
    {
        return ((BlockPos*(*)(BlockPos*,mc_boost::shared_ptr<Entity> const&))0x020C3C2C)(ptr, arg2);
    }
    static BlockPos *__ct(BlockPos *ptr, Entity *arg2)
    {
        return ((BlockPos*(*)(BlockPos*,Entity*))0x020C3D38)(ptr, arg2);
    }
    static BlockPos *__ct(BlockPos *ptr, Vec3 *arg2)
    {
        return ((BlockPos*(*)(BlockPos*,Vec3*))0x020C3DB0)(ptr, arg2);
    }
    static BlockPos *__ct(BlockPos *ptr, Vec3i const &arg2)
    {
        return ((BlockPos*(*)(BlockPos*,Vec3i const&))0x020C3E28)(ptr, arg2);
    }

    BlockPos() { __ct(this); }
    BlockPos(int arg1, int arg2, int arg3) { __ct(this, arg1, arg2, arg3); }
    BlockPos(double arg1, double arg2, double arg3) { __ct(this, arg1, arg2, arg3); }
    BlockPos(mc_boost::shared_ptr<Entity> const &arg1) { __ct(this, arg1); }
    BlockPos(Entity *arg1) { __ct(this, arg1); }
    BlockPos(Vec3 *arg1) { __ct(this, arg1); }
    BlockPos(Vec3i const &arg1) { __ct(this, arg1); }
    
    bool equals(BlockPos const &arg1)
    {
        return ((bool(*)(BlockPos*,BlockPos const&))0x020C3ECC)(this, arg1);
    }
    bool equals(BlockPos const *arg1)
    {
        return ((bool(*)(BlockPos*,BlockPos const*))0x020C3F0C)(this, arg1);
    }
    int hashCode()
    {
        return ((int(*)(BlockPos*))0x020C3F5C)(this);
    }
    void randomSeed()
    {
        ((void(*)(BlockPos*))0x020C3F7C)(this);
    }
    void offset(double arg1, double arg2, double arg3)
    {
        ((void(*)(BlockPos*,double,double,double))0x020C3FC4)(this, arg1, arg2, arg3);
    }
    void offset(int arg1, int arg2, int arg3)
    {
        ((void(*)(BlockPos*,int,int,int))0x020C4070)(this, arg1, arg2, arg3);
    }
    void offset(Vec3i const &arg1)
    {
        ((void(*)(BlockPos*,Vec3i const&))0x020C40DC)(this, arg1);
    }
    void subtract(Vec3i const &arg1)
    {
        ((void(*)(BlockPos*,Vec3i const&))0x020C40FC)(this, arg1);
    }
    void multiply(int arg1)
    {
        ((void(*)(BlockPos*,int))0x020C4124)(this, arg1);
    }
    void relative(Direction const *arg1, int arg2)
    {
        ((void(*)(BlockPos*,Direction const*,int))0x020C4200)(this, arg1, arg2);
    }
    void relative(Direction const *arg1)
    {
        ((void(*)(BlockPos*,Direction const*))0x020C43A4)(this, arg1);
    }
    void rotate(Rotation *arg1)
    {
        ((void(*)(BlockPos*,Rotation*))0x020C43B8)(this, arg1);
    }
    void compressBlockPos()
    {
        ((void(*)(BlockPos*))0x020C450C)(this);
    }
    void getRandomSeed()
    {
        ((void(*)(BlockPos*))0x020C45D0)(this);
    }
    static void decompressBlockPos(long long arg1)
    {
        ((void(*)(long long))0x020C46D4)(arg1);
    }
    static void decompressBlockPosAsPointer(long long arg1)
    {
        ((void(*)(long long))0x020C482C)(arg1);
    }
    static void between(BlockPos const &arg1, BlockPos const &arg2)
    {
        ((void(*)(BlockPos const&,BlockPos const&))0x020C4A98)(arg1, arg2);
    }
    static void mutablesBetween(int arg1, int arg2, int arg3, int arg4, int arg5, int arg6)
    {
        ((void(*)(int,int,int,int,int,int))0x020C4B40)(arg1, arg2, arg3, arg4, arg5, arg6);
    }
    static void mutablesBetween(BlockPos const &arg1, BlockPos const &arg2)
    {
        ((void(*)(BlockPos const&,BlockPos const&))0x020C4B70)(arg1, arg2);
    }

    void above(int arg1)
    {
        ((void(*)(BlockPos*,int))0x020C4284)(this, arg1);
    }
    void above()
    {
        ((void(*)(BlockPos*))0x020C42A0)(this);
    }
    void below(int arg1)
    {
        ((void(*)(BlockPos*,int))0x020C42B4)(this, arg1);
    }
    void below()
    {
        ((void(*)(BlockPos*))0x020C42D0)(this);
    }
    void north(int arg1)
    {
        ((void(*)(BlockPos*,int))0x020C42E4)(this, arg1);
    }
    void north()
    {
        ((void(*)(BlockPos*))0x020C4300)(this);
    }
    void south(int arg1)
    {
        ((void(*)(BlockPos*,int))0x020C4314)(this, arg1);
    }
    void south()
    {
        ((void(*)(BlockPos*))0x020C4330)(this);
    }
    void west(int arg1)
    {
        ((void(*)(BlockPos*,int))0x020C4344)(this, arg1);
    }
    void west()
    {
        ((void(*)(BlockPos*))0x020C4360)(this);
    }
    void east(int arg1)
    {
        ((void(*)(BlockPos*,int))0x020C4374)(this, arg1);
    }
    void east()
    {
        ((void(*)(BlockPos*))0x020C4390)(this);
    }
    
    bool operator==(BlockPos const &arg1) const
    {
        return ((bool(*)(BlockPos*,BlockPos const&))0x020C4BF4)(const_cast<BlockPos*>(this), arg1);
    }
    bool operator!=(BlockPos const &arg1) const
    {
        return ((bool(*)(BlockPos*,BlockPos const&))0x020C4C04)(const_cast<BlockPos*>(this), arg1);
    }
    BlockPos &operator+(BlockPos const &arg1) const
    {
        return ((BlockPos&(*)(BlockPos*,BlockPos const&))0x020C4C38)(const_cast<BlockPos*>(this), arg1);
    }
    BlockPos &operator-(BlockPos const &arg1) const
    {
        return ((BlockPos&(*)(BlockPos*,BlockPos const&))0x020C4CB0)(const_cast<BlockPos*>(this), arg1);
    }
    BlockPos &operator-(Vec3 const *arg1) const
    {
        return ((BlockPos&(*)(BlockPos*,Vec3 const*))0x020C4D28)(const_cast<BlockPos*>(this), arg1);
    }
};

// TODO: 削除もしくは難読化の実装
class BlockPos_OB : public BlockPos
{
public:
};

} // namespace mc
