#pragma once

#include <libs/mc/internal/common.h>
#include <libs/mc/internal/ghs/VTable.hpp>
#include <libs/mc/util/ArrayWithLength.hpp>
#include "../eAward.hpp"

namespace mc
{

class CommonStats;
class Stat;

} // namespace mc

namespace mc_vtbl
{

struct VTable_CommonStats_Functions
{
    MC_VFUNC(void, mc::CommonStats, __dt__Fv, bool);
    MC_VFUNC(mc::Stat*, mc::CommonStats, get_stat__Fi);
    MC_VFUNC(mc::Stat*, mc::CommonStats, get_achievement__F6eAward);
    MC_VFUNC(mc::Stat*, mc::CommonStats, get_walkOneM__Fv);
    MC_VFUNC(mc::Stat*, mc::CommonStats, get_swimOneM__Fv);
    MC_VFUNC(mc::Stat*, mc::CommonStats, get_fallOneM__Fv);
    MC_VFUNC(mc::Stat*, mc::CommonStats, get_climbOneM__Fv);
    MC_VFUNC(mc::Stat*, mc::CommonStats, get_minecartOneM__Fv);
    MC_VFUNC(mc::Stat*, mc::CommonStats, get_boatOneM__Fv);
    MC_VFUNC(mc::Stat*, mc::CommonStats, get_pigOneM__Fv);
    MC_VFUNC(mc::Stat*, mc::CommonStats, get_portalsCreated__Fv);
    MC_VFUNC(mc::Stat*, mc::CommonStats, get_cowsMilked__Fv);
    MC_VFUNC(mc::Stat*, mc::CommonStats, get_netherLavaCollected__Fv);
    MC_VFUNC(mc::Stat*, mc::CommonStats, get_killMob__Fv);
    MC_VFUNC(mc::Stat*, mc::CommonStats, get_killsZombie__Fv);
    MC_VFUNC(mc::Stat*, mc::CommonStats, get_killsSkeleton__Fv);
    MC_VFUNC(mc::Stat*, mc::CommonStats, get_killsCreeper__Fv);
    MC_VFUNC(mc::Stat*, mc::CommonStats, get_killsSpider__Fv);
    MC_VFUNC(mc::Stat*, mc::CommonStats, get_killsSpiderJockey__Fv);
    MC_VFUNC(mc::Stat*, mc::CommonStats, get_killsZombiePigman__Fv);
    MC_VFUNC(mc::Stat*, mc::CommonStats, get_killsSlime__Fv);
    MC_VFUNC(mc::Stat*, mc::CommonStats, get_killsGhast__Fv);
    MC_VFUNC(mc::Stat*, mc::CommonStats, get_killsNetherZombiePigman__Fv);
    MC_VFUNC(mc::Stat*, mc::CommonStats, get_breedEntity__FUL);
    MC_VFUNC(mc::Stat*, mc::CommonStats, get_tamedEntity__FUL);
    MC_VFUNC(mc::Stat*, mc::CommonStats, get_curedEntity__FUL);
    MC_VFUNC(mc::Stat*, mc::CommonStats, get_craftedEntity__FUL);
    MC_VFUNC(mc::Stat*, mc::CommonStats, get_shearedEntity__FUL);
    MC_VFUNC(mc::Stat*, mc::CommonStats, get_totalBlocksMined__Fv);
    MC_VFUNC(mc::Stat*, mc::CommonStats, get_timePlayed__Fv);
    MC_VFUNC(mc::Stat*, mc::CommonStats, get_blocksPlaced__Fi);
    MC_VFUNC(mc::Stat*, mc::CommonStats, get_blocksMined__Fi);
    MC_VFUNC(mc::Stat*, mc::CommonStats, get_itemsCollected__FiT1);
    MC_VFUNC(mc::Stat*, mc::CommonStats, get_itemsCrafted__Fi);
    MC_VFUNC(mc::Stat*, mc::CommonStats, get_itemsSmelted__Fi);
    MC_VFUNC(mc::Stat*, mc::CommonStats, get_itemsUsed__Fi);
    MC_VFUNC(mc::Stat*, mc::CommonStats, get_itemsBought__Fi, int);
    MC_VFUNC(mc::Stat*, mc::CommonStats, get_armourDyed__Fi);
    MC_VFUNC(mc::Stat*, mc::CommonStats, get_killsEnderdragon__Fv);
    MC_VFUNC(mc::Stat*, mc::CommonStats, get_completeTheEnd__Fv);
    MC_VFUNC(mc::Stat*, mc::CommonStats, get_changedDimension__FiT1);
    MC_VFUNC(mc::Stat*, mc::CommonStats, get_enteredBiome__Fi);
    MC_VFUNC(mc::Stat*, mc::CommonStats, get_MG03_Score__Fv);
    MC_VFUNC(mc::Stat*, mc::CommonStats, get_MG03_RingCount__Fv);
    MC_VFUNC(mc::Stat*, mc::CommonStats, get_MG03_BestTimeScoreChallenge__Fv);
    MC_VFUNC(mc::Stat*, mc::CommonStats, get_MG03_BestTime__Fv);
    MC_VFUNC(void, mc::CommonStats, getParam_walkOneM__Fi);
    MC_VFUNC(void, mc::CommonStats, getParam_swimOneM__Fi);
    MC_VFUNC(void, mc::CommonStats, getParam_fallOneM__Fi);
    MC_VFUNC(void, mc::CommonStats, getParam_climbOneM__Fi);
    MC_VFUNC(void, mc::CommonStats, getParam_minecartOneM__Fi);
    MC_VFUNC(void, mc::CommonStats, getParam_boatOneM__Fi);
    MC_VFUNC(void, mc::CommonStats, getParam_pigOneM__Fi);
    MC_VFUNC(void, mc::CommonStats, getParam_cowsMilked__Fv);
    MC_VFUNC(void, mc::CommonStats, getParam_blocksPlaced__FiN21);
    MC_VFUNC(void, mc::CommonStats, getParam_blocksMined__FiN21);
    MC_VFUNC(void, mc::CommonStats, getParam_itemsCollected__FiN21);
    MC_VFUNC(void, mc::CommonStats, getParam_itemsCrafted__FiN21);
    MC_VFUNC(void, mc::CommonStats, getParam_itemsSmelted__FiN21);
    MC_VFUNC(void, mc::CommonStats, getParam_itemsUsed__FQ2_5boost25shared_ptr__tm__8_6Player35not_null_ptr__tm__15_12ItemInstance);
    MC_VFUNC(void, mc::CommonStats, getParam_itemsBought__FiN21);
    MC_VFUNC(void, mc::CommonStats, getParam_mobKill__FQ2_5boost25shared_ptr__tm__8_6PlayerQ2_5boost22shared_ptr__tm__5_3MobPC12DamageSource);
    MC_VFUNC(void, mc::CommonStats, getParam_breedEntity__FUL);
    MC_VFUNC(void, mc::CommonStats, getParam_tamedEntity__FUL);
    MC_VFUNC(void, mc::CommonStats, getParam_curedEntity__FUL);
    MC_VFUNC(void, mc::CommonStats, getParam_craftedEntity__FUL);
    MC_VFUNC(void, mc::CommonStats, getParam_shearedEntity__FUL);
    MC_VFUNC(void, mc::CommonStats, getParam_time__Fi);
    MC_VFUNC(void, mc::CommonStats, getParam_changedDimension__FiT1);
    MC_VFUNC(void, mc::CommonStats, getParam_enteredBiome__Fi);
    MC_VFUNC(void, mc::CommonStats, getParam_achievement__F6eAward);
    MC_VFUNC(void, mc::CommonStats, getParam_onARail__Fi);
    MC_VFUNC(void, mc::CommonStats, getParam_overkill__Fi);
    MC_VFUNC(void, mc::CommonStats, getParam_openInventory__Fi);
    MC_VFUNC(void, mc::CommonStats, getParam_chestfulOfCobblestone__Fi);
    MC_VFUNC(void, mc::CommonStats, getParam_musicToMyEars__Fi);
    MC_VFUNC(void, mc::CommonStats, getParam_MG03Score__Fi);
    MC_VFUNC(void, mc::CommonStats, getParam_MG03RingCount__Fi);
    MC_VFUNC(void, mc::CommonStats, getParam_MG03BestTime__FUi);
    MC_VFUNC(void, mc::CommonStats, getParam_tieDyeOutfit__Fi);
    MC_VFUNC(void, mc::CommonStats, getParam_trampoline__Fi);
    MC_VFUNC(void, mc::CommonStats, getParam_spawnWither__Fv);
    MC_VFUNC(void, mc::CommonStats, getParam_killWither__Fv);
    MC_VFUNC(void, mc::CommonStats, getParam_fullBeacon__Fv);
    MC_VFUNC(void, mc::CommonStats, getParam_overpowered__Fv);
    MC_VFUNC(void, mc::CommonStats, getParam_smeltEverything__Fv);
    MC_VFUNC(void, mc::CommonStats, getParam_camouflage__Fv);
    MC_VFUNC(void, mc::CommonStats, getParam_freightStation__Fv);
    MC_VFUNC(void, mc::CommonStats, getParam_theStudent__Fv);
    MC_VFUNC(void, mc::CommonStats, getParam_hasBecomeTheMaster__Fv);
    MC_VFUNC(void, mc::CommonStats, getParam_tisButAScratch__Fv);
    MC_VFUNC(void, mc::CommonStats, getParam_cupid__Fv);
    MC_VFUNC(void, mc::CommonStats, getParam_youWontLikeMeWhenImHungry__Fv);
    MC_VFUNC(void, mc::CommonStats, getParam_mine__Fv);
    MC_VFUNC(void, mc::CommonStats, getParam_superSonic__Fi);
    MC_VFUNC(void, mc::CommonStats, getParam_freeDiver__Fi);
    MC_VFUNC(void, mc::CommonStats, getParam_beamMeUp__Fi);
    MC_VFUNC(void, mc::CommonStats, getParam_mapRoom__Fi);
    MC_VFUNC(void, mc::CommonStats, getParam_tenaciousBall__Fi);
    MC_VFUNC(void, mc::CommonStats, getParam_suckMySnowballs__Fi);
    MC_VFUNC(void, mc::CommonStats, getParam_greatViewFromUpHere__Fi);
    MC_VFUNC(void, mc::CommonStats, getParam_soIGotThatGoingForMe__Fi);
    MC_VFUNC(void, mc::CommonStats, getParam_noArgs__Fv);
};

struct VTable_CommonStats : public mc_ghs::VTable, public VTable_CommonStats_Functions
{
};

} // namespace mc_vtbl

