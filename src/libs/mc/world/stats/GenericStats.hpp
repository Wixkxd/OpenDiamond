#pragma once

#include <libs/mc/internal/boost/shared_ptr.hpp>
#include "../eAward.hpp"

namespace mc
{

class BlockState;
class DamageSource;
class Item;
class ItemInstance;
class Mob;
class Player;
class Stats;

class GenericStats
{
public:
    static void openInventory()
    {
        ((void(*)())0x023FA408)();
    }
    static void mineWood()
    {
        ((void(*)())0x023FA424)();
    }
    static void buildWorkbench()
    {
        ((void(*)())0x023FA440)();
    }
    static void buildPickaxe()
    {
        ((void(*)())0x023FA45C)();
    }
    static void buildFurnace()
    {
        ((void(*)())0x023FA478)();
    }
    static void acquireIron()
    {
        ((void(*)())0x023FA494)();
    }
    static void buildHoe()
    {
        ((void(*)())0x023FA4B0)();
    }
    static void makeBread()
    {
        ((void(*)())0x023FA4CC)();
    }
    static void bakeCake()
    {
        ((void(*)())0x023FA4E8)();
    }
    static void buildBetterPickaxe()
    {
        ((void(*)())0x023FA504)();
    }
    static void cookFish()
    {
        ((void(*)())0x023FA520)();
    }
    static void onARail()
    {
        ((void(*)())0x023FA53C)();
    }
    static void buildSword()
    {
        ((void(*)())0x023FA558)();
    }
    static void killEnemy()
    {
        ((void(*)())0x023FA574)();
    }
    static void killCow()
    {
        ((void(*)())0x023FA590)();
    }
    static void flyPig()
    {
        ((void(*)())0x023FA5AC)();
    }
    static void snipeSkeleton()
    {
        ((void(*)())0x023FA5C8)();
    }
    static void diamonds()
    {
        ((void(*)())0x023FA5E4)();
    }
    static void ghast()
    {
        ((void(*)())0x023FA600)();
    }
    static void blazeRod()
    {
        ((void(*)())0x023FA61C)();
    }
    static void potion()
    {
        ((void(*)())0x023FA638)();
    }
    static void theEnd()
    {
        ((void(*)())0x023FA654)();
    }
    static void winGame()
    {
        ((void(*)())0x023FA670)();
    }
    static void enchantments()
    {
        ((void(*)())0x023FA68C)();
    }
    static void overkill()
    {
        ((void(*)())0x023FA6A8)();
    }
    static void bookcase()
    {
        ((void(*)())0x023FA6C4)();
    }
    static void leaderOfThePack()
    {
        ((void(*)())0x023FA6E0)();
    }
    static void MOARTools()
    {
        ((void(*)())0x023FA6FC)();
    }
    static void dispenseWithThis()
    {
        ((void(*)())0x023FA718)();
    }
    static void InToTheNether()
    {
        ((void(*)())0x023FA734)();
    }
    static void socialPost()
    {
        ((void(*)())0x023FA750)();
    }
    static void mine100Blocks()
    {
        ((void(*)())0x023FA76C)();
    }
    static void kill10Creepers()
    {
        ((void(*)())0x023FA788)();
    }
    static void adventuringTime()
    {
        ((void(*)())0x023FA7A4)();
    }
    static void repopulation()
    {
        ((void(*)())0x023FA7C0)();
    }
    static void diamondsToYou()
    {
        ((void(*)())0x023FA7DC)();
    }
    static void porkChop()
    {
        ((void(*)())0x023FA7F8)();
    }
    static void passingTheTime()
    {
        ((void(*)())0x023FA814)();
    }
    static void archer()
    {
        ((void(*)())0x023FA830)();
    }
    static void theHaggler()
    {
        ((void(*)())0x023FA84C)();
    }
    static void potPlanter()
    {
        ((void(*)())0x023FA868)();
    }
    static void itsASign()
    {
        ((void(*)())0x023FA884)();
    }
    static void ironBelly()
    {
        ((void(*)())0x023FA8A0)();
    }
    static void haveAShearfulDay()
    {
        ((void(*)())0x023FA8BC)();
    }
    static void rainbowCollection()
    {
        ((void(*)())0x023FA8D8)();
    }
    static void stayinFrosty()
    {
        ((void(*)())0x023FA8F4)();
    }
    static void chestfulOfCobblestone()
    {
        ((void(*)())0x023FA910)();
    }
    static void renewableEnergy()
    {
        ((void(*)())0x023FA92C)();
    }
    static void musicToMyEars()
    {
        ((void(*)())0x023FA948)();
    }
    static void bodyGuard()
    {
        ((void(*)())0x023FA964)();
    }
    static void ironMan()
    {
        ((void(*)())0x023FA980)();
    }
    static void zombieDoctor()
    {
        ((void(*)())0x023FA99C)();
    }
    static void lionTamer()
    {
        ((void(*)())0x023FA9B8)();
    }
    static void spawnWither()
    {
        ((void(*)())0x023FA9D4)();
    }
    static void killWither()
    {
        ((void(*)())0x023FA9F0)();
    }
    static void fullBeacon()
    {
        ((void(*)())0x023FAA0C)();
    }
    static void overpowered()
    {
        ((void(*)())0x023FAA28)();
    }
    static void tieDyeOutfit()
    {
        ((void(*)())0x023FAA44)();
    }
    static void trampoline()
    {
        ((void(*)())0x023FAA60)();
    }
    static void theStudent()
    {
        ((void(*)())0x023FAA7C)();
    }
    static bool hasBecomeTheMaster()
    {
        return ((bool(*)())0x023FAA98)();
    }
    static void tisButAScratch()
    {
        ((void(*)())0x023FAAB4)();
    }
    static void cupid()
    {
        ((void(*)())0x023FAAD0)();
    }
    static void youWontLikeMeWhenImHungry()
    {
        ((void(*)())0x023FAAEC)();
    }
    static void mine()
    {
        ((void(*)())0x023FAB08)();
    }
    static void theEndAgain()
    {
        ((void(*)())0x023FAB24)();
    }
    static void youNeedAMint()
    {
        ((void(*)())0x023FAB40)();
    }
    static void superSonic()
    {
        ((void(*)())0x023FAB5C)();
    }
    static void drySpell()
    {
        ((void(*)())0x023FAB78)();
    }
    static void freeDiver()
    {
        ((void(*)())0x023FAB94)();
    }
    static void superFuel()
    {
        ((void(*)())0x023FABB0)();
    }
    static void saddleUp()
    {
        ((void(*)())0x023FABCC)();
    }
    static void tasteOfYourOwnMedicine()
    {
        ((void(*)())0x023FABE8)();
    }
    static void beamMeUp()
    {
        ((void(*)())0x023FAC04)();
    }
    static void mapRoom()
    {
        ((void(*)())0x023FAC20)();
    }
    static void camouflage()
    {
        ((void(*)())0x023FAC3C)();
    }
    static void backFromTheDead()
    {
        ((void(*)())0x023FAC58)();
    }
    static void equipYourFists()
    {
        ((void(*)())0x023FAC74)();
    }
    static void tenaciousBall()
    {
        ((void(*)())0x023FAC90)();
    }
    static void deadshot()
    {
        ((void(*)())0x023FACAC)();
    }
    static void suckMySnowballs()
    {
        ((void(*)())0x023FACC8)();
    }
    static void mountainTop()
    {
        ((void(*)())0x023FACE4)();
    }
    static void willLikeNoOther()
    {
        ((void(*)())0x023FAD00)();
    }
    static void theDeepEnd()
    {
        ((void(*)())0x023FAD1C)();
    }
    static void greatViewFromUpHere()
    {
        ((void(*)())0x023FAD38)();
    }
    static void changeOfSheets()
    {
        ((void(*)())0x023FAD54)();
    }
    static void cheatingDeath()
    {
        ((void(*)())0x023FAD70)();
    }
    static void soIGotThatGoingForMe()
    {
        ((void(*)())0x023FAD8C)();
    }
    static void letItGo()
    {
        ((void(*)())0x023FADA8)();
    }
    static void feelingIll()
    {
        ((void(*)())0x023FADC4)();
    }
    static void _1234Pickle()
    {
        ((void(*)())0x023FADE0)();
    }
    static void alternativeFuel()
    {
        ((void(*)())0x023FADFC)();
    }
    static void moskstraumen()
    {
        ((void(*)())0x023FAE18)();
    }
    static void castaway()
    {
        ((void(*)())0x023FAE34)();
    }
    static void sleepWithTheFishes()
    {
        ((void(*)())0x023FAE50)();
    }
    static void echolocation()
    {
        ((void(*)())0x023FAE6C)();
    }
    static void param_MG03Score(int arg1)
    {
        ((void(*)(int))0x023FAE88)(arg1);
    }
    static void param_MG03BestTime(unsigned int arg1)
    {
        ((void(*)(unsigned int))0x023FAEC0)(arg1);
    }
    static void param_MG03RingCount(int arg1)
    {
        ((void(*)(int))0x023FAEF8)(arg1);
    }
    static void param_walk(int arg1)
    {
        ((void(*)(int))0x023FAF30)(arg1);
    }
    static void param_swim(int arg1)
    {
        ((void(*)(int))0x023FAF68)(arg1);
    }
    static void param_fall(int arg1)
    {
        ((void(*)(int))0x023FAFA0)(arg1);
    }
    static void param_climb(int arg1)
    {
        ((void(*)(int))0x023FAFD8)(arg1);
    }
    static void param_minecart(int arg1)
    {
        ((void(*)(int))0x023FB010)(arg1);
    }
    static void param_boat(int arg1)
    {
        ((void(*)(int))0x023FB048)(arg1);
    }
    static void param_pig(int arg1)
    {
        ((void(*)(int))0x023FB080)(arg1);
    }
    static void param_cowsMilked()
    {
        ((void(*)())0x023FB0B8)();
    }
    static void param_blocksPlaced(BlockState const *arg1, int arg2)
    {
        ((void(*)(BlockState const*,int))0x023FB0EC)(arg1, arg2);
    }
    static void param_blocksMined(BlockState const *arg1, int arg2)
    {
        ((void(*)(BlockState const*,int))0x023FB19C)(arg1, arg2);
    }
    static void param_itemsCollected(Item *arg1, int arg2, int arg3)
    {
        ((void(*)(Item*,int,int))0x023FB24C)(arg1, arg2, arg3);
    }
    static void param_itemsCrafted(Item *arg1, int arg2, int arg3)
    {
        ((void(*)(Item*,int,int))0x023FB2C8)(arg1, arg2, arg3);
    }
    static void param_itemsSmelted(Item *arg1, int arg2, int arg3)
    {
        ((void(*)(Item*,int,int))0x023FB344)(arg1, arg2, arg3);
    }
    static void param_itemsUsed(mc_boost::shared_ptr<Player> arg1, mc_boost::shared_ptr<ItemInstance> arg2)
    {
        ((void(*)(mc_boost::shared_ptr<Player>,mc_boost::shared_ptr<ItemInstance>))0x023FB3C0)(arg1, arg2);
    }
    static void param_itemsBought(Item *arg1, int arg2, int arg3)
    {
        ((void(*)(Item*,int,int))0x023FB638)(arg1, arg2, arg3);
    }
    static void param_mobKill(mc_boost::shared_ptr<Player> arg1, mc_boost::shared_ptr<Mob> arg2, DamageSource const *arg3)
    {
        ((void(*)(mc_boost::shared_ptr<Player>,mc_boost::shared_ptr<Mob>,DamageSource const*))0x023FB6B4)(arg1, arg2, arg3);
    }
    static void param_breedEntity(unsigned long long arg1)
    {
        ((void(*)(unsigned long long))0x023FB8CC)(arg1);
    }
    static void param_tamedEntity(unsigned long long arg1)
    {
        ((void(*)(unsigned long long))0x023FB908)(arg1);
    }
    static void param_curedEntity(unsigned long long arg1)
    {
        ((void(*)(unsigned long long))0x023FB944)(arg1);
    }
    static void param_craftedEntity(unsigned long long arg1)
    {
        ((void(*)(unsigned long long))0x023FB980)(arg1);
    }
    static void param_shearedEntity(unsigned long long arg1)
    {
        ((void(*)(unsigned long long))0x023FB9BC)(arg1);
    }
    static void param_time(int arg1)
    {
        ((void(*)(int))0x023FB9F8)(arg1);
    }
    static void param_changedDimension(int arg1, int arg2)
    {
        ((void(*)(int,int))0x023FBA30)(arg1, arg2);
    }
    static void param_enteredBiome(int arg1)
    {
        ((void(*)(int))0x023FBA6C)(arg1);
    }
    static void param_noArgs()
    {
        ((void(*)())0x023FBAA4)();
    }
    static void param_openInventory()
    {
        ((void(*)())0x023FBAD8)();
    }
    static void param_mineWood()
    {
        ((void(*)())0x023FBB10)();
    }
    static void param_buildWorkbench()
    {
        ((void(*)())0x023FBB48)();
    }
    static void param_buildPickaxe()
    {
        ((void(*)())0x023FBB80)();
    }
    static void param_buildFurnace()
    {
        ((void(*)())0x023FBBB8)();
    }
    static void param_acquireIron()
    {
        ((void(*)())0x023FBBF0)();
    }
    static void param_buildHoe()
    {
        ((void(*)())0x023FBC28)();
    }
    static void param_makeBread()
    {
        ((void(*)())0x023FBC60)();
    }
    static void param_bakeCake()
    {
        ((void(*)())0x023FBC98)();
    }
    static void param_buildBetterPickaxe()
    {
        ((void(*)())0x023FBCD0)();
    }
    static void param_cookFish()
    {
        ((void(*)())0x023FBD08)();
    }
    static void param_onARail(int arg1)
    {
        ((void(*)(int))0x023FBD40)(arg1);
    }
    static void param_buildSword()
    {
        ((void(*)())0x023FBD78)();
    }
    static void param_killEnemy()
    {
        ((void(*)())0x023FBDB0)();
    }
    static void param_killCow()
    {
        ((void(*)())0x023FBDE8)();
    }
    static void param_flyPig()
    {
        ((void(*)())0x023FBE20)();
    }
    static void param_snipeSkeleton()
    {
        ((void(*)())0x023FBE58)();
    }
    static void param_diamonds()
    {
        ((void(*)())0x023FBE90)();
    }
    static void param_ghast()
    {
        ((void(*)())0x023FBEC8)();
    }
    static void param_blazeRod()
    {
        ((void(*)())0x023FBF00)();
    }
    static void param_potion()
    {
        ((void(*)())0x023FBF38)();
    }
    static void param_theEnd()
    {
        ((void(*)())0x023FBF70)();
    }
    static void param_winGame()
    {
        ((void(*)())0x023FBFA8)();
    }
    static void param_enchantments()
    {
        ((void(*)())0x023FBFE0)();
    }
    static void param_overkill(int arg1)
    {
        ((void(*)(int))0x023FC018)(arg1);
    }
    static void param_bookcase()
    {
        ((void(*)())0x023FC050)();
    }
    static void param_leaderOfThePack()
    {
        ((void(*)())0x023FC088)();
    }
    static void param_MOARTools()
    {
        ((void(*)())0x023FC0C0)();
    }
    static void param_dispenseWithThis()
    {
        ((void(*)())0x023FC0F8)();
    }
    static void param_InToTheNether()
    {
        ((void(*)())0x023FC130)();
    }
    static void param_socialPost()
    {
        ((void(*)())0x023FC168)();
    }
    static void param_mine100Blocks()
    {
        ((void(*)())0x023FC1A0)();
    }
    static void param_kill10Creepers()
    {
        ((void(*)())0x023FC1D8)();
    }
    static void param_adventuringTime()
    {
        ((void(*)())0x023FC210)();
    }
    static void param_repopulation()
    {
        ((void(*)())0x023FC248)();
    }
    static void param_porkChop()
    {
        ((void(*)())0x023FC280)();
    }
    static void param_diamondsToYou()
    {
        ((void(*)())0x023FC2B8)();
    }
    static void param_passingTheTime()
    {
        ((void(*)())0x023FC2F0)();
    }
    static void param_archer()
    {
        ((void(*)())0x023FC328)();
    }
    static void param_theHaggler()
    {
        ((void(*)())0x023FC360)();
    }
    static void param_potPlanter()
    {
        ((void(*)())0x023FC398)();
    }
    static void param_itsASign()
    {
        ((void(*)())0x023FC3D0)();
    }
    static void param_ironBelly()
    {
        ((void(*)())0x023FC408)();
    }
    static void param_haveAShearfulDay()
    {
        ((void(*)())0x023FC440)();
    }
    static void param_rainbowCollection()
    {
        ((void(*)())0x023FC478)();
    }
    static void param_stayinFrosty()
    {
        ((void(*)())0x023FC4B0)();
    }
    static void param_chestfulOfCobblestone(int arg1)
    {
        ((void(*)(int))0x023FC4E8)(arg1);
    }
    static void param_renewableEnergy()
    {
        ((void(*)())0x023FC520)();
    }
    static void param_musicToMyEars(int arg1)
    {
        ((void(*)(int))0x023FC558)(arg1);
    }
    static void param_bodyGuard()
    {
        ((void(*)())0x023FC590)();
    }
    static void param_ironMan()
    {
        ((void(*)())0x023FC5C8)();
    }
    static void param_zombieDoctor()
    {
        ((void(*)())0x023FC600)();
    }
    static void param_lionTamer()
    {
        ((void(*)())0x023FC638)();
    }
    static void param_tieDyeOutfit(int arg1)
    {
        ((void(*)(int))0x023FC670)(arg1);
    }
    static void param_trampoline(int arg1)
    {
        ((void(*)(int))0x023FC6A8)(arg1);
    }
    static void param_spawnWither()
    {
        ((void(*)())0x023FC6E0)();
    }
    static void param_killWither()
    {
        ((void(*)())0x023FC714)();
    }
    static void param_fullBeacon()
    {
        ((void(*)())0x023FC748)();
    }
    static void param_overpowered()
    {
        ((void(*)())0x023FC77C)();
    }
    static void param_smeltEverything()
    {
        ((void(*)())0x023FC7B0)();
    }
    static void param_freightStation()
    {
        ((void(*)())0x023FC7E4)();
    }
    static void param_theStudent()
    {
        ((void(*)())0x023FC818)();
    }
    static void param_hasBecomeTheMaster()
    {
        ((void(*)())0x023FC84C)();
    }
    static void param_tisButAScratch()
    {
        ((void(*)())0x023FC880)();
    }
    static void param_cupid()
    {
        ((void(*)())0x023FC8B4)();
    }
    static void param_youWontLikeMeWhenImHungry()
    {
        ((void(*)())0x023FC8E8)();
    }
    static void param_mine()
    {
        ((void(*)())0x023FC91C)();
    }
    static void param_theEndAgain()
    {
        ((void(*)())0x023FC950)();
    }
    static void param_youNeedAMint()
    {
        ((void(*)())0x023FC988)();
    }
    static void param_superSonic(int arg1)
    {
        ((void(*)(int))0x023FC9C0)(arg1);
    }
    static void param_drySpell()
    {
        ((void(*)())0x023FC9F8)();
    }
    static void param_freeDiver(int arg1)
    {
        ((void(*)(int))0x023FCA30)(arg1);
    }
    static void param_superFuel()
    {
        ((void(*)())0x023FCA68)();
    }
    static void param_saddleUp()
    {
        ((void(*)())0x023FCAA0)();
    }
    static void param_tasteOfYourOwnMedicine()
    {
        ((void(*)())0x023FCAD8)();
    }
    static void param_beamMeUp(int arg1)
    {
        ((void(*)(int))0x023FCB10)(arg1);
    }
    static void param_mapRoom(int arg1)
    {
        ((void(*)(int))0x023FCB48)(arg1);
    }
    static void param_camouflage()
    {
        ((void(*)())0x023FCB80)();
    }
    static void param_backFromTheDead()
    {
        ((void(*)())0x023FCBB8)();
    }
    static void param_equipYourFists()
    {
        ((void(*)())0x023FCBF0)();
    }
    static void param_tenaciousBall(int arg1)
    {
        ((void(*)(int))0x023FCC28)(arg1);
    }
    static void param_deadshot()
    {
        ((void(*)())0x023FCC60)();
    }
    static void param_suckMySnowballs(int arg1)
    {
        ((void(*)(int))0x023FCC98)(arg1);
    }
    static void param_mountainTop()
    {
        ((void(*)())0x023FCCD0)();
    }
    static void param_willLikeNoOther()
    {
        ((void(*)())0x023FCD08)();
    }
    static void param_theDeepEnd()
    {
        ((void(*)())0x023FCD40)();
    }
    static void param_greatViewFromUpHere(int arg1)
    {
        ((void(*)(int))0x023FCD78)(arg1);
    }
    static void param_soIGotThatGoingForMe(int arg1)
    {
        ((void(*)(int))0x023FCDB0)(arg1);
    }
    static void param_letItGo()
    {
        ((void(*)())0x023FCDE8)();
    }
    static void param_feelingIll()
    {
        ((void(*)())0x023FCE20)();
    }
    static void param_changeOfSheets()
    {
        ((void(*)())0x023FCE58)();
    }
    static void param_1234Pickle()
    {
        ((void(*)())0x023FCE90)();
    }
    static void param_alternativeFuel()
    {
        ((void(*)())0x023FCEC8)();
    }
    static void param_moskstraumen()
    {
        ((void(*)())0x023FCF00)();
    }
    static void param_castaway()
    {
        ((void(*)())0x023FCF38)();
    }
    static void param_sleepWithTheFishes()
    {
        ((void(*)())0x023FCF70)();
    }
    static void param_echolocation()
    {
        ((void(*)())0x023FCFA8)();
    }
    Stats *get_achievement(eAward arg1)
    {
        return ((Stats*(*)(GenericStats*,eAward))0x023FCFE0)(this, arg1);
    }
    Stats *get_walkOneM()
    {
        return ((Stats*(*)(GenericStats*))0x023FCFE8)(this);
    }
    Stats *get_swimOneM()
    {
        return ((Stats*(*)(GenericStats*))0x023FCFF0)(this);
    }
    Stats *get_fallOneM()
    {
        return ((Stats*(*)(GenericStats*))0x023FCFF8)(this);
    }
    Stats *get_climbOneM()
    {
        return ((Stats*(*)(GenericStats*))0x023FD000)(this);
    }
    Stats *get_minecartOneM()
    {
        return ((Stats*(*)(GenericStats*))0x023FD008)(this);
    }
    Stats *get_boatOneM()
    {
        return ((Stats*(*)(GenericStats*))0x023FD010)(this);
    }
    Stats *get_pigOneM()
    {
        return ((Stats*(*)(GenericStats*))0x023FD018)(this);
    }
    Stats *get_portalsCreated()
    {
        return ((Stats*(*)(GenericStats*))0x023FD020)(this);
    }
    Stats *get_cowsMilked()
    {
        return ((Stats*(*)(GenericStats*))0x023FD028)(this);
    }
    Stats *get_netherLavaCollected()
    {
        return ((Stats*(*)(GenericStats*))0x023FD030)(this);
    }
    Stats *get_killMob()
    {
        return ((Stats*(*)(GenericStats*))0x023FD038)(this);
    }
    Stats *get_killsZombie()
    {
        return ((Stats*(*)(GenericStats*))0x023FD040)(this);
    }
    Stats *get_killsSkeleton()
    {
        return ((Stats*(*)(GenericStats*))0x023FD048)(this);
    }
    Stats *get_killsCreeper()
    {
        return ((Stats*(*)(GenericStats*))0x023FD050)(this);
    }
    Stats *get_killsSpider()
    {
        return ((Stats*(*)(GenericStats*))0x023FD058)(this);
    }
    Stats *get_killsSpiderJockey()
    {
        return ((Stats*(*)(GenericStats*))0x023FD060)(this);
    }
    Stats *get_killsZombiePigman()
    {
        return ((Stats*(*)(GenericStats*))0x023FD068)(this);
    }
    Stats *get_killsSlime()
    {
        return ((Stats*(*)(GenericStats*))0x023FD070)(this);
    }
    Stats *get_killsGhast()
    {
        return ((Stats*(*)(GenericStats*))0x023FD078)(this);
    }
    Stats *get_killsNetherZombiePigman()
    {
        return ((Stats*(*)(GenericStats*))0x023FD080)(this);
    }
    Stats *get_breedEntity(unsigned long long arg1)
    {
        return ((Stats*(*)(GenericStats*,unsigned long long))0x023FD088)(this, arg1);
    }
    Stats *get_tamedEntity(unsigned long long arg1)
    {
        return ((Stats*(*)(GenericStats*,unsigned long long))0x023FD090)(this, arg1);
    }
    Stats *get_curedEntity(unsigned long long arg1)
    {
        return ((Stats*(*)(GenericStats*,unsigned long long))0x023FD098)(this, arg1);
    }
    Stats *get_craftedEntity(unsigned long long arg1)
    {
        return ((Stats*(*)(GenericStats*,unsigned long long))0x023FD0A0)(this, arg1);
    }
    Stats *get_shearedEntity(unsigned long long arg1)
    {
        return ((Stats*(*)(GenericStats*,unsigned long long))0x023FD0A8)(this, arg1);
    }
    Stats *get_totalBlocksMined()
    {
        return ((Stats*(*)(GenericStats*))0x023FD0B0)(this);
    }
    Stats *get_timePlayed()
    {
        return ((Stats*(*)(GenericStats*))0x023FD0B8)(this);
    }
    Stats *get_blocksPlaced(int arg1)
    {
        return ((Stats*(*)(GenericStats*,int))0x023FD0C0)(this, arg1);
    }
    Stats *get_blocksMined(int arg1)
    {
        return ((Stats*(*)(GenericStats*,int))0x023FD0C8)(this, arg1);
    }
    Stats *get_itemsCollected(int arg1, int arg2)
    {
        return ((Stats*(*)(GenericStats*,int,int))0x023FD0D0)(this, arg1, arg2);
    }
    Stats *get_itemsCrafted(int arg1)
    {
        return ((Stats*(*)(GenericStats*,int))0x023FD0D8)(this, arg1);
    }
    Stats *get_itemsSmelted(int arg1)
    {
        return ((Stats*(*)(GenericStats*,int))0x023FD0E0)(this, arg1);
    }
    Stats *get_itemsUsed(int arg1)
    {
        return ((Stats*(*)(GenericStats*,int))0x023FD0F0)(this, arg1);
    }
    Stats *get_itemsBought(int arg1)
    {
        return ((Stats*(*)(GenericStats*,int))0x023FD0F8)(this, arg1);
    }
    Stats *get_armourDyed(int arg1)
    {
        return ((Stats*(*)(GenericStats*,int))0x023FD100)(this, arg1);
    }
    Stats *get_killsEnderdragon()
    {
        return ((Stats*(*)(GenericStats*))0x023FD108)(this);
    }
    Stats *get_completeTheEnd()
    {
        return ((Stats*(*)(GenericStats*))0x023FD110)(this);
    }
    Stats *get_changedDimension(int arg1, int arg2)
    {
        return ((Stats*(*)(GenericStats*,int,int))0x023FD118)(this, arg1, arg2);
    }
    Stats *get_enteredBiome(int arg1)
    {
        return ((Stats*(*)(GenericStats*,int))0x023FD120)(this, arg1);
    }
    Stats *get_MG03_Score()
    {
        return ((Stats*(*)(GenericStats*))0x023FD128)(this);
    }
    Stats *get_MG03_RingCount()
    {
        return ((Stats*(*)(GenericStats*))0x023FD130)(this);
    }
    Stats *get_MG03_BestTimeScoreChallenge()
    {
        return ((Stats*(*)(GenericStats*))0x023FD138)(this);
    }
    Stats *get_MG03_BestTime()
    {
        return ((Stats*(*)(GenericStats*))0x023FD140)(this);
    }
    void getParam_walkOneM(int arg1)
    {
        ((void(*)(GenericStats*,int))0x023FD148)(this, arg1);
    }
    void getParam_swimOneM(int arg1)
    {
        ((void(*)(GenericStats*,int))0x023FD174)(this, arg1);
    }
    void getParam_fallOneM(int arg1)
    {
        ((void(*)(GenericStats*,int))0x023FD1A0)(this, arg1);
    }
    void getParam_climbOneM(int arg1)
    {
        ((void(*)(GenericStats*,int))0x023FD1CC)(this, arg1);
    }
    void getParam_minecartOneM(int arg1)
    {
        ((void(*)(GenericStats*,int))0x023FD1F8)(this, arg1);
    }
    void getParam_boatOneM(int arg1)
    {
        ((void(*)(GenericStats*,int))0x023FD224)(this, arg1);
    }
    void getParam_pigOneM(int arg1)
    {
        ((void(*)(GenericStats*,int))0x023FD250)(this, arg1);
    }
    void getParam_cowsMilked()
    {
        ((void(*)(GenericStats*))0x023FD27C)(this);
    }
    void getParam_blocksPlaced(int arg1, int arg2, int arg3)
    {
        ((void(*)(GenericStats*,int,int,int))0x023FD2A8)(this, arg1, arg2, arg3);
    }
    void getParam_blocksMined(int arg1, int arg2, int arg3)
    {
        ((void(*)(GenericStats*,int,int,int))0x023FD2D4)(this, arg1, arg2, arg3);
    }
    void getParam_itemsCollected(int arg1, int arg2, int arg3)
    {
        ((void(*)(GenericStats*,int,int,int))0x023FD300)(this, arg1, arg2, arg3);
    }
    void getParam_itemsCrafted(int arg1, int arg2, int arg3)
    {
        ((void(*)(GenericStats*,int,int,int))0x023FD32C)(this, arg1, arg2, arg3);
    }
    void getParam_itemsSmelted(int arg1, int arg2, int arg3)
    {
        ((void(*)(GenericStats*,int,int,int))0x023FD358)(this, arg1, arg2, arg3);
    }
    void getParam_itemsUsed(mc_boost::shared_ptr<Player> arg1, mc_boost::shared_ptr<ItemInstance> arg2)
    {
        ((void(*)(GenericStats*,mc_boost::shared_ptr<Player>,mc_boost::shared_ptr<ItemInstance>))0x023FD384)(this, arg1, arg2);
    }
    void getParam_itemsBought(int arg1, int arg2, int arg3)
    {
        ((void(*)(GenericStats*,int,int,int))0x023FD3B0)(this, arg1, arg2, arg3);
    }
    void getParam_mobKill(mc_boost::shared_ptr<Player> arg1, mc_boost::shared_ptr<Mob> arg2, DamageSource const *arg3)
    {
        ((void(*)(GenericStats*,mc_boost::shared_ptr<Player>,mc_boost::shared_ptr<Mob>,DamageSource const*))0x023FD3DC)(this, arg1, arg2, arg3);
    }
    void getParam_breedEntity(unsigned long long arg1)
    {
        ((void(*)(GenericStats*,unsigned long long))0x023FD408)(this, arg1);
    }
    void getParam_tamedEntity(unsigned long long arg1)
    {
        ((void(*)(GenericStats*,unsigned long long))0x023FD434)(this, arg1);
    }
    void getParam_curedEntity(unsigned long long arg1)
    {
        ((void(*)(GenericStats*,unsigned long long))0x023FD460)(this, arg1);
    }
    void getParam_craftedEntity(unsigned long long arg1)
    {
        ((void(*)(GenericStats*,unsigned long long))0x023FD48C)(this, arg1);
    }
    void getParam_shearedEntity(unsigned long long arg1)
    {
        ((void(*)(GenericStats*,unsigned long long))0x023FD4B8)(this, arg1);
    }
    void getParam_time(int arg1)
    {
        ((void(*)(GenericStats*,int))0x023FD4E4)(this, arg1);
    }
    void getParam_changedDimension(int arg1, int arg2)
    {
        ((void(*)(GenericStats*,int,int))0x023FD510)(this, arg1, arg2);
    }
    void getParam_enteredBiome(int arg1)
    {
        ((void(*)(GenericStats*,int))0x023FD53C)(this, arg1);
    }
    void getParam_achievement(eAward arg1)
    {
        ((void(*)(GenericStats*,eAward))0x023FD568)(this, arg1);
    }
    void getParam_onARail(int arg1)
    {
        ((void(*)(GenericStats*,int))0x023FD594)(this, arg1);
    }
    void getParam_overkill(int arg1)
    {
        ((void(*)(GenericStats*,int))0x023FD5C4)(this, arg1);
    }
    void getParam_openInventory(int arg1)
    {
        ((void(*)(GenericStats*,int))0x023FD5F4)(this, arg1);
    }
    void getParam_chestfulOfCobblestone(int arg1)
    {
        ((void(*)(GenericStats*,int))0x023FD624)(this, arg1);
    }
    void getParam_musicToMyEars(int arg1)
    {
        ((void(*)(GenericStats*,int))0x023FD654)(this, arg1);
    }
    void getParam_MG03Score(int arg1)
    {
        ((void(*)(GenericStats*,int))0x023FD684)(this, arg1);
    }
    int getParam_MG03RingCount(int arg1)
    {
        return ((int(*)(GenericStats*,int))0x023FD6B0)(this, arg1);
    }
    void getParam_MG03BestTime(unsigned int arg1)
    {
        ((void(*)(GenericStats*,unsigned int))0x023FD6DC)(this, arg1);
    }
    void getParam_tieDyeOutfit(int arg1)
    {
        ((void(*)(GenericStats*,int))0x023FD708)(this, arg1);
    }
    void getParam_trampoline(int arg1)
    {
        ((void(*)(GenericStats*,int))0x023FD738)(this, arg1);
    }
    void getParam_spawnWither()
    {
        ((void(*)(GenericStats*))0x023FD768)(this);
    }
    void getParam_killWither()
    {
        ((void(*)(GenericStats*))0x023FD798)(this);
    }
    void getParam_fullBeacon()
    {
        ((void(*)(GenericStats*))0x023FD7C8)(this);
    }
    void getParam_overpowered()
    {
        ((void(*)(GenericStats*))0x023FD7F8)(this);
    }
    void getParam_smeltEverything()
    {
        ((void(*)(GenericStats*))0x023FD828)(this);
    }
    void getParam_camouflage()
    {
        ((void(*)(GenericStats*))0x023FD85C)(this);
    }
    void getParam_freightStation()
    {
        ((void(*)(GenericStats*))0x023FD890)(this);
    }
    void getParam_theStudent()
    {
        ((void(*)(GenericStats*))0x023FD8C4)(this);
    }
    void getParam_hasBecomeTheMaster()
    {
        ((void(*)(GenericStats*))0x023FD8F4)(this);
    }
    void getParam_tisButAScratch()
    {
        ((void(*)(GenericStats*))0x023FD924)(this);
    }
    void getParam_cupid()
    {
        ((void(*)(GenericStats*))0x023FD954)(this);
    }
    void getParam_youWontLikeMeWhenImHungry()
    {
        ((void(*)(GenericStats*))0x023FD984)(this);
    }
    void getParam_mine()
    {
        ((void(*)(GenericStats*))0x023FD9B4)(this);
    }
    void getParam_superSonic(int arg1)
    {
        ((void(*)(GenericStats*,int))0x023FD9E4)(this, arg1);
    }
    void getParam_freeDiver(int arg1)
    {
        ((void(*)(GenericStats*,int))0x023FDA14)(this, arg1);
    }
    void getParam_beamMeUp(int arg1)
    {
        ((void(*)(GenericStats*,int))0x023FDA44)(this, arg1);
    }
    void getParam_mapRoom(int arg1)
    {
        ((void(*)(GenericStats*,int))0x023FDA74)(this, arg1);
    }
    void getParam_tenaciousBall(int arg1)
    {
        ((void(*)(GenericStats*,int))0x023FDAA4)(this, arg1);
    }
    void getParam_suckMySnowballs(int arg1)
    {
        ((void(*)(GenericStats*,int))0x023FDAD4)(this, arg1);
    }
    void getParam_greatViewFromUpHere(int arg1)
    {
        ((void(*)(GenericStats*,int))0x023FDB04)(this, arg1);
    }
    void getParam_soIGotThatGoingForMe(int arg1)
    {
        ((void(*)(GenericStats*,int))0x023FDB34)(this, arg1);
    }
    void getParam_noArgs()
    {
        ((void(*)(GenericStats*))0x023FDB64)(this);
    }
    void __dt(bool disposing = true)
    {
        ((void(*)(GenericStats*,bool))0x0246C5E4)(this, disposing);
    }
    static void itemsCollected(mc_boost::shared_ptr<ItemInstance> arg1)
    {
        ((void(*)(mc_boost::shared_ptr<ItemInstance>))0x0249BEBC)(arg1);
    }
    static void param_itemsCollected(mc_boost::shared_ptr<ItemInstance> arg1)
    {
        ((void(*)(mc_boost::shared_ptr<ItemInstance>))0x0249BFB0)(arg1);
    }
    static arrayWithLength<unsigned char> param_itemsBought(mc_boost::shared_ptr<ItemInstance> arg1)
    {
        return ((arrayWithLength<unsigned char>(*)(mc_boost::shared_ptr<ItemInstance>))0x0326D554)(arg1);
    }
};

} // namespace mc
