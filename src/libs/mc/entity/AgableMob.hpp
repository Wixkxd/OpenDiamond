#pragma once

#include "PathfinderMob.hpp"

namespace mc
{

class AgableMob : public PathfinderMob
{
public:
    unsigned int field_0x730;
    unsigned int field_0x734;
    unsigned int field_0x738;
    unsigned int field_0x73C;
    unsigned int field_0x740;
    unsigned int field_0x744;

    static void staticCtor()
    {
        ((void(*)())0x02011B6C)();
    }
    static AgableMob *__ct(AgableMob *ptr, Level *arg2)
    {
        return ((AgableMob*(*)(AgableMob*,Level*))0x02011D18)(ptr, arg2);
    }
    void mobInteract(mc_boost::shared_ptr<Player> const &arg1, InteractionHand::EInteractionHand arg2)
    {
        ((void(*)(AgableMob*,mc_boost::shared_ptr<Player> const&,InteractionHand::EInteractionHand))0x02012090)(this, arg1, arg2);
    }
    void holdingSpawnEggOfClass(mc_boost::shared_ptr<ItemInstance> const &arg1, unsigned long long arg2)
    {
        ((void(*)(AgableMob*,mc_boost::shared_ptr<ItemInstance> const&,unsigned long long))0x02012D7C)(this, arg1, arg2);
    }
    void defineSynchedData()
    {
        ((void(*)(AgableMob*))0x02012F74)(this);
    }
    void getAge()
    {
        ((void(*)(AgableMob*))0x02013068)(this);
    }
    void ageUp(int arg1, bool arg2)
    {
        ((void(*)(AgableMob*,int,bool))0x020131C0)(this, arg1, arg2);
    }
    void ageUp(int arg1)
    {
        ((void(*)(AgableMob*,int))0x020132C0)(this, arg1);
    }
    void setAge(int arg1)
    {
        ((void(*)(AgableMob*,int))0x020132D4)(this, arg1);
    }
    void addAdditonalSaveData(CompoundTag *arg1)
    {
        ((void(*)(AgableMob*,CompoundTag*))0x020133F8)(this, arg1);
    }
    void readAdditionalSaveData(CompoundTag *arg1)
    {
        ((void(*)(AgableMob*,CompoundTag*))0x02013568)(this, arg1);
    }
    void onSyncedDataUpdated(EntityDataAccessor_Base const *arg1)
    {
        ((void(*)(AgableMob*,EntityDataAccessor_Base const*))0x020136C4)(this, arg1);
    }
    void aiStep()
    {
        ((void(*)(AgableMob*))0x02013734)(this);
    }
    bool isBaby()
    {
        return ((bool(*)(AgableMob*))0x02013978)(this);
    }
    void GetInteractTooltip(EntityTooltipDataHolder const &arg1)
    {
        ((void(*)(AgableMob*,EntityTooltipDataHolder const&))0x020139A8)(this, arg1);
    }
    void grewUp()
    {
        ((void(*)(AgableMob*))0x02013AAC)(this);
    }
    void internalSetSize(float arg1)
    {
        ((void(*)(AgableMob*,float))0x02013AB0)(this, arg1);
    }
    void updateSize(bool arg1)
    {
        ((void(*)(AgableMob*,bool))0x02013AD0)(this, arg1);
    }
    void setSize(float arg1, float arg2)
    {
        ((void(*)(AgableMob*,float,float))0x02013B08)(this, arg1, arg2);
    }
    void __dt(bool disposing = true)
    {
        ((void(*)(AgableMob*,bool))0x020B033C)(this, disposing);
    }
};
MC_CHECK_SIZE(AgableMob, 0x748);

} // namespace mc
