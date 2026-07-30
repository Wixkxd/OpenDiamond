#pragma once


#include <vector>

#include <opend/infrastructure/input/ControllerInputDefined.h>

#include <libs/mc/client/Minecraft.hpp>
#include <libs/mc/client/sound/SoundEvent.hpp>
#include <libs/mc/entity/player/MultiplayerLocalPlayer.hpp>
#include <libs/mc/world/level/Level.hpp>
#include <libs/mc/network/listener/ClientPacketListener.hpp>
#include <libs/mc/network/packet/serverbound/ServerboundMovePlayerPacket.hpp>
// #include "utils/Notification.hpp"

#define KauraTargetUidList_OB ((int*)(0x10CB5000))

struct KauraCoreButtonState_OB{
    bool nextPlayer                     = false;
    bool previousPlayer                 = false;
    bool atkSpeedUp                     = false;
    bool atkSpeedDown                   = false;
    bool multiAtkUp                     = false;
    bool multiAtkDown                   = false;
    bool hitRateUp                      = false;
    bool hitRateDown                    = false;
    bool infiniteAura                   = false;
    bool singleAura                     = false;
    bool targetAura                     = false;
    int infiniteAuraButtonCount         = 0;
    int singleAuraButtonCount           = 0;
    int targetAuraButtonCount           = 0;
    int infiniteAuraButtonTimeOutCount  = 0;
    int singleAuraButtonTimeOutCount    = 0;
    int targetAuraButtonTimeOutCount    = 0;
    bool fullAtk                        = false;
    bool singleAtk                      = false;
    bool targetAtk                      = false;
    bool targetUidList                  = false;
    bool seeSelectMode                  = false;
};

class KauraCore{
    enum class ButtonFlag{
        none,
        nextPlayer,
        previousPlayer,
        atkSpeedUp,
        atkSpeedDown,
        multiAtkUp,
        multiAtkDown,
        hitRateUp,
        hitRateDown,
        infiniteAura,
        singleAura,
        targetAura,
        fullAtk,
        singleAtk,
        targetAtk,
        targetUidList,
        seeSelect,
    };

    std::vector<wchar_t> signalMessage;
    std::vector<wchar_t> addMessage;

    mc::Minecraft *minecraft;
    mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> me;
    mc::Level *level;

    // Notification *notif = Notification::GetInstance();
    // int notifId = notif->generateId();

    KauraCoreButtonState_OB buttonState;
    int  playerUID[4]           = {};
    mc_boost::shared_ptr<mc::Player> target   = nullptr;
    ButtonFlag buttonFlag       = ButtonFlag::none;

    int  atkInterval            = 0;
    int  multiAtkValue          = 0;
    char atkSpeed               = 0;
    char multiAtk               = 0;
    char hitRate                = 0;
    char atkSpeedValue          = 0;
    bool isInfiniteAura         = false;
    bool isSingleAura           = false;
    bool isTargetAura           = false;
    bool targetSign             = false;
    bool seeSelectMode          = false;
    bool isLooking              = false;
    bool targetSelectShow       = false;
    
    FORCE_INLINE void begin();
    FORCE_INLINE void ButtonHandle();
    FORCE_INLINE void setUid(mc_boost::shared_ptr<mc::Player> player);
    FORCE_INLINE bool isMatchUid(mc_boost::shared_ptr<mc::Player> player);
    FORCE_INLINE mc_boost::shared_ptr<mc::Player> isMatchUid(int uid[4]);
    FORCE_INLINE uint32_t getUidOwnerOffset();
    FORCE_INLINE mc_boost::shared_ptr<mc::Player> targetUidListGetPlayer(int listNum);
    FORCE_INLINE void targetUidListPush(int *uid);
    FORCE_INLINE void targetUidListPop(int *uid);
    FORCE_INLINE bool targetUidListIf(int *uid);
    FORCE_INLINE void showTargetNNID(std::vector<wchar_t> &str);
    FORCE_INLINE void showSelectPlayerMsg();
    FORCE_INLINE void selectPlayerHandle();
    FORCE_INLINE void selectShowHandle();
    FORCE_INLINE void buttonFlagHandle();
    FORCE_INLINE void packet(double x, double y, double z, mc::Entity *ptr);
    FORCE_INLINE void attack();
    FORCE_INLINE void statusMessageHandle();
    FORCE_INLINE void targetUidListHandle();
    FORCE_INLINE void seeSelectHandle();
    FORCE_INLINE void posCorrection(double &posx, double &posy, double &posz);
    FORCE_INLINE void sendAddMessage();
    FORCE_INLINE static void addMsg(std::vector<wchar_t> &str, const wchar_t *substr);

public:
    int attackCount             = 0;
    FORCE_INLINE std::vector<wchar_t> *update();
};

