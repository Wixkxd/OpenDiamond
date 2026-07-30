#pragma once
#ifndef __MC_IUICONTROLLER_H_
#define __MC_IUICONTROLLER_H_

#include "../../internal/ghs/VTable.hpp"

namespace mc {

class IUIController;

class IUIControllerVTable : public mc_ghs::VTable {
	
};

class IUIController {
	public:
	IUIControllerVTable *vtable;
};

}
	
#endif //__MC_IUICONTROLLER_H_