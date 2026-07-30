#pragma once

#include <cstdint>
#include <vector>

#include "../../../network/packet/Packet.hpp"
#include "../../../internal/boost/shared_ptr.hpp"
#include "../../../item/ItemInstance.hpp"

namespace mc
{

class ClientboundContainerSetContentPacket : public Packet
{
public:
    unsigned int field_0x10;
    unsigned int field_0x14;
    unsigned int field_0x18;
    unsigned int field_0x1C;

    static ClientboundContainerSetContentPacket* __ct(ClientboundContainerSetContentPacket *this__)
    {
        return ((ClientboundContainerSetContentPacket*(*)(ClientboundContainerSetContentPacket*))0x021D5A80)(this__);
    }
    static ClientboundContainerSetContentPacket* __ct(ClientboundContainerSetContentPacket *this__, std::vector<mc_boost::shared_ptr<ItemInstance>> items)
    {
        return ((ClientboundContainerSetContentPacket*(*)(ClientboundContainerSetContentPacket*, std::vector<mc_boost::shared_ptr<ItemInstance>>))0x021D5B80)(this__, items);
    }
};

class OB_ClientboundContainerSetContentPacket : public OB_Packet
{
public:
    unsigned int field_0x10;
    unsigned int field_0x14;
    unsigned int field_0x18;
    unsigned int field_0x1C;

    static OB_ClientboundContainerSetContentPacket* __ct(OB_ClientboundContainerSetContentPacket *this__)
    {
        return ((OB_ClientboundContainerSetContentPacket*(*)(OB_ClientboundContainerSetContentPacket*))0x021D5A80)(this__);
    }
    static OB_ClientboundContainerSetContentPacket* __ct(OB_ClientboundContainerSetContentPacket *this__, std::vector<mc_boost::shared_ptr<ItemInstance>> items)
    {
        return ((OB_ClientboundContainerSetContentPacket*(*)(OB_ClientboundContainerSetContentPacket*, std::vector<mc_boost::shared_ptr<ItemInstance>>))0x021D5B80)(this__, items);
    }
};
}