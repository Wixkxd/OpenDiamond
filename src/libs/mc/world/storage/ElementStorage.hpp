#pragma once
#ifndef __MC_ELEMENTSTORAGE_H_
#define __MC_ELEMENTSTORAGE_H_

#include "../../internal/ghs/VTable.hpp"
#include "../../world/storage/HierarchicalElementStorage.hpp"

namespace mc {

class ElementStorage;

class ElementStorageVTable_PART {
	public:
	MC_VFUNC(ElementStorage, void, __dt__Fv, bool);
};

class ElementStorageVTable : public mc_ghs::VTable, public ElementStorageVTable_PART {
	
};

static const unsigned int __CPR75__CreateNewThreadStorage__14ElementStorageSFQ2_J24J12eHESThreadId = 0x0229CFFC;
static const unsigned int ReleaseThreadStorage__14ElementStorageSFv = 0x0229D1B4;

class alignas(4) ElementStorage : public HierarchicalElementStorage {
    public:
	
	enum eHESThreadId {
		SERVER_THREAD = 1,
		SERVER_POST_UPDATE = 2,
		SERVER_LEVEL_UPDATE = 7,
		NETWORK_GAME = 8,
		MAIN_THREAD = 10,
		RENDER_UPDATE = 11,
		GAME_MODE_TRANSITION = 16,
		REMOTE_SAVE = 17,
		CLIENT_CHUNK_STORAGE = 18,

		BLOCK_PACKET_API = CLIENT_CHUNK_STORAGE,
		SERVER_BLOCK_API = SERVER_POST_UPDATE,
		BACKGROUND_WORKER = CLIENT_CHUNK_STORAGE
	};
	
	unsigned int lastFrame;
	int critIndex;
	
	INLINE_CLASS_FUNC
	void __dt(bool disposing) {
		getVtbl<ElementStorageVTable>()->__dt__Fv(this, disposing);
	}
	
	INLINE_CLASS_FUNC
	static void CreateNewThreadStorage(eHESThreadId id) {
		mcfunc(void, __CPR75__CreateNewThreadStorage__14ElementStorageSFQ2_J24J12eHESThreadId,
			eHESThreadId)
			(id);
	}
	
	INLINE_CLASS_FUNC
	static void ReleaseThreadStorage() {
		mcfunc(void, ReleaseThreadStorage__14ElementStorageSFv)
			();
	}
};
MC_CHECK_SIZE(ElementStorage, 0x44);

}
	
#endif //__MC_ELEMENTSTORAGE_H_
