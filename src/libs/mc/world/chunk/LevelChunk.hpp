#pragma once
#ifndef __MC_LEVELCHUNK_H_
#define __MC_LEVELCHUNK_H_

#include "../../internal/ghs/VTable.hpp"

namespace mc {

class ElementStorage;
class LevelChunk;
class BlockStateImpl;
class BlockPos;
class BlockState;

class LevelChunkVTable_PART {
	
};

class LevelChunkVTable : public mc_ghs::VTable, public LevelChunkVTable_PART {
	
};

static const unsigned int getExtraBlockState__10LevelChunkFRC8BlockPos = 0x02596AA0;
static const unsigned int getBlockState__10LevelChunkFRC8BlockPos = 0x02596A84;
static const unsigned int CreateNewThreadStorage__10LevelChunkSFv = 0x025A1AD0;
static const unsigned int ReleaseThreadStorage__10LevelChunkSFv = 0x025A1B8C;

class alignas(4) LevelChunk {
    public:
	
	unsigned int field_0x0;
	unsigned int field_0x4;
	unsigned int field_0x8;
	ElementStorage *storage;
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
	unsigned int field_0x58;
	unsigned int field_0x5C;
	unsigned int field_0x60;
	unsigned int field_0x64;
	unsigned int field_0x68;
	unsigned int field_0x6C;
	unsigned int field_0x70;
	unsigned int field_0x74;
	unsigned int field_0x78;
	unsigned int field_0x7C;
	unsigned int field_0x80;
	unsigned int field_0x84;
	unsigned int field_0x88;
	unsigned int field_0x8C;
	unsigned int field_0x90;
	unsigned int field_0x94;
	unsigned int field_0x98;
	unsigned int field_0x9C;
	unsigned int field_0xA0;
	unsigned int field_0xA4;
	unsigned int field_0xA8;
	unsigned int field_0xAC;
	unsigned int field_0xB0;
	unsigned int field_0xB4;
	unsigned int field_0xB8;
	unsigned int field_0xBC;
	unsigned int field_0xC0;
	unsigned int field_0xC4;
	unsigned int field_0xC8;
	unsigned int field_0xCC;
	unsigned int field_0xD0;
	unsigned int field_0xD4;
	unsigned int field_0xD8;
	unsigned int field_0xDC;
	unsigned int field_0xE0;
	unsigned int field_0xE4;
	unsigned int field_0xE8;
	unsigned int field_0xEC;
	unsigned int field_0xF0;
	unsigned int field_0xF4;
	unsigned int field_0xF8;
	unsigned int field_0xFC;
	unsigned int field_0x100;
	unsigned int field_0x104;
	unsigned int field_0x108;
	unsigned int field_0x10C;
	unsigned int field_0x110;
	unsigned int field_0x114;
	unsigned int field_0x118;
	unsigned int field_0x11C;
	unsigned int field_0x120;
	unsigned int field_0x124;
	unsigned int field_0x128;
	unsigned int field_0x12C;
	unsigned int field_0x130;
	unsigned int field_0x134;
	unsigned int field_0x138;
	unsigned int field_0x13C;
	unsigned int field_0x140;
	unsigned int field_0x144;
	unsigned int field_0x148;
	unsigned int field_0x14C;
	unsigned int field_0x150;
	unsigned int field_0x154;
	unsigned int field_0x158;
	unsigned int field_0x15C;
	unsigned int field_0x160;
	unsigned int field_0x164;
	unsigned int field_0x168;
	unsigned int field_0x16C;
	unsigned int field_0x170;
	unsigned int field_0x174;
	unsigned int field_0x178;
	unsigned int field_0x17C;
	unsigned int field_0x180;
	unsigned int field_0x184;
	unsigned int field_0x188;
	unsigned int field_0x18C;
	unsigned int field_0x190;
	unsigned int field_0x194;
	unsigned int field_0x198;
	unsigned int lightStorage;
	unsigned int field_0x1A0;
	unsigned int lightStorage2;
	unsigned int field_0x1A8;
	unsigned int field_0x1AC;
	unsigned int field_0x1B0;
	unsigned int field_0x1B4;
	int chunkPosX;
	int chunkPosY;
	unsigned int field_0x1C0;
	unsigned int field_0x1C4;
	unsigned int field_0x1C8;
	unsigned int field_0x1CC;
	unsigned int field_0x1D0;
	unsigned int field_0x1D4;
	unsigned int field_0x1D8;
	unsigned int field_0x1DC;
	unsigned int field_0x1E0;
	unsigned int field_0x1E4;
	unsigned int field_0x1E8;
	unsigned int field_0x1EC;
	unsigned int field_0x1F0;
	unsigned int field_0x1F4;
	unsigned int field_0x1F8;
	unsigned int field_0x1FC;
	unsigned int field_0x200;
	unsigned int field_0x204;
	unsigned int field_0x208;
	unsigned int field_0x20C;
	unsigned int field_0x210;
	unsigned int field_0x214;
	unsigned int field_0x218;
	unsigned int field_0x21C;
	unsigned int field_0x220;
	unsigned int field_0x224;
	unsigned int field_0x228;
	unsigned int field_0x22C;
	unsigned int field_0x230;
	unsigned int field_0x234;
	unsigned int field_0x238;
	unsigned int field_0x23C;
	unsigned int field_0x240;
	mc_ghs::VTable *vtable;
	
	inline void setBlock(BlockPos const &pos, BlockState const *block) {
		mcfunc(void, 0x02596F88,
			LevelChunk*, BlockPos const&, BlockState const*)
			(this, pos, block);
	}
	
	inline void setBrightness(void* unk0, BlockPos const &pos, int level) {
		mcfunc(void, 0x02598E1C,
			LevelChunk*, void*, BlockPos const&, int)
			(this, unk0, pos, level);
	}
	
	inline BlockStateImpl *getBlockState(BlockPos const &pos) {
		return mcfunc(BlockStateImpl*, getBlockState__10LevelChunkFRC8BlockPos,
			LevelChunk*, BlockPos const&)
			(this, pos);
	}
	
	inline BlockStateImpl*getExtraBlockState(BlockPos const &pos) {
		return mcfunc(BlockStateImpl*, getExtraBlockState__10LevelChunkFRC8BlockPos,
			LevelChunk*, BlockPos const&)
			(this, pos);
	}
	
	template<typename T>
	inline T *getVtbl() {
		return (T*)this->vtable;
	}
	
	inline static void CreateNewThreadStorage() {
		mcfunc(void, CreateNewThreadStorage__10LevelChunkSFv)
			();
	}
	
	inline static void ReleaseThreadStorage() {
		mcfunc(void, ReleaseThreadStorage__10LevelChunkSFv)
			();
	}
};
//MC_CLASS_SASSERT(LevelChunk, 0x50);

}
	
#endif //__MC_LEVELCHUNK_H_