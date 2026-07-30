#pragma once
#include "NQRNetworkPlayer.hpp"

namespace nn{

class NintendoVoiceChat_WiiU{
public:
    static void AddPlayer(NQRNetworkPlayer *player){
        ((void(*)(NQRNetworkPlayer*))0x03472EB0)(player);
    }
    static void RemovePlayer(NQRNetworkPlayer *player){
        ((void(*)(NQRNetworkPlayer*))0x03472774)(player);
    }
};

}