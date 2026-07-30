#pragma once

#include "Packet.hpp"
#include "../../entity/player/PlayerUID.hpp"

namespace net_link {
    static const unsigned int preparePacket__15TeleportCommandSF9PlayerUIDT1   = 0x03364494;
    static const unsigned int preparePacket__15TeleportCommandSF9PlayerUIDfN22 = 0x033648F8;
}

namespace mc
{

class TeleportCommand {
public:

    static inline mc_boost::shared_ptr<Packet> preparePacket(PlayerUID me, PlayerUID target) {
        mc_boost::shared_ptr<Packet> packet;
        ((void(*)(mc_boost::shared_ptr<Packet>*, PlayerUID, PlayerUID))net_link::preparePacket__15TeleportCommandSF9PlayerUIDT1)
        (&packet, me, target);
        return packet;
    }

    static inline mc_boost::shared_ptr<Packet> preparePacket(PlayerUID uid, float x, float y, float z) {
        mc_boost::shared_ptr<Packet> packet;
        ((void(*)(mc_boost::shared_ptr<Packet>*, PlayerUID, float, float, float))net_link::preparePacket__15TeleportCommandSF9PlayerUIDfN22)
        (&packet, uid, x, y, z);
        return packet;
    }

};

}