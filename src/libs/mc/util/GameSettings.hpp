#pragma once

#include <libs/mc/client/app/CInput.hpp>
#include <libs/mc/world/gamemode/GameModeOptions.hpp>
#include <libs/mc/internal/std/string.hpp>

namespace mc
{

class GameSettings
{
public:
    enum eGameSetting
    {
        SETTING_MUSIC_VOLUME = 0,
        SETTING_SOUND_VOLUME = 1,
        SETTING_GAMMA = 2,
        SETTING_SENSITIVITY_IN_GAME = 4,
        SETTING_SENSITIVITY_IN_MENU = 5,
        SETTING_BOBBING_VIEW = 6,
    };

    enum eDebugSetting
    {
    };

    enum eKey
    {
        KEY_JUMP = 0,
        KEY_USE = 1,
        KEY_ACTION = 2,
        KEY_CYCLE_HELD_ITEM_LEFT = 3,
        KEY_CYCLE_HELD_ITEM_RIGHT = 4,
        KEY_INVENTORY = 5,
        KEY_DROP = 6,
        KEY_SNEAK_DISMOUNT = 7,
        KEY_CRAFTING = 8,
        KEY_CHANGE_CAMERA_MODE = 9,
        KEY_SPRINT = 14,
        KEY_PICK_BLOCK = 15,
    };

    static bool IsKeyDown(eKey key)
    {
        CInput *input = CInput::instance;
        int actionMapping = GetActionMapping(0, key);
        int actionVal = GetActionVal(actionMapping);
        return input->pressedButton & actionVal;
    }

