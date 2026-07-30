#pragma once

#include <libs/mc/internal/common.h>

#include "Mob.hpp"

namespace mc
{

class PathfinderMob;

} // namespace mc

namespace mc_vtbl
{

struct VTable_PathfinderMob_Functions : public VTable_Mob_Functions
{
    MC_VFUNC(void, mc::PathfinderMob, getWalkTargetValue__FRC8BlockPos, mc::BlockPos const&);
    MC_VFUNC(bool, mc::PathfinderMob, isPathFinding__Fv);
    MC_VFUNC(bool, mc::PathfinderMob, isWithinRestriction__Fv);
    MC_VFUNC(bool, mc::PathfinderMob, isWithinRestriction__FRC8BlockPos, mc::BlockPos const&);
    MC_VFUNC(void, mc::PathfinderMob, restrictTo__FRC8BlockPosi, mc::BlockPos const&, int);
    MC_VFUNC(void, mc::PathfinderMob, getRestrictCenter__Fv);
    MC_VFUNC(void, mc::PathfinderMob, getRestrictRadius__Fv);
    MC_VFUNC(void, mc::PathfinderMob, clearRestriction__Fv);
    MC_VFUNC(void, mc::PathfinderMob, hasRestriction__Fv);
    MC_VFUNC(void, mc::PathfinderMob, onLeashDistance__Ff, float);
    MC_VFUNC(void, mc::PathfinderMob, followLeashSpeed__Fv);
};

struct VTable_PathfinderMob : public mc_ghs::VTable, public VTable_PathfinderMob_Functions
{
};

} // namespace mc_vtbl

namespace mc
{

class PathfinderMob : public Mob
{
public:
    unsigned int field_0x708;
    unsigned int field_0x70C;
    unsigned int field_0x710;
    unsigned int field_0x714;
    unsigned int field_0x718;
    unsigned int field_0x71C;
    unsigned int field_0x720;
    unsigned int field_0x724;
    unsigned int field_0x728;
    unsigned int field_0x72C;

    mc_vtbl::VTable_PathfinderMob *getVTable()
    {
        return reinterpret_cast<mc_vtbl::VTable_PathfinderMob*>(vtable);
    }
    void __dt(bool disposing = true)
    {
        ((void(*)(PathfinderMob*,bool))0x026D1DD8)(this, disposing);
    }
    static PathfinderMob *__ct(PathfinderMob *ptr, Level *arg2)
    {
        return ((PathfinderMob*(*)(PathfinderMob*,Level*))0x027076F0)(ptr, arg2);
    }
    void getWalkTargetValue(BlockPos const &arg1)
    {
        ((void(*)(PathfinderMob*,BlockPos const&))0x02707928)(this, arg1);
    }
    void checkSpawnRules()
    {
        ((void(*)(PathfinderMob*))0x02707934)(this);
    }
    bool isPathFinding()
    {
        return ((bool(*)(PathfinderMob*))0x02707A4C)(this);
    }
    bool isWithinRestriction()
    {
        return ((bool(*)(PathfinderMob*))0x02707A84)(this);
    }
    bool isWithinRestriction(BlockPos const &arg1)
    {
        return ((bool(*)(PathfinderMob*,BlockPos const&))0x02707C80)(this, arg1);
    }
    void restrictTo(BlockPos const &arg1, int arg2)
    {
        ((void(*)(PathfinderMob*,BlockPos const&,int))0x02707CE8)(this, arg1, arg2);
    }
    void getRestrictCenter()
    {
        ((void(*)(PathfinderMob*))0x02707D34)(this);
    }
    void getRestrictRadius()
    {
        ((void(*)(PathfinderMob*))0x02707D50)(this);
    }
    void clearRestriction()
    {
        ((void(*)(PathfinderMob*))0x02707D58)(this);
    }
    bool hasRestriction()
    {
        return ((bool(*)(PathfinderMob*))0x02707D68)(this);
    }
    void tickLeash()
    {
        ((void(*)(PathfinderMob*))0x02707D88)(this);
    }
    void onLeashDistance(float arg1)
    {
        ((void(*)(PathfinderMob*,float))0x02708B00)(this, arg1);
    }
    void followLeashSpeed()
    {
        ((void(*)(PathfinderMob*))0x02708B04)(this);
    }
    void couldWander()
    {
        ((void(*)(PathfinderMob*))0x02708B10)(this);
    }

    void invoke_getWalkTargetValue(mc::BlockPos const &arg1) { getVTable()->getWalkTargetValue__FRC8BlockPos(this, arg1); }
    bool invoke_isPathFinding() { return getVTable()->isPathFinding__Fv(this); }
    bool invoke_isWithinRestriction() { return getVTable()->isWithinRestriction__Fv(this); }
    bool invoke_isWithinRestriction(mc::BlockPos const &arg1) { return getVTable()->isWithinRestriction__FRC8BlockPos(this, arg1); }
    void invoke_restrictTo(mc::BlockPos const &arg1, int arg2) { getVTable()->restrictTo__FRC8BlockPosi(this, arg1, arg2); }
    void invoke_getRestrictCenter() { getVTable()->getRestrictCenter__Fv(this); }
    void invoke_getRestrictRadius() { getVTable()->getRestrictRadius__Fv(this); }
    void invoke_clearRestriction() { getVTable()->clearRestriction__Fv(this); }
    void invoke_hasRestriction() { getVTable()->hasRestriction__Fv(this); }
    void invoke_onLeashDistance(float arg1) { getVTable()->onLeashDistance__Ff(this, arg1); }
    void invoke_followLeashSpeed() { getVTable()->followLeashSpeed__Fv(this); }
};
MC_CHECK_SIZE(PathfinderMob, 0x730);

} // namespace mc