FORCE_INLINE void KauraCore::begin(){
    targetSelectShow    = false;
    minecraft           = mc::Minecraft::GetInstance();
    signalMessage       = std::vector<wchar_t>();
}

FORCE_INLINE void KauraCore::ButtonHandle(){
    buttonFlag = ButtonFlag::none;

    if(!operation_prohibited){

        if(_BUTTON_DPAD_DOWN && _BUTTON_R){
            if(!buttonState.nextPlayer) buttonFlag = ButtonFlag::nextPlayer;
            buttonState.nextPlayer = true;
        }
        else buttonState.nextPlayer = false;
        if(_BUTTON_DPAD_DOWN && _BUTTON_L){
            if(!buttonState.previousPlayer) buttonFlag = ButtonFlag::previousPlayer;
            buttonState.previousPlayer = true;
        }
        else buttonState.previousPlayer = false;

        if(_BUTTON_DPAD_LEFT && _BUTTON_R){
            if(!buttonState.atkSpeedUp) buttonFlag = ButtonFlag::atkSpeedUp;
            buttonState.atkSpeedUp = true;
        }
        else buttonState.atkSpeedUp = false;
        if(_BUTTON_DPAD_LEFT && _BUTTON_L){
            if(!buttonState.atkSpeedDown) buttonFlag = ButtonFlag::atkSpeedDown;
            buttonState.atkSpeedDown = true;
        }
        else buttonState.atkSpeedDown = false;

        if(_BUTTON_DPAD_UP && _BUTTON_R){
            if(!buttonState.multiAtkUp) buttonFlag = ButtonFlag::multiAtkUp;
            buttonState.multiAtkUp = true;
        }
        else buttonState.multiAtkUp = false;
        if(_BUTTON_DPAD_UP && _BUTTON_L){
            if(!buttonState.multiAtkDown) buttonFlag = ButtonFlag::multiAtkDown;
            buttonState.multiAtkDown = true;
        }
        else buttonState.multiAtkDown = false;

        if(_BUTTON_DPAD_RIGHT && _BUTTON_R){
            if(!buttonState.hitRateUp) buttonFlag = ButtonFlag::hitRateUp;
            buttonState.hitRateUp = true;
        }
        else buttonState.hitRateUp = false;
        if(_BUTTON_DPAD_RIGHT && _BUTTON_L){
            if(!buttonState.hitRateDown) buttonFlag = ButtonFlag::hitRateDown;
            buttonState.hitRateDown = true;
        }
        else buttonState.hitRateDown = false;

    }

    if(_BUTTON_DPAD_LEFT && !operation_prohibited){
        if(!buttonState.infiniteAura) buttonState.infiniteAuraButtonCount++;
        buttonState.infiniteAura = true;
    }
    else buttonState.infiniteAura = false;

    if(buttonState.infiniteAuraButtonCount){
        if(buttonState.infiniteAuraButtonCount == 5){
            buttonState.infiniteAuraButtonTimeOutCount = 0;
            buttonState.infiniteAuraButtonCount = 0;
            buttonFlag = ButtonFlag::infiniteAura;
        }
        buttonState.infiniteAuraButtonTimeOutCount++;
    }
    if(buttonState.infiniteAuraButtonTimeOutCount > 0x40){
        buttonState.infiniteAuraButtonTimeOutCount = 0;
        buttonState.infiniteAuraButtonCount = 0;
    }

    if(_BUTTON_DPAD_UP && !operation_prohibited){
        if(!buttonState.singleAura) buttonState.singleAuraButtonCount++;
        buttonState.singleAura = true;
    }
    else buttonState.singleAura = false;
    if(buttonState.singleAuraButtonCount){
        if(buttonState.singleAuraButtonCount == 5){
            buttonState.singleAuraButtonTimeOutCount = 0;
            buttonState.singleAuraButtonCount = 0;
            buttonFlag = ButtonFlag::singleAura;
        }
        buttonState.singleAuraButtonTimeOutCount++;
    }
    if(buttonState.singleAuraButtonTimeOutCount > 0x40){
        buttonState.singleAuraButtonTimeOutCount = 0;
        buttonState.singleAuraButtonCount = 0;
    }

    if(_BUTTON_DPAD_DOWN && !operation_prohibited){
        if(!buttonState.targetAura) buttonState.targetAuraButtonCount++;
        buttonState.targetAura = true;
    }
    else buttonState.targetAura = false;
    if(buttonState.targetAuraButtonCount){
        if(buttonState.targetAuraButtonCount == 5){
            buttonState.targetAuraButtonTimeOutCount = 0;
            buttonState.targetAuraButtonCount = 0;
            buttonFlag = ButtonFlag::targetAura;
        }
        buttonState.targetAuraButtonTimeOutCount++;
    }
    if(buttonState.targetAuraButtonTimeOutCount > 0x40){
        buttonState.targetAuraButtonTimeOutCount = 0;
        buttonState.targetAuraButtonCount = 0;
    }
    if(_BUTTON_DPAD_LEFT && _BUTTON_ZR){
        if(!buttonState.fullAtk) buttonFlag = ButtonFlag::fullAtk;
        buttonState.fullAtk = true;
    }
    else buttonState.fullAtk = false;
    if(_BUTTON_DPAD_UP && _BUTTON_ZR){
        if(!buttonState.singleAtk) buttonFlag = ButtonFlag::singleAtk;
        buttonState.singleAtk = true;
    }
    else buttonState.singleAtk = false;
    
    if(_BUTTON_DPAD_DOWN && _BUTTON_ZR){
        if(!buttonState.targetAtk) buttonFlag = ButtonFlag::targetAtk;
        buttonState.targetAtk = true;
    }
    else buttonState.targetAtk = false;

    if(_BUTTON_DPAD_DOWN && _BUTTON_ZL){
        if(!buttonState.targetUidList) buttonFlag = ButtonFlag::targetUidList;
        buttonState.targetUidList = true;
    }
    else buttonState.targetUidList = false;

    if(_BUTTON_DPAD_LEFT && _BUTTON_ZL) seeSelectMode = true;
    else seeSelectMode = false;
}

