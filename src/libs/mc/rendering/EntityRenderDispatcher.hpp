#pragma once

#include <libs/mc/internal/common.h>

namespace mc
{

class Culler;
class Entity;
class EntityRenderer;
class Font;
class ItemRenderer;
class Options;
class PlayerRenderer;
class TexturePack;
class Textures;

class EntityRenderDispatcher
{
public:
    enum class EPlayerModelType
    {
    };
    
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
    unsigned int field_0x80;
    unsigned int field_0x84;
    unsigned int field_0x88;
    unsigned int field_0x8C;
    bool field_0x90;
    bool field_0x91;
    bool shouldRenderHitbox;
    bool field_0x93;
    unsigned int field_0x94;

    double distanceToSqr(double arg1, double arg2, double arg3)
    {
        return ((double(*)(EntityRenderDispatcher*,double,double,double))0x030E6914)(this, arg1, arg2, arg3);
    }
    bool shouldRenderShadow()
    {
        return ((bool(*)(EntityRenderDispatcher*))0x030E693C)(this);
    }
    void getFont()
    {
        ((void(*)(EntityRenderDispatcher*))0x030E6D88)(this);
    }
    static EntityRenderDispatcher *__ct(EntityRenderDispatcher *ptr, Textures *textures, ItemRenderer *itemRenderer)
    {
        return ((EntityRenderDispatcher*(*)(EntityRenderDispatcher*,Textures*,ItemRenderer*))0x030F6620)(ptr, textures, itemRenderer);
    }
    void setPosition(double x, double y, double z)
    {
        ((void(*)(EntityRenderDispatcher*,double,double,double))0x030F8350)(this, x, y, z);
    }
    EntityRenderer *getRenderer(unsigned long long arg1)
    {
        return ((EntityRenderer*(*)(EntityRenderDispatcher*,unsigned long long))0x030F8360)(this, arg1);
    }
    PlayerRenderer *getPlayerRenderer(EPlayerModelType modelType)
    {
        return ((PlayerRenderer*(*)(EntityRenderDispatcher*,EPlayerModelType))0x030F83C4)(this, modelType);
    }
    EntityRenderer *getRenderer(mc_boost::shared_ptr<Entity> entity)
    {
        return ((EntityRenderer*(*)(EntityRenderDispatcher*,mc_boost::shared_ptr<Entity>))0x030F842C)(this, entity);
    }
    void prepare(Level *level, Font *font, mc_boost::shared_ptr<Entity> entity1, mc_boost::shared_ptr<Entity> entity2, Options *option, float arg6)
    {
        ((void(*)(EntityRenderDispatcher*,Level*,Font*,mc_boost::shared_ptr<Entity>,mc_boost::shared_ptr<Entity>,Options*,float))0x030F885C)(this, level, font, entity1, entity2, option, arg6);
    }
    bool hasSecondPass(mc_boost::shared_ptr<Entity> &arg1)
    {
        return ((bool(*)(EntityRenderDispatcher*,mc_boost::shared_ptr<Entity>&))0x030F929C)(this, arg1);
    }
    bool shouldRender(mc_boost::shared_ptr<Entity> &arg1, Culler *arg2, double arg3, double arg4, double arg5)
    {
        return ((bool(*)(EntityRenderDispatcher*,mc_boost::shared_ptr<Entity>&,Culler*,double,double,double))0x030F93A4)(this, arg1, arg2, arg3, arg4, arg5);
    }
    bool shouldRender(mc_boost::shared_ptr<Entity> &arg1, Culler *arg2, double arg3)
    {
        return ((bool(*)(EntityRenderDispatcher*,mc_boost::shared_ptr<Entity>&,Culler*,double))0x030F9578)(this, arg1, arg2, arg3);
    }
    void renderHitbox(mc_boost::shared_ptr<Entity> &entity, double x, double y, double z, float yaw, float pitch, int arg7)
    {
        ((void(*)(EntityRenderDispatcher*,mc_boost::shared_ptr<Entity>&,double,double,double,float,float,int))0x030F9784)(this, entity, x, y, z, yaw, pitch, arg7);
    }
    void render(mc_boost::shared_ptr<Entity> &entity, double x, double y, double z, float yaw, float pitch, bool arg7, bool arg8, bool arg9, bool arg10)
    {
        ((void(*)(EntityRenderDispatcher*,mc_boost::shared_ptr<Entity>&,double,double,double,float,float,bool,bool,bool,bool))0x030F9E14)(this, entity, x, y, z, yaw, pitch, arg7, arg8, arg9, arg10);
    }
    void render(mc_boost::shared_ptr<Entity> &arg1, float arg2, bool arg3)
    {
        ((void(*)(EntityRenderDispatcher*,mc_boost::shared_ptr<Entity>&,float,bool))0x030FA114)(this, arg1, arg2, arg3);
    }
    void renderSecondPass(mc_boost::shared_ptr<Entity> &arg1, float arg2)
    {
        ((void(*)(EntityRenderDispatcher*,mc_boost::shared_ptr<Entity>&,float))0x030FA7C8)(this, arg1, arg2);
    }
    void setupForTexturePack(TexturePack *arg1)
    {
        ((void(*)(EntityRenderDispatcher*,TexturePack*))0x030FAE98)(this, arg1);
    }
};
MC_CHECK_SIZE(EntityRenderDispatcher, 0x98);

} // namespace mc
