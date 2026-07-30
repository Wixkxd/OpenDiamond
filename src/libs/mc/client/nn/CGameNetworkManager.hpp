#pragma once

#include <utils/InstanceAddress.h>

#include "../../internal/std/vector.hpp"

#include "CPlatformNetworkManagerNintendo.hpp"
#include "FriendSessionInfo.hpp"

namespace nn{

class CGameNetworkManager{
public:
    static CGameNetworkManager *getInstance(){
        return (CGameNetworkManager*)0x109F83FC_IA;
    }
    CGameNetworkManager(){
        ((int(*)(CGameNetworkManager*))0x02D53CC0)(this);
    }
    ~CGameNetworkManager(){
        ((int(*)(CGameNetworkManager*))0x02D53D74)(this);
    }
    int GetLocalPlayerByUserIndex(int arg0){
        return ((int(*)(CGameNetworkManager*,int))0x02CF0930)(this,arg0);
    }
    int ServerStoppedCreate(bool arg0){
        return ((int(*)(CGameNetworkManager*,bool))0x02D53DF0)(this,arg0);
    }
    int ServerReadyCreate(bool arg0){
        return ((int(*)(CGameNetworkManager*,bool))0x02D53E40)(this,arg0);
    }
    int Initialise(){
        return ((int(*)(CGameNetworkManager*))0x02D53E90)(this);
    }
    int Terminate(){
        return ((int(*)(CGameNetworkManager*))0x02D53F44)(this);
    }
    int IsInSession(){
        return ((int(*)(CGameNetworkManager*))0x02D53F84)(this);
    }
    int SetLocalGame(bool arg0){
        return ((int(*)(CGameNetworkManager*,bool))0x02D54038)(this,arg0);
    }
    int HandleInviteWhenInMenus(int arg0,void* arg1){
        return ((int(*)(CGameNetworkManager*,int,void*))0x02D54408)(this,arg0,arg1);
    }
    int GameInviteReceived(int arg0,void* arg1){
        return ((int(*)(CGameNetworkManager*,int,void*))0x02D54794)(this,arg0,arg1);
    }
    int TickInvitePending(){
        return ((int(*)(CGameNetworkManager*))0x02D54B00)(this);
    }
    int DoWork(){
        return ((int(*)(CGameNetworkManager*))0x02D54B78)(this);
    }
    int IsHost(){
        return ((int(*)(CGameNetworkManager*))0x02D54BD4)(this);
    }
    int ServerReadyWait(){
        return ((int(*)(CGameNetworkManager*))0x02D54F04)(this);
    }
    int ServerReadyDestroy(){
        return ((int(*)(CGameNetworkManager*))0x02D54F1C)(this);
    }
    int IsReadyToPlayOrIdle(){
        return ((int(*)(CGameNetworkManager*))0x02D54F6C)(this);
    }
    int CorrectErrorIDS(int arg0){
        return ((int(*)(CGameNetworkManager*,int))0x02D54F84)(this,arg0);
    }
    int GetJoiningReadyPercentage(){
        return ((int(*)(CGameNetworkManager*))0x02D54F9C)(this);
    }
    int IsLeavingGame(){
        return ((int(*)(CGameNetworkManager*))0x02D54FB4)(this);
    }
    int GetPlayerCount(){
        return ((int(*)(CGameNetworkManager*))0x02D54FCC)(this);
    }
    int IsLocalGame(){
        return ((int(*)(CGameNetworkManager*))0x02D54FE4)(this);
    }
    int StartNetworkGame(void* arg0,void* arg1){
        return ((int(*)(CGameNetworkManager*,void*,void*))0x02D54FFC)(this,arg0,arg1);
    }
    int RunNetworkGame(){
        return ((int(*)(CGameNetworkManager*))0x02D56E48)(this);
    }
    int GetOnlinePlayerCount(){
        return ((int(*)(CGameNetworkManager*))0x02D5700C)(this);
    }
    int AddLocalPlayerByUserIndex(int arg0){
        return ((int(*)(CGameNetworkManager*,int))0x02D57024)(this,arg0);
    }
    int RemoveLocalPlayerByUserIndex(int arg0){
        return ((int(*)(CGameNetworkManager*,int))0x02D5703C)(this,arg0);
    }
    int GetPlayerByIndex(int arg0){
        return ((int(*)(CGameNetworkManager*,int))0x02D57054)(this,arg0);
    }
    int GetPlayerBySmallId(unsigned char arg0){
        return ((int(*)(CGameNetworkManager*,unsigned char))0x02D570D0)(this,arg0);
    }
    int GetHostPlayer(){
        return ((int(*)(CGameNetworkManager*))0x02D57198)(this);
    }
    int HandleSignInChange(){
        return ((int(*)(CGameNetworkManager*))0x02D571E0)(this);
    }
    int ShouldMessageForFullSession(){
        return ((int(*)(CGameNetworkManager*))0x02D571F8)(this);
    }
    int IsInGameplay(){
        return ((int(*)(CGameNetworkManager*))0x02D57210)(this);
    }
    int SetPrivateGame(bool arg0){
        return ((int(*)(CGameNetworkManager*,bool))0x02D57228)(this,arg0);
    }
    int IsPrivateGame(){
        return ((int(*)(CGameNetworkManager*))0x02D57240)(this);
    }
    int IsInStatsEnabledSession(){
        return ((int(*)(CGameNetworkManager*))0x02D572EC)(this);
    }
    int IsMatchmakingEnabled(){
        return ((int(*)(CGameNetworkManager*))0x02D57304)(this);
    }
    int IsInPublicJoinableGame(){
        return ((int(*)(CGameNetworkManager*))0x02D5731C)(this);
    }
    int SetIsInPublicJoinableGame(bool arg0){
        return ((int(*)(CGameNetworkManager*,bool))0x02D573A0)(this,arg0);
    }
    int IsInActiveCoopOrCompetitive(int arg0){
        return ((int(*)(CGameNetworkManager*,int))0x02D573A8)(this,arg0);
    }
    int SessionHasSpace(unsigned int arg0){
        return ((int(*)(CGameNetworkManager*,unsigned int))0x02D57498)(this,arg0);
    }
    int SessionHasMii(int arg0){
        return ((int(*)(CGameNetworkManager*,int))0x02D574B0)(this,arg0);
    }
    mstd::vector<FriendSessionInfo*> GetSessionList(int unk1, int unk2, bool unk3){
        return ((mstd::vector<FriendSessionInfo*>(*)(CGameNetworkManager*, int, int, bool))0x02D574C8)(this,unk1,unk2,unk3);
    }
    int GetGameSessionInfo(int arg0,unsigned int arg1,FriendSessionInfo* arg2){
        return ((int(*)(CGameNetworkManager*,int,unsigned int,FriendSessionInfo*))0x02D574E0)(this,arg0,arg1,arg2);
    }
    int SetSessionsUpdatedCallback(void *(*arg0)(void*),void* arg1){
        return ((int(*)(CGameNetworkManager*,void*(*)(void*),void*))0x02D574F8)(this,arg0,arg1);
    }
    int GetFullFriendSessionInfo(void* arg0,void* arg1,void* arg2,void* arg3){
        return ((int(*)(CGameNetworkManager*,void*,void*,void*,void*))0x02D57510)(this,arg0,arg1,arg2,arg3);
    }
    int ForceFriendsSessionRefresh(){
        return ((int(*)(CGameNetworkManager*))0x02D57528)(this);
    }
    int ClearFriendsSessions(){
        return ((int(*)(CGameNetworkManager*))0x02D57540)(this);
    }
    void JoinGame(FriendSessionInfo* session,int arg1,bool arg2){
        return ((void(*)(CGameNetworkManager*,void*,int,bool))0x02D57558)(this,session,arg1,arg2);
    }
    void LeaveGame(bool arg0){
        return ((void(*)(CGameNetworkManager*,bool))0x02D578C8)(this,arg0);
    }
    void LeaveGame(){
        return ((void(*)(CGameNetworkManager*))0x02D58190)(this);
    }
    int UpdateAndSetGameSessionData(void* arg0){
        return ((int(*)(CGameNetworkManager*,void*))0x02D57934)(this,arg0);
    }
    int SendInviteGUI(int arg0){
        return ((int(*)(CGameNetworkManager*,int))0x02D579FC)(this,arg0);
    }
    int ResetLeavingGame(){
        return ((int(*)(CGameNetworkManager*))0x02D57A14)(this);
    }
    int AlreadyInSession(void* arg0){
        return ((int(*)(CGameNetworkManager*,void*))0x02D57A2C)(this,arg0);
    }
    int IsNetworkThreadRunning(){
        return ((int(*)(CGameNetworkManager*))0x02D57A44)(this);
    }
    int SystemFlagSet(void* arg0,int arg1){
        return ((int(*)(CGameNetworkManager*,void*,int))0x02D58FF0)(this,arg0,arg1);
    }
    int SystemFlagGet(void* arg0,int arg1){
        return ((int(*)(CGameNetworkManager*,void*,int))0x02D59008)(this,arg0,arg1);
    }
    int SystemFlagClearAll(void* arg0){
        return ((int(*)(CGameNetworkManager*,void*))0x02D59020)(this,arg0);
    }
    int ServerReady(){
        return ((int(*)(CGameNetworkManager*))0x02D59038)(this);
    }
    int ServerStopped(){
        return ((int(*)(CGameNetworkManager*))0x02D5904C)(this);
    }
    int ServerStoppedWait(){
        return ((int(*)(CGameNetworkManager*))0x02D59060)(this);
    }
    int ServerStoppedDestroy(){
        return ((int(*)(CGameNetworkManager*))0x02D591A4)(this);
    }
    int ServerStoppedValid(){
        return ((int(*)(CGameNetworkManager*))0x02D591F4)(this);
    }
    int RemoveCreatedConnection(void* arg0){
        return ((int(*)(CGameNetworkManager*,void*))0x02D59204)(this,arg0);
    }
    int usingLanMode(){
        return ((int(*)(CGameNetworkManager*))0x02D592B8)(this);
    }
    int setLanMode(bool arg0){
        return ((int(*)(CGameNetworkManager*,bool))0x02D592D0)(this,arg0);
    }
    bool isLanConnected(){
        return ((bool(*)(CGameNetworkManager*))0x02D592E8)(this);
    }
    int isLanModeChangeInProgress(){
        return ((int(*)(CGameNetworkManager*))0x02D59300)(this);
    }
    int GatherStats(){
        return ((int(*)(CGameNetworkManager*))0x02D59318)(this);
    }
    int renderQueueMeter(){
        return ((int(*)(CGameNetworkManager*))0x02D59330)(this);
    }
    int GatherRTTStats(){
        return ((int(*)(CGameNetworkManager*))0x02D59334)(this);
    }
    int SetSessionGameModeId(int arg0){
        return ((int(*)(CGameNetworkManager*,int))0x02D5934C)(this,arg0);
    }
    int StateChange_AnyToHosting(){
        return ((int(*)(CGameNetworkManager*))0x02D59364)(this);
    }
    int StateChange_AnyToJoining(bool arg0){
        return ((int(*)(CGameNetworkManager*,bool))0x02D59414)(this,arg0);
    }
    int StateChange_AnyToStarting(){
        return ((int(*)(CGameNetworkManager*))0x02D59740)(this);
    }
    int CreateSocket(void* arg0,bool arg1){
        return ((int(*)(CGameNetworkManager*,void*,bool))0x02D59C9C)(this,arg0,arg1);
    }
    int CloseConnection(void* arg0){
        return ((int(*)(CGameNetworkManager*,void*))0x02D5A470)(this,arg0);
    }
    int PlayerJoining(void* arg0){
        return ((int(*)(CGameNetworkManager*,void*))0x02D5A4F4)(this,arg0);
    }
    int PlayerLeaving(void* arg0){
        return ((int(*)(CGameNetworkManager*,void*))0x02D5AA00)(this,arg0);
    }
    int HostChanged(){
        return ((int(*)(CGameNetworkManager*))0x02D5AAE4)(this);
    }
    int WriteStats(void* arg0){
        return ((int(*)(CGameNetworkManager*,void*))0x02D5AB3C)(this,arg0);
    }
    int AddLocalPlayerFailed(int arg0,bool arg1){
        return ((int(*)(CGameNetworkManager*,int,bool))0x02D5AB9C)(this,arg0,arg1);
    }
    int GetPrimaryPad(){
        return ((int(*)(CGameNetworkManager*))0x02D5AC08)(this);
    }
    int GetLockedProfile(){
        return ((int(*)(CGameNetworkManager*))0x02D5AC20)(this);
    }
    int HandleDisconnect(bool arg0){
        return ((int(*)(CGameNetworkManager*,bool))0x02D5AC38)(this,arg0);
    }
    int IsSignedInLive(int arg0){
        return ((int(*)(CGameNetworkManager*,int))0x02D5AD28)(this,arg0);
    }
    int AllowedToPlayMultiplayer(int arg0){
        return ((int(*)(CGameNetworkManager*,int))0x02D5AD40)(this,arg0);
    }
    int FakeLocalPlayerJoined(){
        return ((int(*)(CGameNetworkManager*))0x02D5AD58)(this);
    }
    int IsHandlingBootInvite(){
        return ((int(*)(CGameNetworkManager*))0x02D5AD70)(this);
    }
    int WiiU_ClearIsHandlingBootInvite(){
        return ((int(*)(CGameNetworkManager*))0x02D5AD88)(this);
    }
    int WiiU_ShowErrorViewer(){
        return ((int(*)(CGameNetworkManager*))0x02D5AD98)(this);
    }
    int WiiU_ReleaseForeground(){
        return ((int(*)(CGameNetworkManager*))0x02D5ADC4)(this);
    }
    int WiiU_AcquiredForeground(){
        return ((int(*)(CGameNetworkManager*))0x02D5AE04)(this);
    }
    int WiiU_ReleaseCallback(){
        return ((int(*)(CGameNetworkManager*))0x02D5AE54)(this);
    }
    int WiiU_SetBootFromFriendList(){
        return ((int(*)(CGameNetworkManager*))0x02D5AE64)(this);
    }
    int IsUGCRestricted(int arg0){
        return ((int(*)(CGameNetworkManager*,int))0x02D5AF28)(this,arg0);
    }
    int IsFriendsOnlyUGC(int arg0){
        return ((int(*)(CGameNetworkManager*,int))0x02D5B090)(this,arg0);
    }
    int GetMaxPlayers(){
        return ((int(*)(CGameNetworkManager*))0x02D5B260)(this);
    }
    int RecvInviteGUI(){
        return ((int(*)(CGameNetworkManager*))0x02D5B340)(this);
    }
    int ClearInviteInfo(){
        return ((int(*)(CGameNetworkManager*))0x02D5B358)(this);
    }
};

}