FORCE_INLINE void KauraCore::setUid(mc_boost::shared_ptr<mc::Player> player){
    if(!player) return;
    for(int i = 0; i != 4; i++){playerUID[i] = player->firstUid.uid[i];}
}

FORCE_INLINE bool KauraCore::isMatchUid(mc_boost::shared_ptr<mc::Player> player){
    if(!player) return false;
    bool isMatch = true;
    for(int i = 0; i != 4; i++){
        if(playerUID[i] != (int)player->firstUid.uid[i]) isMatch = false;
    }
    return isMatch;
}

FORCE_INLINE mc_boost::shared_ptr<mc::Player> KauraCore::isMatchUid(int uid[4]){
    if(!((int)level->players.size() > 1)) return nullptr;
    for(mc_boost::shared_ptr<mc::Player> player : level->players){
        bool isMatch = true;
        for(int i = 0; i != 4; i++){
            if(uid[i] != (int)player->firstUid.uid[i]) isMatch = false;
        }
        if(isMatch) return player;
    }
    return nullptr;
}

FORCE_INLINE uint32_t KauraCore::getUidOwnerOffset(){
    if(!((int)level->players.size() > 1)) return 0;
    int i = 0;
    for(mc_boost::shared_ptr<mc::Player> player : level->players){
        if(isMatchUid(player)) return i;
        i++;
    }
    return 0;
}

