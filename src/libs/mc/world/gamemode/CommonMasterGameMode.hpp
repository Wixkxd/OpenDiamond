#pragma once

#include "minigames/MiniGameDef.hpp"
#include <libs/mc/internal/std/vector.hpp>

namespace mc
{

class AABB;
class CheckpointRuleDefinition;
class Player;
class PowerupRuleDefinition;
class RoundInfo;
class StringTable;
class TargetAreaRuleDefinition;
class Team;

class CommonMasterGameMode
{
public:
    unsigned int field_0x0;
    unsigned int field_0x4;
    StringTable *stringTables[2];
    char roundInfo[0x4C]; // RoundInfo
    unsigned int field_0x5C;
    int field_0x60;
    int field_0x64;
    float field_0x68;
    unsigned int field_0x6C;
    unsigned int field_0x70;
    unsigned int field_0x74;
    unsigned int field_0x78;
    unsigned int field_0x7C;
    unsigned int field_0x80;
    unsigned int field_0x84;
    unsigned int field_0x88;
    unsigned int field_0x8C;
    unsigned int field_0x90;
    unsigned int field_0x94;
    unsigned int field_0x98;
    unsigned int field_0x9C;
    unsigned int field_0xA0;
    unsigned int field_0xA4;
    unsigned int field_0xA8;
    unsigned int field_0xAC;
    unsigned int field_0xB0;
    unsigned int field_0xB4;
    unsigned int field_0xB8;
    unsigned int field_0xBC;
    unsigned int field_0xC0;
    unsigned int field_0xC4;
    unsigned int field_0xC8;
    unsigned int field_0xCC;
    unsigned int field_0xD0;
    unsigned int field_0xD4;
    unsigned int field_0xD8;
    unsigned int field_0xDC;
    unsigned int field_0xE0;
    unsigned int field_0xE4;
    unsigned int field_0xE8;
    unsigned int field_0xEC;
    unsigned int field_0xF0;
    mstd::vector<CheckpointRuleDefinition*> field_0xF4;
    unsigned int field_0x104;
    unsigned int field_0x108;
    unsigned int field_0x10C;
    unsigned int field_0x110;
    unsigned int field_0x114;
    unsigned int field_0x118;
    unsigned int field_0x11C;
    unsigned int field_0x120;
    unsigned int field_0x124;

