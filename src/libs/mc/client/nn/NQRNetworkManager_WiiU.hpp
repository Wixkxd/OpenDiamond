#pragma once
#include <utils/InstanceAddress.h>

#include "NQRNetworkPlayer.hpp"

namespace nn{

class PlayerUID;

class NQRNetworkManager_WiiU{
public:
    class ClientJoinData{
        ClientJoinData(){
            ((int(*)(ClientJoinData*))0x03495E2C)(this);
        }
    };
    static NQRNetworkManager_WiiU *getInstance(){
        return *(NQRNetworkManager_WiiU**)0x109D1DDC_IA;
    }
    static NQRNetworkManager_WiiU *getInstance_OB(){
        return *(NQRNetworkManager_WiiU**)0x109D1DDC_IA;
    }
    NQRNetworkManager_WiiU(void* arg0){
        ((int(*)(NQRNetworkManager_WiiU*,void*))0x0348ACC4)(this,arg0);
    }
    ~NQRNetworkManager_WiiU(){
        ((int(*)(NQRNetworkManager_WiiU*))0x0349DFB0)(this);
    }
    bool IsInSession(){
        return ((bool(*)(NQRNetworkManager_WiiU*))0x03499464)(this);
    }
    int CancelConnectCallbacks(){
        return ((int(*)(NQRNetworkManager_WiiU*))0x0348B4B4)(this);
    }
    int UpdateInvitationChecks(){
        return ((int(*)(NQRNetworkManager_WiiU*))0x0348B77C)(this);
    }
    int Tick(){
        return ((int(*)(NQRNetworkManager_WiiU*))0x0348BB94)(this);
    }
    int RemoveConnectedPlayer(void* arg0){
        return ((int(*)(NQRNetworkManager_WiiU*,void*))0x0348BDD8)(this,arg0);
    }
    int NonNetworkPlayerComplete(void* arg0,unsigned char arg1){
        return ((int(*)(NQRNetworkManager_WiiU*,void*,unsigned char))0x0348C594)(this,arg0,arg1);
    }
    int AddConnectedPlayer(void* arg0){
        return ((int(*)(NQRNetworkManager_WiiU*,void*))0x0348DEAC)(this,arg0);
    }
    int HandlePlayerJoined(void* arg0){
        return ((int(*)(NQRNetworkManager_WiiU*,void*))0x0348E1A0)(this,arg0);
    }
    int NetworkPlayerSmallIdAllocated(void* arg0,unsigned char arg1){
        return ((int(*)(NQRNetworkManager_WiiU*,void*,unsigned char))0x0348E4FC)(this,arg0,arg1);
    }
    int MapRoomSlotPlayers(int arg0){
        return ((int(*)(NQRNetworkManager_WiiU*,int))0x0348E5DC)(this,arg0);
    }
    int UpdateRoomSyncUIDsFromPlayers(){
        return ((int(*)(NQRNetworkManager_WiiU*))0x0348EC54)(this);
    }
    int SyncRoomData(){
        return ((int(*)(NQRNetworkManager_WiiU*))0x0348F23C)(this);
    }
    int ClearSendQueue(){
        return ((int(*)(NQRNetworkManager_WiiU*))0x0348F5D4)(this);
    }
    // int SetState(/*Unknown*/ arg0){
    //     return ((int(*)(NQRNetworkManager_WiiU*,/*Unknown*/))0x0348F660)(this,arg0);
    // } // ['NQRNetworkManager::eNQRNetworkManagerInternalState{NQRNetworkManager::eNQRNetworkManagerInternalState}']
    int TickSendQueue(){
        return ((int(*)(NQRNetworkManager_WiiU*))0x0348F74C)(this);
    }
    int Pia_InitializeInet(){
        return ((int(*)(NQRNetworkManager_WiiU*))0x0348FAF4)(this);
    }
    // int Pia_InitializeSession(/*Unknown*/ arg0){
    //     return ((int(*)(NQRNetworkManager_WiiU*,/*Unknown*/))0x0348FB9C)(this,arg0);
    // } // ['nn::pia::session::Session::Setting{nn::pia::session::Session::Setting const &}']
    int Pia_SignalLeaveSession(){
        return ((int(*)(NQRNetworkManager_WiiU*))0x034904E4)(this);
    }
    int NexFacadeLogin(unsigned int arg0){
        return ((int(*)(NQRNetworkManager_WiiU*,unsigned int))0x034906AC)(this,arg0);
    }
    int InitialiseAfterOnline(){
        return ((int(*)(NQRNetworkManager_WiiU*))0x034907E8)(this);
    }
    int OnlineCheck(){
        return ((int(*)(NQRNetworkManager_WiiU*))0x03490A78)(this);
    }
    int FriendSearchTick(){
        return ((int(*)(NQRNetworkManager_WiiU*))0x03490B20)(this);
    }
    int Session_CleanupSession(){
        return ((int(*)(NQRNetworkManager_WiiU*))0x034919F0)(this);
    }
    int Inet_Logout(){
        return ((int(*)(NQRNetworkManager_WiiU*))0x03491A10)(this);
    }
    int Inet_FinalizeNetwork(){
        return ((int(*)(NQRNetworkManager_WiiU*))0x03491AE8)(this);
    }
    int Session_FinalizePiaSession(){
        return ((int(*)(NQRNetworkManager_WiiU*))0x03491B40)(this);
    }
    int Inet_FinalizePiaInet(){
        return ((int(*)(NQRNetworkManager_WiiU*))0x03491B9C)(this);
    }
    int Pia_FinalizeCommon(){
        return ((int(*)(NQRNetworkManager_WiiU*))0x03491BD8)(this);
    }
    int Pia_Finalize(){
        return ((int(*)(NQRNetworkManager_WiiU*))0x03491C34)(this);
    }
    int Pia_Shutdown(){
        return ((int(*)(NQRNetworkManager_WiiU*))0x03491D68)(this);
    }
    // int SetLastNetworkError(/*Unknown*/ arg0){
    //     return ((int(*)(NQRNetworkManager_WiiU*,/*Unknown*/))0x03491F04)(this,arg0);
    // } // ['nn::pia::Result{nn::pia::Result}']
    int UpdateApplicationConnected(){
        return ((int(*)(NQRNetworkManager_WiiU*))0x03491F54)(this);
    }
    int Pia_CreateSession(){
        return ((int(*)(NQRNetworkManager_WiiU*))0x03492474)(this);
    }
    int canRunRateControlledEvent(){
        return ((int(*)(NQRNetworkManager_WiiU*))0x034926E8)(this);
    }
    int Pia_JoinSession(){
        return ((int(*)(NQRNetworkManager_WiiU*))0x03492760)(this);
    }
    int Pia_JoinMatchmakeSession(){
        return ((int(*)(NQRNetworkManager_WiiU*))0x03492934)(this);
    }
    int Pia_LeaveSession(){
        return ((int(*)(NQRNetworkManager_WiiU*))0x03492ACC)(this);
    }
    int Pia_BrowseSession(){
        return ((int(*)(NQRNetworkManager_WiiU*))0x03492B78)(this);
    }
    int Pia_JoinRandomSession(){
        return ((int(*)(NQRNetworkManager_WiiU*))0x03492C00)(this);
    }
    int UpdateExternalRoomDataFromThread(){
        return ((int(*)(NQRNetworkManager_WiiU*))0x03492DC0)(this);
    }
    int UpdateMatchmakingAttributes(){
        return ((int(*)(NQRNetworkManager_WiiU*))0x03492F44)(this);
    }
    int Pia_StartupSession(){
        return ((int(*)(NQRNetworkManager_WiiU*))0x03493090)(this);
    }
    int Pia_SignalCreateSession(){
        return ((int(*)(NQRNetworkManager_WiiU*))0x034931C0)(this);
    }
    int Pia_SignalJoinSession(){
        return ((int(*)(NQRNetworkManager_WiiU*))0x034931CC)(this);
    }
    int SetLocalPlayersAndSync(){
        return ((int(*)(NQRNetworkManager_WiiU*))0x03493B68)(this);
    }
    int SetNQRPresenceInfoFromExtData(void* arg0,void* arg1){
        return ((int(*)(NQRNetworkManager_WiiU*,void*,void*))0x03493C8C)(this,arg0,arg1);
    }
    int UpdateRichPresenceCustomData(void* arg0,unsigned int arg1){
        return ((int(*)(NQRNetworkManager_WiiU*,void*,unsigned int))0x03493CD4)(this,arg0,arg1);
    }
    int RemoveAllPlayersOnClient(){
        return ((int(*)(NQRNetworkManager_WiiU*))0x03493E74)(this);
    }
    int ResetToIdle(){
        return ((int(*)(NQRNetworkManager_WiiU*))0x03494024)(this);
    }
    int TickNexAsyncProcess(){
        return ((int(*)(NQRNetworkManager_WiiU*))0x034949C4)(this);
    }
    int SendJoinData(){
        return ((int(*)(NQRNetworkManager_WiiU*))0x03495E9C)(this);
    }
    int NetworkPlayerConnectionComplete(void* arg0){
        return ((int(*)(NQRNetworkManager_WiiU*,void*))0x03496218)(this,arg0);
    }
    int PollUnconnectedStations(){
        return ((int(*)(NQRNetworkManager_WiiU*))0x034962F0)(this);
    }
    int PollReceiveData(){
        return ((int(*)(NQRNetworkManager_WiiU*))0x0349706C)(this);
    }
    int RemoveLocalClientPlayers(int arg0){
        return ((int(*)(NQRNetworkManager_WiiU*,int))0x034979E0)(this,arg0);
    }
    int ErrorHandlingTick(){
        return ((int(*)(NQRNetworkManager_WiiU*))0x03497B70)(this);
    }
    // int TryToConnectOnline(void* arg0,bool arg1,/*Unknown*/ arg2,void* arg3,bool arg4){
    //     return ((int(*)(NQRNetworkManager_WiiU*,void*,bool,/*Unknown*/,void*,bool))0x0349D9A4)(this,arg0,arg1,arg2,arg3,arg4);
    // } // ['int){int)}']
    int TickFromThread(){
        return ((int(*)(NQRNetworkManager_WiiU*))0x03497F38)(this);
    }
    int RunTickThread(){
        return ((int(*)(NQRNetworkManager_WiiU*))0x034984BC)(this);
    }
    int MallocAndSetExtDataFromNQRPresenceInfo(void* arg0,void* arg1){
        return ((int(*)(NQRNetworkManager_WiiU*,void*,void*))0x03498ECC)(this,arg0,arg1);
    }
    int UpdateFriendFromPresence(unsigned int arg0){
        return ((int(*)(NQRNetworkManager_WiiU*,unsigned int))0x03498FDC)(this,arg0);
    }
    int Initialise(){
        return ((int(*)(NQRNetworkManager_WiiU*))0x03499244)(this);
    }
    int Terminate(){
        return ((int(*)(NQRNetworkManager_WiiU*))0x03499364)(this);
    }
    int GetState(){
        return ((int(*)(NQRNetworkManager_WiiU*))0x0349941C)(this);
    }
    bool IsHost(){
        return ((bool(*)(NQRNetworkManager_WiiU*))0x03499424)(this);
    }
    int IsReadyToPlayOrIdle(){
        return ((int(*)(NQRNetworkManager_WiiU*))0x0349942C)(this);
    }
    int IsMatchmakingEnabled(){
        return ((int(*)(NQRNetworkManager_WiiU*))0x0349946C)(this);
    }
    int UpdateExternalRoomData(){
        return ((int(*)(NQRNetworkManager_WiiU*))0x034998F8)(this);
    }
    int FriendRoomManagerIsBusy(){
        return ((int(*)(NQRNetworkManager_WiiU*))0x03499904)(this);
    }
    int GetFriendsFromPresence(){
        return ((int(*)(NQRNetworkManager_WiiU*))0x03499914)(this);
    }
    int FriendRoomManagerSearch(){
        return ((int(*)(NQRNetworkManager_WiiU*))0x03499B70)(this);
    }
    int FriendRoomManagerSearch2(){
        return ((int(*)(NQRNetworkManager_WiiU*))0x0349ABB4)(this);
    }
    int FriendRoomManagerGetCount(){
        return ((int(*)(NQRNetworkManager_WiiU*))0x0349AE44)(this);
    }
    int FriendRoomManagerGetRoomInfo(int arg0,void* arg1){
        return ((int(*)(NQRNetworkManager_WiiU*,int,void*))0x0349AEDC)(this,arg0,arg1);
    }
    int GetFriendRoomSearchResults(int * arg0){
        return ((int(*)(NQRNetworkManager_WiiU*,int *))0x0349AFA0)(this,arg0);
    }
    int JoinRoom(int arg0,void* arg1){
        return ((int(*)(NQRNetworkManager_WiiU*,int,void*))0x0349B328)(this,arg0,arg1);
    }
    int Pia_SignalBrowseSession(){
        return ((int(*)(NQRNetworkManager_WiiU*))0x0349B348)(this);
    }
    int FindAndJoinRoom(int arg0,unsigned int arg1,void* arg2,unsigned char arg3){
        return ((int(*)(NQRNetworkManager_WiiU*,int,unsigned int,void*,unsigned char))0x0349B354)(this,arg0,arg1,arg2,arg3);
    }
    int StartGame(){
        return ((int(*)(NQRNetworkManager_WiiU*))0x0349BA14)(this);
    }
    int ClearRichPresenceCustomData(){
        return ((int(*)(NQRNetworkManager_WiiU*))0x0349BA68)(this);
    }
    int LeaveRoom(bool arg0){
        return ((int(*)(NQRNetworkManager_WiiU*,bool))0x0349BAEC)(this,arg0);
    }
    int EndGame(){
        return ((int(*)(NQRNetworkManager_WiiU*))0x0349BD5C)(this);
    }
    int SessionHasSpace(int arg0){
        return ((int(*)(NQRNetworkManager_WiiU*,int))0x0349BD60)(this,arg0);
    }
    int SessionHasMii(int arg0){
        return ((int(*)(NQRNetworkManager_WiiU*,int))0x0349BDBC)(this,arg0);
    }
    int UpdateRemotePlay(){
        return ((int(*)(NQRNetworkManager_WiiU*))0x0349BEB0)(this);
    }
    int AddLocalPlayerByUserIndex(int arg0){
        return ((int(*)(NQRNetworkManager_WiiU*,int))0x0349BF94)(this,arg0);
    }
    int SendLeaveData(unsigned int arg0){
        return ((int(*)(NQRNetworkManager_WiiU*,unsigned int))0x0349C6B4)(this,arg0);
    }
    int RemoveLocalPlayerByUserIndex(int arg0){
        return ((int(*)(NQRNetworkManager_WiiU*,int))0x0349C704)(this,arg0);
    }
    int GetExtDataForRoom(unsigned int arg0, void *arg1, void *arg2, void *arg3){
        return ((int(*)(NQRNetworkManager_WiiU*,unsigned int,void*,void*,void*))0x0349C9C4)(this,arg0,arg1,arg2,arg3);
    }
    int GetPlayerCount(){
        return ((int(*)(NQRNetworkManager_WiiU*))0x0349C9E8)(this);
    }
    int GetOnlinePlayerCount(){
        return ((int(*)(NQRNetworkManager_WiiU*))0x0349C9F8)(this);
    }
    int GetPlayerIfReady(void* arg0){
        return ((int(*)(NQRNetworkManager_WiiU*,void*))0x0349CB68)(this,arg0);
    }
    NQRNetworkPlayer *GetPlayerByIndex(int playerNumber){
        return ((NQRNetworkPlayer*(*)(NQRNetworkManager_WiiU*,int))0x0349CBB8)(this,playerNumber);
    }
    NQRNetworkPlayer *GetPlayerByIndex_OB(int playerNumber){
        return ((NQRNetworkPlayer*(*)(NQRNetworkManager_WiiU*,int))0x0349CBB8)(this,playerNumber);
    }
    NQRNetworkPlayer *GetPlayerBySmallId(int smallId){
        return ((NQRNetworkPlayer*(*)(NQRNetworkManager_WiiU*,int))0x0349CBE8)(this,smallId);
    }
    NQRNetworkPlayer *GetPlayerByXuid(PlayerUID *playerUID){
        return ((NQRNetworkPlayer*(*)(NQRNetworkManager_WiiU*,PlayerUID*))0x0349CCD8)(this,playerUID);
    }
    int GetLocalPlayerByUserIndex(int arg0){
        return ((int(*)(NQRNetworkManager_WiiU*,int))0x0349D554)(this,arg0);
    }
    int GetHostPlayer(){
        return ((int(*)(NQRNetworkManager_WiiU*))0x0349D670)(this);
    }
    int GetSessionIndex(void* arg0){
        return ((int(*)(NQRNetworkManager_WiiU*,void*))0x0349D778)(this,arg0);
    }
    int SetPresenceDataStartHostingGame(){
        return ((int(*)(NQRNetworkManager_WiiU*))0x0349D888)(this);
    }
    int GetJoiningReadyPercentage(){
        return ((int(*)(NQRNetworkManager_WiiU*))0x0349D914)(this);
    }
    int SetApplicationDisconnected(){
        return ((int(*)(NQRNetworkManager_WiiU*))0x0349D938)(this);
    }
    int Pia_ShutdownForLan(){
        return ((int(*)(NQRNetworkManager_WiiU*))0x0349D964)(this);
    }
    int isAdhocConnected(){
        return ((int(*)(NQRNetworkManager_WiiU*))0x0349D9CC)(this);
    }
    int connectToAdhoc(){
        return ((int(*)(NQRNetworkManager_WiiU*))0x0349D9D4)(this);
    }
    int isLanConnected(){
        return ((int(*)(NQRNetworkManager_WiiU*))0x0349D9DC)(this);
    }
    int FriendPresenceUpdatedRoomList(){
        return ((int(*)(NQRNetworkManager_WiiU*))0x0349E390)(this);
    }
    int SendInviteGUI(){
        return ((int(*)(NQRNetworkManager_WiiU*))0x0349E398)(this);
    }
};

}