FORCE_INLINE mc_boost::shared_ptr<mc::Player> KauraCore::targetUidListGetPlayer(int listNum){
    if(!((int)level->players.size() > 1)) return nullptr;
    listNum *= 4;
    if(
        KauraTargetUidList_OB[listNum+0] == 0 &&
        KauraTargetUidList_OB[listNum+1] == 0 &&
        KauraTargetUidList_OB[listNum+2] == 0 &&
        KauraTargetUidList_OB[listNum+3] == 0
    );
    else for(mc_boost::shared_ptr<mc::Player> player : level->players){
        bool isMatch = true;
        for(int i = 0; i != 4; i++){
            if(KauraTargetUidList_OB[listNum+i] != (int)player->firstUid.uid[i]) isMatch = false;
        }
        if(isMatch) return player;
    }
    return nullptr;
}

FORCE_INLINE void KauraCore::targetUidListPush(int *uid){
    targetSign = true;
    int i = 0;
    for( ; KauraTargetUidList_OB[i] && i != 400; i+=4);
    if(i >= 400) return;
    for(int c = 0; c != 4; c++){KauraTargetUidList_OB[i+c] = uid[c];}
}

FORCE_INLINE void KauraCore::targetUidListPop(int *uid){
    targetSign = false;
    for(int i = 0; i != 400; i+=4){
        if(
            KauraTargetUidList_OB[i+0] == uid[0] &&
            KauraTargetUidList_OB[i+1] == uid[1] &&
            KauraTargetUidList_OB[i+2] == uid[2] &&
            KauraTargetUidList_OB[i+3] == uid[3]
        ){
            for(int c = 0; c != 4; c++){KauraTargetUidList_OB[i+c] = 0;}
        }
    }
}

FORCE_INLINE bool KauraCore::targetUidListIf(int *uid){
    for(int i = 0; i != 400; i+=4){
        if(
            KauraTargetUidList_OB[i+0] == 0 &&
            KauraTargetUidList_OB[i+1] == 0 &&
            KauraTargetUidList_OB[i+2] == 0 &&
            KauraTargetUidList_OB[i+3] == 0
        ){
            continue;
        }
        if(
            KauraTargetUidList_OB[i+0] == uid[0] &&
            KauraTargetUidList_OB[i+1] == uid[1] &&
            KauraTargetUidList_OB[i+2] == uid[2] &&
            KauraTargetUidList_OB[i+3] == uid[3]
        ){
            return true;
        }
    }
    return false;
}

FORCE_INLINE void KauraCore::showTargetNNID(std::vector<wchar_t> &str){
    if(!target) return;
    if(targetSign) addMsg(str,L"[T] ");
    for(uint32_t ad = target->nnidWchar; ad > 0x10000000 && ad < 0x40000000 && *(wchar_t*)ad; ad += 2){
        str.push_back(*(wchar_t*)ad);
    }
}

FORCE_INLINE void KauraCore::showSelectPlayerMsg(){
    addMsg(addMessage,L"[Kaura] Target \"");
    showTargetNNID(addMessage);
    addMsg(addMessage,L"\" ");
    sendAddMessage();
}

FORCE_INLINE void KauraCore::selectPlayerHandle(){
    if(!me || !me->level) return;
    if(!getUidOwnerOffset()) target = nullptr;
    if(!((int)level->players.size() > 1)) return;
    if(buttonFlag == ButtonFlag::nextPlayer){
        if(getUidOwnerOffset() >= level->players.size() - 1) setUid(level->players[1]);
        else setUid(level->players[getUidOwnerOffset() + 1]);
        targetSelectShow = true;
    }
    if(buttonFlag == ButtonFlag::previousPlayer){
        if((int)getUidOwnerOffset() <= 1) setUid(level->players[level->players.size() - 1]);
        else setUid(level->players[getUidOwnerOffset() - 1]);
        targetSelectShow = true;
    }
}

FORCE_INLINE void KauraCore::selectShowHandle(){
    if((int)level->players.size() > 1) target = level->players[getUidOwnerOffset()];
    if(!target || target.get() == me.get()) target = nullptr;
    if(target){
        targetSign = targetUidListIf((int*)target->firstUid.uid);
        if(targetSelectShow){
            me->playSound(*(mc::SoundEvent**)(0x109C6A68),3.0f,3.0f);
            showSelectPlayerMsg();
        }
    }
}

