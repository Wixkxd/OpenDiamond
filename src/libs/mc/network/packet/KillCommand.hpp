#pragma once

#include "Packet.hpp"

namespace net_link {
    static const unsigned int preparePacket__11KillCommandSFv = 0x02520B58;
}

class KillCommand {
public:

    static inline mc_boost::shared_ptr<mc::Packet> preparePacket() {
        mc_boost::shared_ptr<mc::Packet> packet;
        ((void(*)(mc_boost::shared_ptr<mc::Packet>*))net_link::preparePacket__11KillCommandSFv)
        (&packet);
        return packet;
    }

};