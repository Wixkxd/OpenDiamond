#pragma once

#include "Packet.hpp"
#include "../../entity/player/PlayerUID.hpp"

namespace mc
{

class GameModeCommand {
public:

    static inline mc_boost::shared_ptr<Packet> preparePacket(PlayerUID me, char mode) {
        mc_boost::shared_ptr<Packet> packet;
        ((void(*)(mc_boost::shared_ptr<Packet>*, PlayerUID, char))0x0245761C)
        (&packet, me, mode);
        return packet;
    }

};

}