FORCE_INLINE void KauraCore::buttonFlagHandle(){
    if(!me) return;
    if(buttonFlag == ButtonFlag::atkSpeedUp){
        if(atkSpeed < 10){
            me->playSound(*(mc::SoundEvent**)(0x109C69E0),1.0f,2.0f);
            atkSpeed++;
        }
        else me->playSound(*(mc::SoundEvent**)(0x109C64EC),2.0f,3.0f);
    }
    if(buttonFlag == ButtonFlag::atkSpeedDown && atkSpeed > 0){
        me->playSound(*(mc::SoundEvent**)(0x109C69E0),1.0f,1.5f);
        atkSpeed--;
    }
    if(atkSpeed <= 0)  atkSpeedValue = 0x20;
    if(atkSpeed == 1)  atkSpeedValue = 0x18;
    if(atkSpeed == 2)  atkSpeedValue = 0x14;
    if(atkSpeed == 3)  atkSpeedValue = 0x10;
    if(atkSpeed == 4)  atkSpeedValue = 0xC;
    if(atkSpeed == 5)  atkSpeedValue = 0xA;
    if(atkSpeed == 6)  atkSpeedValue = 0x8;
    if(atkSpeed == 7)  atkSpeedValue = 0x6;
    if(atkSpeed == 8)  atkSpeedValue = 0x4;
    if(atkSpeed == 9)  atkSpeedValue = 0x2;
    if(atkSpeed >= 10) atkSpeedValue = 0x1;
    if(buttonFlag == ButtonFlag::multiAtkUp){
        if(multiAtk < 10){
            me->playSound(*(mc::SoundEvent**)(0x109C69E0),1.0f,2.0f);
            multiAtk++;
        }
        else me->playSound(*(mc::SoundEvent**)(0x109C64EC),2.0f,3.0f);
    }
    if(buttonFlag == ButtonFlag::multiAtkDown && multiAtk > 0){
        me->playSound(*(mc::SoundEvent**)(0x109C69E0),1.0f,1.5f);
        multiAtk--;
    }
    if(multiAtk == 0)  multiAtkValue = 0;
    if(multiAtk == 1)  multiAtkValue = 5;
    if(multiAtk == 2)  multiAtkValue = 10;
    if(multiAtk == 3)  multiAtkValue = 25;
    if(multiAtk == 4)  multiAtkValue = 50;
    if(multiAtk == 5)  multiAtkValue = 100;
    if(multiAtk == 6)  multiAtkValue = 150;
    if(multiAtk == 7)  multiAtkValue = 250;
    if(multiAtk == 8)  multiAtkValue = 500;
    if(multiAtk == 9)  multiAtkValue = 1000;
    if(multiAtk >= 10) multiAtkValue = 5000;
    if(buttonFlag == ButtonFlag::hitRateUp){
        if(hitRate < 5){
            me->playSound(*(mc::SoundEvent**)(0x109C69E0),1.0f,2.0f);
            hitRate++;
        }
        else me->playSound(*(mc::SoundEvent**)(0x109C64EC),2.0f,3.0f);
    }
    if(buttonFlag == ButtonFlag::hitRateDown && hitRate > 0){
        me->playSound(*(mc::SoundEvent**)(0x109C69E0),1.0f,1.5f);
        hitRate--;
    }
    if(buttonFlag == ButtonFlag::infiniteAura){
        if(isInfiniteAura){
            isInfiniteAura = false;
            me->playSound(*(mc::SoundEvent**)(0x109C65AC),1.0f,1.0f);
        }
        else{
            isInfiniteAura = true;
            isSingleAura   = false;
            isTargetAura   = false;
            me->playSound(*(mc::SoundEvent**)(0x109C65AC),1.0f,2.0f);
        }
    }
    if(buttonFlag == ButtonFlag::singleAura){
        if(isSingleAura){
            isSingleAura = false;
            me->playSound(*(mc::SoundEvent**)(0x109C6A7C),1.0f,1.0f);
        }
        else{
            isSingleAura   = true;
            isInfiniteAura = false;
            isTargetAura   = false;
            me->playSound(*(mc::SoundEvent**)(0x109C6A7C),1.0f,2.0f);
        }
    }
    if(buttonFlag == ButtonFlag::targetAura){
        if(isTargetAura){
            isTargetAura = false;
            me->playSound(*(mc::SoundEvent**)(0x109C6A1C),1.0f,1.0f);
        }
        else{
            isTargetAura   = true;
            isInfiniteAura = false;
            isSingleAura   = false;
            me->playSound(*(mc::SoundEvent**)(0x109C6A1C),1.0f,2.0f);
        }
    }
    if(buttonState.seeSelectMode){
        if(!seeSelectMode){
            me->playSound(*(mc::SoundEvent**)(0x109C6A78),1.0f,2.5f);
            buttonState.seeSelectMode = false;
        }
    }
    else if(seeSelectMode){
        me->playSound(*(mc::SoundEvent**)(0x109C6A78),1.0f,3.0f);
        buttonState.seeSelectMode = true;
    }
    
}

