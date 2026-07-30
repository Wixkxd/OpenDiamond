#pragma once

#include <cstdint>
#include "../../network/packet/Packet.hpp"
#include "../../internal/boost/shared_ptr.hpp"

namespace mc
{

class TextureChangePacket : public Packet
{
public:
    static TextureChangePacket* __ct(TextureChangePacket *this__)
    {
        return ((TextureChangePacket*(*)(TextureChangePacket*))0x029A1BC0)(this__);
    }
};

class OB_TextureChangePacket : public OB_Packet
{
public:

    static OB_TextureChangePacket* __ct(OB_TextureChangePacket *this__)
    {
        return ((OB_TextureChangePacket*(*)(OB_TextureChangePacket*))0x029A1BC0)(this__);
    }
};
}