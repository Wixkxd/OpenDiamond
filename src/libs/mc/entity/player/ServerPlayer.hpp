#pragma once
#ifndef MC_SERVERPLAYER_H_
#define MC_SERVERPLAYER_H_

#include <utils/strUtils.h>
#include "../../entity/player/Player.hpp"
#include "../../internal/common.h"
#include "../../network/listener/ServerGamePacketListenerImpl.hpp"
#include "../../network/packet/clientbound/ClientboundChatPacket.hpp"

namespace mc_boost { template <typename T> class shared_ptr; }

// forward declaration
namespace mc {
    class AbstractContainerMenu;
    class AbstractHorse;
    class BlockEntity;
    class Container;
    class DataFixerUpper;
    class GameType;
    class Merchant;
    class MobEffectInstance;
    class ServerLevel;
    class ServerPlayer;
    class ServerPlayerGameMode;
    class SignBlockEntity;
}

// linking for minecraft internal functions
namespace mc_link {
}

// vtable defines for minecraft internal classes
namespace mc_vtbl {
}

namespace mc {

class ServerPlayer : public Player {
public:
    unsigned int field_0x868;
    ServerGamePacketListenerImpl *packetListener;
    unsigned int field_0x870;
    unsigned int field_0x874;
    ServerPlayerGameMode *gamemode;
    unsigned int field_0x87C;
    unsigned int field_0x880;
    unsigned int field_0x884;
    unsigned int field_0x888;
    unsigned int field_0x88C;
    unsigned int field_0x890;
    unsigned int field_0x894;
    unsigned int field_0x898;
    unsigned int field_0x89C;
    unsigned int field_0x8A0;
    unsigned int field_0x8A4;
    unsigned int field_0x8A8;
    unsigned int field_0x8AC;
    unsigned int field_0x8B0;
    unsigned int field_0x8B4;
    unsigned int field_0x8B8;
    unsigned int field_0x8BC;
    unsigned int field_0x8C0;
    unsigned int field_0x8C4;
    unsigned int field_0x8C8;
    unsigned int field_0x8CC;
    unsigned int field_0x8D0;
    unsigned int field_0x8D4;
    unsigned int field_0x8D8;
    unsigned int field_0x8DC;
    unsigned int field_0x8E0;
    unsigned int field_0x8E4;
    unsigned int field_0x8E8;
    unsigned int field_0x8EC;
    unsigned int field_0x8F0;
    unsigned int field_0x8F4;
    unsigned int field_0x8F8;
    unsigned int field_0x8FC;
    unsigned int field_0x900;
    unsigned int field_0x904;
    unsigned int field_0x908;
    unsigned int field_0x90C;
    unsigned int field_0x910;
    unsigned int field_0x914;
    unsigned int field_0x918;
    unsigned int field_0x91C;
    unsigned int field_0x920;
    unsigned int field_0x924;
    unsigned int field_0x928;
    unsigned int field_0x92C;
    unsigned int field_0x930;
    unsigned int field_0x934;
    unsigned int field_0x938;
    unsigned int field_0x93C;
    unsigned int field_0x940;
    unsigned int field_0x944;

    ServerGamePacketListenerImpl *getPacketListener(){
        return packetListener;
    }

