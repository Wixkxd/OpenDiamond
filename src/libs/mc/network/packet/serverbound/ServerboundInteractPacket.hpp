#pragma once
#ifndef __MC_SERVERBOUNDINTERACTPACKET_H_
#define __MC_SERVERBOUNDINTERACTPACKET_H_
#include "../../../network/packet/Packet.hpp"
#include "../../../entity/Entity.hpp"
#include "../../../internal/boost/shared_ptr.hpp"

namespace mc {

enum class EInteractionHand {
    Interact = 0,
	Attack = 1,
	InteractAt = 2
};

static const unsigned int __ct__25ServerboundInteractPacketFv = 0x028AC18C;
static const unsigned int __ct__25ServerboundInteractPacketFQ2_5boost25shared_ptr__tm__8_6Entity = 0x028AC244;
static const unsigned int __ct__25ServerboundInteractPacketFQ2_5boost25shared_ptr__tm__8_6EntityQ2_15InteractionHand16EInteractionHand = 0x028AC354;
static const unsigned int __ct__25ServerboundInteractPacketFQ2_5boost25shared_ptr__tm__8_6EntityQ2_15InteractionHand16EInteractionHandP4Vec3 = 0x028AC46C;

class alignas(4) ServerboundInteractPacket : public Packet {
	public:
	
	unsigned int field_0x10;
	unsigned int field_0x14;
	unsigned int targetEntityID;
	EInteractionHand interactionHand;
	unsigned int field_0x20;
	unsigned int field_0x24;

	ServerboundInteractPacket()
	{
		__ct(this);
	}

	ServerboundInteractPacket(Entity *target)
	{
		if(!target) __ct(this);
		else __ct(this, target);
	}

	ServerboundInteractPacket(Entity *target, EInteractionHand interactionHand)
	{
		if(!target) __ct(this);
		else __ct(this, target, interactionHand);
	}

	ServerboundInteractPacket(Entity *target, EInteractionHand interactionHand, Vec3 *pos)
	{
		if(!target) __ct(this);
		else __ct(this, target, interactionHand, pos);
	}

	~ServerboundInteractPacket()
	{
		__dt(this);
	}
	
	static inline ServerboundInteractPacket *__ct(void* ptr) {
		return mcfunc(ServerboundInteractPacket*, __ct__25ServerboundInteractPacketFv, void*)
		(ptr);
	}
	
	static inline ServerboundInteractPacket *__ct(void* ptr, mc_boost::shared_ptr<Entity> target) {
		return mcfunc(ServerboundInteractPacket*, __ct__25ServerboundInteractPacketFQ2_5boost25shared_ptr__tm__8_6Entity, void*, mc_boost::shared_ptr<Entity>)
		(ptr, target);
	}
	
	static inline ServerboundInteractPacket *__ct(void* ptr, mc_boost::shared_ptr<Entity> target, EInteractionHand interactionHand) {
		return mcfunc(ServerboundInteractPacket*, __ct__25ServerboundInteractPacketFQ2_5boost25shared_ptr__tm__8_6EntityQ2_15InteractionHand16EInteractionHand, void*, mc_boost::shared_ptr<Entity>, EInteractionHand)
		(ptr, target, interactionHand);
	}
	
	static inline ServerboundInteractPacket *__ct(void* ptr, mc_boost::shared_ptr<Entity> target, EInteractionHand interactionHand, Vec3 *pos) {
		return mcfunc(ServerboundInteractPacket*, __ct__25ServerboundInteractPacketFQ2_5boost25shared_ptr__tm__8_6EntityQ2_15InteractionHand16EInteractionHandP4Vec3, void*, mc_boost::shared_ptr<Entity>, EInteractionHand, Vec3*)
		(ptr, target, interactionHand, pos);
	}

	static inline void __dt(void* ptr, bool disposing = false) {
		return mcfunc(void, 0x028ac5a8, void*, bool)(ptr, disposing);
	}

};



class alignas(4) OB_ServerboundInteractPacket : public OB_Packet {
	public:
	enum class Action {
		Interact = 0,
		Attack = 1,
		InteractAt = 2
	};
	
	unsigned int field_0x10;
	unsigned int field_0x14;
	unsigned int field_0x18;
	Action action;
	unsigned int field_0x20;
	unsigned int field_0x24;
	
	static inline OB_ServerboundInteractPacket *__ct(void* ptr) {
		return ((OB_ServerboundInteractPacket*(*)(void*))(0x028AC18C))(ptr);
	}
	
	static inline OB_ServerboundInteractPacket *__ct(void* ptr, mc_boost::shared_ptr<Entity> target) {
		return ((OB_ServerboundInteractPacket*(*)(void*,mc_boost::shared_ptr<Entity>))(0x028AC244))(ptr,target);
	}
	
	static inline OB_ServerboundInteractPacket *__ct(void* ptr, mc_boost::shared_ptr<Entity> target, EInteractionHand hand) {
		return ((OB_ServerboundInteractPacket*(*)(void*,mc_boost::shared_ptr<Entity>,EInteractionHand))(0x028AC354))(ptr,target,hand);
	}
	
	static inline OB_ServerboundInteractPacket *__ct(void* ptr, mc_boost::shared_ptr<Entity> target, EInteractionHand hand, Vec3 *pos) {
		return ((OB_ServerboundInteractPacket*(*)(void*,mc_boost::shared_ptr<Entity>,EInteractionHand,Vec3*))(0x028AC46C))(ptr,target,hand,pos);
	}
};

}
	
#endif //__MC_SERVERBOUNDINTERACTPACKET_H_