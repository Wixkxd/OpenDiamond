#pragma once
#ifndef __MC_HIERARCHICALELEMENTSTORAGE_H_
#define __MC_HIERARCHICALELEMENTSTORAGE_H_

#include <cstdint>

#include "../../internal/ghs/VTable.hpp"
#include "../../client/Minecraft.hpp"

namespace mc {
	
class HierarchicalElementStorage;

class HierarchicalElementStorageVTable_PART {
	
};

class HierarchicalElementStorageVTable : public mc_ghs::VTable, public HierarchicalElementStorageVTable_PART {
	
};

static const unsigned int get__26HierarchicalElementStorageFUiN21Pb = 0x024AB328;
static const unsigned int set__26HierarchicalElementStorageFUiN21Us = 0x024AE524;

class alignas(4) HierarchicalElementStorage {
    public:
	
	unsigned int field_0x0;
	unsigned int field_0x4;
	unsigned int field_0x8;
	unsigned int field_0xC;
	unsigned int field_0x10;
	unsigned int field_0x14;
	unsigned int field_0x18;
	unsigned int field_0x1C;
	unsigned int field_0x20;
	unsigned int field_0x24;
	unsigned int field_0x28;
	unsigned int field_0x2C;
	unsigned int field_0x30;
	int allocatedBytes;
	mc_ghs::VTable *vtable;
	
	template<typename T>
	inline T *getVtbl() {
		return (T*)this->vtable;
	}
	
	inline uint16_t get(unsigned int x, unsigned int y, unsigned int z, bool *result) {
		return mcfunc(uint16_t, get__26HierarchicalElementStorageFUiN21Pb,
			HierarchicalElementStorage *, unsigned int, unsigned int, unsigned int, bool)
			(this, x, y, z, result);
	}
	
	inline void set(unsigned int x, unsigned int y, unsigned int z, uint16_t element) {
		mcfunc(void, set__26HierarchicalElementStorageFUiN21Us,
			HierarchicalElementStorage*, int, int, int, int16_t)
			(this, x, y, z, element);
	}
};
MC_CHECK_SIZE(HierarchicalElementStorage, 0x3C);

}
	
#endif //__MC_HIERARCHICALELEMENTSTORAGE_H_