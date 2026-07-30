#pragma once

#include "ItemTransforms.hpp"
#include <libs/mc/util/InteractionHand.hpp>
#include <libs/mc/internal/boost/shared_ptr.hpp>
#include <libs/mc/internal/common.h>

namespace mc
{

class AbstractClientPlayer;
class HumanoidArm;
class ItemInstance;
class ItemRenderer;
class LivingEntity;
class LocalPlayer;
class Minecraft;
class Tesselator;
class TextureAtlasSprite;

class ItemInHandRenderer
{
public:
    enum eItemRenderMode
    {
    };

    Minecraft *minecraft;
    mc_boost::shared_ptr<ItemInstance> item;
    mc_boost::shared_ptr<ItemInstance> item2;
    float field_0x14;
    float field_0x18;
    float field_0x1C;
    float field_0x20;
    EntityRenderDispatcher *entityRenderDispatcher;
    ItemRenderer *itemRenderer;
    int field_0x2C;

    void renderItem3D(Tesselator *arg1, float arg2, float arg3, float arg4, float arg5, int arg6, int arg7, float arg8, ItemInHandRenderer::eItemRenderMode arg9)
    {
        ((void(*)(ItemInHandRenderer*,Tesselator*,float,float,float,float,int,int,float,ItemInHandRenderer::eItemRenderMode))0x03166A28)(this, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9);
    }
    static ItemInHandRenderer *__ct(ItemInHandRenderer *ptr, Minecraft *arg2)
    {
        return ((ItemInHandRenderer*(*)(ItemInHandRenderer*,Minecraft*))0x03177000)(ptr, arg2);
    }
    void Reset()
    {
        ((void(*)(ItemInHandRenderer*))0x03179A4C)(this);
    }
    void renderItem(mc_boost::shared_ptr<LivingEntity> arg1, mc_boost::shared_ptr<ItemInstance> arg2, ItemTransforms::TransformType arg3, bool arg4, int arg5, bool arg6)
    {
        ((void(*)(ItemInHandRenderer*,mc_boost::shared_ptr<LivingEntity>,mc_boost::shared_ptr<ItemInstance>,ItemTransforms::TransformType,bool,int,bool))0x03179C50)(this, arg1, arg2, arg3, arg4, arg5, arg6);
    }
    bool isTransparentBlock(Block *arg1)
    {
        return ((bool(*)(ItemInHandRenderer*,Block*))0x03179F0C)(this, arg1);
    }
    void enableLight(float arg1, float arg2)
    {
        ((void(*)(ItemInHandRenderer*,float,float))0x0317A408)(this, arg1, arg2);
    }
    void setLightValue(mc_boost::shared_ptr<AbstractClientPlayer> arg1)
    {
        ((void(*)(ItemInHandRenderer*,mc_boost::shared_ptr<AbstractClientPlayer>))0x0317A4EC)(this, arg1);
    }
    void setPlayerBob(mc_boost::shared_ptr<LocalPlayer> arg1, float arg2)
    {
        ((void(*)(ItemInHandRenderer*,mc_boost::shared_ptr<LocalPlayer>,float))0x0317A6AC)(this, arg1, arg2);
    }
    void calculateMapTilt(float arg1)
    {
        ((void(*)(ItemInHandRenderer*,float))0x0317AA5C)(this, arg1);
    }
    void renderMapHand(HumanoidArm const *arg1)
    {
        ((void(*)(ItemInHandRenderer*,HumanoidArm const*))0x0317AAD8)(this, arg1);
    }
    void renderMapHands()
    {
        ((void(*)(ItemInHandRenderer*))0x0317B058)(this);
    }
    void renderPlayerArm(float arg1, float arg2, HumanoidArm const *arg3)
    {
        ((void(*)(ItemInHandRenderer*,float,float,HumanoidArm const*))0x0317B188)(this, arg1, arg2, arg3);
    }
    void renderMap(mc_boost::shared_ptr<ItemInstance> arg1, int arg2)
    {
        ((void(*)(ItemInHandRenderer*,mc_boost::shared_ptr<ItemInstance>,int))0x0317EDE4)(this, arg1, arg2);
    }
    void renderOneHandedMap(float arg1, HumanoidArm const *arg2, float arg3, mc_boost::shared_ptr<ItemInstance> arg4)
    {
        ((void(*)(ItemInHandRenderer*,float,HumanoidArm const*,float,mc_boost::shared_ptr<ItemInstance>))0x0317F2B8)(this, arg1, arg2, arg3, arg4);
    }
    void renderTwoHandedMap(float arg1, float arg2, float arg3)
    {
        ((void(*)(ItemInHandRenderer*,float,float,float))0x0317F724)(this, arg1, arg2, arg3);
    }
    void applyEatTransform(float arg1, HumanoidArm const *arg2, mc_boost::shared_ptr<ItemInstance> arg3)
    {
        ((void(*)(ItemInHandRenderer*,float,HumanoidArm const*,mc_boost::shared_ptr<ItemInstance>))0x0317FA28)(this, arg1, arg2, arg3);
    }
    void applyItemArmAttackTransform(HumanoidArm const *arg1, float swingProgress)
    {
        ((void(*)(ItemInHandRenderer*,HumanoidArm const*,float))0x0317FD10)(this, arg1, swingProgress);
    }
    void applyItemArmTransform(HumanoidArm const *arg1, float arg2)
    {
        ((void(*)(ItemInHandRenderer*,HumanoidArm const*,float))0x0317FEF4)(this, arg1, arg2);
    }
    void renderArmWithItem(mc_boost::shared_ptr<LocalPlayer> arg1, float arg2, float arg3, InteractionHand::EInteractionHand arg4, float arg5, mc_boost::shared_ptr<ItemInstance> arg6, float arg7)
    {
        ((void(*)(ItemInHandRenderer*,mc_boost::shared_ptr<LocalPlayer>,float,float,InteractionHand::EInteractionHand,float,mc_boost::shared_ptr<ItemInstance>,float))0x0317FF84)(this, arg1, arg2, arg3, arg4, arg5, arg6, arg7);
    }
    void render(float arg1)
    {
        ((void(*)(ItemInHandRenderer*,float))0x0318156C)(this, arg1);
    }
    void renderTex(TextureAtlasSprite *arg1)
    {
        ((void(*)(ItemInHandRenderer*,TextureAtlasSprite*))0x031823E0)(this, arg1);
    }
    void renderWater(float arg1)
    {
        ((void(*)(ItemInHandRenderer*,float))0x0318269C)(this, arg1);
    }
    void renderFire()
    {
        ((void(*)(ItemInHandRenderer*))0x03182A24)(this);
    }
    void renderScreenEffect(float arg1)
    {
        ((void(*)(ItemInHandRenderer*,float))0x0318304C)(this, arg1);
    }
    void CalculateNewHandHeights(bool arg1)
    {
        ((void(*)(ItemInHandRenderer*,bool))0x03183764)(this, arg1);
    }
    void tick()
    {
        ((void(*)(ItemInHandRenderer*))0x03183BCC)(this);
    }
    void itemUsed(InteractionHand::EInteractionHand arg1)
    {
        ((void(*)(ItemInHandRenderer*,InteractionHand::EInteractionHand))0x031844B8)(this, arg1);
    }
};
MC_CHECK_SIZE(ItemInHandRenderer, 0x30);

} // namespace mc
