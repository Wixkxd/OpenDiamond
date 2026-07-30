#pragma once

#include <libs/mc/internal/std/string.hpp>
#include <libs/mc/internal/boost/shared_ptr.hpp>
#include <libs/mc/util/Vec3i.hpp>

namespace mc
{

class Random;
class Vec3;
class BlockPos;
class LivingEntity;

class Direction
{
public:
    enum EDirection
    {
        EDirection_DOWN,
        EDirection_UP,
        EDirection_NORTH,
        EDirection_SOUTH,
        EDirection_WEST,
        EDirection_EAST
    };

    class Plane
    {
    public:
        unsigned int field_0x0;

        unsigned long long getFaces()
        {
            return ((unsigned long long(*)(Plane*))0x0229A9E8)(this);
        }
        void getRandomDirection(Random &arg1)
        {
            ((void(*)(Plane*,Random&))0x0229AAC4)(this, arg1);
        }
        void apply(Direction const *arg1)
        {
            ((void(*)(Plane*,Direction const*))0x0229AB2C)(this, arg1);
        }
        void iterator()
        {
            ((void(*)(Plane*))0x0229AB98)(this);
        }
        void __dt(bool disposing = true)
        {
            ((void(*)(Plane*,bool))0x02303F98)(this, disposing);
        }
    };
    MC_CHECK_SIZE(Plane, 0x4);

    class Axis
    {
    public:
        enum EAxis
        {
        };

        unsigned int field_0x0;
        unsigned int field_0x4;
        mstd::wstring field_0x8;
        Plane *field_0x28;
        EAxis field_0x2C;
    
        void toString(mstd::wstring &result)
        {
            ((void(*)(Axis*,mstd::wstring&))0x0228B890)(this, result);
        }
        mstd::wstring toString()
        {
            mstd::wstring result;
            toString(result);
            return result;
        }
        void getSerializedName()
        {
            ((void(*)(Axis*))0x0228B91C)(this);
        }
        static Axis *__ct(Axis *ptr, const mstd::wstring &arg2, Plane *arg3, EAxis arg4)
        {
            return ((Axis*(*)(Axis*,const mstd::wstring&,Plane*,EAxis))0x022972A4)(ptr, arg2, arg3, arg4);
        }
        void getName(mstd::wstring &result)
        {
            ((void(*)(Axis*,mstd::wstring&))0x022980D8)(this, result);
        }
        mstd::wstring getName()
        {
            mstd::wstring result;
            getName(result);
            return result;
        }
        static void staticCtor()
        {
            ((void(*)())0x02298150)();
        }
        bool isHorizontal()
        {
            return ((bool(*)(Axis*))0x02298C5C)(this);
        }
        void getId()
        {
            ((void(*)(Axis*))0x0229A110)(this);
        }
        Plane *getPlane()
        {
            return ((Plane*(*)(Axis*))0x0229AB24)(this);
        }
        bool isVertical()
        {
            return ((bool(*)(Axis*))0x0229AC7C)(this);
        }
        void apply(Direction const *arg1)
        {
            ((void(*)(Axis*,Direction const*))0x0229AC98)(this, arg1);
        }
        void __dt(bool disposing = true)
        {
            ((void(*)(Axis*,bool))0x02303FB8)(this, disposing);
        }
    };
    MC_CHECK_SIZE(Axis, 0x30);

    class AxisDirection
    {
    public:
        unsigned int field_0x0;
        unsigned int field_0x4;
        unsigned int field_0x8;
        unsigned int field_0xC;
        unsigned int field_0x10;
        unsigned int field_0x14;
        unsigned int field_0x18;
        unsigned int field_0x1C;
        unsigned int field_0x20;
        unsigned int field_0x24;
        
