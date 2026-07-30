#pragma once
#ifndef __MC_SERVERBOUNDMOVEPLAYERPACKET_H_
#define __MC_SERVERBOUNDMOVEPLAYERPACKET_H_

#include <cstdint>
#include "../../../network/packet/Packet.hpp"

namespace mc {

static const unsigned int __ct__27ServerboundMovePlayerPacketFbT1 = 0x028ACF38;
static const unsigned int __ct__Q2_27ServerboundMovePlayerPacket3PosFv = 0x028AD650;
static const unsigned int __ct__Q2_27ServerboundMovePlayerPacket3PosFdN31bT5 = 0x028AD6C4;
static const unsigned int __ct__Q2_27ServerboundMovePlayerPacket3RotFv = 0x028AD8E0;
static const unsigned int __ct__Q2_27ServerboundMovePlayerPacket3RotFfT1bT3 = 0x028AD954;
static const unsigned int __ct__Q2_27ServerboundMovePlayerPacket6PosRotFv = 0x028AD320;
static const unsigned int __ct__Q2_27ServerboundMovePlayerPacket6PosRotFdN21fT4bT6 = 0x028AD398;

class alignas(4) ServerboundMovePlayerPacket : public Packet {
	public:
	unsigned int field_0x10;
	unsigned int field_0x14;
	double x;
	double y;
	double z;
	float yaw;
	float pitch;
	unsigned int field_0x38;
	unsigned int field_0x3C;
	
	static inline ServerboundMovePlayerPacket *__ct(void* ptr, bool unk_b0, bool unk_b1) {
		return mcfunc(ServerboundMovePlayerPacket*, __ct__27ServerboundMovePlayerPacketFbT1, void*, bool, bool)
		(ptr, unk_b0, unk_b1);
	}

	static inline void __dt(void* ptr, bool disposing = false) {
		return mcfunc(void, 0x028d007c, void*, bool)(ptr, disposing);
	}

};
MC_CHECK_SIZE(ServerboundMovePlayerPacket, 0x40);

class alignas(4) ServerboundMovePlayerPosPacket : public ServerboundMovePlayerPacket {
	public:
	ServerboundMovePlayerPosPacket(double x, double y, double z, bool isGround, bool isFly)
	{
		__ct(this, x, y, 0.0d, z, isGround, isFly);
	}

	~ServerboundMovePlayerPosPacket()
	{
		__dt(this);
	}

	static inline ServerboundMovePlayerPosPacket *__ct(void* ptr, double x, double y, double ymax, double z, bool isGround, bool isFly) {
		return mcfunc(ServerboundMovePlayerPosPacket*, __ct__Q2_27ServerboundMovePlayerPacket3PosFdN31bT5, void*, double, double, double, double, bool, bool)
		(ptr, x, y, ymax, z, isGround, isFly);
	}

	static inline void __dt(void* ptr, bool disposing = false) {
		return mcfunc(void, 0x028d01d4, void*, bool)(ptr, disposing);
	}

};

class alignas(4) ServerboundMovePlayerRotPacket : public ServerboundMovePlayerPacket {
	public:
	ServerboundMovePlayerRotPacket(float yaw, float pitch, bool isGround, bool isFly)
	{
		__ct(this, yaw, pitch, isGround, isFly);
	}

	~ServerboundMovePlayerRotPacket()
	{
		__dt(this);
	}

	static inline ServerboundMovePlayerRotPacket *__ct(void* ptr, float yaw, float pitch, bool unk_bool, unsigned int unk_num) {
		return mcfunc(ServerboundMovePlayerRotPacket*, __ct__Q2_27ServerboundMovePlayerPacket3RotFfT1bT3, void*, float, float, bool, unsigned int)
		(ptr, yaw, pitch, unk_bool, unk_num);
	}

	static inline void __dt(void* ptr, bool disposing = false) {
		return mcfunc(void, 0x028d0280, void*, bool)(ptr, disposing);
	}

};

class alignas(4) ServerboundMovePlayerPosRotPacket : public ServerboundMovePlayerPacket {
	public:
	ServerboundMovePlayerPosRotPacket(double x, double y, double z, float yaw, float pitch, bool isGround, bool isFly)
	{
		__ct(this, x, y, z, yaw, pitch, isGround, isFly);
	}

	~ServerboundMovePlayerPosRotPacket()
	{
		__dt(this);
	}

	static inline ServerboundMovePlayerPosRotPacket *__ct(void* ptr, double x, double y, double z, float yaw, float pitch, bool unk_b0, bool unk_b1) {
		return mcfunc(ServerboundMovePlayerPosRotPacket*, __ct__Q2_27ServerboundMovePlayerPacket6PosRotFdN21fT4bT6, void*, double, double, double, float, float, bool, bool)
		(ptr, x, y, z, yaw, pitch, unk_b0, unk_b1);
	}

	static inline void __dt(void* ptr, bool disposing = false) {
		return mcfunc(void, 0x028d0128, void*, bool)(ptr, disposing);
	}

};




class alignas(4) OB_ServerboundMovePlayerPacket : public OB_Packet {
	public:
	unsigned int field_0x10;
	unsigned int field_0x14;
	double x;
	double y;
	double z;
	float yaw;
	float pitch;
	unsigned int field_0x38;
	unsigned int field_0x3C;
	
	static inline OB_ServerboundMovePlayerPacket *__ct(void* ptr, bool unk_b0, bool unk_b1) {
		return ((OB_ServerboundMovePlayerPacket*(*)(void*,bool,bool))(0x028ACF38))(ptr,unk_b0,unk_b1);
	}
};
MC_CHECK_SIZE(OB_ServerboundMovePlayerPacket, 0x40);

class alignas(4) OB_ServerboundMovePlayerPosPacket : public OB_ServerboundMovePlayerPacket {
	public:
	static inline OB_ServerboundMovePlayerPosPacket *__ct(void* ptr, double x, double y, double ymax, double z, bool unk_b0, bool unk_b1) {
		return ((OB_ServerboundMovePlayerPosPacket*(*)(void*,double,double,double,double,bool,bool))(0x028AD6C4))(ptr,x,y,ymax,z,unk_b0,unk_b1);
	}
};

class alignas(4) OB_ServerboundMovePlayerRotPacket : public OB_ServerboundMovePlayerPacket {
	public:
	static inline OB_ServerboundMovePlayerRotPacket *__ct(void* ptr, float yaw, float pitch, bool unk_bool, unsigned int unk_num) {
		return ((OB_ServerboundMovePlayerRotPacket*(*)(void*,float,float,bool,unsigned int))(0x028AD954))(ptr,yaw,pitch,unk_bool,unk_num);
	}
};

class alignas(4) OB_ServerboundMovePlayerPosRotPacket : public OB_ServerboundMovePlayerPacket {
	public:
	static inline OB_ServerboundMovePlayerPosRotPacket *__ct(void* ptr, double x, double y, double z, float yaw, float pitch, bool unk_b0, bool unk_b1) {
		return ((OB_ServerboundMovePlayerPosRotPacket*(*)(void*,double,double,double,float,float,bool,bool))(0x028AD398))(ptr,x,y,z,yaw,pitch,unk_b0,unk_b1);
	}
};

}
	
#endif //__MC_SERVERBOUNDMOVEPLAYERPACKET_H_