    static int GetGameSettings(int arg1, eGameSetting arg2)
    {
        return ((int(*)(int,eGameSetting))0x02F16B10)(arg1, arg2);
    }
    static int GetActionMapping(int arg1, int arg2)
    {
        return ((int(*)(int,int))0x02F17274)(arg1, arg2);
    }
    static void SetActionMapping(int arg1, int arg2, unsigned char arg3)
    {
        ((void(*)(int,int,unsigned char))0x02F17B38)(arg1, arg2, arg3);
    }
    static void UpdateActionMapping(int arg1, int arg2, bool arg3)
    {
        ((void(*)(int,int,bool))0x02F17B54)(arg1, arg2, arg3);
    }
    static int GetInputButton(unsigned int arg1)
    {
        return ((int(*)(unsigned int))0x02F17F04)(arg1);
    }
    static int GetActionVal(unsigned char arg1)
    {
        return ((int(*)(unsigned char))0x02F17F40)(arg1);
    }
    static void ActionGameSettings(int arg1, eGameSetting arg2)
    {
        ((void(*)(int,eGameSetting))0x02F17FA0)(arg1, arg2);
    }
    static void SetSettingsChanged(int arg1)
    {
        ((void(*)(int))0x02F18C94)(arg1);
    }
    static void SetGameSettings(int arg1, eGameSetting arg2, unsigned char arg3)
    {
        ((void(*)(int,eGameSetting,unsigned char))0x02F18F18)(arg1, arg2, arg3);
    }
    static void GetMinecraftLanguage(int arg1)
    {
        ((void(*)(int))0x02F22C80)(arg1);
    }
    static void GetMinecraftLocale(int arg1)
    {
        ((void(*)(int))0x02F22D80)(arg1);
    }
    static void SetDefaultActionMapping(unsigned char arg1, int arg2, unsigned char arg3)
    {
        ((void(*)(unsigned char,int,unsigned char))0x02F23028)(arg1, arg2, arg3);
    }
    static void SetSecondaryActionMapping(unsigned char arg1, int arg2, unsigned char arg3)
    {
        ((void(*)(unsigned char,int,unsigned char))0x02F23040)(arg1, arg2, arg3);
    }
    static void SetCustomisableControllerMapping(int arg1, GameSettings *arg2)
    {
        ((void(*)(int,GameSettings*))0x02F297E8)(arg1, arg2);
    }
    void updateToLatestVersionFrom(unsigned short arg1, int arg2)
    {
        ((void(*)(GameSettings*,unsigned short,int))0x02F29A18)(this, arg1, arg2);
    }
    static void OldProfileVersionCallback(void *arg1, unsigned char *arg2, unsigned short arg3, int arg4)
    {
        ((void(*)(void*,unsigned char*,unsigned short,int))0x02F29D84)(arg1, arg2, arg3, arg4);
    }
    static void SetDefaultControls(MC_UNDEFINED_TYPE(C4JStorage::PROFILESETTINGS) *arg1, int arg2, bool arg3)
    {
        ((void(*)(MC_UNDEFINED_TYPE(C4JStorage::PROFILESETTINGS)*,int,bool))0x02F2A294)(arg1, arg2, arg3);
    }
    static void SetDefaultGameOptions(MC_UNDEFINED_TYPE(C4JStorage::PROFILESETTINGS) *arg1, int arg2, bool arg3)
    {
        ((void(*)(MC_UNDEFINED_TYPE(C4JStorage::PROFILESETTINGS)*,int,bool))0x02F2A5E0)(arg1, arg2, arg3);
    }
    static void InitGameSettings()
    {
        ((void(*)())0x02F2AB78)();
    }
    static void ClearGameSettingsChangedFlag(int arg1)
    {
        ((void(*)(int))0x02F2BF7C)(arg1);
    }
    static void ApplyGameSettingsChanged(int arg1)
    {
        ((void(*)(int))0x02F2BF94)(arg1);
    }
    static void CheckGameSettingsChanged(bool arg1, int arg2)
    {
        ((void(*)(bool,int))0x02F2F950)(arg1, arg2);
    }
    static void GetInputButton(int arg1, bool arg2, MC_UNDEFINED_TYPE(EControllerActions) arg3)
    {
        ((void(*)(int,bool,MC_UNDEFINED_TYPE(EControllerActions)))0x02F5EFBC)(arg1, arg2, arg3);
    }
    static void SetPlayerCape(int arg1, unsigned int arg2, bool arg3)
    {
        ((void(*)(int,unsigned int,bool))0x02F6FC2C)(arg1, arg2, arg3);
    }
    static void SetPlayerCape(int arg1, mstd::wstring const &arg2)
    {
        ((void(*)(int,mstd::wstring const&))0x02F6FCE4)(arg1, arg2);
    }
    static void GetPlayerCapeName(int arg1)
    {
        ((void(*)(int))0x02F6FD3C)(arg1);
    }
    static bool IsAllowedSkin(int arg1)
    {
        return ((bool(*)(int))0x02F6FD60)(arg1);
    }
    static void GetPlayerCapeId(int arg1)
    {
        ((void(*)(int))0x02F6FFC4)(arg1);
    }
    static void SetPlayerSkin(int arg1, unsigned int arg2, bool arg3)
    {
        ((void(*)(int,unsigned int,bool))0x02F70028)(arg1, arg2, arg3);
    }
    static void SetPlayerSkin(int arg1, mstd::wstring const &arg2)
    {
        ((void(*)(int,mstd::wstring const&))0x02F700FC)(arg1, arg2);
    }
    static void GetPlayerSkinName(int arg1)
    {
        ((void(*)(int))0x02F70154)(arg1);
    }
    static void GetPlayerSkinId(int arg1)
    {
        ((void(*)(int))0x02F70178)(arg1);
    }
    static void SetPlayerFavoriteSkin(int arg1, int arg2, unsigned int arg3)
    {
        ((void(*)(int,int,unsigned int))0x02F701DC)(arg1, arg2, arg3);
    }
    static void GetPlayerFavoriteSkin(int arg1, int arg2)
    {
        ((void(*)(int,int))0x02F70204)(arg1, arg2);
    }
    static void GetPlayerFavoriteSkinsPos(int arg1)
    {
        ((void(*)(int))0x02F70224)(arg1);
    }
    static void GetPlayerFavoriteSkinsPos(int arg1, unsigned int arg2)
    {
        ((void(*)(int,unsigned int))0x02F7023C)(arg1, arg2);
    }
    static void SetPlayerFavoriteSkinsPos(int arg1, int arg2)
    {
        ((void(*)(int,int))0x02F70318)(arg1, arg2);
    }
    static int GetPlayerFavoriteSkinsCount(int arg1)
    {
        return ((int(*)(int))0x02F70338)(arg1);
    }
    static void ValidateFavoriteSkins(int arg1)
    {
        ((void(*)(int))0x02F703EC)(arg1);
    }
    static void HideMashupPackWorld(int arg1, unsigned int arg2)
    {
        ((void(*)(int,unsigned int))0x02F706EC)(arg1, arg2);
    }
    static void SetBattleMiniGameMapSelection(int arg1, unsigned int arg2)
    {
        ((void(*)(int,unsigned int))0x02F70718)(arg1, arg2);
    }
    static void GetBattleMiniGameMapSelection(int arg1)
    {
        ((void(*)(int))0x02F70738)(arg1);
    }
    static void SetGlideMiniGameMapSelection(int arg1, unsigned int arg2)
    {
        ((void(*)(int,unsigned int))0x02F70750)(arg1, arg2);
    }
    static void GetGlideMiniGameMapSelection(int arg1)
    {
        ((void(*)(int))0x02F70770)(arg1);
    }
    static void GetTumbleMiniGameMapSelection()
    {
        ((void(*)())0x02F70788)();
    }
    static void SetMinecraftLanguage(int arg1, unsigned char arg2)
    {
        ((void(*)(int,unsigned char))0x02F707D4)(arg1, arg2);
    }
    static void SetMinecraftLocale(int arg1, unsigned char arg2)
    {
        ((void(*)(int,unsigned char))0x02F707F4)(arg1, arg2);
    }
    static void SetGameSettings(int arg1, eCustomGameModeHostOption arg2, unsigned int arg3)
    {
        ((void(*)(int,eCustomGameModeHostOption,unsigned int))0x02F70814)(arg1, arg2, arg3);
    }
    static void GetGameSettings(eGameSetting arg1)
    {
        ((void(*)(eGameSetting))0x02F70914)(arg1);
    }
    static void GetGameSettingsDebugMask(int arg1, bool arg2)
    {
        ((void(*)(int,bool))0x02F70968)(arg1, arg2);
    }
    static bool IsDebugSettingEnabled(eDebugSetting arg1, int arg2)
    {
        return ((bool(*)(eDebugSetting,int))0x02F70970)(arg1, arg2);
    }
    static void SetGameSettingsDebugMask(int arg1, unsigned int arg2)
    {
        ((void(*)(int,unsigned int))0x02F70978)(arg1, arg2);
    }
    static void GetLoggingMask()
    {
        ((void(*)())0x02F7097C)();
    }
    static void SetSpecialTutorialCompletionFlag(int arg1, int arg2)
    {
        ((void(*)(int,int))0x02F709C4)(arg1, arg2);
    }
    static void SetTutorialCompletionFlag(int arg1, int arg2)
    {
        ((void(*)(int,int))0x02F709F8)(arg1, arg2);
    }
    static void GetTutorialCompletionFlag(int arg1, int arg2)
    {
        ((void(*)(int,int))0x02F70A44)(arg1, arg2);
    }


