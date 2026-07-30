#pragma once

#include <libs/mc/internal/common.h>

namespace mc
{

class ItemInstance;
class ItemTransform;
class LivingEntity;

class ItemTransforms
{
public:
    enum TransformType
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

    void getTransform(TransformType arg1)
    {
        ((void(*)(ItemTransforms*,TransformType))0x03161CB8)(this, arg1);
    }
    void set_thirdperson_righthand(float arg1, float arg2, float arg3, float arg4, float arg5, float arg6, float arg7, float arg8, float arg9)
    {
        ((void(*)(ItemTransforms*,float,float,float,float,float,float,float,float,float))0x031620FC)(this, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9);
    }
    void set_thirdperson_lefthand(float arg1, float arg2, float arg3, float arg4, float arg5, float arg6, float arg7, float arg8, float arg9)
    {
        ((void(*)(ItemTransforms*,float,float,float,float,float,float,float,float,float))0x0316214C)(this, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9);
    }
    void set_thirdperson_hands(float arg1, float arg2, float arg3, float arg4, float arg5, float arg6, float arg7, float arg8, float arg9)
    {
        ((void(*)(ItemTransforms*,float,float,float,float,float,float,float,float,float))0x0316219C)(this, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9);
    }
    static ItemTransforms *__ct(ItemTransforms *ptr, ItemTransforms const &arg2)
    {
        return ((ItemTransforms*(*)(ItemTransforms*,ItemTransforms const&))0x031622E8)(ptr, arg2);
    }
    static ItemTransforms *__ct(ItemTransforms *ptr, ItemTransform *arg2, ItemTransform *arg3, ItemTransform *arg4, ItemTransform *arg5, ItemTransform *arg6, ItemTransform *arg7, ItemTransform *arg8, ItemTransform *arg9)
    {
        return ((ItemTransforms*(*)(ItemTransforms*,ItemTransform*,ItemTransform*,ItemTransform*,ItemTransform*,ItemTransform*,ItemTransform*,ItemTransform*,ItemTransform*))0x03162374)(ptr, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9);
    }
    static void GetDefaultTransforms()
    {
        ((void(*)())0x031623FC)();
    }
    static void getArmourStandTransforms(ItemInstance const *arg1, LivingEntity *arg2)
    {
        ((void(*)(ItemInstance const*,LivingEntity*))0x03162944)(arg1, arg2);
    }
    void set_firstperson_lefthand(float arg1, float arg2, float arg3, float arg4, float arg5, float arg6, float arg7, float arg8, float arg9)
    {
        ((void(*)(ItemTransforms*,float,float,float,float,float,float,float,float,float))0x03163594)(this, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9);
    }
    void set_firstperson_righthand(float arg1, float arg2, float arg3, float arg4, float arg5, float arg6, float arg7, float arg8, float arg9)
    {
        ((void(*)(ItemTransforms*,float,float,float,float,float,float,float,float,float))0x031635E4)(this, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9);
    }
    static ItemTransforms *__ct(ItemTransforms *ptr)
    {
        return ((ItemTransforms*(*)(ItemTransforms*))0x03163634)(ptr);
    }
    void set_ground(float arg1, float arg2, float arg3, float arg4, float arg5, float arg6, float arg7, float arg8, float arg9)
    {
        ((void(*)(ItemTransforms*,float,float,float,float,float,float,float,float,float))0x0316369C)(this, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9);
    }
    void set_fixed(float arg1, float arg2, float arg3, float arg4, float arg5, float arg6, float arg7, float arg8, float arg9)
    {
        ((void(*)(ItemTransforms*,float,float,float,float,float,float,float,float,float))0x031636EC)(this, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9);
    }
    void set_gui(float arg1, float arg2, float arg3, float arg4, float arg5, float arg6, float arg7, float arg8, float arg9)
    {
        ((void(*)(ItemTransforms*,float,float,float,float,float,float,float,float,float))0x0316373C)(this, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9);
    }
    void set_head(float arg1, float arg2, float arg3, float arg4, float arg5, float arg6, float arg7, float arg8, float arg9)
    {
        ((void(*)(ItemTransforms*,float,float,float,float,float,float,float,float,float))0x0316378C)(this, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9);
    }
    void set_firstperson_hands(float arg1, float arg2, float arg3, float arg4, float arg5, float arg6, float arg7, float arg8, float arg9)
    {
        ((void(*)(ItemTransforms*,float,float,float,float,float,float,float,float,float))0x031637DC)(this, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9);
    }
    static void getTransforms(ItemInstance const *arg1, LivingEntity *arg2)
    {
        ((void(*)(ItemInstance const*,LivingEntity*))0x03163928)(arg1, arg2);
    }
    static void apply(ItemTransform *arg1, bool arg2)
    {
        ((void(*)(ItemTransform*,bool))0x0316682C)(arg1, arg2);
    }
};
MC_CHECK_SIZE(ItemTransforms, 0x20);

} // namespace mc