namespace mc
{

class CommonStats
{
public:
    mc_ghs::VTable *vtable;
    unsigned int field_0x4;
    unsigned int field_0x8;
    unsigned int field_0xC;
    unsigned int field_0x10;
    unsigned int field_0x14;
    unsigned int field_0x18;

    static CommonStats *&instance;

    mc_vtbl::VTable_CommonStats *getVTable()
    {
        return reinterpret_cast<mc_vtbl::VTable_CommonStats*>(vtable);
    }

    Stat *get_stat(int arg1)
    {
        return ((Stat*(*)(CommonStats*,int))0x02259840)(this, arg1);
    }
    Stat *get_walkOneM()
    {
        return ((Stat*(*)(CommonStats*))0x02259854)(this);
    }
    Stat *get_swimOneM()
    {
        return ((Stat*(*)(CommonStats*))0x02259860)(this);
    }
    Stat *get_fallOneM()
    {
        return ((Stat*(*)(CommonStats*))0x0225986C)(this);
    }
    Stat *get_climbOneM()
    {
        return ((Stat*(*)(CommonStats*))0x02259878)(this);
    }
    Stat *get_minecartOneM()
    {
        return ((Stat*(*)(CommonStats*))0x02259884)(this);
    }
    Stat *get_boatOneM()
    {
        return ((Stat*(*)(CommonStats*))0x02259890)(this);
    }
    Stat *get_pigOneM()
    {
        return ((Stat*(*)(CommonStats*))0x0225989C)(this);
    }
    Stat *get_portalsCreated()
    {
        return ((Stat*(*)(CommonStats*))0x022598A8)(this);
    }
    Stat *get_cowsMilked()
    {
        return ((Stat*(*)(CommonStats*))0x022598B4)(this);
    }
    Stat *get_netherLavaCollected()
    {
        return ((Stat*(*)(CommonStats*))0x022598C0)(this);
    }
    Stat *get_killsZombie()
    {
        return ((Stat*(*)(CommonStats*))0x022598CC)(this);
    }
    Stat *get_killsSkeleton()
    {
        return ((Stat*(*)(CommonStats*))0x022598D8)(this);
    }
    Stat *get_killsCreeper()
    {
        return ((Stat*(*)(CommonStats*))0x022598E4)(this);
    }
    Stat *get_killsSpider()
    {
        return ((Stat*(*)(CommonStats*))0x022598F0)(this);
    }
    Stat *get_killsSpiderJockey()
    {
        return ((Stat*(*)(CommonStats*))0x022598FC)(this);
    }
    Stat *get_killsZombiePigman()
    {
        return ((Stat*(*)(CommonStats*))0x02259908)(this);
    }
    Stat *get_killsSlime()
    {
        return ((Stat*(*)(CommonStats*))0x02259914)(this);
    }
    Stat *get_killsGhast()
    {
        return ((Stat*(*)(CommonStats*))0x02259920)(this);
    }
    Stat *get_killsNetherZombiePigman()
    {
        return ((Stat*(*)(CommonStats*))0x0225992C)(this);
    }
    Stat *get_totalBlocksMined()
    {
        return ((Stat*(*)(CommonStats*))0x02259938)(this);
    }
    Stat *get_timePlayed()
    {
        return ((Stat*(*)(CommonStats*))0x02259944)(this);
    }
    Stat *get_MG03_Score()
    {
        return ((Stat*(*)(CommonStats*))0x02259950)(this);
    }
    Stat *get_MG03_RingCount()
    {
        return ((Stat*(*)(CommonStats*))0x0225995C)(this);
    }
    Stat *get_MG03_BestTimeScoreChallenge()
    {
        return ((Stat*(*)(CommonStats*))0x02259968)(this);
    }
    Stat *get_MG03_BestTime()
    {
        return ((Stat*(*)(CommonStats*))0x02259974)(this);
    }
    Stat *get_breedEntity(unsigned long long arg1)
    {
        return ((Stat*(*)(CommonStats*,unsigned long long))0x02259980)(this, arg1);
    }
    Stat *get_tamedEntity(unsigned long long arg1)
    {
        return ((Stat*(*)(CommonStats*,unsigned long long))0x022599A0)(this, arg1);
    }
    Stat *get_craftedEntity(unsigned long long arg1)
    {
        return ((Stat*(*)(CommonStats*,unsigned long long))0x02259A08)(this, arg1);
    }
    Stat *get_shearedEntity(unsigned long long arg1)
    {
        return ((Stat*(*)(CommonStats*,unsigned long long))0x02259A54)(this, arg1);
    }
    Stat *get_blocksPlaced(int arg1)
    {
        return ((Stat*(*)(CommonStats*,int))0x02259A7C)(this, arg1);
    }
    Stat *get_blocksMined(int arg1)
    {
        return ((Stat*(*)(CommonStats*,int))0x02259A90)(this, arg1);
    }
    Stat *get_itemsCollected(int arg1, int arg2)
    {
        return ((Stat*(*)(CommonStats*,int,int))0x02259AB0)(this, arg1, arg2);
    }
    Stat *get_itemsCrafted(int arg1)
    {
        return ((Stat*(*)(CommonStats*,int))0x02259B48)(this, arg1);
    }
    Stat *get_itemsSmelted(int arg1)
    {
        return ((Stat*(*)(CommonStats*,int))0x02259B5C)(this, arg1);
    }
    Stat *get_itemsUsed(int arg1)
    {
        return ((Stat*(*)(CommonStats*,int))0x02259B70)(this, arg1);
    }
    Stat *get_itemsBought(int arg1)
    {
        return ((Stat*(*)(CommonStats*,int))0x02259BB0)(this, arg1);
    }
    Stat *get_armourDyed(int arg1)
    {
        return ((Stat*(*)(CommonStats*,int))0x02259C18)(this, arg1);
    }
    Stat *get_killsEnderdragon()
    {
        return ((Stat*(*)(CommonStats*))0x02259C7C)(this);
    }
    Stat *get_completeTheEnd()
    {
        return ((Stat*(*)(CommonStats*))0x02259C88)(this);
    }
    Stat *get_enteredBiome(int arg1)
    {
        return ((Stat*(*)(CommonStats*,int))0x02259C94)(this, arg1);
    }
    Stat *get_achievement(eAward arg1)
    {
        return ((Stat*(*)(CommonStats*,eAward))0x02259CD4)(this, arg1);
    }
    static void makeParam(int arg1)
    {
        ((void(*)(int))0x0225A300)(arg1);
    }
    void getParam_MG03Score(int arg1)
    {
        ((void(*)(CommonStats*,int))0x0225A37C)(this, arg1);
    }
    int getParam_MG03RingCount(int arg1)
    {
        return ((int(*)(CommonStats*,int))0x0225A3AC)(this, arg1);
    }
    void getParam_MG03BestTime(unsigned int arg1)
    {
        ((void(*)(CommonStats*,unsigned int))0x0225A3DC)(this, arg1);
    }
    void getParam_walkOneM(int arg1)
    {
        ((void(*)(CommonStats*,int))0x0225A458)(this, arg1);
    }
    void getParam_swimOneM(int arg1)
    {
        ((void(*)(CommonStats*,int))0x0225A488)(this, arg1);
    }
    void getParam_fallOneM(int arg1)
    {
        ((void(*)(CommonStats*,int))0x0225A4B8)(this, arg1);
    }
    void getParam_climbOneM(int arg1)
    {
        ((void(*)(CommonStats*,int))0x0225A4E8)(this, arg1);
    }
    void getParam_minecartOneM(int arg1)
    {
        ((void(*)(CommonStats*,int))0x0225A518)(this, arg1);
    }
    void getParam_boatOneM(int arg1)
    {
        ((void(*)(CommonStats*,int))0x0225A548)(this, arg1);
    }
    void getParam_pigOneM(int arg1)
    {
        ((void(*)(CommonStats*,int))0x0225A578)(this, arg1);
    }
    void getParam_blocksMined(int arg1, int arg2, int arg3)
    {
        ((void(*)(CommonStats*,int,int,int))0x0225A5A8)(this, arg1, arg2, arg3);
    }
    void getParam_itemsCollected(int arg1, int arg2, int arg3)
    {
        ((void(*)(CommonStats*,int,int,int))0x0225A5D8)(this, arg1, arg2, arg3);
    }
    void getParam_itemsCrafted(int arg1, int arg2, int arg3)
    {
        ((void(*)(CommonStats*,int,int,int))0x0225A608)(this, arg1, arg2, arg3);
    }
    void getParam_itemsSmelted(int arg1, int arg2, int arg3)
    {
        ((void(*)(CommonStats*,int,int,int))0x0225A638)(this, arg1, arg2, arg3);
    }
    void getParam_itemsBought(int arg1, int arg2, int arg3)
    {
        ((void(*)(CommonStats*,int,int,int))0x0225A668)(this, arg1, arg2, arg3);
    }
    void getParam_time(int arg1)
    {
        ((void(*)(CommonStats*,int))0x0225A698)(this, arg1);
    }
    void getParam_noArgs()
    {
        ((void(*)(CommonStats*))0x0225A6C8)(this);
    }
    static void readParam(arrayWithLength<unsigned char> arg1)
    {
        ((void(*)(arrayWithLength<unsigned char>))0x0225A6F8)(arg1);
    }
    void __dt(bool disposing = true)
    {
        ((void(*)(CommonStats*,bool))0x02282F30)(this, disposing);
    }

