#pragma once

#include "GameMode.hpp"
#include <libs/mc/util/InteractionHand.hpp>
#include <libs/mc/internal/boost/shared_ptr.hpp>

namespace mc
{

class BlockPos;
class Direction;
class GameRulesInstance;
class GameType;
class MasterGameMode;
class ServerLevel;
class ServerPlayer;

class ServerPlayerGameMode : public GameMode
{
public:
    unsigned int field_0xC;
    unsigned int field_0x10;
    unsigned int field_0x14;
    unsigned int field_0x18;
    unsigned int field_0x1C;
    unsigned int field_0x20;
    unsigned int field_0x24;
    unsigned int field_0x28;
    unsigned int field_0x2C;
    unsigned int field_0x30;
    unsigned int field_0x34;
    unsigned int field_0x38;
    unsigned int field_0x3C;
    unsigned int field_0x40;
    unsigned int field_0x44;
    unsigned int field_0x48;
    unsigned int field_0x4C;
    unsigned int field_0x50;
    unsigned int field_0x54;
    unsigned int field_0x58;
    unsigned int field_0x5C;

    void setLevel(ServerLevel *arg1)
    {
        ((void(*)(ServerPlayerGameMode*,ServerLevel*))0x0328AF38)(this, arg1);
    }
    void updateGameMode(GameType const *arg1)
    {
        ((void(*)(ServerPlayerGameMode*,GameType const*))0x0328C910)(this, arg1);
    }
    static ServerPlayerGameMode *__ct(ServerPlayerGameMode *ptr, Level *arg2, MasterGameMode *arg3)
    {
        return ((ServerPlayerGameMode*(*)(ServerPlayerGameMode*,Level*,MasterGameMode*))0x0329A940)(ptr, arg2, arg3);
    }
    void setGameRules(GameRulesInstance *arg1)
    {
        ((void(*)(ServerPlayerGameMode*,GameRulesInstance*))0x0329AA68)(this, arg1);
    }
    void nullifyGameRules()
    {
        ((void(*)(ServerPlayerGameMode*))0x0329B1F8)(this);
    }
    void setLastCheckpoint(int arg1)
    {
        ((void(*)(ServerPlayerGameMode*,int))0x032D516C)(this, arg1);
    }
    void getLastCheckpoint()
    {
        ((void(*)(ServerPlayerGameMode*))0x032D5174)(this);
    }
    void RestoreFromOld(ServerPlayerGameMode *arg1)
    {
        ((void(*)(ServerPlayerGameMode*,ServerPlayerGameMode*))0x032D517C)(this, arg1);
    }
    void getServerPlayer(mc_boost::shared_ptr<ServerPlayer> &result)
    {
        ((void(*)(ServerPlayerGameMode*,mc_boost::shared_ptr<ServerPlayer>&))0x032DE5D8)(this, result);
    }
    mc_boost::shared_ptr<ServerPlayer> getServerPlayer()
    {
        mc_boost::shared_ptr<ServerPlayer> player;
        getServerPlayer(player);
        return player;
    }
    void superDestroyBlock(BlockPos const &arg1)
    {
        ((void(*)(ServerPlayerGameMode*,BlockPos const&))0x032DE7AC)(this, arg1);
    }
    void destroyBlock(BlockPos const &arg1)
    {
        ((void(*)(ServerPlayerGameMode*,BlockPos const&))0x032DE9D8)(this, arg1);
    }
    void stopDestroyBlock(BlockPos const &arg1)
    {
        ((void(*)(ServerPlayerGameMode*,BlockPos const&))0x032DFE58)(this, arg1);
    }
    void abortDestroyBlock()
    {
        ((void(*)(ServerPlayerGameMode*))0x032DFF38)(this);
    }
    void useItemOn(mc_boost::shared_ptr<Player> arg1, Level *arg2, mc_boost::shared_ptr<ItemInstance> arg3, InteractionHand::EInteractionHand arg4, BlockPos const &arg5, Direction const *arg6, float arg7, float arg8, float arg9, bool arg10, bool *arg11)
    {
        ((void(*)(ServerPlayerGameMode*,mc_boost::shared_ptr<Player>,Level*,mc_boost::shared_ptr<ItemInstance>,InteractionHand::EInteractionHand,BlockPos const&,Direction const*,float,float,float,bool,bool*))0x032E15D4)(this, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9, arg10, arg11);
    }
    void __dt(bool disposing = true)
    {
        ((void(*)(ServerPlayerGameMode*,bool))0x032FE99C)(this, disposing);
    }
    void SetGameType(GameType const *arg1)
    {
        ((void(*)(ServerPlayerGameMode*,GameType const*))0x032FEA1C)(this, arg1);
    }
    void GetGameType()
    {
        ((void(*)(ServerPlayerGameMode*))0x032FEF18)(this);
    }
    void startDestroyBlock(BlockPos const &arg1, Direction const *arg2)
    {
        ((void(*)(ServerPlayerGameMode*,BlockPos const&,Direction const*))0x032FEF20)(this, arg1, arg2);
    }
    bool IsNearCentreOf(AABB const *arg1, ServerPlayer *arg2, double arg3, double arg4, double arg5)
    {
        return ((bool(*)(ServerPlayerGameMode*,AABB const*,ServerPlayer*,double,double,double))0x032FFC50)(this, arg1, arg2, arg3, arg4, arg5);
    }
    void useItem(mc_boost::shared_ptr<Player> arg1, Level *arg2, InteractionHand::EInteractionHand arg3, bool arg4)
    {
        ((void(*)(ServerPlayerGameMode*,mc_boost::shared_ptr<Player>,Level*,InteractionHand::EInteractionHand,bool))0x032FFCF4)(this, arg1, arg2, arg3, arg4);
    }
    void tick()
    {
        ((void(*)(ServerPlayerGameMode*))0x03301490)(this);
    }
    void OnDeath(mc_boost::shared_ptr<ServerPlayer> arg1)
    {
        ((void(*)(ServerPlayerGameMode*,mc_boost::shared_ptr<ServerPlayer>))0x03301AC8)(this, arg1);
    }
    void GetDeaths()
    {
        ((void(*)(ServerPlayerGameMode*))0x03301BD4)(this);
    }
    void SetDeaths(int arg1)
    {
        ((void(*)(ServerPlayerGameMode*,int))0x03301BDC)(this, arg1);
    }
    void GetKills()
    {
        ((void(*)(ServerPlayerGameMode*))0x03301BE4)(this);
    }
    void SetKills(int arg1)
    {
        ((void(*)(ServerPlayerGameMode*,int))0x03301BEC)(this, arg1);
    }
    void RecordDamage(mc_boost::shared_ptr<Entity> arg1, CombatEntry *arg2, mc_boost::shared_ptr<ClientboundChatPacket> arg3)
    {
        ((void(*)(ServerPlayerGameMode*,mc_boost::shared_ptr<Entity>,CombatEntry*,mc_boost::shared_ptr<ClientboundChatPacket>))0x03301BF0)(this, arg1, arg2, arg3);
    }
    void RecordDeath(mc_boost::shared_ptr<Entity> arg1)
    {
        ((void(*)(ServerPlayerGameMode*,mc_boost::shared_ptr<Entity>))0x03301DE4)(this, arg1);
    }
    void RecordItem(mc_boost::shared_ptr<ItemInstance> arg1)
    {
        ((void(*)(ServerPlayerGameMode*,mc_boost::shared_ptr<ItemInstance>))0x03301F08)(this, arg1);
    }
    void RecordContainer(int arg1, int arg2, int arg3, int arg4)
    {
        ((void(*)(ServerPlayerGameMode*,int,int,int,int))0x0330212C)(this, arg1, arg2, arg3, arg4);
    }
    void RecordWalk(int arg1, bool arg2, bool arg3)
    {
        ((void(*)(ServerPlayerGameMode*,int,bool,bool))0x033022A8)(this, arg1, arg2, arg3);
    }
    void RecordSwim(int arg1, bool arg2)
    {
        ((void(*)(ServerPlayerGameMode*,int,bool))0x0330241C)(this, arg1, arg2);
    }
    void RecordClimb(int arg1)
    {
        ((void(*)(ServerPlayerGameMode*,int))0x033025A0)(this, arg1);
    }
    void RecordUseItem(mc_boost::shared_ptr<ItemInstance> arg1)
    {
        ((void(*)(ServerPlayerGameMode*,mc_boost::shared_ptr<ItemInstance>))0x03302714)(this, arg1);
    }
    void RecordJump()
    {
        ((void(*)(ServerPlayerGameMode*))0x03302938)(this);
    }
    void RecordGainPoints(int arg1)
    {
        ((void(*)(ServerPlayerGameMode*,int))0x03302A9C)(this, arg1);
    }
    void ResetTempPoints()
    {
        ((void(*)(ServerPlayerGameMode*))0x03302C10)(this);
    }
    void RecordSecondaryTargetReached(mstd::wstring const &arg1, int arg2, MC_UNDEFINED_TYPE(GlideRingGenerator::eGlideRingSize) arg3)
    {
        ((void(*)(ServerPlayerGameMode*,mstd::wstring const&,int,MC_UNDEFINED_TYPE(GlideRingGenerator::eGlideRingSize)))0x03302D74)(this, arg1, arg2, arg3);
    }
    void RecordLastCheckpoint(int arg1, int arg2, bool arg3, bool arg4, bool arg5)
    {
        ((void(*)(ServerPlayerGameMode*,int,int,bool,bool,bool))0x03302F08)(this, arg1, arg2, arg3, arg4, arg5);
    }
    void RecordLapCompleted()
    {
        ((void(*)(ServerPlayerGameMode*))0x0330323C)(this);
    }
    void RecordThermalEntered()
    {
        ((void(*)(ServerPlayerGameMode*))0x033033C0)(this);
    }
    void RecordProgress(double arg1, double arg2, double arg3, double arg4)
    {
        ((void(*)(ServerPlayerGameMode*,double,double,double,double))0x03303524)(this, arg1, arg2, arg3, arg4);
    }
    void RecordSpawnedAtCheckpoint(int arg1)
    {
        ((void(*)(ServerPlayerGameMode*,int))0x03303744)(this, arg1);
    }
    void RecordBlockPlaced(BlockPos const &arg1, int arg2)
    {
        ((void(*)(ServerPlayerGameMode*,BlockPos const&,int))0x033038B8)(this, arg1, arg2);
    }
    void RecordBlockDestroyed(BlockPos const &arg1, int arg2)
    {
        ((void(*)(ServerPlayerGameMode*,BlockPos const&,int))0x03303A3C)(this, arg1, arg2);
    }
    void RecordBlockPresent(BlockPos const &arg1, int arg2)
    {
        ((void(*)(ServerPlayerGameMode*,BlockPos const&,int))0x03303BC0)(this, arg1, arg2);
    }
    void RecordLayerTime()
    {
        ((void(*)(ServerPlayerGameMode*))0x03303D44)(this);
    }
    void RecordSnowballHit()
    {
        ((void(*)(ServerPlayerGameMode*))0x03304088)(this);
    }
    void RecordHitBySnowball()
    {
        ((void(*)(ServerPlayerGameMode*))0x033041EC)(this);
    }
    void RecordLanding(BlockPos const &arg1)
    {
        ((void(*)(ServerPlayerGameMode*,BlockPos const&))0x03304350)(this, arg1);
    }
    void GetMiniGame()
    {
        ((void(*)(ServerPlayerGameMode*))0x033044AC)(this);
    }
    void GetPlayer()
    {
        ((void(*)(ServerPlayerGameMode*))0x033044BC)(this);
    }
    ServerLevel *GetLevel()
    {
        return ((ServerLevel*(*)(ServerPlayerGameMode*))0x03304690)(this);
    }


    //     mcTable.new_usertype<ServerPlayerGameMode>
    //     (
    //         "ServerPlayerGameMode",
    //         "GetLevel", &ServerPlayerGameMode::GetLevel,
    //         "getServerPlayer", [](ServerPlayerGameMode *this__) { return this__->getServerPlayer().get(); }
    //     );

};
MC_CHECK_SIZE(ServerPlayerGameMode, 0x60);

} // namespace mc
