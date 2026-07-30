#pragma once

#include <libs/mc/internal/boost/shared_ptr.hpp>
#include <libs/mc/internal/std/string.hpp>

namespace mc
{

class ItemInstance;
class Entity;
class Tesselator;
class EntityRenderDispatcher;
class Textures;
class ItemColors;
class ItemEntity;
class TextureAtlasSprite;
class LivingEntity;
class Font;

class ItemRenderer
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
    unsigned int field_0x28;
    unsigned int field_0x2C;
    unsigned int field_0x30;

    void getItemColors()
    {
        ((void(*)(ItemRenderer*))0x03166824)(this);
    }
    void renderFoilLayer(Tesselator *arg1)
    {
        ((void(*)(ItemRenderer*,Tesselator*))0x03166E14)(this, arg1);
    }
    static ItemRenderer *__ct(ItemRenderer *ptr, EntityRenderDispatcher *arg2, Textures *arg3, ItemColors *arg4)
    {
        return ((ItemRenderer*(*)(ItemRenderer*,EntityRenderDispatcher*,Textures*,ItemColors*))0x0316A5B8)(ptr, arg2, arg3, arg4);
    }
    void __dt(bool disposing = true)
    {
        ((void(*)(ItemRenderer*,bool))0x0316AEA0)(this, disposing);
    }
    void render(mc_boost::shared_ptr<Entity> &arg1, double arg2, double arg3, double arg4, float arg5, float arg6)
    {
        ((void(*)(ItemRenderer*,mc_boost::shared_ptr<Entity>&,double,double,double,float,float))0x0316AF14)(this, arg1, arg2, arg3, arg4, arg5, arg6);
    }
    void getTextureLocation(mc_boost::shared_ptr<Entity> &arg1)
    {
        ((void(*)(ItemRenderer*,mc_boost::shared_ptr<Entity>&))0x0316CA34)(this, arg1);
    }
    void getTextureLocation(int arg1)
    {
        ((void(*)(ItemRenderer*,int))0x0316CC60)(this, arg1);
    }
    void renderItemBillboard(mc_boost::shared_ptr<ItemEntity> &arg1, TextureAtlasSprite *arg2, int arg3, float arg4, float arg5, float arg6, float arg7)
    {
        ((void(*)(ItemRenderer*,mc_boost::shared_ptr<ItemEntity>&,TextureAtlasSprite*,int,float,float,float,float))0x0316CC7C)(this, arg1, arg2, arg3, arg4, arg5, arg6, arg7);
    }
    void setupGuiItem(float arg1, float arg2, float arg3, float arg4, bool arg5)
    {
        ((void(*)(ItemRenderer*,float,float,float,float,bool))0x0316DE34)(this, arg1, arg2, arg3, arg4, arg5);
    }
    bool isGui3d(mc_boost::shared_ptr<ItemInstance> arg1)
    {
        return ((bool(*)(ItemRenderer*,mc_boost::shared_ptr<ItemInstance>))0x0316DF88)(this, arg1);
    }
    void renderStatic(mc_boost::shared_ptr<ItemInstance> const &arg1, mc_boost::shared_ptr<LivingEntity> arg2, MC_UNDEFINED_TYPE(ItemTransforms::TransformType) arg3, float arg4, bool arg5, TextureAtlasSprite *arg6)
    {
        ((void(*)(ItemRenderer*,mc_boost::shared_ptr<ItemInstance> const&,mc_boost::shared_ptr<LivingEntity>,MC_UNDEFINED_TYPE(ItemTransforms::TransformType),float,bool,TextureAtlasSprite*))0x0316DF98)(this, arg1, arg2, arg3, arg4, arg5, arg6);
    }
    void renderGuiItem(mc_boost::shared_ptr<ItemInstance> arg1, float arg2, float arg3, float arg4, float arg5, float arg6, bool arg7, TextureAtlasSprite *arg8)
    {
        ((void(*)(ItemRenderer*,mc_boost::shared_ptr<ItemInstance>,float,float,float,float,float,bool,TextureAtlasSprite*))0x0316F5F0)(this, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8);
    }
    void renderGuiItem(mc_boost::shared_ptr<ItemInstance> arg1, float arg2, float arg3, float arg4, float arg5)
    {
        ((void(*)(ItemRenderer*,mc_boost::shared_ptr<ItemInstance>,float,float,float,float))0x0316F934)(this, arg1, arg2, arg3, arg4, arg5);
    }
    void renderGuiItem(mc_boost::shared_ptr<ItemInstance> arg1, int arg2, int arg3)
    {
        ((void(*)(ItemRenderer*,mc_boost::shared_ptr<ItemInstance>,int,int))0x0316FA2C)(this, arg1, arg2, arg3);
    }
    void renderAndDecorateItem(mc_boost::shared_ptr<ItemInstance> arg1, float arg2, float arg3, float arg4, float arg5, float arg6, bool arg7, bool arg8, bool arg9, TextureAtlasSprite *arg10)
    {
        ((void(*)(ItemRenderer*,mc_boost::shared_ptr<ItemInstance>,float,float,float,float,float,bool,bool,bool,TextureAtlasSprite*))0x0316FB58)(this, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9, arg10);
    }
    void renderAndDecorateItem(mc_boost::shared_ptr<ItemInstance> arg1, float arg2, float arg3, float arg4, float arg5, bool arg6)
    {
        ((void(*)(ItemRenderer*,mc_boost::shared_ptr<ItemInstance>,float,float,float,float,bool))0x0316FD58)(this, arg1, arg2, arg3, arg4, arg5, arg6);
    }
    void renderAndDecorateItem(mc_boost::shared_ptr<ItemInstance> arg1, int arg2, int arg3)
    {
        ((void(*)(ItemRenderer*,mc_boost::shared_ptr<ItemInstance>,int,int))0x0316FF3C)(this, arg1, arg2, arg3);
    }
    void fillRect(Tesselator *arg1, int arg2, int arg3, int arg4, int arg5, int arg6, int arg7)
    {
        ((void(*)(ItemRenderer*,Tesselator*,int,int,int,int,int,int))0x031701BC)(this, arg1, arg2, arg3, arg4, arg5, arg6, arg7);
    }
    void renderGuiItemDecorations(Font *arg1, mc_boost::shared_ptr<ItemInstance> arg2, int arg3, int arg4, const mstd::wstring &arg5, int arg6, float arg7)
    {
        ((void(*)(ItemRenderer*,Font*,mc_boost::shared_ptr<ItemInstance>,int,int,const mstd::wstring&,int,float))0x031707EC)(this, arg1, arg2, arg3, arg4, arg5, arg6, arg7);
    }
    void renderGuiItemDecorations(Font *arg1, mc_boost::shared_ptr<ItemInstance> arg2, int arg3, int arg4, float arg5)
    {
        ((void(*)(ItemRenderer*,Font*,mc_boost::shared_ptr<ItemInstance>,int,int,float))0x0317157C)(this, arg1, arg2, arg3, arg4, arg5);
    }
    void blit(float arg1, float arg2, TextureAtlasSprite *arg3, float arg4, float arg5)
    {
        ((void(*)(ItemRenderer*,float,float,TextureAtlasSprite*,float,float))0x03171730)(this, arg1, arg2, arg3, arg4, arg5);
    }
    void SetItemFrame(bool arg1)
    {
        ((void(*)(ItemRenderer*,bool))0x0323E970)(this, arg1);
    }
};
MC_CHECK_SIZE(ItemRenderer, 0x34);

} // namespace mc
