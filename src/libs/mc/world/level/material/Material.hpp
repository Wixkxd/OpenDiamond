#pragma once

#include <libs/mc/world/level/material/PushReaction.hpp>
#include <libs/mc/internal/ghs/VTable.hpp>
#include <libs/mc/internal/common.h>

namespace mc
{

class Material;
class MaterialColor;

} // namespace mc

namespace mc_vtbl
{

struct VTable_Material_Functions
{
    MC_VFUNC(void, mc::Material, __dt__Fv, bool);
    MC_VFUNC(bool, mc::Material, isLiquid__Fv);
    MC_VFUNC(bool, mc::Material, letsWaterThrough__Fv);
    MC_VFUNC(bool, mc::Material, isSolid__Fv);
    MC_VFUNC(bool, mc::Material, blocksLight__Fv);
    MC_VFUNC(bool, mc::Material, blocksMotion__Fv);
    MC_VFUNC(mc::Material*, mc::Material, neverBuildable__Fv);
    MC_VFUNC(mc::Material*, mc::Material, notAlwaysDestroyable__Fv);
    MC_VFUNC(mc::Material*, mc::Material, flammable__Fv);
    MC_VFUNC(bool, mc::Material, isFlammable__Fv);
    MC_VFUNC(mc::Material*, mc::Material, replaceable__Fv);
    MC_VFUNC(bool, mc::Material, isReplaceable__Fv);
    MC_VFUNC(bool, mc::Material, isSolidBlocking__Fv);
    MC_VFUNC(bool, mc::Material, isAlwaysDestroyable__Fv);
    MC_VFUNC(mc::PushReaction, mc::Material, getPushReaction__Fv);
};

struct VTable_Material : public mc_ghs::VTable, public VTable_Material_Functions
{
};

} // namespace mc_vtbl

namespace mc
{

class Material
{
public:
    static Material *&AIR;
    static Material *&GRASS;
    static Material *&DIRT;
    static Material *&WOOD;
    static Material *&STONE;
    static Material *&METAL;
    static Material *&HEAVY_METAL;
    static Material *&WATER;
    static Material *&MATERIAL_104c3520;
    static Material *&LAVA;
    static Material *&LEAVES;
    static Material *&PLANTS;
    static Material *&MOSS;
    static Material *&MATERIAL_104c3534;
    static Material *&SPONGE;
    static Material *&WOOL;
    static Material *&FIRE;
    static Material *&SAND;
    static Material *&CIRCUITS;
    static Material *&CLOTH_DECORATION;
    static Material *&MATERIAL_104c3550;
    static Material *&GLASS;
    static Material *&REDSTONE_LIGHT;
    static Material *&EXPLOSIVE;
    static Material *&CORAL;
    static Material *&ICE;
    static Material *&ICE_SOLID;
    static Material *&TOP_SNOW;
    static Material *&SNOW;
    static Material *&CACTUS;
    static Material *&CLAY;
    static Material *&VEGETABLE;
    static Material *&EGG;
    static Material *&PORTAL;
    static Material *&CAKE;
    static Material *&CLOTH;
    static Material *&PISTON;
    static Material *&BARRIER;
    static Material *&STRUCTURAL_AIR;

    bool isFlammable_;
    bool isReplaceable_;
    bool isNeverBuildable;
    bool field_0x3;
    MaterialColor const *color;
    unsigned int field_0x8;
    PushReaction pushReaction;
    bool canBeDestroyedByHand;
    bool isUnderWater_;
    bool field_0x12;
    bool field_0x13;
    mc_ghs::VTable *vtable;

    mc_vtbl::VTable_Material *getVTable()
    {
        return reinterpret_cast<mc_vtbl::VTable_Material*>(vtable);
    }

