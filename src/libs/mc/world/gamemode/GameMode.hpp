#pragma once

#include <libs/mc/internal/boost/shared_ptr.hpp>
#include <libs/mc/internal/std/string.hpp>
#include <libs/mc/internal/ghs/VTable.hpp>

#include <vector>

namespace mc
{

class Block;
class BlockItem;
class BlockPos;
class ClientboundChatPacket;
class CombatEntry;
class Entity;
class GameMode;
class Inventory;
class Item;
class ItemInstance;
class Player;

} // namespace mc

namespace mc_vtbl
{

struct VTable_GameMode_Functions
{
    MC_VFUNC(void, mc::GameMode, __dt__Fv, bool);
    MC_VFUNC(void, mc::GameMode, __pure_virtual_called);
    MC_VFUNC(void, mc::GameMode, __pure_virtual_called_1);
    MC_VFUNC(void, mc::GameMode, __pure_virtual_called_2);
    MC_VFUNC(void, mc::GameMode, __pure_virtual_called_3);
    MC_VFUNC(void, mc::GameMode, __pure_virtual_called_4);
    MC_VFUNC(bool, mc::GameMode, CanRecordStatsAndAchievements__Fv);
    MC_VFUNC(bool, mc::GameMode, MayDestroy__FRC8BlockPos, mc::BlockPos const&);
    MC_VFUNC(bool, mc::GameMode, MayPlace__FRC8BlockPosP9BlockItem, mc::BlockPos const&, mc::Block*);
    MC_VFUNC(bool, mc::GameMode, MayUse__FRC8BlockPosP4Item, mc::BlockPos const&, mc::BlockItem*);
    MC_VFUNC(void, mc::GameMode, __pure_virtual_called_5);
    MC_VFUNC(void, mc::GameMode, __pure_virtual_called_6);
    MC_VFUNC(void, mc::GameMode, __pure_virtual_called_7);
    MC_VFUNC(void, mc::GameMode, RecordDamage__FQ2_5boost25shared_ptr__tm__8_6EntityP11CombatEntryQ2_5boost42shared_ptr__tm__24_21ClientboundChatPacket);
    MC_VFUNC(void, mc::GameMode, RecordDeath__FQ2_5boost25shared_ptr__tm__8_6Entity);
    MC_VFUNC(void, mc::GameMode, RecordItem__F35not_null_ptr__tm__15_12ItemInstance);
    MC_VFUNC(void, mc::GameMode, RecordContainer__FiN31);
    MC_VFUNC(void, mc::GameMode, RecordWalk__FibT2);
    MC_VFUNC(void, mc::GameMode, RecordSwim__Fib);
    MC_VFUNC(void, mc::GameMode, RecordClimb__Fi);
    MC_VFUNC(void, mc::GameMode, RecordUseItem__F35not_null_ptr__tm__15_12ItemInstance);
    MC_VFUNC(void, mc::GameMode, RecordJump__Fv);
    MC_VFUNC(void, mc::GameMode, RecordGainPoints__Fi);
    MC_VFUNC(void, mc::GameMode, ResetTempPoints__Fv);
    MC_VFUNC(void, mc::GameMode, RecordSecondaryTargetReached__FRCQ2_3std78basic_string__tm__58_wQ2_3std20char_traits__tm__2_wQ2_3std18allocator__tm__2_wiQ2_18GlideRingGenerator14eGlideRingSize);
    MC_VFUNC(void, mc::GameMode, RecordLastCheckpoint__FiT1bN23);
    MC_VFUNC(void, mc::GameMode, RecordLapCompleted__Fv);
    MC_VFUNC(void, mc::GameMode, RecordThermalEntered__Fv);
    MC_VFUNC(void, mc::GameMode, RecordProgress__FdN31);
    MC_VFUNC(void, mc::GameMode, RecordSpawnedAtCheckpoint__Fi);
    MC_VFUNC(void, mc::GameMode, RecordBlockPlaced__FRC8BlockPosi);
    MC_VFUNC(void, mc::GameMode, RecordBlockDestroyed__FRC8BlockPosi);
    MC_VFUNC(void, mc::GameMode, RecordBlockPresent__FRC8BlockPosi);
    MC_VFUNC(void, mc::GameMode, RecordLayerTime__Fv);
    MC_VFUNC(void, mc::GameMode, RecordSnowballHit__Fv);
    MC_VFUNC(void, mc::GameMode, RecordHitBySnowball__Fv);
    MC_VFUNC(void, mc::GameMode, RecordLanding__FRC8BlockPos);
    MC_VFUNC(void, mc::GameMode, OnMouseDown__Fv);
    MC_VFUNC(void, mc::GameMode, handleCraftItem__FiT1Q2_5boost25shared_ptr__tm__8_6Player, mc_boost::shared_ptr<mc::ItemInstance>&, int, int, mc_boost::shared_ptr<mc::Player>);
    MC_VFUNC(void, mc::GameMode, __CPR169__handleStackedCraftItem__FRQ2_3std88vector__tm__74_Q2_3std14pair__tm__3_iiQ2_3std41allocator__tm__24_Q2_3stdJ66JiQ2_5boost25shared_ptr__tm__8_6Player);
    MC_VFUNC(void, mc::GameMode, handleCustomCraftItem__FRQ2_3std43vector__tm__29_iQ2_3std18allocator__tm__2_iQ2_5boost25shared_ptr__tm__8_6Player, mc_boost::shared_ptr<mc::ItemInstance>&, std::vector<int>&, mc_boost::shared_ptr<mc::Player>);
};

struct VTable_GameMode : public mc_ghs::VTable, public VTable_GameMode_Functions
{
};
    
} // namespace mc_vtbl

