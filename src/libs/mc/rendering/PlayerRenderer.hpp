#pragma once

#include <libs/mc/internal/std/string.hpp>

namespace mc {

class Entity;
class EntityRenderDispatcher;
class LivingEntity;
class player;

class PlayerRenderer {
public:
    void _init() {
        ((void(*)(PlayerRenderer*))0x0330C738)(this);
    }
    static PlayerRenderer *__ct(void *ptr, EntityRenderDispatcher *arg2, bool arg3, bool arg4) {
        return ((PlayerRenderer*(*)(void*,EntityRenderDispatcher*,bool,bool))0x0330C928)(ptr, arg2, arg3, arg4);
    }
    PlayerRenderer(EntityRenderDispatcher *arg1, bool arg2, bool arg3) {
        ((void(*)(PlayerRenderer*,EntityRenderDispatcher*,bool,bool))0x0330C928)(this, arg1, arg2, arg3);
    }
    static unsigned int getNametagColour(int arg1) {
        return ((unsigned int(*)(int))0x0330CA08)(arg1);
    }
    void getModel() {
        ((void(*)(PlayerRenderer*))0x0330CA28)(this);
    }
    void getElytraModel() {
        ((void(*)(PlayerRenderer*))0x0330CA38)(this);
    }
    void setModelProperties(mc_boost::shared_ptr<Player> arg1, float arg2) {
        ((void(*)(PlayerRenderer*,mc_boost::shared_ptr<Player>,float))0x0330CA4C)(this, arg1, arg2);
    }
    void hideAdditionalModelParts(mc_boost::shared_ptr<Player> arg1) {
        ((void(*)(PlayerRenderer*,mc_boost::shared_ptr<Player>))0x0330D720)(this, arg1);
    }
    // void updatePartVisibility(ModelPart *arg1, mc_boost::shared_ptr<Player> arg2, bool arg3) {
    //     ((void(*)(PlayerRenderer*,ModelPart*,mc_boost::shared_ptr<Player>,bool))0x0330D7D8)(this, arg1, arg2, arg3);
    // }
    void showAdditionalModelParts(mc_boost::shared_ptr<Player> arg1) {
        ((void(*)(PlayerRenderer*,mc_boost::shared_ptr<Player>))0x0330E1F0)(this, arg1);
    }
    void render(mc_boost::shared_ptr<Entity> &arg1, double arg2, double arg3, double arg4, float arg5, float arg6) {
        ((void(*)(PlayerRenderer*,mc_boost::shared_ptr<Entity>&,double,double,double,float,float))0x0330E360)(this, arg1, arg2, arg3, arg4, arg5, arg6);
    }
    void getTextureLocation(mc_boost::shared_ptr<Entity> &arg1) {
        ((void(*)(PlayerRenderer*,mc_boost::shared_ptr<Entity>&))0x0330F118)(this, arg1);
    }
    void translateWeaponItem() {
        ((void(*)(PlayerRenderer*))0x0330F248)(this);
    }
    void renderNameTags(mc_boost::shared_ptr<Entity> &arg1, double arg2, double arg3, double arg4, const mstd::wstring &arg5, double arg6, int arg7) {
        ((void(*)(PlayerRenderer*,mc_boost::shared_ptr<Entity>&,double,double,double,const mstd::wstring&,double,int))0x0330F26C)(this, arg1, arg2, arg3, arg4, arg5, arg6, arg7);
    }
    void scale(mc_boost::shared_ptr<LivingEntity> &arg1, float arg2) {
        ((void(*)(PlayerRenderer*,mc_boost::shared_ptr<LivingEntity>&,float))0x0330F428)(this, arg1, arg2);
    }
    void renderRightHand(mc_boost::shared_ptr<Player> arg1) {
        ((void(*)(PlayerRenderer*,mc_boost::shared_ptr<Player>))0x0330F448)(this, arg1);
    }
    void renderLeftHand(mc_boost::shared_ptr<Player> arg1) {
        ((void(*)(PlayerRenderer*,mc_boost::shared_ptr<Player>))0x0330F918)(this, arg1);
    }
    void setupPosition(mc_boost::shared_ptr<LivingEntity> &arg1, double arg2, double arg3, double arg4) {
        ((void(*)(PlayerRenderer*,mc_boost::shared_ptr<LivingEntity>&,double,double,double))0x0330FDE8)(this, arg1, arg2, arg3, arg4);
    }
    void setupRotations(mc_boost::shared_ptr<LivingEntity> &arg1, float arg2, float arg3, float arg4) {
        ((void(*)(PlayerRenderer*,mc_boost::shared_ptr<LivingEntity>&,float,float,float))0x033101F0)(this, arg1, arg2, arg3, arg4);
    }
    void renderShadow(mc_boost::shared_ptr<Entity> &arg1, double arg2, double arg3, double arg4, float arg5, float arg6) {
        ((void(*)(PlayerRenderer*,mc_boost::shared_ptr<Entity>&,double,double,double,float,float))0x03310D34)(this, arg1, arg2, arg3, arg4, arg5, arg6);
    }
    void bindTexture(mc_boost::shared_ptr<Entity> &arg1) {
        ((void(*)(PlayerRenderer*,mc_boost::shared_ptr<Entity>&))0x03311118)(this, arg1);
    }
    void renderLayers(mc_boost::shared_ptr<LivingEntity> &arg1, float arg2, float arg3, float arg4, float arg5, float arg6, float arg7, float arg8, bool arg9) {
        ((void(*)(PlayerRenderer*,mc_boost::shared_ptr<LivingEntity>&,float,float,float,float,float,float,float,bool))0x03311288)(this, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9);
    }
    void __dt(bool disposing = true) {
        ((void(*)(PlayerRenderer*,bool))0x033301B0)(this, disposing);
    }
    ~PlayerRenderer() {
        ((void(*)(PlayerRenderer*))0x033301B0)(this);
    }
};

}