    void invoke___dt(bool arg1) { getVTable()->__dt__Fv(this, arg1); }
    mc::Stat *invoke_get_stat() { return getVTable()->get_stat__Fi(this); }
    mc::Stat *invoke_get_achievement() { return getVTable()->get_achievement__F6eAward(this); }
    mc::Stat *invoke_get_walkOneM() { return getVTable()->get_walkOneM__Fv(this); }
    mc::Stat *invoke_get_swimOneM() { return getVTable()->get_swimOneM__Fv(this); }
    mc::Stat *invoke_get_fallOneM() { return getVTable()->get_fallOneM__Fv(this); }
    mc::Stat *invoke_get_climbOneM() { return getVTable()->get_climbOneM__Fv(this); }
    mc::Stat *invoke_get_minecartOneM() { return getVTable()->get_minecartOneM__Fv(this); }
    mc::Stat *invoke_get_boatOneM() { return getVTable()->get_boatOneM__Fv(this); }
    mc::Stat *invoke_get_pigOneM() { return getVTable()->get_pigOneM__Fv(this); }
    mc::Stat *invoke_get_portalsCreated() { return getVTable()->get_portalsCreated__Fv(this); }
    mc::Stat *invoke_get_cowsMilked() { return getVTable()->get_cowsMilked__Fv(this); }
    mc::Stat *invoke_get_netherLavaCollected() { return getVTable()->get_netherLavaCollected__Fv(this); }
    mc::Stat *invoke_get_killMob() { return getVTable()->get_killMob__Fv(this); }
    mc::Stat *invoke_get_killsZombie() { return getVTable()->get_killsZombie__Fv(this); }
    mc::Stat *invoke_get_killsSkeleton() { return getVTable()->get_killsSkeleton__Fv(this); }
    mc::Stat *invoke_get_killsCreeper() { return getVTable()->get_killsCreeper__Fv(this); }
    mc::Stat *invoke_get_killsSpider() { return getVTable()->get_killsSpider__Fv(this); }
    mc::Stat *invoke_get_killsSpiderJockey() { return getVTable()->get_killsSpiderJockey__Fv(this); }
    mc::Stat *invoke_get_killsZombiePigman() { return getVTable()->get_killsZombiePigman__Fv(this); }
    mc::Stat *invoke_get_killsSlime() { return getVTable()->get_killsSlime__Fv(this); }
    mc::Stat *invoke_get_killsGhast() { return getVTable()->get_killsGhast__Fv(this); }
    mc::Stat *invoke_get_killsNetherZombiePigman() { return getVTable()->get_killsNetherZombiePigman__Fv(this); }
    mc::Stat *invoke_get_breedEntity() { return getVTable()->get_breedEntity__FUL(this); }
    mc::Stat *invoke_get_tamedEntity() { return getVTable()->get_tamedEntity__FUL(this); }
    mc::Stat *invoke_get_curedEntity() { return getVTable()->get_curedEntity__FUL(this); }
    mc::Stat *invoke_get_craftedEntity() { return getVTable()->get_craftedEntity__FUL(this); }
    mc::Stat *invoke_get_shearedEntity() { return getVTable()->get_shearedEntity__FUL(this); }
    mc::Stat *invoke_get_totalBlocksMined() { return getVTable()->get_totalBlocksMined__Fv(this); }
    mc::Stat *invoke_get_timePlayed() { return getVTable()->get_timePlayed__Fv(this); }
    mc::Stat *invoke_get_blocksPlaced() { return getVTable()->get_blocksPlaced__Fi(this); }
    mc::Stat *invoke_get_blocksMined() { return getVTable()->get_blocksMined__Fi(this); }
    mc::Stat *invoke_get_itemsCollected() { return getVTable()->get_itemsCollected__FiT1(this); }
    mc::Stat *invoke_get_itemsCrafted() { return getVTable()->get_itemsCrafted__Fi(this); }
    mc::Stat *invoke_get_itemsSmelted() { return getVTable()->get_itemsSmelted__Fi(this); }
    mc::Stat *invoke_get_itemsUsed() { return getVTable()->get_itemsUsed__Fi(this); }
    mc::Stat *invoke_get_itemsBought(int arg1) { return getVTable()->get_itemsBought__Fi(this, arg1); }
    mc::Stat *invoke_get_armourDyed() { return getVTable()->get_armourDyed__Fi(this); }
    mc::Stat *invoke_get_killsEnderdragon() { return getVTable()->get_killsEnderdragon__Fv(this); }
    mc::Stat *invoke_get_completeTheEnd() { return getVTable()->get_completeTheEnd__Fv(this); }
    mc::Stat *invoke_get_changedDimension() { return getVTable()->get_changedDimension__FiT1(this); }
    mc::Stat *invoke_get_enteredBiome() { return getVTable()->get_enteredBiome__Fi(this); }
    mc::Stat *invoke_get_MG03_Score() { return getVTable()->get_MG03_Score__Fv(this); }
    mc::Stat *invoke_get_MG03_RingCount() { return getVTable()->get_MG03_RingCount__Fv(this); }
    mc::Stat *invoke_get_MG03_BestTimeScoreChallenge() { return getVTable()->get_MG03_BestTimeScoreChallenge__Fv(this); }
    mc::Stat *invoke_get_MG03_BestTime() { return getVTable()->get_MG03_BestTime__Fv(this); }
    void invoke_getParam_walkOneM() { getVTable()->getParam_walkOneM__Fi(this); }
    void invoke_getParam_swimOneM() { getVTable()->getParam_swimOneM__Fi(this); }
    void invoke_getParam_fallOneM() { getVTable()->getParam_fallOneM__Fi(this); }
    void invoke_getParam_climbOneM() { getVTable()->getParam_climbOneM__Fi(this); }
    void invoke_getParam_minecartOneM() { getVTable()->getParam_minecartOneM__Fi(this); }
    void invoke_getParam_boatOneM() { getVTable()->getParam_boatOneM__Fi(this); }
    void invoke_getParam_pigOneM() { getVTable()->getParam_pigOneM__Fi(this); }
    void invoke_getParam_cowsMilked() { getVTable()->getParam_cowsMilked__Fv(this); }
    void invoke_getParam_blocksPlaced() { getVTable()->getParam_blocksPlaced__FiN21(this); }
    void invoke_getParam_blocksMined() { getVTable()->getParam_blocksMined__FiN21(this); }
    void invoke_getParam_itemsCollected() { getVTable()->getParam_itemsCollected__FiN21(this); }
    void invoke_getParam_itemsCrafted() { getVTable()->getParam_itemsCrafted__FiN21(this); }
    void invoke_getParam_itemsSmelted() { getVTable()->getParam_itemsSmelted__FiN21(this); }
    void invoke_getParam_itemsUsed() { getVTable()->getParam_itemsUsed__FQ2_5boost25shared_ptr__tm__8_6Player35not_null_ptr__tm__15_12ItemInstance(this); }
    void invoke_getParam_itemsBought() { getVTable()->getParam_itemsBought__FiN21(this); }
    void invoke_getParam_mobKill() { getVTable()->getParam_mobKill__FQ2_5boost25shared_ptr__tm__8_6PlayerQ2_5boost22shared_ptr__tm__5_3MobPC12DamageSource(this); }
    void invoke_getParam_breedEntity() { getVTable()->getParam_breedEntity__FUL(this); }
    void invoke_getParam_tamedEntity() { getVTable()->getParam_tamedEntity__FUL(this); }
    void invoke_getParam_curedEntity() { getVTable()->getParam_curedEntity__FUL(this); }
    void invoke_getParam_craftedEntity() { getVTable()->getParam_craftedEntity__FUL(this); }
    void invoke_getParam_shearedEntity() { getVTable()->getParam_shearedEntity__FUL(this); }
    void invoke_getParam_time() { getVTable()->getParam_time__Fi(this); }
    void invoke_getParam_changedDimension() { getVTable()->getParam_changedDimension__FiT1(this); }
    void invoke_getParam_enteredBiome() { getVTable()->getParam_enteredBiome__Fi(this); }
    void invoke_getParam_achievement() { getVTable()->getParam_achievement__F6eAward(this); }
    void invoke_getParam_onARail() { getVTable()->getParam_onARail__Fi(this); }
    void invoke_getParam_overkill() { getVTable()->getParam_overkill__Fi(this); }
    void invoke_getParam_openInventory() { getVTable()->getParam_openInventory__Fi(this); }
    void invoke_getParam_chestfulOfCobblestone() { getVTable()->getParam_chestfulOfCobblestone__Fi(this); }
    void invoke_getParam_musicToMyEars() { getVTable()->getParam_musicToMyEars__Fi(this); }
    void invoke_getParam_MG03Score() { getVTable()->getParam_MG03Score__Fi(this); }
    void invoke_getParam_MG03RingCount() { getVTable()->getParam_MG03RingCount__Fi(this); }
    void invoke_getParam_MG03BestTime() { getVTable()->getParam_MG03BestTime__FUi(this); }
    void invoke_getParam_tieDyeOutfit() { getVTable()->getParam_tieDyeOutfit__Fi(this); }
    void invoke_getParam_trampoline() { getVTable()->getParam_trampoline__Fi(this); }
    void invoke_getParam_spawnWither() { getVTable()->getParam_spawnWither__Fv(this); }
    void invoke_getParam_killWither() { getVTable()->getParam_killWither__Fv(this); }
    void invoke_getParam_fullBeacon() { getVTable()->getParam_fullBeacon__Fv(this); }
    void invoke_getParam_overpowered() { getVTable()->getParam_overpowered__Fv(this); }
    void invoke_getParam_smeltEverything() { getVTable()->getParam_smeltEverything__Fv(this); }
    void invoke_getParam_camouflage() { getVTable()->getParam_camouflage__Fv(this); }
    void invoke_getParam_freightStation() { getVTable()->getParam_freightStation__Fv(this); }
    void invoke_getParam_theStudent() { getVTable()->getParam_theStudent__Fv(this); }
    void invoke_getParam_hasBecomeTheMaster() { getVTable()->getParam_hasBecomeTheMaster__Fv(this); }
    void invoke_getParam_tisButAScratch() { getVTable()->getParam_tisButAScratch__Fv(this); }
    void invoke_getParam_cupid() { getVTable()->getParam_cupid__Fv(this); }
    void invoke_getParam_youWontLikeMeWhenImHungry() { getVTable()->getParam_youWontLikeMeWhenImHungry__Fv(this); }
    void invoke_getParam_mine() { getVTable()->getParam_mine__Fv(this); }
    void invoke_getParam_superSonic() { getVTable()->getParam_superSonic__Fi(this); }
    void invoke_getParam_freeDiver() { getVTable()->getParam_freeDiver__Fi(this); }
    void invoke_getParam_beamMeUp() { getVTable()->getParam_beamMeUp__Fi(this); }
    void invoke_getParam_mapRoom() { getVTable()->getParam_mapRoom__Fi(this); }
    void invoke_getParam_tenaciousBall() { getVTable()->getParam_tenaciousBall__Fi(this); }
    void invoke_getParam_suckMySnowballs() { getVTable()->getParam_suckMySnowballs__Fi(this); }
    void invoke_getParam_greatViewFromUpHere() { getVTable()->getParam_greatViewFromUpHere__Fi(this); }
    void invoke_getParam_soIGotThatGoingForMe() { getVTable()->getParam_soIGotThatGoingForMe__Fi(this); }
    void invoke_getParam_noArgs() { getVTable()->getParam_noArgs__Fv(this); }
};
MC_CHECK_SIZE(CommonStats, 0x1C);

} // namespace mc