        static AxisDirection *__ct(AxisDirection *ptr, int arg2, const mstd::string &arg3, int arg4)
        {
            return ((AxisDirection*(*)(AxisDirection*,int,const mstd::string&,int))0x0229ABC4)(ptr, arg2, arg3, arg4);
        }
        void getStep()
        {
            ((void(*)(AxisDirection*))0x0229AC6C)(this);
        }
        void getOrdinal()
        {
            ((void(*)(AxisDirection*))0x0229AC74)(this);
        }
    };
    MC_CHECK_SIZE(AxisDirection, 0x28);

    static const Direction *&DOWN;
    static const Direction *&UP;
    static const Direction *&NORTH;
    static const Direction *&SOUTH;
    static const Direction *&WEST;
    static const Direction *&EAST;

    Vec3i dir;
    mstd::wstring name;
    Axis *axis;
    AxisDirection *axisDirection;
    Vec3i *pos;
    unsigned int field_0x38;
    unsigned int field_0x3C;
    int x, y, z;

    static Direction *__ct(Direction *ptr, int arg2, int arg3, int arg4, const mstd::wstring &arg5, AxisDirection *arg6, Axis *arg7, Vec3i *arg8, unsigned char arg9)
    {
        return ((Direction*(*)(Direction*,int,int,int,const mstd::wstring&,AxisDirection*,Axis*,Vec3i*,unsigned char))0x02298B2C)(ptr, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9);
    }
    void getAxis()
    {
        ((void(*)(Direction*))0x02298C78)(this);
    }
    void getName(const mstd::wstring &name)
    {
        ((void(*)(Direction*,const mstd::wstring&))0x022999F4)(this, name);
    }
    static void staticCtor()
    {
        ((void(*)())0x02299A6C)();
    }
    unsigned int get3DDataValue()
    {
        return ((unsigned int(*)(Direction*))0x0229A088)(this);
    }
    int get2DDataValue()
    {
        return ((int(*)(Direction*))0x0229A090)(this);
    }
    void getOrdinal()
    {
        ((void(*)(Direction*))0x0229A098)(this);
    }
    void getAxisDirection()
    {
        ((void(*)(Direction*))0x0229A0A0)(this);
    }
    static void from3DDataValue(int arg1)
    {
        ((void(*)(int))0x0229A0A8)(arg1);
    }
    const Direction *getOpposite()
    {
        return ((const Direction*(*)(Direction*))0x0229A0FC)(this);
    }
    void getClockWise()
    {
        ((void(*)(Direction*))0x0229A118)(this);
    }
    void getCounterClockWise()
    {
        ((void(*)(Direction*))0x0229A1D0)(this);
    }
    static void from2DDataValue(int arg1)
    {
        ((void(*)(int))0x0229A288)(arg1);
    }
    static void fromYRot(double arg1)
    {
        ((void(*)(double))0x0229A2D4)(arg1);
    }
    static void fromVec3(Vec3 const *arg1)
    {
        ((void(*)(Vec3 const*))0x0229A358)(arg1);
    }
    void toYRot()
    {
        ((void(*)(Direction*))0x0229A4D8)(this);
    }
    static void getRandomDirection(Random &arg1)
    {
        ((void(*)(Random&))0x0229A51C)(arg1);
    }
    void toString()
    {
        ((void(*)(Direction*))0x0229A57C)(this);
    }
    void getSerializedName()
    {
        ((void(*)(Direction*))0x0229A5F4)(this);
    }
    static void get(AxisDirection *arg1, Axis *arg2)
    {
        ((void(*)(AxisDirection*,Axis*))0x0229A66C)(arg1, arg2);
    }
    static void getDirectionFromLivingEntity(BlockPos const &arg1, mc_boost::shared_ptr<LivingEntity> const &arg2)
    {
        ((void(*)(BlockPos const&,mc_boost::shared_ptr<LivingEntity> const&))0x0229A704)(arg1, arg2);
    }
    void getNormal()
    {
        ((void(*)(Direction*))0x0229A9C8)(this);
    }
};
MC_CHECK_SIZE(Direction, 0x4C);

} // namespace mc
