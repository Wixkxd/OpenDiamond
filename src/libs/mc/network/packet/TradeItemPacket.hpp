#pragma once

#include <libs/mc/internal/boost/shared_ptr.hpp>
#include "Packet.hpp"

namespace mc
{

class DataInputStream;
class DataOutputStream;
class PacketListener;

class TradeItemPacket : public Packet
{
public:
    mc_boost::shared_ptr<TradeItemPacket> packet;
    unsigned int field_0x18; // 交易をすればするほど上がる(少なくとも36以上) おそらくプレイヤー固有のもの
    unsigned int slot; // 取引画面のスロット番号

    static void create()
    {
        ((void(*)())0x027C10AC)();
    }
    static TradeItemPacket *__ct(TradeItemPacket *ptr)
    {
        return ((TradeItemPacket*(*)(TradeItemPacket*))0x0299F528)(ptr);
    }
    static TradeItemPacket *__ct(TradeItemPacket *ptr, int field_0x8, int slot)
    {
        return ((TradeItemPacket*(*)(TradeItemPacket*,int,int))0x0299F5D4)(ptr, field_0x8, slot);
    }
    void handle(PacketListener *arg1)
    {
        ((void(*)(TradeItemPacket*,PacketListener*))0x0299F690)(this, arg1);
    }
    void read(DataInputStream *arg1)
    {
        ((void(*)(TradeItemPacket*,DataInputStream*))0x0299F87C)(this, arg1);
    }
    void write(DataOutputStream *arg1)
    {
        ((void(*)(TradeItemPacket*,DataOutputStream*))0x0299F8E0)(this, arg1);
    }
    void getEstimatedSize()
    {
        ((void(*)(TradeItemPacket*))0x0299F944)(this);
    }
    void getPacketId()
    {
        ((void(*)(TradeItemPacket*))0x02A0F7C0)(this);
    }
    void __dt(bool disposing = true)
    {
        ((void(*)(TradeItemPacket*,bool))0x02A0F7C8)(this, disposing);
    }
};
MC_CHECK_SIZE(TradeItemPacket, 0x20);

} // namespace mc
