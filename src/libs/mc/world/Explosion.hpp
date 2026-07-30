#pragma once

#include <libs/mc/util/Random.hpp>
#include <libs/mc/util/BlockPos.hpp>

namespace mstd { template <typename T> class vector; }
namespace mc_boost { template <typename T> class unordered_set; }

namespace mc
{

class BlockPos;
class Entity;
class Level;
class Player;

class Explosion
{
public:
    unsigned int field_0x0;
    unsigned int field_0x4;
    Random random;
    unsigned int field_0x20;
    unsigned int field_0x24;
    unsigned int field_0x28;
    unsigned int field_0x2C;
    unsigned int field_0x30;
    unsigned int field_0x34;
    unsigned int field_0x38;
    unsigned int field_0x3C;
    unsigned int field_0x40;
    unsigned int field_0x44;
    unsigned int field_0x48;
    unsigned int field_0x4C;
    unsigned int field_0x50;
    unsigned int field_0x54;
    unsigned int field_0x58;
    unsigned int field_0x5C;
    unsigned int field_0x60;
    unsigned int field_0x64;
    unsigned int field_0x68;
    unsigned int field_0x6C;
    unsigned int field_0x70;
    unsigned int field_0x74;
    unsigned int field_0x78;
    unsigned int field_0x7C;

    void _init(Level *arg1, mc_boost::shared_ptr<Entity> arg2, double arg3, double arg4, double arg5, float arg6, bool arg7, bool arg8, bool arg9, bool arg10, bool arg11, float arg12, bool arg13)
    {
        ((void(*)(Explosion*,Level*,mc_boost::shared_ptr<Entity>,double,double,double,float,bool,bool,bool,bool,bool,float,bool))0x02354BE0)(this, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9, arg10, arg11, arg12, arg13);
    }
    static Explosion *__ct(Explosion *ptr, Level *arg2, mc_boost::shared_ptr<Entity> arg3, double arg4, double arg5, double arg6, float arg7, float arg8)
    {
        return ((Explosion*(*)(Explosion*,Level*,mc_boost::shared_ptr<Entity>,double,double,double,float,float))0x02354F38)(ptr, arg2, arg3, arg4, arg5, arg6, arg7, arg8);
    }
    static Explosion *__ct(Explosion *ptr, Level *arg2, mc_boost::shared_ptr<Entity> arg3, double arg4, double arg5, double arg6, float arg7, mstd::vector<BlockPos> *arg8, float arg9)
    {
        return ((Explosion*(*)(Explosion*,Level*,mc_boost::shared_ptr<Entity>,double,double,double,float,mstd::vector<BlockPos>*,float))0x02355DA4)(ptr, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9);
    }
    static Explosion *__ct(Explosion *ptr, Level *arg2, mc_boost::shared_ptr<Entity> arg3, double arg4, double arg5, double arg6, float arg7, bool arg8, bool arg9, bool arg10, mstd::vector<BlockPos> *arg11, float arg12)
    {
        return ((Explosion*(*)(Explosion*,Level*,mc_boost::shared_ptr<Entity>,double,double,double,float,bool,bool,bool,mstd::vector<BlockPos>*,float))0x02356040)(ptr, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9, arg10, arg11, arg12);
    }
    static Explosion *__ct(Explosion *ptr, Level *arg2, mc_boost::shared_ptr<Entity> arg3, double arg4, double arg5, double arg6, float arg7, bool arg8, bool arg9, bool arg10, bool arg11, bool arg12, float arg13, bool arg14)
    {
        return ((Explosion*(*)(Explosion*,Level*,mc_boost::shared_ptr<Entity>,double,double,double,float,bool,bool,bool,bool,bool,float,bool))0x023562D0)(ptr, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9, arg10, arg11, arg12, arg13, arg14);
    }
    void __dt(bool disposing = true)
    {
        ((void(*)(Explosion*,bool))0x02356944)(this, disposing);
    }
    void explode()
    {
        ((void(*)(Explosion*))0x02357CCC)(this);
    }
    void finalizeExplosion(bool arg1, mstd::vector<BlockPos> *arg2)
    {
        ((void(*)(Explosion*,bool,mstd::vector<BlockPos>*))0x0235A4C4)(this, arg1, arg2);
    }
    void getHitPlayerKnockback(mc_boost::shared_ptr<Player> arg1)
    {
        ((void(*)(Explosion*,mc_boost::shared_ptr<Player>))0x0235AFB8)(this, arg1);
    }
    void getSourceMob()
    {
        ((void(*)(Explosion*))0x0235B024)(this);
    }
    void getDirectSource()
    {
        ((void(*)(Explosion*))0x0235B290)(this);
    }
    void clearToBlow()
    {
        ((void(*)(Explosion*))0x0235B3C0)(this);
    }
    mc_boost::unordered_set<BlockPos> *getToBlow()
    {
        return ((mc_boost::unordered_set<BlockPos>*(*)(Explosion*))0x0235B3D4)(this);
    }
};
MC_CHECK_SIZE(Explosion, 0x80);

} // namespace mc
