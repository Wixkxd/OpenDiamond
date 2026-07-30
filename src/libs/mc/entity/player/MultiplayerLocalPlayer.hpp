#pragma once
#ifndef __MC_MULTIPLAYERLOCALPLAYER_H_
#define __MC_MULTIPLAYERLOCALPLAYER_H_

#include <cstdint>
#include "../../entity/player/LocalPlayer.hpp"

namespace mc {

class Minecraft;
class User;
class Level;
class ClientPacketListener;
class MultiPlayerLevel;

class MultiplayerLocalPlayer : public LocalPlayer
{
public:
	unsigned int field_0xA10;
    unsigned int field_0xA14;
    unsigned int field_0xA18;
    unsigned int field_0xA1C;
    unsigned int field_0xA20;
    unsigned int field_0xA24;

    static inline MultiplayerLocalPlayer *__ct(MultiplayerLocalPlayer *__this, mc::Minecraft *minecraft, mc::Level *level, mc::User *user, mc::ClientPacketListener *listener)
    {
        return ((MultiplayerLocalPlayer*(*)(MultiplayerLocalPlayer*, mc::Minecraft*, mc::Level*, mc::User*, mc::ClientPacketListener*))0x033BF898)(__this, minecraft, level, user, listener);
    }

    MultiPlayerLevel *GetLevel()
    {
        return ((MultiPlayerLevel*(*)(MultiplayerLocalPlayer*))0x0319E4F0)(this);
    }

};

}
	
#endif //__MC_MULTIPLAYERLOCALPLAYER_H_