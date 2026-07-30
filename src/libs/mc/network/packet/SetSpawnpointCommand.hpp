#pragma once

#include "Packet.hpp"
#include "../../entity/player/PlayerUID.hpp"

namespace mc
{

class SetSpawnpointCommand {
public:

    static inline mc_boost::shared_ptr<Packet> preparePacket(PlayerUID me) {
        mc_boost::shared_ptr<Packet> packet;
        ((void(*)(mc_boost::shared_ptr<Packet>*, PlayerUID))0x028B6760)
        (&packet, me);
        return packet;
    }

};

}