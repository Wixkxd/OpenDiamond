#pragma once

#include "../Vec3.hpp"

namespace mc
{

class BlockPos;
class HitResult;

class AABB
{
public:
    class ThreadStorage
    {
    public:
        AABB *storage;
        unsigned int field_0x0;

        static ThreadStorage *__ct(ThreadStorage *ptr)
        {
            return ((ThreadStorage*(*)(ThreadStorage*))0x0200C6F4)(ptr);
        }
        void __dt(bool disposing = true)
        {
            ((void(*)(ThreadStorage*,bool))0x0200C84C)(this, disposing);
        }
    };
    
    Vec3 min;
    Vec3 max;

    AABB() = default;

    AABB(const Vec3 &min, const Vec3 &max)
        : min(min), max(max)
    {
    }

    AABB(double minX, double minY, double minZ, double maxX, double maxY, double maxZ)
        : min(minX, minY, minZ), max(maxX, maxY, maxZ)
    {
    }

    void setPos(double x, double y, double z);
    void setPos(const BlockPos &blockPos);
    void setPos(const Vec3 &vec3);

    static void CreateNewThreadStorage()
    {
        ((void(*)())0x0200C76C)();
    }
    static void UseDefaultThreadStorage()
    {
        ((void(*)())0x0200C82C)();
    }
    static void ReleaseThreadStorage()
    {
        ((void(*)())0x0200C8C8)();
    }
    static AABB *__ct(AABB *ptr, double arg2, double arg3, double arg4, double arg5, double arg6, double arg7)
    {
        return ((AABB*(*)(AABB*,double,double,double,double,double,double))0x0200C920)(ptr, arg2, arg3, arg4, arg5, arg6, arg7);
    }
    static AABB *newPermanent(double arg1, double arg2, double arg3, double arg4, double arg5, double arg6)
    {
        return ((AABB*(*)(double,double,double,double,double,double))0x0200CA30)(arg1, arg2, arg3, arg4, arg5, arg6);
    }
    static AABB *newPermanent(BlockPos const &arg1)
    {
        return ((AABB*(*)(BlockPos const&))0x0200CA44)(arg1);
    }
    static AABB *newPermanent(BlockPos const &arg1, BlockPos const &arg2)
    {
        return ((AABB*(*)(BlockPos const&,BlockPos const&))0x0200CAF8)(arg1, arg2);
    }
    static AABB *newPermanent(AABB const *arg1)
    {
        return ((AABB*(*)(AABB const*))0x0200CBAC)(arg1);
    }
    static void clearPool()
    {
        ((void(*)())0x0200CBD4)();
    }
    static void resetPool()
    {
        ((void(*)())0x0200CBD8)();
    }
    void set(double arg1, double arg2, double arg3, double arg4, double arg5, double arg6)
    {
        ((void(*)(AABB*,double,double,double,double,double,double))0x0200CBDC)(this, arg1, arg2, arg3, arg4, arg5, arg6);
    }
    static AABB *newTemp(double arg1, double arg2, double arg3, double arg4, double arg5, double arg6)
    {
        return ((AABB*(*)(double,double,double,double,double,double))0x0200CC1C)(arg1, arg2, arg3, arg4, arg5, arg6);
    }
    static AABB *newTemp(BlockPos const &arg1)
    {
        return ((AABB*(*)(BlockPos const&))0x0200CD48)(arg1);
    }
    static AABB *newTemp(BlockPos const &arg1, BlockPos const &arg2)
    {
        return ((AABB*(*)(BlockPos const&,BlockPos const&))0x0200CDFC)(arg1, arg2);
    }
    static AABB *newTemp(AABB const *arg1)
    {
        return ((AABB*(*)(AABB const*))0x0200CEB0)(arg1);
    }
    void setMaxY(double arg1)
    {
        ((void(*)(AABB*,double))0x0200CED8)(this, arg1);
    }
    void equals(AABB const *arg1)
    {
        ((void(*)(AABB*,AABB const*))0x0200CF04)(this, arg1);
    }
    void set(AABB const *arg1)
    {
        ((void(*)(AABB*,AABB const*))0x0200CF7C)(this, arg1);
    }
    void contract(double arg1, double arg2, double arg3)
    {
        ((void(*)(AABB*,double,double,double))0x0200CFB0)(this, arg1, arg2, arg3);
    }
    void expand(double arg1, double arg2, double arg3)
    {
        ((void(*)(AABB*,double,double,double))0x0200D05C)(this, arg1, arg2, arg3);
    }
    AABB *grow(double arg1, double arg2, double arg3)
    {
        return ((AABB*(*)(AABB*,double,double,double))0x0200D0E0)(this, arg1, arg2, arg3);
    }
    AABB *grow(double arg1)
    {
        return ((AABB*(*)(AABB*,double))0x0200D128)(this, arg1);
    }
    void intersect(AABB const *arg1)
    {
        ((void(*)(AABB*,AABB const*))0x0200D140)(this, arg1);
    }
    void minmax(AABB const *arg1)
    {
        ((void(*)(AABB*,AABB const*))0x0200D1B0)(this, arg1);
    }
    static void minmax(double arg1, double arg2, double arg3, double arg4, double arg5, double arg6)
    {
        ((void(*)(double,double,double,double,double,double))0x0200D220)(arg1, arg2, arg3, arg4, arg5, arg6);
    }
    AABB *move(double arg1, double arg2, double arg3)
    {
        return ((AABB*(*)(AABB*,double,double,double))0x0200D260)(this, arg1, arg2, arg3);
    }
    AABB *move(BlockPos const &arg1)
    {
        return ((AABB*(*)(AABB*,BlockPos const&))0x0200D2AC)(this, arg1);
    }
    AABB *move(Vec3 const &arg1)
    {
        return ((AABB*(*)(AABB*,Vec3 const&))0x0200D354)(this, arg1);
    }
    double clipXCollide(AABB const *arg1, double arg2)
    {
        return ((double(*)(AABB*,AABB const*,double))0x0200D370)(this, arg1, arg2);
    }
    double clipYCollide(AABB const *arg1, double arg2)
    {
        return ((double(*)(AABB*,AABB const*,double))0x0200D410)(this, arg1, arg2);
    }
    double clipZCollide(AABB const *arg1, double arg2)
    {
        return ((double(*)(AABB*,AABB const*,double))0x0200D4B0)(this, arg1, arg2);
    }
    bool intersects(double arg1, double arg2, double arg3, double arg4, double arg5, double arg6)
    {
        return ((bool(*)(AABB*,double,double,double,double,double,double))0x0200D550)(this, arg1, arg2, arg3, arg4, arg5, arg6);
    }
    bool intersectsInner(AABB const *arg1)
    {
        return ((bool(*)(AABB*,AABB const*))0x0200D5A8)(this, arg1);
    }
    bool intersects(Vec3 *arg1, Vec3 *arg2)
    {
        return ((bool(*)(AABB*,Vec3*,Vec3*))0x0200D618)(this, arg1, arg2);
    }
    bool contains(double arg1, double arg2, double arg3)
    {
        return ((bool(*)(AABB*,double,double,double))0x0200D664)(this, arg1, arg2, arg3);
    }
    bool contains(Vec3 *arg1)
    {
        return ((bool(*)(AABB*,Vec3*))0x0200D6BC)(this, arg1);
    }
    bool contains(BlockPos const &arg1)
    {
        return ((bool(*)(AABB*,BlockPos const&))0x0200D6D8)(this, arg1);
    }
    bool containsIncludingLowerBound(Vec3 *arg1)
    {
        return ((bool(*)(AABB*,Vec3*))0x0200D750)(this, arg1);
    }
    double getSize()
    {
        return ((double(*)(AABB*))0x0200D7B4)(this);
    }
    void shrink(double arg1, double arg2, double arg3)
    {
        ((void(*)(AABB*,double,double,double))0x0200D7F0)(this, arg1, arg2, arg3);
    }
    void shrink(double arg1)
    {
        ((void(*)(AABB*,double))0x0200D80C)(this, arg1);
    }
    void insideYZ(Vec3 *arg1)
    {
        ((void(*)(AABB*,Vec3*))0x0200D820)(this, arg1);
    }
    void collideWithXPlane(double arg1, Vec3 *arg2, Vec3 *arg3)
    {
        ((void(*)(AABB*,double,Vec3*,Vec3*))0x0200D878)(this, arg1, arg2, arg3);
    }
    bool isClosest(Vec3 *arg1, Vec3 *arg2, Vec3 *arg3)
    {
        return ((bool(*)(AABB*,Vec3*,Vec3*,Vec3*))0x0200D908)(this, arg1, arg2, arg3);
    }
    void insideXZ(Vec3 *arg1)
    {
        ((void(*)(AABB*,Vec3*))0x0200D9A8)(this, arg1);
    }
    void collideWithYPlane(double arg1, Vec3 *arg2, Vec3 *arg3)
    {
        ((void(*)(AABB*,double,Vec3*,Vec3*))0x0200DA00)(this, arg1, arg2, arg3);
    }
    void insideXY(Vec3 *arg1)
    {
        ((void(*)(AABB*,Vec3*))0x0200DA90)(this, arg1);
    }
    void collideWithZPlane(double arg1, Vec3 *arg2, Vec3 *arg3)
    {
        ((void(*)(AABB*,double,Vec3*,Vec3*))0x0200DAE8)(this, arg1, arg2, arg3);
    }
    HitResult *clip(Vec3 *arg1, Vec3 *arg2)
    {
        return ((HitResult*(*)(AABB*,Vec3*,Vec3*))0x0200DB78)(this, arg1, arg2);
    }
    bool hasNaN()
    {
        return ((bool(*)(AABB*))0x0200DDB8)(this);
    }
    Vec3 *getCenter()
    {
        return ((Vec3*(*)(AABB*))0x0200DE10)(this);
    }
    void scale(double arg1, double arg2, double arg3)
    {
        ((void(*)(AABB*,double,double,double))0x0200DE58)(this, arg1, arg2, arg3);
    }
    void scaleAndShift(double arg1, double arg2, double arg3)
    {
        ((void(*)(AABB*,double,double,double))0x0200DF74)(this, arg1, arg2, arg3);
    }
    AABB *divideInternalsBy(double arg1)
    {
        return ((AABB*(*)(AABB*,double))0x0200E090)(this, arg1);
    }
    void correctMinMax()
    {
        ((void(*)(AABB*))0x0200E0DC)(this);
    }
    static AABB *__ct(AABB *ptr, AABB const &arg2)
    {
        return ((AABB*(*)(AABB*,AABB const&))0x02CA58A8)(ptr, arg2);
    }
};
MC_CHECK_SIZE(AABB, 0x30);

} // namespace mc