namespace mc
{

class GameMode
{
public:
    unsigned int field_0x0;
    unsigned int field_0x4;
    mc_ghs::VTable *vtable;

    mc_vtbl::VTable_GameMode *getVTable()
    {
        return reinterpret_cast<mc_vtbl::VTable_GameMode*>(vtable);
    }

    void RecordDamage(mc_boost::shared_ptr<Entity> arg1, CombatEntry *arg2, mc_boost::shared_ptr<ClientboundChatPacket> arg3)
    {
        ((void(*)(GameMode*,mc_boost::shared_ptr<Entity>,CombatEntry*,mc_boost::shared_ptr<ClientboundChatPacket>))0x02CDFD14)(this, arg1, arg2, arg3);
    }
    void RecordDeath(mc_boost::shared_ptr<Entity> arg1)
    {
        ((void(*)(GameMode*,mc_boost::shared_ptr<Entity>))0x02CDFD18)(this, arg1);
    }
    void RecordItem(mc_boost::shared_ptr<ItemInstance> arg1)
    {
        ((void(*)(GameMode*,mc_boost::shared_ptr<ItemInstance>))0x02CDFD1C)(this, arg1);
    }
    void RecordContainer(int arg1, int arg2, int arg3, int arg4)
    {
        ((void(*)(GameMode*,int,int,int,int))0x02CDFD20)(this, arg1, arg2, arg3, arg4);
    }
    void RecordWalk(int arg1, bool arg2, bool arg3)
    {
        ((void(*)(GameMode*,int,bool,bool))0x02CDFD24)(this, arg1, arg2, arg3);
    }
    void RecordSwim(int arg1, bool arg2)
    {
        ((void(*)(GameMode*,int,bool))0x02CDFD28)(this, arg1, arg2);
    }
    void RecordClimb(int arg1)
    {
        ((void(*)(GameMode*,int))0x02CDFD2C)(this, arg1);
    }
    void RecordUseItem(mc_boost::shared_ptr<ItemInstance> arg1)
    {
        ((void(*)(GameMode*,mc_boost::shared_ptr<ItemInstance>))0x02CDFD30)(this, arg1);
    }
    void RecordJump()
    {
        ((void(*)(GameMode*))0x02CDFD34)(this);
    }
    void RecordGainPoints(int arg1)
    {
        ((void(*)(GameMode*,int))0x02CDFD38)(this, arg1);
    }
    void ResetTempPoints()
    {
        ((void(*)(GameMode*))0x02CDFD3C)(this);
    }
    void RecordSecondaryTargetReached(const mstd::wstring &arg1, int arg2, MC_UNDEFINED_TYPE(GlideRingGenerator::eGlideRingSize) arg3)
    {
        ((void(*)(GameMode*,const mstd::wstring&,int,MC_UNDEFINED_TYPE(GlideRingGenerator::eGlideRingSize)))0x02CDFD40)(this, arg1, arg2, arg3);
    }
    void RecordThermalEntered()
    {
        ((void(*)(GameMode*))0x02CDFD48)(this);
    }
    void RecordSpawnedAtCheckpoint(int arg1)
    {
        ((void(*)(GameMode*,int))0x02CDFD4C)(this, arg1);
    }
    void RecordBlockPlaced(BlockPos const &arg1, int arg2)
    {
        ((void(*)(GameMode*,BlockPos const&,int))0x02CDFD50)(this, arg1, arg2);
    }
    void RecordBlockDestroyed(BlockPos const &arg1, int arg2)
    {
        ((void(*)(GameMode*,BlockPos const&,int))0x02CDFD54)(this, arg1, arg2);
    }
    void RecordBlockPresent(BlockPos const &arg1, int arg2)
    {
        ((void(*)(GameMode*,BlockPos const&,int))0x02CDFD58)(this, arg1, arg2);
    }
    void RecordLayerTime()
    {
        ((void(*)(GameMode*))0x02CDFD5C)(this);
    }
    void RecordSnowballHit()
    {
        ((void(*)(GameMode*))0x02CDFD60)(this);
    }
    void RecordHitBySnowball()
    {
        ((void(*)(GameMode*))0x02CDFD64)(this);
    }
    void RecordLanding(BlockPos const &arg1)
    {
        ((void(*)(GameMode*,BlockPos const&))0x02CDFD68)(this, arg1);
    }
    void OnMouseDown()
    {
        ((void(*)(GameMode*))0x02CDFD6C)(this);
    }
    void RecordLapCompleted()
    {
        ((void(*)(GameMode*))0x02D6F018)(this);
    }
    void RecordProgress(double arg1, double arg2, double arg3, double arg4)
    {
        ((void(*)(GameMode*,double,double,double,double))0x02D6F024)(this, arg1, arg2, arg3, arg4);
    }
    static GameMode *__ct(GameMode *ptr)
    {
        return ((GameMode*(*)(GameMode*))0x03143728)(ptr);
    }
    bool isSurvival()
    {
        return ((bool(*)(GameMode*))0x0314379C)(this);
    }
    bool isCreative()
    {
        return ((bool(*)(GameMode*))0x031437B0)(this);
    }
    bool isAdventure()
    {
        return ((bool(*)(GameMode*))0x03143928)(this);
    }
    bool isSpectator()
    {
        return ((bool(*)(GameMode*))0x03143944)(this);
    }
    bool isLobby()
    {
        return ((bool(*)(GameMode*))0x03143960)(this);
    }
    bool CanRecordStatsAndAchievements()
    {
        return ((bool(*)(GameMode*))0x0314397C)(this);
    }
    void MayDestroy(BlockPos const &arg1)
    {
        ((void(*)(GameMode*,BlockPos const&))0x031439D8)(this, arg1);
    }
    void MayPlace(BlockPos const &arg1, Block *arg2)
    {
        ((void(*)(GameMode*,BlockPos const&,Block*))0x0314481C)(this, arg1, arg2);
    }
    void MayPlace(BlockPos const &arg1, BlockItem *arg2)
    {
        ((void(*)(GameMode*,BlockPos const&,BlockItem*))0x031448E0)(this, arg1, arg2);
    }
    void MayUse(BlockPos const &arg1, Item *arg2)
    {
        ((void(*)(GameMode*,BlockPos const&,Item*))0x03144B2C)(this, arg1, arg2);
    }
    bool AutoEquipEnabled()
    {
        return ((bool(*)(GameMode*))0x03144D68)(this);
    }
    static void RemoveRecipeItemsFromInventory(MC_UNDEFINED_TYPE(Recipe::INGREDIENTS_REQUIRED) &arg1, Inventory *arg2, mc_boost::shared_ptr<ItemInstance> arg3, bool arg4)
    {
        ((void(*)(MC_UNDEFINED_TYPE(Recipe::INGREDIENTS_REQUIRED)&,Inventory*,mc_boost::shared_ptr<ItemInstance>,bool))0x03144D80)(arg1, arg2, arg3, arg4);
    }
    static void RemoveRecipeItemsFromInventory(MC_UNDEFINED_TYPE(Recipe::INGREDIENTS_REQUIRED) &arg1, mc_boost::shared_ptr<Inventory> arg2, mc_boost::shared_ptr<ItemInstance> arg3, bool arg4)
    {
        ((void(*)(MC_UNDEFINED_TYPE(Recipe::INGREDIENTS_REQUIRED)&,mc_boost::shared_ptr<Inventory>,mc_boost::shared_ptr<ItemInstance>,bool))0x03145B38)(arg1, arg2, arg3, arg4);
    }
    void UpdateCraftAchievements(mc_boost::shared_ptr<Player> arg1, mc_boost::shared_ptr<ItemInstance> arg2, MC_UNDEFINED_TYPE(eAward) arg3)
    {
        ((void(*)(GameMode*,mc_boost::shared_ptr<Player>,mc_boost::shared_ptr<ItemInstance>,MC_UNDEFINED_TYPE(eAward)))0x03145C24)(this, arg1, arg2, arg3);
    }
    void handleCraftItem(mc_boost::shared_ptr<ItemInstance> &result, int arg1, int arg2, mc_boost::shared_ptr<Player> arg3)
    {
        ((void(*)(GameMode*,mc_boost::shared_ptr<ItemInstance>&,int,int,mc_boost::shared_ptr<Player>))0x03146418)(this, result, arg1, arg2, arg3);
    }
    void handleStackedCraftItem(std::vector<std::pair<int, int>> &arg1, int arg2, mc_boost::shared_ptr<Player> arg3)
    {
        ((void(*)(GameMode*,std::vector<std::pair<int, int>>&,int,mc_boost::shared_ptr<Player>))0x03146E2C)(this, arg1, arg2, arg3);
    }
    static void RemoveCustomRecipeItemsFromInventory(int arg1, Inventory *arg2)
    {
        ((void(*)(int,Inventory*))0x03148B64)(arg1, arg2);
    }
    static void RemoveCustomRecipeItemsFromInventory(int arg1, mc_boost::shared_ptr<Inventory> arg2)
    {
        ((void(*)(int,mc_boost::shared_ptr<Inventory>))0x03148C30)(arg1, arg2);
    }
    void handleCustomCraftItem(mc_boost::shared_ptr<ItemInstance> &result, std::vector<int> &arg1, mc_boost::shared_ptr<Player> arg2)
    {
        ((void(*)(GameMode*,mc_boost::shared_ptr<ItemInstance>&,std::vector<int>&,mc_boost::shared_ptr<Player>))0x03148C44)(this, result, arg1, arg2);
    }
    void __dt(bool disposing = true)
    {
        ((void(*)(GameMode*,bool))0x031567A0)(this, disposing);
    }
    void RecordLastCheckpoint(int arg1, int arg2, bool arg3, bool arg4, bool arg5)
    {
        ((void(*)(GameMode*,int,int,bool,bool,bool))0x031567F4)(this, arg1, arg2, arg3, arg4, arg5);
    }
    
