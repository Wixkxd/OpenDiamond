#pragma once
#ifndef __MC_SERVERBOUNDPLAYERACTIONPACKET_H_
#define __MC_SERVERBOUNDPLAYERACTIONPACKET_H_

#include "../../../network/packet/Packet.hpp"
#include "../../../util/BlockPos.hpp"
#include "../../../util/Direction.hpp"

namespace mc {

class Direction;

static const unsigned int __ct__29ServerboundPlayerActionPacketFv = 0x028AEBA4;
static const unsigned int __CPR103____ct__29ServerboundPlayerActionPacketFQ2_J6J6ActionRC8BlockPosPC9Directioni = 0x028AEC5C;

class alignas(4) ServerboundPlayerActionPacket : public Packet {
	public:
	enum class Action {
		startDestroyBlock = 0,
		stopDestroyBlock = 1,
		continueDestroyBlock = 2,
		dropAllItems = 3,
		dropItem = 4,
		releaseItem = 5,
		swapHeldItems = 6
	};
	
	unsigned int field_0x10;
	unsigned int field_0x14;
	BlockPos position;
	Direction *direction;
	Action action;
	int duration;
	
	static inline ServerboundPlayerActionPacket *__ct(void* ptr) {
		return mcfunc(ServerboundPlayerActionPacket*, __ct__29ServerboundPlayerActionPacketFv, void*)
		(ptr);
	}
	
	static inline ServerboundPlayerActionPacket *__ct(void* ptr, Action action, BlockPos const &position, Direction const *direction, int duration) {
		return mcfunc(ServerboundPlayerActionPacket*, __CPR103____ct__29ServerboundPlayerActionPacketFQ2_J6J6ActionRC8BlockPosPC9Directioni, void*, Action, BlockPos const&, Direction const*, int)
		(ptr, action, position, direction, duration);
	}

	static inline void __dt(void* ptr, bool disposing = false)
	{
		return mcfunc(void, 0x028d0530, void*, bool)(ptr, disposing);
	}
	BlockPos getPos() {
        return ((BlockPos(*)(ServerboundPlayerActionPacket*))0x028AF088)(this);
    }
    Direction *getDirection() {
        return ((Direction*(*)(ServerboundPlayerActionPacket*))0x028AF0A4)(this);
    }
    Action getAction() {
        return ((Action(*)(ServerboundPlayerActionPacket*))0x028AF0AC)(this);
    }
};

class alignas(4) OB_ServerboundPlayerActionPacket : public OB_Packet {
	public:
	enum class Action {
		startDestroyBlock = 0,
		stopDestroyBlock = 1,
		continueDestroyBlock = 2,
		dropAllItems = 3,
		dropItem = 4,
		releaseItem = 5,
		swapHeldItems = 6
	};
	
	unsigned int field_0x10;
	unsigned int field_0x14;
	BlockPos_OB position;
	Direction *direction;
	Action action;
	int duration;
	
	static inline OB_ServerboundPlayerActionPacket *__ct(void* ptr) {
		return mcfunc(OB_ServerboundPlayerActionPacket*, (0x028AEBA4), void*)
		(ptr);
	}
	
	static inline OB_ServerboundPlayerActionPacket *__ct(void* ptr, Action action, BlockPos_OB const &position, Direction *direction, int duration) {
		return mcfunc(OB_ServerboundPlayerActionPacket*, (0x028AEC5C), void*, Action, BlockPos_OB const&, Direction*, int)
		(ptr, action, position, direction, duration);
	}
};

}
	
#endif //__MC_SERVERBOUNDPLAYERACTIONPACKET_H_