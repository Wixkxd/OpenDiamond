#pragma once

#include <cstdint>


#include <libs/mc/entity/player/AbstractClientPlayer.hpp>
#include <libs/mc/client/sound/SoundEvent.hpp>
#include <libs/mc/util/BlockPos.hpp>

namespace mc
{

class BlockEntity;
class ClientPacketListener;
class ConsoleUIController;
class Container;
class GameType;
class SignBlockEntity;

class LocalPlayer : public AbstractClientPlayer
{
public:
	ClientPacketListener *packetListener;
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
    ConsoleUIController *uiController;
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
    unsigned int jumpTime;
    unsigned int field_0x908;
    unsigned int field_0x90C;
    unsigned int repeatedHits; //zr 0x00000004 sneak 0x00000090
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
    unsigned int field_0x948;
    unsigned int field_0x94C;
    unsigned int field_0x950;
    unsigned int field_0x954;
    unsigned int field_0x958;
    unsigned int field_0x95C;
    int field_0x960;
    unsigned int field_0x964;
    unsigned int field_0x968;
    unsigned int field_0x96C;
    unsigned int field_0x970;
    unsigned int field_0x974;
    unsigned int field_0x978;
    unsigned int field_0x97C;
    unsigned int field_0x980;
    unsigned int field_0x984;
    unsigned int field_0x988;
    unsigned int field_0x98C;
    unsigned int field_0x990;
    unsigned int field_0x994;
    unsigned int field_0x998;
    unsigned int field_0x99C;
    unsigned int field_0x9A0;
    unsigned int field_0x9A4;
    unsigned int field_0x9A8;
    unsigned int field_0x9AC;
    unsigned int field_0x9B0;
    unsigned int field_0x9B4;
    unsigned int field_0x9B8;
    unsigned int field_0x9BC;
    unsigned int field_0x9C0;
    unsigned int field_0x9C4;
    unsigned int field_0x9C8;
    unsigned int field_0x9CC;
    unsigned int field_0x9D0;
    unsigned int field_0x9D4;
    unsigned int field_0x9D8;
    unsigned int field_0x9DC;
    unsigned int field_0x9E0;
    unsigned int field_0x9E4;
    unsigned int field_0x9E8;
    unsigned int field_0x9EC;
    unsigned int field_0x9F0;
    unsigned int field_0x9F4;
    unsigned int field_0x9F8;
    unsigned int field_0x9FC;
    unsigned int field_0xA00;
    unsigned int field_0xA04;
    bool isTorrent;
    bool field_0xA09;
    bool field_0xA0A;
    bool field_0xA0B;
    unsigned int field_0xA0C;