    static Material *__ct(Material *ptr, MaterialColor const *color)
    {
        return ((Material*(*)(Material*,MaterialColor const*))0x0253B6C8)(ptr, color);
    }
    Material *replaceable()
    {
        return ((Material*(*)(Material*))0x0253B748)(this);
    }
    Material *flammable()
    {
        return ((Material*(*)(Material*))0x0253B754)(this);
    }
    Material *notAlwaysDestroyable()
    {
        return ((Material*(*)(Material*))0x0253B760)(this);
    }
    Material *notPushable()
    {
        return ((Material*(*)(Material*))0x0253B76C)(this);
    }
    Material *underWater()
    {
        return ((Material*(*)(Material*))0x0253B778)(this);
    }
    Material *destroyOnPush()
    {
        return ((Material*(*)(Material*))0x0253B784)(this);
    }
    Material *makeDestroyedByHand()
    {
        return ((Material*(*)(Material*))0x0253B790)(this);
    }
    Material *neverBuildable()
    {
        return ((Material*(*)(Material*))0x0253B79C)(this);
    }
    static void staticCtor()
    {
        ((void(*)())0x0253B7A8)();
    }
    bool isLiquid()
    {
        return ((bool(*)(Material*))0x0253C32C)(this);
    }
    bool letsWaterThrough()
    {
        return ((bool(*)(Material*))0x0253C334)(this);
    }
    bool isSolid()
    {
        return ((bool(*)(Material*))0x0253C3A4)(this);
    }
    bool blocksLight()
    {
        return ((bool(*)(Material*))0x0253C3AC)(this);
    }
    bool blocksMotion()
    {
        return ((bool(*)(Material*))0x0253C3B4)(this);
    }
    bool isFlammable()
    {
        return ((bool(*)(Material*))0x0253C3BC)(this);
    }
    bool isReplaceable()
    {
        return ((bool(*)(Material*))0x0253C3C4)(this);
    }
    bool isUnderWater()
    {
        return ((bool(*)(Material*))0x0253C3CC)(this);
    }
    bool isSolidBlocking()
    {
        return ((bool(*)(Material*))0x0253C3D4)(this);
    }
    bool isAlwaysDestroyable()
    {
        return ((bool(*)(Material*))0x0253C3F8)(this);
    }
    PushReaction getPushReaction()
    {
        return ((PushReaction(*)(Material*))0x0253C400)(this);
    }
    bool isDestroyedByHand()
    {
        return ((bool(*)(Material*))0x0253C408)(this);
    }
    const MaterialColor *getColor()
    {
        return ((const MaterialColor*(*)(Material*))0x0253C410)(this);
    }
    void __dt(bool disposing = true)
    {
        ((void(*)(Material*,bool))0x026022F4)(this, disposing);
    }

    void invoke___dt(bool arg1) { getVTable()->__dt__Fv(this, arg1); }
    bool invoke_isLiquid() { return getVTable()->isLiquid__Fv(this); }
    bool invoke_letsWaterThrough() { return getVTable()->letsWaterThrough__Fv(this); }
    bool invoke_isSolid() { return getVTable()->isSolid__Fv(this); }
    bool invoke_blocksLight() { return getVTable()->blocksLight__Fv(this); }
    bool invoke_blocksMotion() { return getVTable()->blocksMotion__Fv(this); }
    Material *invoke_neverBuildable() { return getVTable()->neverBuildable__Fv(this); }
    Material *invoke_notAlwaysDestroyable() { return getVTable()->notAlwaysDestroyable__Fv(this); }
    Material *invoke_flammable() { return getVTable()->flammable__Fv(this); }
    bool invoke_isFlammable() { return getVTable()->isFlammable__Fv(this); }
    Material *invoke_replaceable() { return getVTable()->replaceable__Fv(this); }
    bool invoke_isReplaceable() { return getVTable()->isReplaceable__Fv(this); }
    bool invoke_isSolidBlocking() { return getVTable()->isSolidBlocking__Fv(this); }
    bool invoke_isAlwaysDestroyable() { return getVTable()->isAlwaysDestroyable__Fv(this); }
    PushReaction invoke_getPushReaction() { return getVTable()->getPushReaction__Fv(this); }
};
MC_CHECK_SIZE(Material, 0x18);

} // namespace mc
