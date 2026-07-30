#pragma once

#include "Packet.hpp"

namespace net_link {
    static const unsigned int preparePacket__11TimeCommandSFL = 0x029F92E0;
}

class TimeCommand {
public:

    static inline mc_boost::shared_ptr<mc::Packet> preparePacket(long long int time_0, long long int time_1) {
        mc_boost::shared_ptr<mc::Packet> packet;
        ((void(*)(mc_boost::shared_ptr<mc::Packet>*, long long int, long long int))net_link::preparePacket__11TimeCommandSFL)
        (&packet, time_0, time_1);
        return packet;
    }

};