    ~LocalPlayer(){
        ((int(*)(void*))0x0315C4E8)((void*)this);
    } // []
    int getCommandSenderBlockPosition(){
        return ((int(*)(void*))0x0315C63C)((void*)this);
    } // []
    int isHandsBusy(){
        return ((int(*)(void*))0x03183BC4)((void*)this);
    } // []
    int SetSessionTimerStart(){
        return ((int(*)(void*))0x0318ABB4)((void*)this);
    } // []
    int IsWaitingForScoreboard(){
        return ((int(*)(void*))0x031945E4)((void*)this);
    } // []
    int doesLevelAllowBlockToBreak(BlockPos* arg0){
        return ((int(*)(void*,BlockPos*))0x0319729C)((void*)this,arg0);
    } // []
    int pickBlock(bool arg0){
        return ((int(*)(void*,bool))0x03198B70)((void*)this,arg0);
    } // []
    int handleMouseClick(int arg0){
        return ((int(*)(void*,int))0x0319AF68)((void*)this,arg0);
    } // []
    int creativeModeHandleMouseClick(int arg0,bool arg1){
        return ((int(*)(void*,int,bool))0x0319DB3C)((void*)this,arg0,arg1);
    } // []
    int handleMouseDown(int arg0,bool arg1){
        return ((int(*)(void*,int,bool))0x031A0740)((void*)this,arg0,arg1);
    } // []
    int SetWaitingForScoreboard(bool arg0){
        return ((int(*)(void*,bool))0x031A09A8)((void*)this,arg0);
    } // []
    int updateRichPresence(){
        return ((int(*)(void*))0x031A0A04)((void*)this);
    } // []
    int ResetPercentageTraversed(){
        return ((int(*)(void*))0x031A245C)((void*)this);
    } // []
    // int hurt(void* arg0,/*Unknown*/ arg1){
    //     return ((int(*)(void*,void*,/*Unknown*/))0x031E28B0)((void*)this,arg0,arg1);
    // } // ['float{float}']
    // int heal(/*Unknown*/ arg0){
    //     return ((int(*)(void*,/*Unknown*/))0x031E28B8)((void*)this,arg0);
    // } // ['float{float}']
    int stopRiding(){
        return ((int(*)(void*))0x031E2E9C)((void*)this);
    } // []
    // int getViewVector(/*Unknown*/ arg0){
    //     return ((int(*)(void*,/*Unknown*/))0x031E2EE4)((void*)this,arg0);
    // } // ['float{float}']
    int isInvisible(){
        return ((int(*)(void*))0x031E2EFC)((void*)this);
    } // []
    int updateProximityIndicator(){
        return ((int(*)(void*))0x031E3278)((void*)this);
    } // []
    int tick(){
        return ((int(*)(void*))0x031E3A80)((void*)this);
    } // []
    bool isSprinting(){
        return ((int(*)(void*))0x031E50E4)((void*)this);
    } // []
    int isInWall(){
        return ((int(*)(void*))0x031E50F8)((void*)this);
    } // []
    int isControlledCamera(){
        return ((int(*)(void*))0x031E55CC)((void*)this);
    } // []
    void sendPosition(){
        return ((void(*)(void*))0x031E55D4)((void*)this);
    } // []
    int drop(bool arg0){
        return ((int(*)(void*,bool))0x031E7534)((void*)this,arg0);
    } // []
    // int swing(/*Unknown*/ arg0){
    //     return ((int(*)(void*,/*Unknown*/))0x031E7D74)((void*)this,arg0);
    // } // ['InteractionHand::EInteractionHand{InteractionHand::EInteractionHand}']
    int respawn(){
        return ((int(*)(void*))0x031E8128)((void*)this);
    } // []
    // int actuallyHurt(void* arg0,/*Unknown*/ arg1){
    //     return ((int(*)(void*,void*,/*Unknown*/))0x031E84C0)((void*)this,arg0,arg1);
    // } // ['float{float}']
    int clientSideCloseContainer(){
        return ((int(*)(void*))0x031E8550)((void*)this);
    } // []
    int closeContainer(){
        return ((int(*)(void*))0x031E8710)((void*)this);
    } // []
    // int hurtTo(/*Unknown*/ arg0,/*Unknown*/ arg1){
    //     return ((int(*)(void*,/*Unknown*/,/*Unknown*/))0x031E8AC0)((void*)this,arg0,arg1);
    // } // ['float{float}', 'TelemetryDamageSource{TelemetryDamageSource}']
    int onUpdateAbilities(){
        return ((int(*)(void*))0x031E8D10)((void*)this);
    } // []
    int isLocalPlayer(){
        return ((int(*)(void*))0x031E90A8)((void*)this);
    } // []
    int getJumpRidingScale(){
        return ((int(*)(void*))0x031E911C)((void*)this);
    } // []
    int sendRidingJump(){
        return ((int(*)(void*))0x031E9124)((void*)this);
    } // []
    int sendOpenInventory(){
        return ((int(*)(void*))0x031E9678)((void*)this);
    } // []
    void openContainer(mc_boost::shared_ptr<Container> container)
    {
        ((void(*)(LocalPlayer*,mc_boost::shared_ptr<Container>))0x031EAAC8)(this, container);
    }
    int getPermissionLevel(){
        return ((int(*)(void*))0x031E9B9C)((void*)this);
    } // []
    int setPermissionLevel(int arg0){
        return ((int(*)(void*,int))0x031E9BA4)((void*)this,arg0);
    } // []
    int freeAtAndAbove(BlockPos* arg0){
        return ((int(*)(void*,BlockPos*))0x031E9BAC)((void*)this,arg0);
    } // []
    int freeAt(BlockPos* arg0){
        return ((int(*)(void*,BlockPos*))0x031E9D20)((void*)this,arg0);
    } // []
    int setSprinting(bool arg0){
        return ((int(*)(void*,bool))0x031EA0D4)((void*)this,arg0);
    } // []
    int handleEntityEvent(unsigned char arg0,int arg1){
        return ((int(*)(void*,unsigned char,int))0x031EA13C)((void*)this,arg0,arg1);
    } // []
    int isEffectiveAi(){
        return ((int(*)(void*))0x031EA234)((void*)this);
    } // []
    // int startUsingItem(/*Unknown*/ arg0){
    //     return ((int(*)(void*,/*Unknown*/))0x031EA23C)((void*)this,arg0);
    // } // ['InteractionHand::EInteractionHand{InteractionHand::EInteractionHand}']
    int isUsingItem(){
        return ((int(*)(void*))0x031EA43C)((void*)this);
    } // []
    int stopUsingItem(){
        return ((int(*)(void*))0x031EA444)((void*)this);
    } // []
    int getUsedItemHand(){
        return ((int(*)(void*))0x031EA484)((void*)this);
    } // []
    int onSyncedDataUpdated(void* arg0){
        return ((int(*)(void*,void*))0x031EA48C)((void*)this,arg0);
    } // []
    int isRidingJumpable(){
        return ((int(*)(void*))0x031EA5F0)((void*)this);
    } // []
    // int startBlockInteraction(/*Unknown*/ arg0){
    //     return ((int(*)(void*,/*Unknown*/))0x031EBB84)((void*)this,arg0);
    // } // ['InteractionObject{InteractionObject &}']
    bool isSneaking(){
        return ((bool(*)(void*))0x031EC5B4)((void*)this);
    } // []
    int serverAiStep(){
        return ((int(*)(void*))0x031EC638)((void*)this);
    } // []
    int aiStep(){
        return ((int(*)(void*))0x031EC9F0)((void*)this);
    } // []
    int rideTick(){
        return ((int(*)(void*))0x031EEB70)((void*)this);
    } // []
    int removeEffectNoUpdate(void* arg0){
        return ((int(*)(void*,void*))0x031EF0D4)((void*)this,arg0);
    } // []
    int isAutoJumpEnabled(){
        return ((int(*)(void*))0x031EF104)((void*)this);
    } // []
    int changeDimension(int arg0){
        return ((int(*)(void*,int))0x031EFC94)((void*)this,arg0);
    } // []
    int displayClientMessage(int arg0,bool arg1){
        return ((int(*)(void*,int,bool))0x031F00CC)((void*)this,arg0,arg1);
    } // []
    int GetThirdPersonView(bool arg0){
        return ((int(*)(void*,bool))0x031F21EC)((void*)this,arg0);
    } // []
    int SetThirdPersonView(int arg0){
        return ((int(*)(void*,int))0x031F22A4)((void*)this,arg0);
    } // []
    int CanChangeThirdPersonView(){
        return ((int(*)(void*))0x031F22AC)((void*)this);
    } // []
    int mapPlayerChunk(unsigned int arg0){
        return ((int(*)(void*,unsigned int))0x031F3038)((void*)this,arg0);
    } // []
    int setAndBroadcastCustomSkin(unsigned int arg0){
        return ((int(*)(void*,unsigned int))0x031F3A30)((void*)this,arg0);
    } // []
    int setAndBroadcastCustomCape(unsigned int arg0){
        return ((int(*)(void*,unsigned int))0x031F3A40)((void*)this,arg0);
    } // []
    int getDamageTaken(){
        return ((int(*)(void*))0x031F3A50)((void*)this);
    } // []
    inline mc_boost::shared_ptr<mc::ItemInstance> getCarriedItem(mc_boost::shared_ptr<mc::ItemInstance> &iteminstance) {
        ((void(*)(LocalPlayer*, mc_boost::shared_ptr<mc::ItemInstance>&))0x031F3AC4)
        (this, iteminstance);
        return iteminstance;
    }
    void SetGameType(GameType const *arg0){
        ((int(*)(LocalPlayer*,GameType const*))0x031F40A0)(this,arg0);
    }
    GameType *GetGameType(){
        return ((GameType*(*)(LocalPlayer*))0x031F4114)(this);
    }
    int GetLocalGameMode(){
        return ((int(*)(void*))0x031F416C)((void*)this);
    } // []
    int GetGameMode(){
        return ((int(*)(void*))0x031F4224)((void*)this);
    } // []
    int SpectatePlayerNext(){
        return ((int(*)(void*))0x031F4558)((void*)this);
    } // []
    int SpectatePlayerPrev(){
        return ((int(*)(void*))0x031F459C)((void*)this);
    } // []
    int StopSpectatingPlayer(){
        return ((int(*)(void*))0x031F45E0)((void*)this);
    } // []
    int StartSpectating(){
        return ((int(*)(void*))0x031F49B0)((void*)this);
    } // []
    int getUnderwaterVisionClarity(){
        return ((int(*)(void*))0x031F4FA8)((void*)this);
    } // []
    int GetPercentageTraversed(){
        return ((int(*)(void*))0x031F5464)((void*)this);
    } // []
    int SetPercentageTraversed(double arg0){
        return ((int(*)(void*,double))0x031F546C)((void*)this,arg0);
    } // []
    int setDamageNearbyMobs(bool arg0){
        return ((int(*)(void*,bool))0x031F5474)((void*)this,arg0);
    } // []
    int getDamageNearbyMobs(){
        return ((int(*)(void*))0x031F5484)((void*)this);
    } // []
    int GetType(){
        return ((int(*)(void*))0x0323FB68)((void*)this);
    } // []

    void playSound(SoundEvent const *arg1, float arg2, float arg3){
        ((void(*)(float,float,void*,SoundEvent const *))0x031EA16C)(arg2,arg3,this,arg1);
    }

    void openTextEdit(mc_boost::shared_ptr<SignBlockEntity> signBlockEntity){
        ((void(*)(LocalPlayer*,mc_boost::shared_ptr<SignBlockEntity>))0x031EA7AC)(this,signBlockEntity);
    }
};

}