    static void GetMasterOrClient()
    {
        ((void(*)())0x02BEAF00)();
    }
    static CommonMasterGameMode *__ct(CommonMasterGameMode *ptr)
    {
        return ((CommonMasterGameMode*(*)(CommonMasterGameMode*))0x02BEB164)(ptr);
    }
    void __dt(bool disposing = true)
    {
        ((void(*)(CommonMasterGameMode*,bool))0x02BEB364)(this, disposing);
    }
    void Setup(EMiniGameId arg1)
    {
        ((void(*)(CommonMasterGameMode*,EMiniGameId))0x02BEB4E8)(this, arg1);
    }
    void Tick()
    {
        ((void(*)(CommonMasterGameMode*))0x02BEB724)(this);
    }
    static void GetMiniGame()
    {
        ((void(*)())0x02BEB7F8)();
    }
    void SetupMiniGameInstance(MiniGameDef const &arg1, int arg2)
    {
        ((void(*)(CommonMasterGameMode*,MiniGameDef const&,int))0x02BEB834)(this, arg1, arg2);
    }
    void OnExitedGame()
    {
        ((void(*)(CommonMasterGameMode*))0x02BEB908)(this);
    }
    void GetNextGameMode()
    {
        ((void(*)(CommonMasterGameMode*))0x02BEB91C)(this);
    }
    void GetTeamArea(Team *arg1)
    {
        ((void(*)(CommonMasterGameMode*,Team*))0x02BEB96C)(this, arg1);
    }
    void GetTeamAtPosition(double arg1, double arg2, double arg3, double arg4)
    {
        ((void(*)(CommonMasterGameMode*,double,double,double,double))0x02BEBC10)(this, arg1, arg2, arg3, arg4);
    }
    bool HasFallenOffLayer(double const &arg1, double const &arg2)
    {
        return ((bool(*)(CommonMasterGameMode*,double const&,double const&))0x02BEBDD8)(this, arg1, arg2);
    }
    bool IsOnGeneratedLayer(int const &arg1, double const &arg2)
    {
        return ((bool(*)(CommonMasterGameMode*,int const&,double const&))0x02BEC1C4)(this, arg1, arg2);
    }
    void GetLayer(double const &arg1)
    {
        ((void(*)(CommonMasterGameMode*,double const&))0x02BEC2C4)(this, arg1);
    }
    int GetLayerCount()
    {
        return ((int(*)(CommonMasterGameMode*))0x02BEC678)(this);
    }
    void GetLayerAABB(int const &arg1)
    {
        ((void(*)(CommonMasterGameMode*,int const&))0x02BEC69C)(this, arg1);
    }
    void UpdateGeneratorSeed(long long arg1, float arg2)
    {
        ((void(*)(CommonMasterGameMode*,long long,float))0x02BEC6C4)(this, arg1, arg2);
    }
    void RestartMapGenerator()
    {
        ((void(*)(CommonMasterGameMode*))0x02BEC728)(this);
    }
    void RemoveMapGenerator()
    {
        ((void(*)(CommonMasterGameMode*))0x02BECB48)(this);
    }
    void CleanUpMapGenerator()
    {
        ((void(*)(CommonMasterGameMode*))0x02BECBC0)(this);
    }
    void clearBuildOffVotes()
    {
        ((void(*)(CommonMasterGameMode*))0x02BECC64)(this);
    }
    void getThemeWordEnglish(int arg1)
    {
        ((void(*)(CommonMasterGameMode*,int))0x02BECCFC)(this, arg1);
    }
    void getRoundLevelGenOptions()
    {
        ((void(*)(CommonMasterGameMode*))0x02BECDB0)(this);
    }
    void CheckpointIDtoSequenceID(int arg1)
    {
        ((void(*)(CommonMasterGameMode*,int))0x02BECE68)(this, arg1);
    }
    void setCheckpoints(mstd::vector<CheckpointRuleDefinition*> arg1)
    {
        ((void(*)(CommonMasterGameMode*,mstd::vector<CheckpointRuleDefinition*>))0x02BECEE8)(this, arg1);
    }
    void getTotalDistance()
    {
        ((void(*)(CommonMasterGameMode*))0x02BECF7C)(this);
    }
    void getCheckpointDistances()
    {
        ((void(*)(CommonMasterGameMode*))0x02BECFC8)(this);
    }
    void ResetMapDistances()
    {
        ((void(*)(CommonMasterGameMode*))0x02BED014)(this);
    }
    void CacheMapDistance()
    {
        ((void(*)(CommonMasterGameMode*))0x02BEE010)(this);
    }
    void CheckProgress(mc_boost::shared_ptr<Player> arg1, mstd::vector<CheckpointRuleDefinition*> const *arg2, mstd::vector<AABB*> const *arg3)
    {
        ((void(*)(CommonMasterGameMode*,mc_boost::shared_ptr<Player>,mstd::vector<CheckpointRuleDefinition*> const*,mstd::vector<AABB*> const*))0x02BEEA3C)(this, arg1, arg2, arg3);
    }
    void CheckProgress(mstd::vector<mc_boost::shared_ptr<Player>> const &arg1)
    {
        ((void(*)(CommonMasterGameMode*,mstd::vector<mc_boost::shared_ptr<Player>> const&))0x02BEF3FC)(this, arg1);
    }
    void OnLapCompleted(mc_boost::shared_ptr<Player> const &arg1)
    {
        ((void(*)(CommonMasterGameMode*,mc_boost::shared_ptr<Player> const&))0x02BEF650)(this, arg1);
    }
    void CheckCheckpoints(mstd::vector<mc_boost::shared_ptr<Player>> const &arg1)
    {
        ((void(*)(CommonMasterGameMode*,mstd::vector<mc_boost::shared_ptr<Player>> const&))0x02BEF708)(this, arg1);
    }
    void CheckTargets(mstd::vector<mc_boost::shared_ptr<Player>> const &arg1)
    {
        ((void(*)(CommonMasterGameMode*,mstd::vector<mc_boost::shared_ptr<Player>> const&))0x02BEF754)(this, arg1);
    }
    void CheckPowerups(mstd::vector<mc_boost::shared_ptr<Player>> const &arg1)
    {
        ((void(*)(CommonMasterGameMode*,mstd::vector<mc_boost::shared_ptr<Player>> const&))0x02BEF824)(this, arg1);
    }
    void OnCheckpointEnter(mc_boost::shared_ptr<Player> const &arg1, unsigned int arg2, CheckpointRuleDefinition *arg3)
    {
        ((void(*)(CommonMasterGameMode*,mc_boost::shared_ptr<Player> const&,unsigned int,CheckpointRuleDefinition*))0x02BEF91C)(this, arg1, arg2, arg3);
    }
    void OnTargetEnter(mc_boost::shared_ptr<Player> const &arg1, unsigned int arg2, TargetAreaRuleDefinition *arg3)
    {
        ((void(*)(CommonMasterGameMode*,mc_boost::shared_ptr<Player> const&,unsigned int,TargetAreaRuleDefinition*))0x02BEFB88)(this, arg1, arg2, arg3);
    }
    void OnPowerupEnter(mc_boost::shared_ptr<Player> const &arg1, unsigned int arg2, PowerupRuleDefinition *arg3)
    {
        ((void(*)(CommonMasterGameMode*,mc_boost::shared_ptr<Player> const&,unsigned int,PowerupRuleDefinition*))0x02BEFF6C)(this, arg1, arg2, arg3);
    }
    void setChosenThemeWordId(int arg1)
    {
        ((void(*)(CommonMasterGameMode*,int))0x02C0F15C)(this, arg1);
    }
    void OnProgressMade(mc_boost::shared_ptr<Player> const &arg1, double arg2)
    {
        ((void(*)(CommonMasterGameMode*,mc_boost::shared_ptr<Player> const&,double))0x02C0F164)(this, arg1, arg2);
    }
    void OnPrimaryTargetEnter(mc_boost::shared_ptr<Player> const &arg1, TargetAreaRuleDefinition *arg2)
    {
        ((void(*)(CommonMasterGameMode*,mc_boost::shared_ptr<Player> const&,TargetAreaRuleDefinition*))0x02C0F168)(this, arg1, arg2);
    }
    void OnSecondaryTargetEnter(mc_boost::shared_ptr<Player> const &arg1, TargetAreaRuleDefinition *arg2)
    {
        ((void(*)(CommonMasterGameMode*,mc_boost::shared_ptr<Player> const&,TargetAreaRuleDefinition*))0x02C0F16C)(this, arg1, arg2);
    }
};
MC_CHECK_SIZE(CommonMasterGameMode, 0x128);

} // namespace mc
