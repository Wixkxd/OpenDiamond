#pragma once

#include <cstdint>
#include "../../../network/packet/Packet.hpp"
#include "../../../client/sound/SoundEvent.hpp"
#include "../../../client/sound/SoundSource.hpp"

namespace mc {
    class ClientboundSoundPacket : public Packet {
    public:
        ClientboundSoundPacket(double posx,double posy,double posz,double vol,double pitch,SoundEvent *soundEvent, int eSoundType)
        {
            __ct(posx, posy, posz, vol, pitch, this, soundEvent, eSoundType);
        }
        ~ClientboundSoundPacket()
        {
            __dt(this);
        }

        SoundEvent *getSound() {
            return ((SoundEvent*(*)(ClientboundSoundPacket*))0x022299D8)
            (this);
        }
        static Packet* __ct(double posx,double posy,double posz,double vol,double pitch,ClientboundSoundPacket *this__,SoundEvent *soundEvent,int eSoundSourced)
        {
            return ((Packet*(*)(double,double,double,double,double,ClientboundSoundPacket*,SoundEvent*,int))0x02229070)(
                posx,posy,posz,vol,pitch,this__,soundEvent,eSoundSourced);
        }
        static Packet* __ct(ClientboundSoundPacket *__this,SoundEvent *soundEvent,SoundSource::ESoundSource eSoundSourced,double posx,double posy,double posz,float vol,float pitch)
        {
            return ((Packet*(*)(ClientboundSoundPacket*,SoundEvent*,SoundSource::ESoundSource,double,double,double,float,float))0x02229070)(
                __this,soundEvent,eSoundSourced,posx,posy,posz,vol,pitch);
        }
        static Packet* __ct(ClientboundSoundPacket *__this,SoundEvent *soundEvent,float vol,float pitch)
        {
            return ((Packet*(*)(ClientboundSoundPacket*,SoundEvent*,float,float))0x02229214)(
                __this,soundEvent,vol,pitch);
        }
        static void __dt(ClientboundSoundPacket *this__, bool disposing = false)
        {
            return ((void(*)(ClientboundSoundPacket*, bool))0x022815B4)(this__, disposing);
        }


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
    };
    MC_CHECK_SIZE(ClientboundSoundPacket, 0x40);

    class OB_ClientboundSoundPacket : public OB_Packet {
    public:

        SoundEvent *getSound() {
            return ((SoundEvent*(*)(OB_ClientboundSoundPacket*))(0x022299D8))
            (this);
        }
        static OB_Packet* __ct(double posx,double posy,double posz,double vol,double pitch,int unk_int,SoundEvent *soundEvent,int eSoundSourced)
        {
            return ((OB_Packet*(*)(double,double,double,double,double,int,SoundEvent*,int))(0x02229070))(
                posx,posy,posz,vol,pitch,unk_int,soundEvent,eSoundSourced);
        }
        static OB_Packet* __ct(OB_ClientboundSoundPacket *__this,SoundEvent *soundEvent,int eSoundSourced,double posx,double posy,double posz,float vol,float pitch)
        {
            return ((OB_Packet*(*)(OB_ClientboundSoundPacket*,SoundEvent*,int,double,double,double,float,float))(0x02229070))(
                __this,soundEvent,eSoundSourced,posx,posy,posz,vol,pitch);
        }
        static OB_Packet* __ct(OB_ClientboundSoundPacket *__this,SoundEvent *soundEvent,float vol,float pitch)
        {
            return ((OB_Packet*(*)(OB_ClientboundSoundPacket*,SoundEvent*,float,float))(0x02229214))(
                __this,soundEvent,vol,pitch);
        }
    };
}