FORCE_INLINE void KauraCore::packet(double x, double y, double z, mc::Entity *ptr){
    mc::ClientPacketListener *listener = me->packetListener;
    if(!listener) return;
    mc_boost::shared_ptr<mc::OB_Packet> move1(mc::OB_ServerboundMovePlayerPosPacket::__ct(
        nullptr, x, y, 0.0d, z, true, true)
    );
    listener->send(move1);
    move1->deletePacket();
    mc_boost::shared_ptr<mc::OB_Packet> move2(mc::OB_ServerboundMovePlayerPosPacket::__ct(
        nullptr, x, y - 0.1f, 0.0d, z, false, false)
    );
    listener->send(move2);
    move2->deletePacket();
    mc_boost::shared_ptr<mc::OB_Packet> interact1(mc::OB_ServerboundInteractPacket::__ct(
        nullptr, ptr)
    );
    for(int multiAtk_c = 0; multiAtk_c <= multiAtkValue; multiAtk_c++){
        listener->send(interact1);
    }
    interact1->deletePacket();
    mc_boost::shared_ptr<mc::OB_Packet> move3(mc::OB_ServerboundMovePlayerPosPacket::__ct(
        nullptr, x, y, 0.0d, z, true, true)
    );
    listener->send(move3);
    move3->deletePacket();
}

FORCE_INLINE void KauraCore::attack(){
    if(!me) return;
    double px=0.0d,py=0.0d,pz=0.0d;
    auto pos_set = [&px,&py,&pz](double x, double y, double z){ px = x,py = y,pz = z; };
    mc::Entity *ptr = nullptr;
    if(target){
        pos_set(target->position.x,target->position.y,target->position.z);
        ptr = target.get();
    }
    
    double distance = 8.0d;
    double hitRatef = hitRate;
    double range = hitRatef*distance;
    if(range < 1.0d) range = 1.0d;
    for(mc_boost::shared_ptr<mc::Player> player : level->players){
        if(player.get() == me.get() || player->isSpectatorMode) continue;
        if(isInfiniteAura || buttonFlag == ButtonFlag::fullAtk){
            pos_set(player->position.x,player->position.y,player->position.z);
            ptr = player.get();
        }
    for(int uidListCount = (0); uidListCount != (int)(100); uidListCount++){

        if(isTargetAura || buttonFlag == ButtonFlag::targetAtk){
            mc_boost::shared_ptr<mc::Player> targets = targetUidListGetPlayer(uidListCount);
            if(!targets) continue;
            pos_set(targets->position.x,targets->position.y,targets->position.z);
            ptr = targets.get();
        }

        for(double x = px-range; x <= px+range; x += distance){
            for(double y = py+range; y >= py-range; y -= distance){
                for(double z = pz-range; z <= pz+range; z += distance){
                    double sx=px,sy=py,sz=pz;
                    if(hitRate) sx = x,sy = y,sz = z;
                    posCorrection(sx,sy,sz);
                    packet(sx, sy, sz, ptr);
                    if(!hitRate) goto end;
                }
            }
        }

        end:
        mc::ClientPacketListener *listener = me->packetListener;
        mc_boost::shared_ptr<mc::OB_Packet> move1(mc::OB_ServerboundMovePlayerPosPacket::__ct(
            nullptr, me->position.x, me->position.y, 0.0d, me->position.z, true, true)
        );
        listener->send(move1);
        move1->deletePacket();
        
    if(!(isTargetAura || buttonFlag == ButtonFlag::targetAtk)) break;
    }
    if(!(isInfiniteAura || buttonFlag == ButtonFlag::fullAtk)) break;
    }
    attackCount++;
}

