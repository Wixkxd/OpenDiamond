#pragma once
#ifndef __MC_CONSOLEUICONTROLLER_H_
#define __MC_CONSOLEUICONTROLLER_H_

#include <utils/InstanceAddress.h>

#include "../../internal/common.h"
#include "../../client/sound/SoundEvent.hpp"
#include "../../client/ui/IUIController.hpp"

namespace mc {

class Gui;

static const unsigned int PlayUISFX__19ConsoleUIControllerFPC10SoundEvent = 0x02DA7918;
static const unsigned int ShowSavingMessage__19ConsoleUIControllerFUiQ2_10C4JStorage14ESavingMessage = 0x02DA90E0;
static const unsigned int instance__19ConsoleUIController = 0x109F95E0_IA;
static const unsigned int SetAchievementUnlocked__19ConsoleUIControllerFiN3 = 0x02DAAD4C;


class ConsoleUIController : public IUIController {
	public:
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
	Gui *gui;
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
	
    static INLINE_CLASS_FUNC
	ConsoleUIController *GetUIController() {
        return (ConsoleUIController*)0x109f95e0_IA;
    }
	
	INLINE_CLASS_FUNC
	void PlayUISFX(SoundEvent const *event) {
		mcfunc(void, PlayUISFX__19ConsoleUIControllerFPC10SoundEvent,
			ConsoleUIController*, SoundEvent const *)
			(this, event);
	}
	
	INLINE_CLASS_FUNC
	void ShowSavingMessage(SoundEvent const *event) {
		mcfunc(void, PlayUISFX__19ConsoleUIControllerFPC10SoundEvent,
			ConsoleUIController*, SoundEvent const *)
			(this, event);
	}

	INLINE_CLASS_FUNC
    void SetAchievementUnlocked(int unk_i0, int id, int unk_i2, int unk_i3) {
		mcfunc(void, SetAchievementUnlocked__19ConsoleUIControllerFiN3,
			ConsoleUIController*, int, int, int, int)
			(this, unk_i0, id, unk_i2, unk_i3);
    }
	
	static ConsoleUIController instance;
};
//ConsoleUIController *const ConsoleUIController::instance = (ConsoleUIController*)instance__19ConsoleUIController;
extern mc::ConsoleUIController ui_controller_main;

}


#endif //__MC_CLIENT_UI_CONSOLEUICONTROLLER_H_