#pragma once

#include "Packet.hpp"

namespace net_link {
    static const unsigned int preparePacket__22DefaultGameModeCommandSFUc = 0x022D02C4;
}

class DefaultGameModeCommand {
public:

    static inline mc_boost::shared_ptr<mc::Packet> preparePacket(unsigned char arg) {
        mc_boost::shared_ptr<mc::Packet> packet;
        ((void(*)(mc_boost::shared_ptr<mc::Packet>*, unsigned char))net_link::preparePacket__22DefaultGameModeCommandSFUc)
        (&packet, arg);
        return packet;
    }

};