FORCE_INLINE void KauraCore::statusMessageHandle(){
    if(!me) return;
    addMsg(signalMessage,L"[ Kaura ] ");
    if(isInfiniteAura)    addMsg(signalMessage,L"InfiniteAura ");
    else if(isSingleAura) addMsg(signalMessage,L"SingleAura ");
    else if(isTargetAura) addMsg(signalMessage,L"TargetAura ");
    else                  addMsg(signalMessage,L"- ");
    
    addMsg(signalMessage,L"| Target\"");
    if(target){
        showTargetNNID(signalMessage);
    }
    else addMsg(signalMessage,L"[None]");
    addMsg(signalMessage,L"\" ");
    if(atkSpeed){
        addMsg(signalMessage,L"AtkSpeed[");
        if(atkSpeed != 10) signalMessage.push_back(L'0' + atkSpeed);
        else addMsg(signalMessage,L"MAX");
        addMsg(signalMessage,L"] ");
    }
    if(multiAtk){
        addMsg(signalMessage,L"MultiAtk[");
        if(multiAtk != 10) signalMessage.push_back(L'0' + multiAtk);
        else addMsg(signalMessage,L"MAX");
        addMsg(signalMessage,L"] ");
    }
    if(hitRate){
        addMsg(signalMessage,L"HitRate[");
        if(hitRate != 5) signalMessage.push_back(L'0' + hitRate);
        else addMsg(signalMessage,L"MAX");
        addMsg(signalMessage,L"] ");
    }
    addMsg(signalMessage,L"| ");
}

FORCE_INLINE void KauraCore::targetUidListHandle(){
    if(buttonFlag != ButtonFlag::targetUidList || !me || !target) return;
    int *uid = (int*)target->firstUid.uid;
    if(targetUidListIf(uid)){
        targetUidListPop(uid);
        addMsg(addMessage,L"[Kaura] TargetList delete \"");
        showTargetNNID(addMessage);
        addMessage.push_back(L'\"');
        sendAddMessage();
        me->playSound(*(mc::SoundEvent**)(0x109C6A64),1.0f,1.5f);
    }
    else{
        targetUidListPush(uid);
        addMsg(addMessage,L"[Kaura] TargetList add \"");
        showTargetNNID(addMessage);
        addMessage.push_back(L'\"');
        sendAddMessage();
        me->playSound(*(mc::SoundEvent**)(0x109C6A64),1.0f,2.0f);
    }
    
}

FORCE_INLINE void KauraCore::seeSelectHandle(){
    if(!me) return;
    if(seeSelectMode){
        *(float*)(0x1088E7D0) = 0.6f;//Fov
        *(float*)(0x108911B0) = 0.6f;//FlyFov
        *(float*)(0x108C9AE4) = 120.0f;//感度
        *(float*)(0x108E0BDC) = 512.0f;//クリエイティブモードのリーチ
        *(float*)(0x108F5620) = 512.0f;//サバイバルモードのリーチ
        *(float*)(0x108C9C20) = 5.0f;//長距離リーチをモブに対応
        *(float*)(0x108C9C28) = 5.0f;//長距離リーチをモブに対応
        kernel_write_value((0x020E8334),(0x38600000));//壁を抜けて指定
    }
    else{
        *(float*)(0x1088E7D0) = 1.0f;//Fov
        *(float*)(0x108911B0) = 1.1f;//FlyFov
        *(float*)(0x108C9AE4) = 100.0f;//感度
        *(float*)(0x108E0BDC) = 5.0f;//クリエイティブモードのリーチ
        *(float*)(0x108F5620) = 4.5f;//サバイバルモードのリーチ
        *(float*)(0x108C9C20) = 2.125f;//長距離リーチをモブに対応
        *(float*)(0x108C9C28) = 2.375f;//長距離リーチをモブに対応
        kernel_write_value((0x020E8334),(0x38600001));//壁を抜けて指定
        return;
    }
    mc_boost::shared_ptr<mc::Entity> seeEntity = minecraft->targetEntity;
    if(!seeEntity){
        if(isLooking){
            isLooking = false;
        }
        return;
    }
    mc_boost::shared_ptr<mc::Player> targetPlayer;
    for(mc_boost::shared_ptr<mc::Player> player : level->players){
        if(player.get() == seeEntity.get()){
            targetPlayer = player;
        }
    }
    if(!targetPlayer || (isMatchUid(playerUID) && 
        targetPlayer.get() == isMatchUid(playerUID).get())
    ) return;

    if(!isLooking){
        setUid(targetPlayer);
        targetSelectShow = true;
    }
    isLooking = true;
}