    //     mcTable["GameSettings"] = gameSettings;
	// 	gameSettings["eGameSettings"] = eGameSettings;
    //     gameSettings["eKey"] = eKey;

	// 	eGameSettings.set("MUSIC_VOLUME", eGameSettings::MUSIC_VOLUME);
    //     eGameSettings.set("SOUND_VOLUME", eGameSettings::SOUND_VOLUME);
    //     eGameSettings.set("GAMMA", eGameSettings::GAMMA);
    //     eGameSettings.set("SENSITIVITY_IN_GAME", eGameSettings::SENSITIVITY_IN_GAME);
    //     eGameSettings.set("SENSITIVITY_IN_MENU", eGameSettings::SENSITIVITY_IN_MENU);
    //     eGameSettings.set("BOBBING_VIEW", eGameSettings::BOBBING_VIEW);
        
    //     eKey.set("JUMP", eKey::JUMP);
    //     eKey.set("USE", eKey::USE);
    //     eKey.set("ACTION", eKey::ACTION);
    //     eKey.set("CYCLE_HELD_ITEM_LEFT", eKey::CYCLE_HELD_ITEM_LEFT);
    //     eKey.set("CYCLE_HELD_ITEM_RIGHT", eKey::CYCLE_HELD_ITEM_RIGHT);
    //     eKey.set("INVENTORY", eKey::INVENTORY);
    //     eKey.set("DROP", eKey::DROP);
    //     eKey.set("SNEAK_DISMOUNT", eKey::SNEAK_DISMOUNT);
    //     eKey.set("CRAFTING", eKey::CRAFTING);
    //     eKey.set("CHANGE_CAMERA_MODE", eKey::CHANGE_CAMERA_MODE);
    //     eKey.set("SPRINT", eKey::SPRINT);
    //     eKey.set("PICK_BLOCK", eKey::PICK_BLOCK);

    //     mcTable.new_usertype<GameSettings>
    //     (
    //         "GameSettings",
    //         "SetGameSettings", &GameSettings::SetGameSettings,
    //         "GetGameSettings", &GameSettings::GetGameSettings,
    //         "GetActionMapping", &GameSettings::GetActionMapping,
    //         "GetInputButton", &GameSettings::GetInputButton,
    //         "GetActionVal", &GameSettings::GetActionVal,
    //         "IsKeyDown", &GameSettings::IsKeyDown,
    //         "eGameSettings", eGameSettings,
    //         "eKey", eKey
    //     );
    // }
};

}