    void invoke___dt(bool arg1) { getVTable()->__dt__Fv(this, arg1); }
    void invoke___pure_virtual_called() { getVTable()->__pure_virtual_called(this); }
    void invoke___pure_virtual_called_1() { getVTable()->__pure_virtual_called_1(this); }
    void invoke___pure_virtual_called_2() { getVTable()->__pure_virtual_called_2(this); }
    void invoke___pure_virtual_called_3() { getVTable()->__pure_virtual_called_3(this); }
    void invoke___pure_virtual_called_4() { getVTable()->__pure_virtual_called_4(this); }
    bool invoke_CanRecordStatsAndAchievements() { return getVTable()->CanRecordStatsAndAchievements__Fv(this); }
    bool invoke_MayDestroy(mc::BlockPos const &arg1) { return getVTable()->MayDestroy__FRC8BlockPos(this, arg1); }
    bool invoke_MayPlace(mc::BlockPos const &arg1, mc::Block *arg2) { return getVTable()->MayPlace__FRC8BlockPosP9BlockItem(this, arg1, arg2); }
    bool invoke_MayUse(mc::BlockPos const &arg1, mc::BlockItem *arg2) { return getVTable()->MayUse__FRC8BlockPosP4Item(this, arg1, arg2); }
    void invoke___pure_virtual_called_5() { getVTable()->__pure_virtual_called_5(this); }
    void invoke___pure_virtual_called_6() { getVTable()->__pure_virtual_called_6(this); }
    void invoke___pure_virtual_called_7() { getVTable()->__pure_virtual_called_7(this); }
    void invoke_RecordDamage() { getVTable()->RecordDamage__FQ2_5boost25shared_ptr__tm__8_6EntityP11CombatEntryQ2_5boost42shared_ptr__tm__24_21ClientboundChatPacket(this); }
    void invoke_RecordDeath() { getVTable()->RecordDeath__FQ2_5boost25shared_ptr__tm__8_6Entity(this); }
    void invoke_RecordItem() { getVTable()->RecordItem__F35not_null_ptr__tm__15_12ItemInstance(this); }
    void invoke_RecordContainer() { getVTable()->RecordContainer__FiN31(this); }
    void invoke_RecordWalk() { getVTable()->RecordWalk__FibT2(this); }
    void invoke_RecordSwim() { getVTable()->RecordSwim__Fib(this); }
    void invoke_RecordClimb() { getVTable()->RecordClimb__Fi(this); }
    void invoke_RecordUseItem() { getVTable()->RecordUseItem__F35not_null_ptr__tm__15_12ItemInstance(this); }
    void invoke_RecordJump() { getVTable()->RecordJump__Fv(this); }
    void invoke_RecordGainPoints() { getVTable()->RecordGainPoints__Fi(this); }
    void invoke_ResetTempPoints() { getVTable()->ResetTempPoints__Fv(this); }
    void invoke_RecordSecondaryTargetReached() { getVTable()->RecordSecondaryTargetReached__FRCQ2_3std78basic_string__tm__58_wQ2_3std20char_traits__tm__2_wQ2_3std18allocator__tm__2_wiQ2_18GlideRingGenerator14eGlideRingSize(this); }
    void invoke_RecordLastCheckpoint() { getVTable()->RecordLastCheckpoint__FiT1bN23(this); }
    void invoke_RecordLapCompleted() { getVTable()->RecordLapCompleted__Fv(this); }
    void invoke_RecordThermalEntered() { getVTable()->RecordThermalEntered__Fv(this); }
    void invoke_RecordProgress() { getVTable()->RecordProgress__FdN31(this); }
    void invoke_RecordSpawnedAtCheckpoint() { getVTable()->RecordSpawnedAtCheckpoint__Fi(this); }
    void invoke_RecordBlockPlaced() { getVTable()->RecordBlockPlaced__FRC8BlockPosi(this); }
    void invoke_RecordBlockDestroyed() { getVTable()->RecordBlockDestroyed__FRC8BlockPosi(this); }
    void invoke_RecordBlockPresent() { getVTable()->RecordBlockPresent__FRC8BlockPosi(this); }
    void invoke_RecordLayerTime() { getVTable()->RecordLayerTime__Fv(this); }
    void invoke_RecordSnowballHit() { getVTable()->RecordSnowballHit__Fv(this); }
    void invoke_RecordHitBySnowball() { getVTable()->RecordHitBySnowball__Fv(this); }
    void invoke_RecordLanding() { getVTable()->RecordLanding__FRC8BlockPos(this); }
    void invoke_OnMouseDown() { getVTable()->OnMouseDown__Fv(this); }
    void invoke_handleCraftItem(mc_boost::shared_ptr<mc::ItemInstance> &arg1, int arg2, int arg3, mc_boost::shared_ptr<mc::Player> arg4) { getVTable()->handleCraftItem__FiT1Q2_5boost25shared_ptr__tm__8_6Player(this, arg1, arg2, arg3, arg4); }
    void invoke_handleStackedCraftItem() { getVTable()->__CPR169__handleStackedCraftItem__FRQ2_3std88vector__tm__74_Q2_3std14pair__tm__3_iiQ2_3std41allocator__tm__24_Q2_3stdJ66JiQ2_5boost25shared_ptr__tm__8_6Player(this); }
    void invoke_handleCustomCraftItem(mc_boost::shared_ptr<mc::ItemInstance> &arg1, std::vector<int> &arg2, mc_boost::shared_ptr<mc::Player> arg3) { getVTable()->handleCustomCraftItem__FRQ2_3std43vector__tm__29_iQ2_3std18allocator__tm__2_iQ2_5boost25shared_ptr__tm__8_6Player(this, arg1, arg2, arg3); }
};
MC_CHECK_SIZE(GameMode, 0xC);

} // namespace mc