FORCE_INLINE void KauraCore::posCorrection(double &posx, double &posy, double &posz){
    double radius = 2.0d;
    double formula = 0.0d;
    bool isCorrection = false;
    for (double x = posx - radius; x < posx + radius; x += 1.0d) {
        for (double y = posy + radius; y > posy - radius; y -= 1.0d) {
            for (double z = posz - radius; z < posz + radius; z += 1.0d) {
                formula = (x-posx)*(x-posx)+
                          (y-posy)*(y-posy)+
                          (z-posz)*(z-posz);
                if(formula >= radius*radius) continue;
                int blockId = level->getBlockId_OB(x,y,z);
                if(
                    (
                        blockId == (int)(8)   ||
                        blockId == (int)(9)   ||
                        blockId == (int)(10)  ||
                        blockId == (int)(11)  ||
                        blockId == (int)(65)  ||
                        blockId == (int)(106)
                    )&& !isCorrection
                ){
                    radius = 4.0d;
                    x = posx - radius;
                    y = posy + radius;
                    z = posz - radius;
                    isCorrection = true;
                    continue;
                }
                if(isCorrection){
                    posx = x, posy = y, posz = z;
                    return;
                }
            }
        }
    }
}

FORCE_INLINE void KauraCore::sendAddMessage(){
    wchar_t *msg = new wchar_t[addMessage.size()];
    for(int i = 0; i < (int)addMessage.size() - 1; i++){
        msg[i] = addMessage[i];
    }
    msg[addMessage.size()-1] = '\0';
    // log(msg);
    // notif->add(msg);
    delete[] msg;
    addMessage.clear();
}

FORCE_INLINE void KauraCore::addMsg(std::vector<wchar_t> &str, const wchar_t *substr){
    if(!substr) return;
    for(int i = 0; substr[i]; i++){
        str.push_back(substr[i]);
    }
}

FORCE_INLINE std::vector<wchar_t> *KauraCore::update(){
    begin();
    if(!minecraft) return nullptr;
    me = minecraft->thePlayer;
    if(me){
        level = me->level;
        if(!level) return nullptr;
        atkInterval++;
        ButtonHandle();
        buttonFlagHandle();
        selectPlayerHandle();
        seeSelectHandle();
        selectShowHandle();
        targetUidListHandle();
        statusMessageHandle();
        if(((atkInterval > atkSpeedValue && (isInfiniteAura || (isSingleAura && target) || isTargetAura)) || 
            buttonFlag == ButtonFlag::fullAtk ||
            (buttonFlag == ButtonFlag::singleAtk && target) ||
            buttonFlag == ButtonFlag::targetAtk)
        ){
            attack();
            atkInterval = -(hitRate > 2 ? (hitRate*hitRate)*(hitRate*hitRate) : 0);
        }
        signalMessage.emplace_back(0);
        return &signalMessage;
    }
    else{
        atkInterval             = 0;
        atkSpeed                = 0;
        multiAtk                = 0;
        hitRate                 = 0;
        atkSpeedValue           = 0;
        multiAtkValue           = 0;
        isInfiniteAura          = false;
        isSingleAura            = false;
        isTargetAura            = false;
        seeSelectMode           = false;
        isLooking               = false;
        targetSelectShow        = false;
        target                  = nullptr;
        buttonFlag              = ButtonFlag::none;
    }
    return nullptr;
}
