#pragma once


namespace mc_boost
{

template<typename T>
class shared_ptr;

}

namespace mc
{

class Entity;
class BlockEntity;
class Level;
class TexturePack;
class Textures;
class Font;
class HitResult;

class BlockEntityRenderDispatcher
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
    Level *level;
    unsigned int field_0x24;
    unsigned int field_0x28;
    unsigned int field_0x2C;
    unsigned int field_0x30;
    unsigned int field_0x34;
    unsigned int field_0x38;
    unsigned int field_0x3C;

    BlockEntityRenderDispatcher()
    {
        ((void(*)(BlockEntityRenderDispatcher*))0x02FE11B0)(this);
    }
    static void staticCtor()
    {
        ((void(*)())0x02FE1AB4)();
    }
    Font *getFont()
    {
        return ((Font*(*)(BlockEntityRenderDispatcher*))0x02FD4B4C)(this);
    }
    void getRenderer(unsigned long long arg1)
    {
        ((void(*)(BlockEntityRenderDispatcher*,unsigned long long))0x02FE1B04)(this, arg1);
    }
    void getRenderer(mc_boost::shared_ptr<BlockEntity> arg1)
    {
        ((void(*)(BlockEntityRenderDispatcher*,mc_boost::shared_ptr<BlockEntity>))0x02FE1B5C)(this, arg1);
    }
    bool hasRenderer(mc_boost::shared_ptr<BlockEntity> arg1)
    {
        return ((bool(*)(BlockEntityRenderDispatcher*,mc_boost::shared_ptr<BlockEntity>))0x02FE1C20)(this, arg1);
    }
    void setLevel(Level *arg1)
    {
        ((void(*)(BlockEntityRenderDispatcher*,Level*))0x02FE1D1C)(this, arg1);
    }
    void prepare(Level *arg1, Textures *arg2, Font *arg3, mc_boost::shared_ptr<Entity> arg4, HitResult const *arg5, float arg6)
    {
        ((void(*)(BlockEntityRenderDispatcher*,Level*,Textures*,Font*,mc_boost::shared_ptr<Entity>,HitResult const*,float))0x02FE1F40)(this, arg1, arg2, arg3, arg4, arg5, arg6);
    }
    void render(mc_boost::shared_ptr<BlockEntity> arg1, double arg2, double arg3, double arg4, float arg5, int arg6, bool arg7, float arg8, bool arg9)
    {
        ((void(*)(BlockEntityRenderDispatcher*,mc_boost::shared_ptr<BlockEntity>,double,double,double,float,int,bool,float,bool))0x02FE2438)(this, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9);
    }
    void render(mc_boost::shared_ptr<BlockEntity> arg1, float arg2, int arg3, bool arg4)
    {
        ((void(*)(BlockEntityRenderDispatcher*,mc_boost::shared_ptr<BlockEntity>,float,int,bool))0x02FE288C)(this, arg1, arg2, arg3, arg4);
    }
    void render(mc_boost::shared_ptr<BlockEntity> arg1, float arg2)
    {
        ((void(*)(BlockEntityRenderDispatcher*,mc_boost::shared_ptr<BlockEntity>,float))0x02FE2C80)(this, arg1, arg2);
    }
    void render(mc_boost::shared_ptr<BlockEntity> arg1, double arg2, double arg3, double arg4, float arg5, bool arg6, float arg7, bool arg8)
    {
        ((void(*)(BlockEntityRenderDispatcher*,mc_boost::shared_ptr<BlockEntity>,double,double,double,float,bool,float,bool))0x02FE2D70)(this, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8);
    }
    void setupForTexturePack(TexturePack *arg1)
    {
        ((void(*)(BlockEntityRenderDispatcher*,TexturePack*))0x02FE2E68)(this, arg1);
    }
};

}
