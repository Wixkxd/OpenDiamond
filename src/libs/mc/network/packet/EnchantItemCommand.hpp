#pragma once

#include "Packet.hpp"

namespace net_link {
    static const unsigned int preparePacket__18EnchantItemCommandSFQ2_5boost25shared_ptr__tm__8_6PlayeriT2 = 0x022F1518;
}

class EnchantItemCommand {
public:

    static inline mc_boost::shared_ptr<mc::Packet> preparePacket(mc_boost::shared_ptr<mc::Player> player, int id, int level) {
        mc_boost::shared_ptr<mc::Packet> packet;
        ((void(*)(mc_boost::shared_ptr<mc::Packet>*, mc_boost::shared_ptr<mc::Player>, int, int))net_link::preparePacket__18EnchantItemCommandSFQ2_5boost25shared_ptr__tm__8_6PlayeriT2)
        (&packet, player, id, level);
        return packet;
    }

};