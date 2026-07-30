#pragma once

namespace nn{

class NQRNetworkPlayer{
public:
    unsigned int field_0x0;
    unsigned int field_0x4;
    unsigned int field_0x8;
    unsigned int field_0xC;
    unsigned int field_0x10;
    unsigned int pid;
    unsigned int field_0x18;
    unsigned int uid[4];

    ~NQRNetworkPlayer(){
        ((int(*)(NQRNetworkPlayer*))0x03467558)(this);
    }
    int GetSmallId(){
        return ((int(*)(NQRNetworkPlayer*))0x03467014)(this);
    }
    const wchar_t *GetMiiName(){
        return ((const wchar_t*(*)(NQRNetworkPlayer*))0x0346701C)(this);
    }
    const char *GetNetworkName(){
        return ((const char*(*)(NQRNetworkPlayer*))0x03467024)(this);
    }
    const wchar_t *GetNetworkNameW(){
        return ((const wchar_t*(*)(NQRNetworkPlayer*))0x0346702C)(this);
    }
    bool IsLocal(){
        return ((bool(*)(NQRNetworkPlayer*))0x03467034)(this);
    }
    bool IsRemote(){
        return ((bool(*)(NQRNetworkPlayer*))0x03467074)(this);
    }
    bool IsHost(){
        return ((bool(*)(NQRNetworkPlayer*))0x034670A8)(this);
    }
    int GetLocalPlayerIndex(){
        return ((int(*)(NQRNetworkPlayer*))0x034670B8)(this);
    }
    int IsSameSystem(void* arg0){
        return ((int(*)(NQRNetworkPlayer*,void*))0x034670C0)(this,arg0);
    }
    int GetCustomDataValue(){
        return ((int(*)(NQRNetworkPlayer*))0x034670F4)(this);
    }
    int SetCustomDataValue(unsigned int arg0){
        return ((int(*)(NQRNetworkPlayer*,unsigned int))0x034670FC)(this,arg0);
    }
    int HasVoice(){
        return ((int(*)(NQRNetworkPlayer*))0x03467104)(this);
    }
    int IsTalking(){
        return ((int(*)(NQRNetworkPlayer*))0x03467164)(this);
    }
    int IsMutedByLocalUser(int arg0){
        return ((int(*)(NQRNetworkPlayer*,int))0x03467214)(this,arg0);
    }
    unsigned int* GetUID(){
        return uid;
    }
    // int SetUID(/*Unknown*/ arg0){
    //     return ((int(*)(NQRNetworkPlayer*,/*Unknown*/))0x03467600)(this,arg0);
    // } // ['PlayerUID{PlayerUID}']
    int IsReady(){
        return ((int(*)(NQRNetworkPlayer*))0x0346762C)(this);
    }
    bool IsConnectionComplete(){
        return ((bool(*)(NQRNetworkPlayer*))0x03467644)(this);
    }
    int ConnectionComplete(){
        return ((int(*)(NQRNetworkPlayer*))0x03467650)(this);
    }
    int SmallIdAllocated(unsigned char arg0){
        return ((int(*)(NQRNetworkPlayer*,unsigned char))0x03467660)(this,arg0);
    }
    int SendData(void* arg0,void* arg1,unsigned int arg2,bool arg3){
        return ((int(*)(NQRNetworkPlayer*,void*,void*,unsigned int,bool))0x0346775C)(this,arg0,arg1,arg2,arg3);
    }
    int WriteAck(void* arg0){
        return ((int(*)(NQRNetworkPlayer*,void*))0x034678AC)(this,arg0);
    }
    int GetOutstandingAckCount(){
        return ((int(*)(NQRNetworkPlayer*))0x03467940)(this);
    }
    int GetSendQueueSizeBytes(){
        return ((int(*)(NQRNetworkPlayer*))0x03467958)(this);
    }
    int GetSendQueueSizeMessages(){
        return ((int(*)(NQRNetworkPlayer*))0x0346796C)(this);
    }
    int GetTotalSendQueueBytes(){
        return ((int(*)(NQRNetworkPlayer*))0x03467980)(this);
    }
    int GetTotalSendQueueMessages(){
        return ((int(*)(NQRNetworkPlayer*))0x03467988)(this);
    }
    int GetSessionIndex(){
        return ((int(*)(NQRNetworkPlayer*))0x034679EC)(this);
    }
};

}