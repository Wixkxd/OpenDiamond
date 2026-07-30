#pragma once

#include <cstdint>
#include "../../../network/packet/Packet.hpp"

namespace mc {
    class ClientboundSetEntityMotionPacket : public Packet {
    public:
        ClientboundSetEntityMotionPacket(int id, double x, double y, double z)
        {
            __ct(this, id, x, y, z);
        }

        ~ClientboundSetEntityMotionPacket()
        {
            __dt(this);
        }

        static ClientboundSetEntityMotionPacket* __ct(ClientboundSetEntityMotionPacket *this__, int id, double x, double y, double z)
        {
            return ((ClientboundSetEntityMotionPacket*(*)(ClientboundSetEntityMotionPacket*, int, double, double, double))0x0221E214)(this__, id, x, y, z);
        }

        static void __dt(ClientboundSetEntityMotionPacket *this__, bool disposing = false)
        {
            return ((void(*)(ClientboundSetEntityMotionPacket*, bool))0x02280750)(this__, disposing);
        }


        unsigned int field_0x10;
        unsigned int field_0x14;
        unsigned int field_0x18;
        unsigned int field_0x1C;
        unsigned int field_0x20;
        unsigned int field_0x24;
        unsigned int field_0x28;
        unsigned int field_0x2C;
    };
    MC_CHECK_SIZE(ClientboundSetEntityMotionPacket, 0x30);

    class OB_ClientboundSetEntityMotionPacket : public OB_Packet {
    public:
        static OB_ClientboundSetEntityMotionPacket* __ct(OB_ClientboundSetEntityMotionPacket *this__, int id, double x, double y, double z)
        {
            return ((OB_ClientboundSetEntityMotionPacket*(*)(OB_ClientboundSetEntityMotionPacket*, int, double, double, double))0x0221E214)(this__, id, x, y, z);
        }
    };
}