    inline void __dt(bool disposing = false) {
        ((void(*)(ServerPlayer*,bool))0x03249C1C)(this, disposing);
    }
    inline void sendMessage(ClientboundChatPacket::EChatPacketMessage arg1, int *arg2, unsigned int arg3, mstd::wstring * *arg4, unsigned int arg5) {
        return ((void(*)(ServerPlayer*,ClientboundChatPacket::EChatPacketMessage,int*,unsigned int,mstd::wstring **,unsigned int))0x0324A1D0)(this, arg1, arg2, arg3, arg4, arg5);
    }
    //inline bool hasPermission(EGameCommand arg1) {
    //    return ((bool(*)(ServerPlayer*,EGameCommand))0x0324A8E4)(this, arg1);
    //}
    inline void getCommandSenderBlockPosition() {
        return ((void(*)(ServerPlayer*))0x0324AB80)(this);
    }
    inline void refreshContainer(AbstractContainerMenu *arg1, mstd::vector<mc_boost::shared_ptr<ItemInstance>> *arg2) {
        return ((void(*)(ServerPlayer*,AbstractContainerMenu*,mstd::vector<mc_boost::shared_ptr<ItemInstance>>*))0x0324ACCC)(this, arg1, arg2);
    }
    inline void slotChanged(AbstractContainerMenu *arg1, int arg2, mc_boost::shared_ptr<ItemInstance> arg3) {
        return ((void(*)(ServerPlayer*,AbstractContainerMenu*,int,mc_boost::shared_ptr<ItemInstance>))0x0324B528)(this, arg1, arg2, arg3);
    }
    inline void setContainerData(AbstractContainerMenu *arg1, int arg2, int arg3) {
        return ((void(*)(ServerPlayer*,AbstractContainerMenu*,int,int))0x0324BA30)(this, arg1, arg2, arg3);
    }
    inline void setAllContainerData(AbstractContainerMenu *arg1, mc_boost::shared_ptr<Container> arg2) {
        return ((void(*)(ServerPlayer*,AbstractContainerMenu*,mc_boost::shared_ptr<Container>))0x0324BE2C)(this, arg1, arg2);
    }
    inline void flagEntitiesToBeRemoved(unsigned int *arg1, bool *arg2) {
        return ((void(*)(ServerPlayer*,unsigned int*,bool*))0x03273C7C)(this, arg1, arg2);
    }
    //static inline void getFlagIndexForChunk(ChunkPos const &arg1, int arg2) {
    //    return ((void(*)(ChunkPos const&,int))0x0327A76C)(arg1, arg2);
    //}
    inline void disconnect() {
        return ((void(*)(ServerPlayer*))0x03286798)(this);
    }
    inline ServerLevel *getLevel() {
        return ((ServerLevel*(*)(ServerPlayer*))0x03286A58)(this);
    }
    inline void doTickA() {
        return ((void(*)(ServerPlayer*))0x032902C0)(this);
    }
    inline void broadcast(mc_boost::shared_ptr<BlockEntity> arg1, bool arg2) {
        return ((void(*)(ServerPlayer*,mc_boost::shared_ptr<BlockEntity>,bool))0x03290CC8)(this, arg1, arg2);
    }
    inline void doChunkSendingTick(bool arg1, bool arg2) {
        return ((void(*)(ServerPlayer*,bool,bool))0x03290FEC)(this, arg1, arg2);
    }
    inline void doTickB() {
        return ((void(*)(ServerPlayer*))0x032921CC)(this);
    }
    inline void doTick(bool arg1, bool arg2, bool arg3) {
        return ((void(*)(ServerPlayer*,bool,bool,bool))0x03292FC4)(this, arg1, arg2, arg3);
    }
    inline void initMenu() {
        return ((void(*)(ServerPlayer*))0x03294B38)(this);
    }
    static inline ServerPlayer *__ct(void *ptr, MinecraftServer *arg2, ServerLevel *arg3, mstd::wstring *arg4, ServerPlayerGameMode *arg5) {
        return ((ServerPlayer*(*)(void*,MinecraftServer*,ServerLevel*,mstd::wstring*,ServerPlayerGameMode*))0x03299F8C)(ptr, arg2, arg3, arg4, arg5);
    }
    //inline ServerPlayer(MinecraftServer *arg1, ServerLevel *arg2, mstd::wstring *arg3, ServerPlayerGameMode *arg4) {
    //    ((void(*)(ServerPlayer*,MinecraftServer*,ServerLevel*,mstd::wstring*,ServerPlayerGameMode*))0x03299F8C)(this, arg1, arg2, arg3, arg4);
    //}
    inline void SpectatePlayerChange(bool arg1) {
        return ((void(*)(ServerPlayer*,bool))0x0329B204)(this, arg1);
    }
    inline void updateClientsCameras() {
        return ((void(*)(ServerPlayer*))0x0329B89C)(this);
    }
    inline void notifyPlayerRespawn(mc_boost::shared_ptr<ServerPlayer> arg1, mc_boost::shared_ptr<ServerPlayer> arg2) {
        return ((void(*)(ServerPlayer*,mc_boost::shared_ptr<ServerPlayer>,mc_boost::shared_ptr<ServerPlayer>))0x0329BC24)(this, arg1, arg2);
    }
    inline void flushEntitiesToRemove() {
        return ((void(*)(ServerPlayer*))0x032A0994)(this);
    }
    inline void markAttributesDirty() {
        return ((void(*)(ServerPlayer*))0x032A2170)(this);
    }
    inline void refreshContainer(AbstractContainerMenu *arg1) {
        return ((void(*)(ServerPlayer*,AbstractContainerMenu*))0x032A2264)(this, arg1);
    }
    inline void resetSentInfo() {
        return ((void(*)(ServerPlayer*))0x032A2304)(this);
    }
    static inline void getFlagIndexForChunk(int arg1, int arg2, int arg3) {
        return ((void(*)(int,int,int))0x032A8DE4)(arg1, arg2, arg3);
    }
    inline void resetChunkFlagsOutsideArea(int arg1, int arg2, int arg3, int arg4, int arg5) {
        return ((void(*)(ServerPlayer*,int,int,int,int,int))0x032A8E28)(this, arg1, arg2, arg3, arg4, arg5);
    }
    inline void readAdditionalSaveData(CompoundTag *arg1) {
        return ((void(*)(ServerPlayer*,CompoundTag*))0x032C1C50)(this, arg1);
    }
    static inline void addWalkers(DataFixerUpper *arg1) {
        return ((void(*)(DataFixerUpper*))0x032C2080)(arg1);
    }
    inline void addAdditonalSaveData(CompoundTag *arg1) {
        return ((void(*)(ServerPlayer*,CompoundTag*))0x032C20E8)(this, arg1);
    }
    inline void giveExperienceLevels(int arg1) {
        return ((void(*)(ServerPlayer*,int))0x032C2730)(this, arg1);
    }
    inline void onEnchantmentPerformed(int arg1) {
        return ((void(*)(ServerPlayer*,int))0x032C2770)(this, arg1);
    }
    inline void onEnterCombat() {
        return ((void(*)(ServerPlayer*))0x032C27B0)(this);
    }
    inline void onLeaveCombat() {
        return ((void(*)(ServerPlayer*))0x032C2C5C)(this);
    }
    inline void ResetSpawnInvulnerableTime() {
        return ((void(*)(ServerPlayer*))0x032C3108)(this);
    }
    inline void tick() {
        return ((void(*)(ServerPlayer*))0x032C3114)(this);
    }
    inline void die(DamageSource const *arg1) {
        return ((void(*)(ServerPlayer*,DamageSource const*))0x032C3ABC)(this, arg1);
    }
    inline void hurt(DamageSource const *arg1, float arg2) {
        return ((void(*)(ServerPlayer*,DamageSource const*,float))0x032C5058)(this, arg1, arg2);
    }
    inline bool isPvpAllowed() {
        return ((bool(*)(ServerPlayer*))0x032C6BF4)(this);
    }
    inline bool canHarmPlayer(mc_boost::shared_ptr<Player> arg1) {
        return ((bool(*)(ServerPlayer*,mc_boost::shared_ptr<Player>))0x032C6C08)(this, arg1);
    }
    inline bool canHarmPlayer(mstd::wstring * arg1) {
        return ((bool(*)(ServerPlayer*,mstd::wstring *))0x032C6D5C)(this, arg1);
    }
    inline void addEffect(MobEffectInstance *arg1, mc_boost::shared_ptr<Entity> const &arg2) {
        return ((void(*)(ServerPlayer*,MobEffectInstance*,mc_boost::shared_ptr<Entity> const&))0x032C6FD8)(this, arg1, arg2);
    }
    inline void changeDimension(int arg1) {
        return ((void(*)(ServerPlayer*,int))0x032C7178)(this, arg1);
    }
    inline void broadcastToPlayer(mc_boost::shared_ptr<ServerPlayer> arg1) {
        return ((void(*)(ServerPlayer*,mc_boost::shared_ptr<ServerPlayer>))0x032C8ADC)(this, arg1);
    }
    inline void take(mc_boost::shared_ptr<Entity> arg1, int arg2) {
        return ((void(*)(ServerPlayer*,mc_boost::shared_ptr<Entity>,int))0x032C8EBC)(this, arg1, arg2);
    }
    inline void startSleepInBed(BlockPos const &arg1, bool arg2) {
        return ((void(*)(ServerPlayer*,BlockPos const&,bool))0x032C8FC8)(this, arg1, arg2);
    }
    inline void stopSleepInBed(bool arg1, bool arg2, bool arg3) {
        return ((void(*)(ServerPlayer*,bool,bool,bool))0x032C9A20)(this, arg1, arg2, arg3);
    }
    inline void startRiding(Entity *arg1) {
        return ((void(*)(ServerPlayer*,Entity*))0x032CA21C)(this, arg1);
    }
    inline void stopRiding() {
        return ((void(*)(ServerPlayer*))0x032CA550)(this);
    }
    inline void stopRidingBeforeTeleport() {
        return ((void(*)(ServerPlayer*))0x032CA708)(this);
    }
    inline bool isChangingDimension() {
        return ((bool(*)(ServerPlayer*))0x032CA7F4)(this);
    }
    inline bool isInvulnerableTo(DamageSource const *arg1) {
        return ((bool(*)(ServerPlayer*,DamageSource const*))0x032CA7FC)(this, arg1);
    }
    inline void checkFallDamage(double arg1, bool arg2, Block *arg3, BlockPos const &arg4) {
        return ((void(*)(ServerPlayer*,double,bool,Block*,BlockPos const&))0x032CA908)(this, arg1, arg2, arg3, arg4);
    }
    inline void doCheckFallDamage(double arg1, bool arg2) {
        return ((void(*)(ServerPlayer*,double,bool))0x032CA90C)(this, arg1, arg2);
    }
    inline void nextContainerCounter() {
        return ((void(*)(ServerPlayer*))0x032CACA0)(this);
    }
    inline void openTextEdit(mc_boost::shared_ptr<SignBlockEntity> arg1) {
        return ((void(*)(ServerPlayer*,mc_boost::shared_ptr<SignBlockEntity>))0x032CACD0)(this, arg1);
    }
    //inline void startBlockInteraction(InteractionObject &arg1) {
    //    return ((void(*)(ServerPlayer*,InteractionObject&))0x032CB524)(this, arg1);
    //}
    inline void openFireworks(int arg1, int arg2, int arg3) {
        return ((void(*)(ServerPlayer*,int,int,int))0x032CBCDC)(this, arg1, arg2, arg3);
    }
    inline void openContainer(mc_boost::shared_ptr<Container> arg1) {
        return ((void(*)(ServerPlayer*,mc_boost::shared_ptr<Container>))0x032CC440)(this, arg1);
    }
    inline void openTrading(mc_boost::shared_ptr<Merchant> arg1, mstd::wstring *arg2, int arg3) {
        return ((void(*)(ServerPlayer*,mc_boost::shared_ptr<Merchant>,mstd::wstring*,int))0x032CE0C0)(this, arg1, arg2, arg3);
    }
    inline void openHorseInventory(mc_boost::shared_ptr<AbstractHorse> arg1, mc_boost::shared_ptr<Container> arg2) {
        return ((void(*)(ServerPlayer*,mc_boost::shared_ptr<AbstractHorse>,mc_boost::shared_ptr<Container>))0x032CF49C)(this, arg1, arg2);
    }
    inline void openItemInstanceGui(mc_boost::shared_ptr<ItemInstance> arg1, InteractionHand::EInteractionHand arg2) {
        return ((void(*)(ServerPlayer*,mc_boost::shared_ptr<ItemInstance>,InteractionHand::EInteractionHand))0x032D0068)(this, arg1, arg2);
    }
    inline void doCloseContainer() {
        return ((void(*)(ServerPlayer*))0x032D053C)(this);
    }
    inline void closeContainer() {
        return ((void(*)(ServerPlayer*))0x032D0800)(this);
    }
    inline void broadcastCarriedItem() {
        return ((void(*)(ServerPlayer*))0x032D0BEC)(this);
    }
    inline void setPlayerInput(float arg1, float arg2, bool arg3, bool arg4) {
        return ((void(*)(ServerPlayer*,float,float,bool,bool))0x032D10A8)(this, arg1, arg2, arg3, arg4);
    }
    //inline void awardStat(Stat *arg1, arrayWithLength<unsigned char> arg2) {
    //    return ((void(*)(ServerPlayer*,Stat*,arrayWithLength<unsigned char>))0x032D1188)(this, arg1, arg2);
    //}
    //inline void resetStat(Stat *arg1) {
    //    return ((void(*)(ServerPlayer*,Stat*))0x032D1600)(this, arg1);
    //}
    inline bool hasDisconnected() {
        return ((bool(*)(ServerPlayer*))0x032D1604)(this);
    }
    inline void displayClientMessage(int arg1, bool arg2) {
        return ((void(*)(ServerPlayer*,int,bool))0x032D160C)(this, arg1, arg2);
    }
    inline void completeUsingItem() {
        return ((void(*)(ServerPlayer*))0x032D4AD4)(this);
    }
    inline void restoreFrom(mc_boost::shared_ptr<Player> arg1, bool arg2) {
        return ((void(*)(ServerPlayer*,mc_boost::shared_ptr<Player>,bool))0x032D5210)(this, arg1, arg2);
    }
    inline void onEffectAdded(MobEffectInstance *arg1) {
        return ((void(*)(ServerPlayer*,MobEffectInstance*))0x032D5D4C)(this, arg1);
    }
    inline void onEffectUpdated(MobEffectInstance *arg1, bool arg2) {
        return ((void(*)(ServerPlayer*,MobEffectInstance*,bool))0x032D61FC)(this, arg1, arg2);
    }
    inline void onEffectRemoved(MobEffectInstance *arg1) {
        return ((void(*)(ServerPlayer*,MobEffectInstance*))0x032D66AC)(this, arg1);
    }
    inline void teleportTo(double arg1, double arg2, double arg3) {
        return ((void(*)(ServerPlayer*,double,double,double))0x032D6B74)(this, arg1, arg2, arg3);
    }
    inline void teleportTo(double x, double y, double z, float yaw, float pitch) {
        return ((void(*)(ServerPlayer*,double,double,double,float,float))0x032D6C50)(this, x, y, z, yaw, pitch);
    }
    inline void crit(mc_boost::shared_ptr<Entity> arg1) {
        return ((void(*)(ServerPlayer*,mc_boost::shared_ptr<Entity>))0x032D6D5C)(this, arg1);
    }
    inline void magicCrit(mc_boost::shared_ptr<Entity> arg1) {
        return ((void(*)(ServerPlayer*,mc_boost::shared_ptr<Entity>))0x032D740C)(this, arg1);
    }
    inline void onUpdateAbilities() {
        return ((void(*)(ServerPlayer*))0x032D7ABC)(this);
    }
    inline void setGameMode(GameType const *arg1) {
        return ((void(*)(ServerPlayer*,GameType const*))0x032D7F3C)(this, arg1);
    }
    inline bool isSpectator() {
        return ((bool(*)(ServerPlayer*))0x032D8000)(this);
    }
    inline bool isCreative() {
        return ((bool(*)(ServerPlayer*))0x032D8060)(this);
    }
    inline void resetLastActionTime() {
        return ((void(*)(ServerPlayer*))0x032D80C0)(this);
    }
    inline void sendRemoveEntity(mc_boost::shared_ptr<Entity> arg1) {
        return ((void(*)(ServerPlayer*,mc_boost::shared_ptr<Entity>))0x032D8100)(this, arg1);
    }
    inline bool cancelRemoveEntity(mc_boost::shared_ptr<Entity> arg1) {
        return ((bool(*)(ServerPlayer*,mc_boost::shared_ptr<Entity>))0x032D869C)(this, arg1);
    }
    inline void updateInvisibilityStatus() {
        return ((void(*)(ServerPlayer*))0x032D877C)(this);
    }
    inline void processDimensionDelay() {
        return ((void(*)(ServerPlayer*))0x032D8A18)(this);
    }
    inline void attack(mc_boost::shared_ptr<Entity> arg1) {
        return ((void(*)(ServerPlayer*,mc_boost::shared_ptr<Entity>))0x032D8A3C)(this, arg1);
    }
    inline void swing(InteractionHand::EInteractionHand arg1) {
        return ((void(*)(ServerPlayer*,InteractionHand::EInteractionHand))0x032D8B5C)(this, arg1);
    }
    inline bool hasChangedDimension() {
        return ((bool(*)(ServerPlayer*))0x032D8BB8)(this);
    }
    inline void startFallFlying() {
        return ((void(*)(ServerPlayer*))0x032D8BC4)(this);
    }
    inline void stopFallFlying() {
        return ((void(*)(ServerPlayer*))0x032D8BDC)(this);
    }
    inline void getPlayerViewDistanceModifier() {
        return ((void(*)(ServerPlayer*))0x032D8C38)(this);
    }
    inline void handleCollectItem(mc_boost::shared_ptr<ItemInstance> arg1) {
        return ((void(*)(ServerPlayer*,mc_boost::shared_ptr<ItemInstance>))0x032D8D28)(this, arg1);
    }
    inline void SetCamera(mc_boost::shared_ptr<Entity> arg1) {
        return ((void(*)(ServerPlayer*,mc_boost::shared_ptr<Entity>))0x032D8E24)(this, arg1);
    }
    inline void GetGameType() {
        return ((void(*)(ServerPlayer*))0x032D8F8C)(this);
    }
    inline void GetGameMode() {
        return ((void(*)(ServerPlayer*))0x032D8FA0)(this);
    }
    inline void OnEquipArmor(mc_boost::shared_ptr<ItemInstance> arg1) {
        return ((void(*)(ServerPlayer*,mc_boost::shared_ptr<ItemInstance>))0x032D8FA8)(this, arg1);
    }
    inline void checkTotemDeathProtection(DamageSource const *arg1) {
        return ((void(*)(ServerPlayer*,DamageSource const*))0x032D9528)(this, arg1);
    }
    inline void GetType() {
        return ((void(*)(ServerPlayer*))0x0332FC30)(this);
    }

    // void teleportTo(double x, double y, double z) {
    //     mcfunc(void, 0x032D6B74, double, double, double)(x, y, z);
    // }

};
MC_CHECK_SIZE(ServerPlayer, 0x948);

}

#endif