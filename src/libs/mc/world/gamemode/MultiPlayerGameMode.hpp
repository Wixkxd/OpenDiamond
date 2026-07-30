#pragma once

#include <libs/mc/entity/player/PlayerUID.hpp>
#include "GameMode.hpp"

namespace mc
{

class ClientPacketListener;
class Direction;
class Entity;
class GameType;
class HitResult;
class ItemInstance;
class Level;
class Player;
class TeamInvite;
class Vec3;

} // namespace mc

namespace mc
{

class MultiPlayerGameMode : public GameMode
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
    unsigned int field_0x60;
    unsigned int field_0x64;

    void getGameModeConstraints()
    {
        ((void(*)(MultiPlayerGameMode*))0x0318C870)(this);
    }
    static MultiPlayerGameMode *__ct(MultiPlayerGameMode *ptr, int arg2, ClientPacketListener *arg3, int arg4, bool arg5, bool arg6)
    {
        return ((MultiPlayerGameMode*(*)(MultiPlayerGameMode*,int,ClientPacketListener*,int,bool,bool))0x0318D4C8)(ptr, arg2, arg3, arg4, arg5, arg6);
    }
    void createPlayer(Level *arg1)
    {
        ((void(*)(MultiPlayerGameMode*,Level*))0x0318D8F0)(this, arg1);
    }
    void initPlayer(mc_boost::shared_ptr<Player> arg1)
    {
        ((void(*)(MultiPlayerGameMode*,mc_boost::shared_ptr<Player>))0x0319222C)(this, arg1);
    }
    void adjustPlayer(mc_boost::shared_ptr<Player> arg1)
    {
        ((void(*)(MultiPlayerGameMode*,mc_boost::shared_ptr<Player>))0x0319229C)(this, arg1);
    }
    void ensureHasSentCarriedItem()
    {
        ((void(*)(MultiPlayerGameMode*))0x031945EC)(this);
    }
    void _useItemOn(mc_boost::shared_ptr<Player> arg1, Level *arg2, BlockPos const &arg3, Direction const *arg4, Vec3 *arg5, MC_UNDEFINED_TYPE(InteractionHand::EInteractionHand) arg6, bool arg7, bool *arg8)
    {
        ((void(*)(MultiPlayerGameMode*,mc_boost::shared_ptr<Player>,Level*,BlockPos const&,Direction const*,Vec3*,MC_UNDEFINED_TYPE(InteractionHand::EInteractionHand),bool,bool*))0x03194AC8)(this, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8);
    }
    void GetTutorialsEnabled()
    {
        ((void(*)(MultiPlayerGameMode*))0x031963B8)(this);
    }
    void useItemOn(mc_boost::shared_ptr<Player> arg1, Level *arg2, BlockPos const &arg3, Direction const *arg4, Vec3 *arg5, MC_UNDEFINED_TYPE(InteractionHand::EInteractionHand) arg6, bool arg7, bool *arg8)
    {
        ((void(*)(MultiPlayerGameMode*,mc_boost::shared_ptr<Player>,Level*,BlockPos const&,Direction const*,Vec3*,MC_UNDEFINED_TYPE(InteractionHand::EInteractionHand),bool,bool*))0x03196440)(this, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8);
    }
    bool hasMissTime()
    {
        return ((bool(*)(MultiPlayerGameMode*))0x03196AF0)(this);
    }
    void attack(mc_boost::shared_ptr<Player> arg1, mc_boost::shared_ptr<Entity> arg2)
    {
        ((void(*)(MultiPlayerGameMode*,mc_boost::shared_ptr<Player>,mc_boost::shared_ptr<Entity>))0x03196B24)(this, arg1, arg2);
    }
    void interact(mc_boost::shared_ptr<Player> arg1, mc_boost::shared_ptr<Entity> arg2, mc_boost::shared_ptr<ItemInstance> arg3, MC_UNDEFINED_TYPE(InteractionHand::EInteractionHand) arg4)
    {
        ((void(*)(MultiPlayerGameMode*,mc_boost::shared_ptr<Player>,mc_boost::shared_ptr<Entity>,mc_boost::shared_ptr<ItemInstance>,MC_UNDEFINED_TYPE(InteractionHand::EInteractionHand)))0x03197360)(this, arg1, arg2, arg3, arg4);
    }
    void interactAt(mc_boost::shared_ptr<Player> arg1, mc_boost::shared_ptr<Entity> arg2, HitResult const *arg3, mc_boost::shared_ptr<ItemInstance> arg4, MC_UNDEFINED_TYPE(InteractionHand::EInteractionHand) arg5)
    {
        ((void(*)(MultiPlayerGameMode*,mc_boost::shared_ptr<Player>,mc_boost::shared_ptr<Entity>,HitResult const*,mc_boost::shared_ptr<ItemInstance>,MC_UNDEFINED_TYPE(InteractionHand::EInteractionHand)))0x0319790C)(this, arg1, arg2, arg3, arg4, arg5);
    }
    bool hasInfiniteItems()
    {
        return ((bool(*)(MultiPlayerGameMode*))0x03197EDC)(this);
    }
    void handlePickItem(mc_boost::shared_ptr<ItemInstance> const &arg1)
    {
        ((void(*)(MultiPlayerGameMode*,mc_boost::shared_ptr<ItemInstance> const&))0x03198688)(this, arg1);
    }
    bool isInputAllowed(int arg1)
    {
        return ((bool(*)(MultiPlayerGameMode*,int))0x0319E76C)(this, arg1);
    }
    void destroyBlock(BlockPos const &arg1)
    {
        ((void(*)(MultiPlayerGameMode*,BlockPos const&))0x0319EB20)(this, arg1);
    }
    static void creativeDestroyBlock(Minecraft *arg1, MultiPlayerGameMode *arg2, BlockPos const &arg3, Direction const *arg4)
    {
        ((void(*)(Minecraft*,MultiPlayerGameMode*,BlockPos const&,Direction const*))0x0319EF44)(arg1, arg2, arg3, arg4);
    }
    void sameDestroyTarget(BlockPos const &arg1)
    {
        ((void(*)(MultiPlayerGameMode*,BlockPos const&))0x0319F078)(this, arg1);
    }
    void continueDestroyBlock(BlockPos const &arg1, Direction const *arg2)
    {
        ((void(*)(MultiPlayerGameMode*,BlockPos const&,Direction const*))0x0319F354)(this, arg1, arg2);
    }
    void stopDestroyBlock()
    {
        ((void(*)(MultiPlayerGameMode*))0x031A0200)(this);
    }
    void getTutorial()
    {
        ((void(*)(MultiPlayerGameMode*))0x031A09B0)(this);
    }
    void releaseUsingItem(mc_boost::shared_ptr<Player> arg1)
    {
        ((void(*)(MultiPlayerGameMode*,mc_boost::shared_ptr<Player>))0x031A1158)(this, arg1);
    }
    bool isServerControlledInventory()
    {
        return ((bool(*)(MultiPlayerGameMode*))0x031A15B0)(this);
    }
    void GetLocalPlayer()
    {
        ((void(*)(MultiPlayerGameMode*))0x031A2470)(this);
    }
    void SpectateSoundEnabled()
    {
        ((void(*)(MultiPlayerGameMode*))0x031A251C)(this);
    }
    void CalcSpectateSoundAllowance()
    {
        ((void(*)(MultiPlayerGameMode*))0x031A26B0)(this);
    }
    bool CanMakeSpectateSound()
    {
        return ((bool(*)(MultiPlayerGameMode*))0x031A2730)(this);
    }
    void MakeSpectateSound()
    {
        ((void(*)(MultiPlayerGameMode*))0x031A2820)(this);
    }
    bool isCutScene()
    {
        return ((bool(*)(MultiPlayerGameMode*))0x031AE8B4)(this);
    }
    void Follow(bool arg1, bool arg2)
    {
        ((void(*)(MultiPlayerGameMode*,bool,bool))0x031F4234)(this, arg1, arg2);
    }
    void StartSpectating()
    {
        ((void(*)(MultiPlayerGameMode*))0x031F47B4)(this);
    }
    void __dt(bool disposing = true)
    {
        ((void(*)(MultiPlayerGameMode*,bool))0x032177BC)(this, disposing);
    }
    void startDestroyBlock(BlockPos const &arg1, Direction const *arg2)
    {
        ((void(*)(MultiPlayerGameMode*,BlockPos const&,Direction const*))0x03217A28)(this, arg1, arg2);
    }
    bool canHurtPlayer()
    {
        return ((bool(*)(MultiPlayerGameMode*))0x032190BC)(this);
    }
    void tick()
    {
        ((void(*)(MultiPlayerGameMode*))0x032190CC)(this);
    }
    void useItem(mc_boost::shared_ptr<Player> arg1, Level *arg2, MC_UNDEFINED_TYPE(InteractionHand::EInteractionHand) arg3, bool arg4)
    {
        ((void(*)(MultiPlayerGameMode*,mc_boost::shared_ptr<Player>,Level*,MC_UNDEFINED_TYPE(InteractionHand::EInteractionHand),bool))0x03219158)(this, arg1, arg2, arg3, arg4);
    }
    void SetGameType(GameType const *arg1)
    {
        ((void(*)(MultiPlayerGameMode*,GameType const*))0x03219E08)(this, arg1);
    }
    void GetGameType()
    {
        ((void(*)(MultiPlayerGameMode*))0x0321A070)(this);
    }
    void setLocalMode(GameType const *arg1)
    {
        ((void(*)(MultiPlayerGameMode*,GameType const*))0x0321A078)(this, arg1);
    }
    void _destroyBlock(BlockPos const &arg1)
    {
        ((void(*)(MultiPlayerGameMode*,BlockPos const&))0x0321A10C)(this, arg1);
    }
    float getPickRange()
    {
        return ((float(*)(MultiPlayerGameMode*))0x0321A758)(this);
    }
    void handleTakeAllInvenetory(int arg1, int arg2, int arg3, int arg4, mc_boost::shared_ptr<Player> arg5)
    {
        ((void(*)(MultiPlayerGameMode*,int,int,int,int,mc_boost::shared_ptr<Player>))0x0321A7AC)(this, arg1, arg2, arg3, arg4, arg5);
    }
    void handleInventoryMouseClick(int arg1, int arg2, int arg3, MC_UNDEFINED_TYPE(ClickType::eClickType) arg4, mc_boost::shared_ptr<Player> arg5)
    {
        ((void(*)(MultiPlayerGameMode*,int,int,int,MC_UNDEFINED_TYPE(ClickType::eClickType),mc_boost::shared_ptr<Player>))0x0321AD48)(this, arg1, arg2, arg3, arg4, arg5);
    }
    void handleInventoryButtonClick(int arg1, int arg2)
    {
        ((void(*)(MultiPlayerGameMode*,int,int))0x0321B528)(this, arg1, arg2);
    }
    void handleCreativeModeItemAdd(mc_boost::shared_ptr<ItemInstance> arg1, int arg2)
    {
        ((void(*)(MultiPlayerGameMode*,mc_boost::shared_ptr<ItemInstance>,int))0x0321B8BC)(this, arg1, arg2);
    }
    void handleCreativeModeItemDrop(mc_boost::shared_ptr<ItemInstance> arg1)
    {
        ((void(*)(MultiPlayerGameMode*,mc_boost::shared_ptr<ItemInstance>))0x0321BD28)(this, arg1);
    }
    bool hasExperience()
    {
        return ((bool(*)(MultiPlayerGameMode*))0x0321C1E4)(this);
    }
    bool hasFarPickRange()
    {
        return ((bool(*)(MultiPlayerGameMode*))0x0321C1F4)(this);
    }
    void handleCraftItem(int arg1, int arg2, mc_boost::shared_ptr<Player> arg3)
    {
        ((void(*)(MultiPlayerGameMode*,int,int,mc_boost::shared_ptr<Player>))0x0321C204)(this, arg1, arg2, arg3);
    }
    void handleStackedCraftItem(std::vector<std::pair<int, int>> &arg1, int arg2, mc_boost::shared_ptr<Player> arg3)
    {
        ((void(*)(MultiPlayerGameMode*,std::vector<std::pair<int, int>>&,int,mc_boost::shared_ptr<Player>))0x0321C7D0)(this, arg1, arg2, arg3);
    }
    void handleCustomCraftItem(std::vector<int> &arg1, mc_boost::shared_ptr<Player> arg2)
    {
        ((void(*)(MultiPlayerGameMode*,std::vector<int>&,mc_boost::shared_ptr<Player>))0x0321CD9C)(this, arg1, arg2);
    }
    void handleDebugOptions(unsigned int arg1, mc_boost::shared_ptr<Player> arg2)
    {
        ((void(*)(MultiPlayerGameMode*,unsigned int,mc_boost::shared_ptr<Player>))0x0321D35C)(this, arg1, arg2);
    }
    void GetMiniGame()
    {
        ((void(*)(MultiPlayerGameMode*))0x0321D73C)(this);
    }
    void GetLevel()
    {
        ((void(*)(MultiPlayerGameMode*))0x0321D750)(this);
    }
    void GetPlayer()
    {
        ((void(*)(MultiPlayerGameMode*))0x0321D75C)(this);
    }
    void OnMouseDown()
    {
        ((void(*)(MultiPlayerGameMode*))0x0321D894)(this);
    }
    void FindTeamInvite(unsigned int arg1)
    {
        ((void(*)(MultiPlayerGameMode*,unsigned int))0x0321D898)(this, arg1);
    }
    void SyncTeamInvite(TeamInvite *arg1)
    {
        ((void(*)(MultiPlayerGameMode*,TeamInvite*))0x0321DE6C)(this, arg1);
    }
    void RemoveTeamInvite(unsigned int arg1)
    {
        ((void(*)(MultiPlayerGameMode*,unsigned int))0x0321E090)(this, arg1);
    }
    void FindTeamInviteFrom(const mstd::wstring &arg1)
    {
        ((void(*)(MultiPlayerGameMode*,const mstd::wstring&))0x0321E224)(this, arg1);
    }
    bool IsTeamInvite(const mstd::wstring &arg1)
    {
        return ((bool(*)(MultiPlayerGameMode*,const mstd::wstring&))0x0321E2E8)(this, arg1);
    }
    void SendTeamInvite(const mstd::wstring &arg1)
    {
        ((void(*)(MultiPlayerGameMode*,const mstd::wstring&))0x0321E53C)(this, arg1);
    }
    void FindTeamInviteTo(const mstd::wstring &arg1)
    {
        ((void(*)(MultiPlayerGameMode*,const mstd::wstring&))0x0321E8E8)(this, arg1);
    }
    bool CanSendInvite(const mstd::wstring &arg1, PlayerUID arg2)
    {
        return ((bool(*)(MultiPlayerGameMode*,const mstd::wstring&,PlayerUID))0x0321E9AC)(this, arg1, arg2);
    }
    bool CanLeaveTeam(PlayerUID arg1)
    {
        return ((bool(*)(MultiPlayerGameMode*,PlayerUID))0x0321ED70)(this, arg1);
    }
    void AcceptTeamInvite(const mstd::wstring &arg1)
    {
        ((void(*)(MultiPlayerGameMode*,const mstd::wstring&))0x0321F0A0)(this, arg1);
    }
    void LeaveTeam()
    {
        ((void(*)(MultiPlayerGameMode*))0x0321F3CC)(this);
    }
    void RecordLastCheckpoint(int arg1, int arg2, bool arg3, bool arg4, bool arg5)
    {
        ((void(*)(MultiPlayerGameMode*,int,int,bool,bool,bool))0x0321F7A8)(this, arg1, arg2, arg3, arg4, arg5);
    }
};
MC_CHECK_SIZE(MultiPlayerGameMode, 0x68);
    
} // namespace mc
