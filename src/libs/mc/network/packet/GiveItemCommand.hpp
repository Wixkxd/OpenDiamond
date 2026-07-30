#pragma once

#include "Packet.hpp"

namespace net_link {
    static const unsigned int preparePacket__15GiveItemCommandSFQ2_5boost25shared_ptr__tm__8_6PlayeriN22RCQ2_3std78basic_string__tm__58_wQ2_3std20char_traits__tm__2_wQ2_3std18allocator__tm__2_w = 0x02460E54;
}

class GiveItemCommand {
public:

    static inline mc_boost::shared_ptr<mc::Packet> preparePacket(mc_boost::shared_ptr<mc::Player> player, int id, int count, int damage, const mstd::wstring &unk) {
        mc_boost::shared_ptr<mc::Packet> packet;
        ((void(*)(mc_boost::shared_ptr<mc::Packet>*, mc_boost::shared_ptr<mc::Player>, int, int, int, const mstd::wstring&))net_link::preparePacket__15GiveItemCommandSFQ2_5boost25shared_ptr__tm__8_6PlayeriN22RCQ2_3std78basic_string__tm__58_wQ2_3std20char_traits__tm__2_wQ2_3std18allocator__tm__2_w)
        (&packet, player, id, count, damage, unk);
        return packet;
    }

};