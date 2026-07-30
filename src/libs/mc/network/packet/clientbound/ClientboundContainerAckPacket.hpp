#pragma once

#include <cstdint>
#include "../../../network/packet/Packet.hpp"
#include "../../../internal/boost/shared_ptr.hpp"

namespace mc
{

class ClientboundContainerAckPacket : public Packet
{
public:
    unsigned int field_0x10;
    unsigned int field_0x14;
    unsigned int field_0x18;
    unsigned int field_0x1C;

    static ClientboundContainerAckPacket* __ct(ClientboundContainerAckPacket *this__)
    {
        return ((ClientboundContainerAckPacket*(*)(ClientboundContainerAckPacket*))0x021D3F6C)(this__);
    }
    static ClientboundContainerAckPacket* __ct(ClientboundContainerAckPacket *this__, int arg1, short arg2, bool arg3)
    {
        return ((ClientboundContainerAckPacket*(*)(ClientboundContainerAckPacket*, int, short, bool))0x021D401C)(this__, arg1, arg2, arg3);
    }
};

class OB_ClientboundContainerAckPacket : public OB_Packet
{
public:
    unsigned int field_0x10;
    unsigned int field_0x14;
    unsigned int field_0x18;
    unsigned int field_0x1C;

    static OB_ClientboundContainerAckPacket* __ct(OB_ClientboundContainerAckPacket *this__)
    {
        return ((OB_ClientboundContainerAckPacket*(*)(OB_ClientboundContainerAckPacket*))0x021D3F6C)(this__);
    }
    static OB_ClientboundContainerAckPacket* __ct(OB_ClientboundContainerAckPacket *this__, int arg1, short arg2, bool arg3)
    {
        return ((OB_ClientboundContainerAckPacket*(*)(OB_ClientboundContainerAckPacket*, int, short, bool))0x021D401C)(this__, arg1, arg2, arg3);
    }
};
}