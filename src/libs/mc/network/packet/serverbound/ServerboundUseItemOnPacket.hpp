#pragma once

#include <cstdint>
#include "../../../network/packet/Packet.hpp"
#include "../../../internal/boost/shared_ptr.hpp"
#include "../../../util/BlockPos.hpp"
#include "../../../util/Direction.hpp"

namespace mc{
    class ServerboundUseItemOnPacket: public Packet{
    public:
        static ServerboundUseItemOnPacket* __ct(void *ptr, BlockPos& pos, mc::Direction const *direction, int arg2, float arg3, float arg4, float arg5){
            return ((ServerboundUseItemOnPacket*(*)(void*, BlockPos&, mc::Direction const*, int, float, float, float))0x028B25B8)(ptr, pos, direction, arg2, arg3, arg4, arg5);
        }
        int read(void* arg0){
            return ((int(*)(void*,void*))0x028B2704)((void*)this,arg0);
        } // []
        int write(void* arg0){
            return ((int(*)(void*,void*))0x028B27D4)((void*)this,arg0);
        } // []
        int handle(void* arg0){
            return ((int(*)(void*,void*))0x028B28B4)((void*)this,arg0);
        } // []
        int getPos(){
            return ((int(*)(void*))0x028B2AA0)((void*)this);
        } // []
        const Direction *getFace(){
            return ((const Direction*(*)(void*))0x028B2ABC)((void*)this);
        } // []
        int getHand(){
            return ((int(*)(void*))0x028B2AC4)((void*)this);
        } // []
        int getClickX(){
            return ((int(*)(void*))0x028B2ACC)((void*)this);
        } // []
        int getClickY(){
            return ((int(*)(void*))0x028B2AD4)((void*)this);
        } // []
        int getClickZ(){
            return ((int(*)(void*))0x028B2ADC)((void*)this);
        } // []
        int getPacketId(){
            return ((int(*)(void*))0x028D0B10)((void*)this);
        } // []
        ~ServerboundUseItemOnPacket(){
            ((int(*)(void*))0x028D0B18)((void*)this);
        } // []
    };


    class OB_ServerboundUseItemOnPacket: public OB_Packet{
    public:
        static OB_ServerboundUseItemOnPacket* __ct(void *ptr, BlockPos& pos, mc::Direction *direction, int arg2, float arg3, float arg4, float arg5){
            return ((OB_ServerboundUseItemOnPacket*(*)(void*, BlockPos&, mc::Direction*, int, float, float, float))0x028B25B8)(ptr, pos, direction, arg2, arg3, arg4, arg5);
        }
        int read(void* arg0){
            return ((int(*)(void*,void*))(0x028B2704))((void*)this,arg0);
        } // []
        int write(void* arg0){
            return ((int(*)(void*,void*))(0x028B27D4))((void*)this,arg0);
        } // []
        int handle(void* arg0){
            return ((int(*)(void*,void*))(0x028B28B4))((void*)this,arg0);
        } // []
        int getPos(){
            return ((int(*)(void*))(0x028B2AA0))((void*)this);
        } // []
        int getFace(){
            return ((int(*)(void*))(0x028B2ABC))((void*)this);
        } // []
        int getHand(){
            return ((int(*)(void*))(0x028B2AC4))((void*)this);
        } // []
        int getClickX(){
            return ((int(*)(void*))(0x028B2ACC))((void*)this);
        } // []
        int getClickY(){
            return ((int(*)(void*))(0x028B2AD4))((void*)this);
        } // []
        int getClickZ(){
            return ((int(*)(void*))(0x028B2ADC))((void*)this);
        } // []
        int getPacketId(){
            return ((int(*)(void*))(0x028D0B10))((void*)this);
        } // []
        ~OB_ServerboundUseItemOnPacket(){
            ((int(*)(void*))(0x028D0B18))((void*)this);
        } // []
    };
}