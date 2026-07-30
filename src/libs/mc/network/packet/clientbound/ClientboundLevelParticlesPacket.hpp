#pragma once

#include "../../../network/packet/Packet.hpp"
#include "../../../util/ArrayWithLength.hpp"

namespace mc
{

class ParticleType;

class ClientboundLevelParticlesPacket : public Packet
{
public:
    unsigned int field_0x10;
    unsigned int field_0x14;
    unsigned int field_0x18;
    unsigned int field_0x1C;
    unsigned int field_0x20;
    unsigned int field_0x24;
    unsigned int field_0x28;
    unsigned int field_0x2C;
    unsigned int field_0x30;
    unsigned int field_0x34;
    unsigned int field_0x38;
    unsigned int field_0x3C;
    unsigned int field_0x40;
    unsigned int field_0x44;
    unsigned int field_0x48;
    unsigned int field_0x4C;
    unsigned int field_0x50;
    unsigned int field_0x54;

    void Init(ParticleType const *arg1, bool arg2, float arg3, float arg4, float arg5, float arg6, float arg7, float arg8, float arg9, int arg10, arrayWithLength<int> arg11, bool arg12, float arg13, float arg14, float arg15)
    {
        ((void(*)(ClientboundLevelParticlesPacket*,ParticleType const*,bool,float,float,float,float,float,float,float,int,arrayWithLength<int>,bool,float,float,float))0x021E252C)(this, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9, arg10, arg11, arg12, arg13, arg14, arg15);
    }
    static ClientboundLevelParticlesPacket *__ct(ClientboundLevelParticlesPacket *ptr)
    {
        return ((ClientboundLevelParticlesPacket*(*)(ClientboundLevelParticlesPacket*))0x021E2650)(ptr);
    }
    static ClientboundLevelParticlesPacket *__ct(ClientboundLevelParticlesPacket *ptr, ParticleType const *particle, bool arg3, float x, float y, float z, float arg7, float arg8, float arg9, float arg10, int arg11, arrayWithLength<int> arg12)
    {
        return ((ClientboundLevelParticlesPacket*(*)(ClientboundLevelParticlesPacket*,ParticleType const*,bool,float,float,float,float,float,float,float,int,arrayWithLength<int>))0x021E2740)(ptr, particle, arg3, x, y, z, arg7, arg8, arg9, arg10, arg11, arg12);
    }
    static ClientboundLevelParticlesPacket *__ct(ClientboundLevelParticlesPacket *ptr, ParticleType const *particle, bool arg3, float x, float y, float z, float arg7, float arg8, float arg9, float arg10, int arg11, arrayWithLength<int> arg12, float arg13, float arg14, float arg15)
    {
        return ((ClientboundLevelParticlesPacket*(*)(ClientboundLevelParticlesPacket*,ParticleType const*,bool,float,float,float,float,float,float,float,int,arrayWithLength<int>,float,float,float))0x021E2908)(ptr, particle, arg3, x, y, z, arg7, arg8, arg9, arg10, arg11, arg12, arg13, arg14, arg15);
    }
    void __dt(bool disposing = true)
    {
        ((void(*)(ClientboundLevelParticlesPacket*,bool))0x021E2B00)(this, disposing);
    }
    void read(DataInputStream *arg1)
    {
        ((void(*)(ClientboundLevelParticlesPacket*,DataInputStream*))0x021E2BCC)(this, arg1);
    }
    void write(DataOutputStream *arg1)
    {
        ((void(*)(ClientboundLevelParticlesPacket*,DataOutputStream*))0x021E2F88)(this, arg1);
    }
    void getX()
    {
        ((void(*)(ClientboundLevelParticlesPacket*))0x021E3350)(this);
    }
    void getY()
    {
        ((void(*)(ClientboundLevelParticlesPacket*))0x021E3358)(this);
    }
    void getZ()
    {
        ((void(*)(ClientboundLevelParticlesPacket*))0x021E3360)(this);
    }
    void getXDist()
    {
        ((void(*)(ClientboundLevelParticlesPacket*))0x021E3368)(this);
    }
    void getYDist()
    {
        ((void(*)(ClientboundLevelParticlesPacket*))0x021E3370)(this);
    }
    void getZDist()
    {
        ((void(*)(ClientboundLevelParticlesPacket*))0x021E3378)(this);
    }
    void getMaxSpeed()
    {
        ((void(*)(ClientboundLevelParticlesPacket*))0x021E3380)(this);
    }
    int getCount()
    {
        return ((int(*)(ClientboundLevelParticlesPacket*))0x021E3388)(this);
    }
    void getType()
    {
        ((void(*)(ClientboundLevelParticlesPacket*))0x021E3390)(this);
    }
    bool isOverrideLimiter()
    {
        return ((bool(*)(ClientboundLevelParticlesPacket*))0x021E3398)(this);
    }
    void getParams()
    {
        ((void(*)(ClientboundLevelParticlesPacket*))0x021E33A0)(this);
    }
    void getXAux()
    {
        ((void(*)(ClientboundLevelParticlesPacket*))0x021E33C4)(this);
    }
    void getYAux()
    {
        ((void(*)(ClientboundLevelParticlesPacket*))0x021E33CC)(this);
    }
    void getZAux()
    {
        ((void(*)(ClientboundLevelParticlesPacket*))0x021E33D4)(this);
    }
    void getHasAux()
    {
        ((void(*)(ClientboundLevelParticlesPacket*))0x021E33DC)(this);
    }
    void handle(PacketListener *arg1)
    {
        ((void(*)(ClientboundLevelParticlesPacket*,PacketListener*))0x021E33E4)(this, arg1);
    }
    void getEstimatedSize()
    {
        ((void(*)(ClientboundLevelParticlesPacket*))0x021E35D0)(this);
    }
    void getPacketId()
    {
        ((void(*)(ClientboundLevelParticlesPacket*))0x02206D48)(this);
    }
    static void create()
    {
        ((void(*)())0x027BCB70)();
    }
};
MC_CHECK_SIZE(ClientboundLevelParticlesPacket, 0x58);

} // namespace mc
