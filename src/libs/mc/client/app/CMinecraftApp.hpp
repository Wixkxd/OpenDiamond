#pragma once

#include <utils/InstanceAddress.h>
#include <libs/mc/internal/std/string.hpp>
#include <libs/mc/util/eGameHostOption.hpp>

namespace mc
{

class CMinecraftApp
{
public:
    class _TipData
    {
        _TipData()
        {
            ((int(*)(_TipData*))0x02F519AC)(this);
        }
        int getNextTip()
        {
            return ((int(*)(_TipData*))0x02F5ED38)(this);
        }
    };

    class PngTagData
    {
        PngTagData()
        {
            ((int(*)(PngTagData*))0x02F51BCC)(this);
        }
    };

    unsigned int unk_0, unk_4, unk_8, unk_C;
    unsigned int unk_10, unk_14, unk_18, unk_1C;
    unsigned int unk_20, unk_24, unk_28, unk_2C;
    unsigned int unk_30, unk_34, unk_38, unk_3C;
    unsigned int unk_40, unk_44, unk_48, unk_4C;
    unsigned int unk_50, unk_54, unk_58, unk_5C;
    unsigned int unk_60, unk_64, unk_68, unk_6C;
    unsigned int unk_70, unk_74, unk_78, unk_7C;
    unsigned int unk_80, unk_84, unk_88, unk_8C;
    unsigned int unk_90, unk_94, unk_98, unk_9C;
    unsigned int unk_A0, unk_A4, unk_A8, unk_AC;
    unsigned int unk_B0, unk_B4, unk_B8, unk_BC;
    unsigned int unk_C0, unk_C4, unk_C8, unk_CC;
    unsigned int unk_D0, unk_D4, unk_D8, unk_DC;
    unsigned int unk_E0, unk_E4, unk_E8, unk_EC;
    unsigned int unk_F0, unk_F4, unk_F8, unk_FC;
    unsigned int unk_100, unk_104, unk_108, unk_10C;
    unsigned int unk_110, unk_114, unk_118, unk_11C;
    unsigned int unk_120, unk_124, unk_128, unk_12C;
    unsigned int unk_130, unk_134, unk_138, unk_13C;
    unsigned int unk_140, unk_144, unk_148, unk_14C;
    unsigned int unk_150, unk_154, unk_158, unk_15C;
    unsigned int unk_160, unk_164, unk_168, unk_16C;
    unsigned int unk_170, unk_174, unk_178, unk_17C;
    unsigned int unk_180, unk_184, unk_188, unk_18C;
    unsigned int unk_190, unk_194, unk_198, unk_19C;
    unsigned int unk_1A0, unk_1A4, unk_1A8, unk_1AC;
    unsigned int unk_1B0, unk_1B4, unk_1B8, unk_1BC;
    unsigned int unk_1C0, unk_1C4, unk_1C8, unk_1CC;
    unsigned int unk_1D0, unk_1D4, unk_1D8, unk_1DC;
    unsigned int unk_1E0, unk_1E4, unk_1E8, unk_1EC;
    unsigned int unk_1F0, unk_1F4, unk_1F8, unk_1FC;
    unsigned int unk_200, unk_204, unk_208, unk_20C;
    unsigned int unk_210, unk_214, unk_218, unk_21C;
    unsigned int unk_220, unk_224, unk_228, unk_22C;
    unsigned int unk_230, unk_234, unk_238, unk_23C;
    unsigned int unk_240, unk_244, unk_248, unk_24C;
    unsigned int unk_250, unk_254, unk_258, unk_25C;
    unsigned int unk_260, unk_264, unk_268, unk_26C;
    unsigned int unk_270, unk_274, unk_278, unk_27C;
    unsigned int unk_280, unk_284, unk_288, unk_28C;
    unsigned int unk_290, unk_294, unk_298, unk_29C;
    unsigned int unk_2A0, unk_2A4, unk_2A8, unk_2AC;
    unsigned int unk_2B0, unk_2B4, unk_2B8, unk_2BC;
    unsigned int unk_2C0, unk_2C4, unk_2C8, unk_2CC;
    unsigned int unk_2D0, unk_2D4, unk_2D8, unk_2DC;
    unsigned int unk_2E0, unk_2E4, unk_2E8, unk_2EC;
    unsigned int unk_2F0, unk_2F4, unk_2F8, unk_2FC;
    unsigned int unk_300, unk_304, unk_308, unk_30C;
    unsigned int unk_310, unk_314, unk_318, unk_31C;
    unsigned int unk_320, unk_324, unk_328, unk_32C;
    unsigned int unk_330, unk_334, unk_338, unk_33C;
    unsigned int unk_340, unk_344, unk_348, unk_34C;
    unsigned int unk_350, unk_354, unk_358, unk_35C;
    unsigned int unk_360, unk_364, unk_368, unk_36C;
    unsigned int unk_370, unk_374, unk_378, unk_37C;
    unsigned int unk_380, unk_384, unk_388, unk_38C;
    unsigned int unk_390, unk_394, unk_398, unk_39C;
    unsigned int unk_3A0, unk_3A4, unk_3A8, unk_3AC;
    unsigned int unk_3B0, unk_3B4, unk_3B8, unk_3BC;
    unsigned int unk_3C0, unk_3C4, unk_3C8, unk_3CC;
    unsigned int unk_3D0, unk_3D4, unk_3D8, unk_3DC;
    unsigned int unk_3E0, unk_3E4, unk_3E8, unk_3EC;
    unsigned int unk_3F0, unk_3F4, unk_3F8, unk_3FC;
    unsigned int unk_400, unk_404, unk_408, unk_40C;
    unsigned int unk_410, unk_414, unk_418, unk_41C;
    unsigned int unk_420, unk_424, unk_428, unk_42C;
    unsigned int unk_430, unk_434, unk_438, unk_43C;
    unsigned int unk_440, unk_444, unk_448, unk_44C;
    unsigned int unk_450, unk_454, unk_458, unk_45C;
    unsigned int unk_460, unk_464, unk_468, unk_46C;
    unsigned int unk_470, unk_474, unk_478, unk_47C;
    unsigned int unk_480, unk_484, unk_488, unk_48C;
    unsigned int unk_490, unk_494, unk_498, unk_49C;
    unsigned int unk_4A0, unk_4A4, unk_4A8, unk_4AC;
    unsigned int unk_4B0, unk_4B4, unk_4B8, unk_4BC;
    unsigned int unk_4C0, unk_4C4, unk_4C8, unk_4CC;
    unsigned int unk_4D0, unk_4D4, unk_4D8, unk_4DC;
    unsigned int unk_4E0, unk_4E4, unk_4E8, unk_4EC;
    unsigned int unk_4F0, unk_4F4, unk_4F8, unk_4FC;
    unsigned int unk_500, unk_504, unk_508, unk_50C;
    unsigned int unk_510, unk_514, unk_518, unk_51C;
    unsigned int unk_520, unk_524, unk_528, unk_52C;
    unsigned int unk_530, unk_534, unk_538, unk_53C;
    unsigned int unk_540, unk_544, unk_548, unk_54C;
    unsigned int unk_550, unk_554, unk_558, unk_55C;
    unsigned int unk_560, unk_564, unk_568, unk_56C;
    unsigned int unk_570, unk_574, unk_578, unk_57C;
    unsigned int unk_580, unk_584, unk_588, unk_58C;
    unsigned int unk_590, unk_594, unk_598, unk_59C;
    unsigned int unk_5A0, unk_5A4, unk_5A8, unk_5AC;
    unsigned int unk_5B0, unk_5B4, unk_5B8, unk_5BC;
    unsigned int unk_5C0, unk_5C4, unk_5C8, unk_5CC;
    unsigned int unk_5D0, unk_5D4, unk_5D8, unk_5DC;
    unsigned int unk_5E0, unk_5E4, unk_5E8, unk_5EC;
    unsigned int unk_5F0, unk_5F4, unk_5F8, unk_5FC;
    unsigned int unk_600, unk_604, unk_608, unk_60C;
    unsigned int unk_610, unk_614, unk_618, unk_61C;
    unsigned int unk_620, unk_624, unk_628, unk_62C;
    unsigned int unk_630, unk_634, unk_638, unk_63C;
    unsigned int unk_640, unk_644, unk_648, unk_64C;
    unsigned int unk_650, unk_654, unk_658, unk_65C;
    unsigned int unk_660, unk_664, unk_668, unk_66C;
    unsigned int unk_670, unk_674, unk_678, unk_67C;
    unsigned int unk_680, unk_684, unk_688, unk_68C;
    unsigned int unk_690, unk_694, unk_698, unk_69C;
    unsigned int unk_6A0, unk_6A4, unk_6A8, unk_6AC;
    unsigned int unk_6B0, unk_6B4, unk_6B8;

    static CMinecraftApp *getInstance()
    {
        return (CMinecraftApp*)0x10A2AFC0_IA;
    }

    static CMinecraftApp *__ct(CMinecraftApp *ptr)
    {
        return ((CMinecraftApp*(*)(CMinecraftApp*))0x02F56EE4)(ptr);
    }
    void __dt(bool disposing = true)
    {
        ((void(*)(CMinecraftApp*,bool))0x02F5817C)(this, disposing);
    }

    int GetPlayerColour(unsigned char smallId)
    {
        return ((int(*)(CMinecraftApp*,unsigned char))0x02F67394)(this,smallId);
    }

    void SetGameHostOption(unsigned int &arg1, eGameHostOption arg2, unsigned int arg3)
    {
        ((void(*)(CMinecraftApp*,unsigned int&,eGameHostOption,unsigned int))0x02F17290)(this, arg1, arg2, arg3);
    }
    void SetGameHostOption(eGameHostOption arg1, unsigned int arg2)
    {
        ((void(*)(CMinecraftApp*,eGameHostOption,unsigned int))0x02F17714)(this, arg1, arg2);
    }
    bool GetGameHostOption(unsigned int arg1, eGameHostOption arg2)
    {
        return ((bool(*)(CMinecraftApp*,unsigned int,eGameHostOption))0x02F17748)(this, arg1, arg2);
    }
    bool GetGameHostOption(eGameHostOption arg1)
    {
        return ((bool(*)(CMinecraftApp*,eGameHostOption))0x02F17B20)(this, arg1);
    }
    int GetOptionsCallbackStatus(int arg0)
    {
        return ((int(*)(CMinecraftApp*,int))0x02F250BC)(this,arg0);
    }
    int UpdateTime()
    {
        return ((int(*)(CMinecraftApp*))0x02F2535C)(this);
    }
    int GetLocalPlayerCount()
    {
        return ((int(*)(CMinecraftApp*))0x02F2591C)(this);
    }
    int loadMediaArchive()
    {
        return ((int(*)(CMinecraftApp*))0x02F26C90)(this);
    }
    int InitTime()
    {
        return ((int(*)(CMinecraftApp*))0x02F27DBC)(this);
    }
    int SetBanListCheck(int arg0,bool arg1)
    {
        return ((int(*)(CMinecraftApp*,int,bool))0x02F28A3C)(this,arg0,arg1);
    }
    int InvalidateBannedList(int arg0)
    {
        return ((int(*)(CMinecraftApp*,int))0x02F28A48)(this,arg0);
    }
    int ClearAndResetDLCDownloadQueue()
    {
        return ((int(*)(CMinecraftApp*))0x02F28AFC)(this);
    }
    int ClearDLCInstalled()
    {
        return ((int(*)(CMinecraftApp*))0x02F28B98)(this);
    }
    int GetLiveLinkRequired()
    {
        return ((int(*)(CMinecraftApp*))0x02F28BA4)(this);
    }
    int EnterSaveNotificationSection()
    {
        return ((int(*)(CMinecraftApp*))0x02F29E60)(this);
    }
    int LeaveSaveNotificationSection()
    {
        return ((int(*)(CMinecraftApp*))0x02F29F9C)(this);
    }
    int GetGameStarted()
    {
        return ((int(*)(CMinecraftApp*))0x02F2A28C)(this);
    }
    int SetDefaultHostOptions()
    {
        return ((int(*)(CMinecraftApp*))0x02F2ACF8)(this);
    }
    int InitGameSettings()
    {
        return ((int(*)(CMinecraftApp*))0x02F2AE00)(this);
    }
    int InitialiseTips()
    {
        return ((int(*)(CMinecraftApp*))0x02F2B138)(this);
    }
    int SetAppPaused(bool arg0)
    {
        return ((int(*)(CMinecraftApp*,bool))0x02F2BF6C)(this,arg0);
    }
    int GetReallyChangingSessionType()
    {
        return ((int(*)(CMinecraftApp*))0x02F2BF74)(this);
    }
    int GetGlobalXuiAction()
    {
        return ((int(*)(CMinecraftApp*))0x02F2C2B8)(this);
    }
    int GetTMSAction(int arg0)
    {
        return ((int(*)(CMinecraftApp*,int))0x02F2C2C0)(this,arg0);
    }
    int GetChangingSessionType()
    {
        return ((int(*)(CMinecraftApp*))0x02F2C598)(this);
    }
    int SetAutosaveTimerTime()
    {
        return ((int(*)(CMinecraftApp*))0x02F2C67C)(this);
    }
    int SetGameStarted(bool arg0)
    {
        return ((int(*)(CMinecraftApp*,bool))0x02F2C70C)(this,arg0);
    }
    int GetXuiServerAction(int arg0)
    {
        return ((int(*)(CMinecraftApp*,int))0x02F2C71C)(this,arg0);
    }
    int SetChangingSessionType(bool arg0)
    {
        return ((int(*)(CMinecraftApp*,bool))0x02F2CA6C)(this,arg0);
    }
    int GetDisconnectReason()
    {
        return ((int(*)(CMinecraftApp*))0x02F2CA74)(this);
    }
    int SetReallyChangingSessionType(bool arg0)
    {
        return ((int(*)(CMinecraftApp*,bool))0x02F2CAEC)(this,arg0);
    }
    int GetXuiAction(int arg0)
    {
        return ((int(*)(CMinecraftApp*,int))0x02F2FA4C)(this,arg0);
    }
    int HandleXuiActions()
    {
        return ((int(*)(CMinecraftApp*))0x02F32040)(this);
    }
    int IsAppPaused()
    {
        return ((int(*)(CMinecraftApp*))0x02F36EEC)(this);
    }
    int UpdateTrialPausedTimer()
    {
        return ((int(*)(CMinecraftApp*))0x02F36EF4)(this);
    }
    int setLevelGenerationOptions(void* arg0)
    {
        return ((int(*)(CMinecraftApp*,void*))0x02F49254)(this,arg0);
    }
    int DLCInstallProcessCompleted()
    {
        return ((int(*)(CMinecraftApp*))0x02F4A5D0)(this);
    }
    int HandleDLC(void* arg0)
    {
        return ((int(*)(CMinecraftApp*,void*))0x02F4D530)(this,arg0);
    }
    int MountNextDLC(int arg0)
    {
        return ((int(*)(CMinecraftApp*,int))0x02F4E18C)(this,arg0);
    }
    int StartInstallDLCProcess(int arg0)
    {
        return ((int(*)(CMinecraftApp*,int))0x02F4E2C0)(this,arg0);
    }
    int getLevelGenerators()
    {
        return ((int(*)(CMinecraftApp*))0x02F4EEA4)(this);
    }
    int ClearTerrainFeaturePosition()
    {
        return ((int(*)(CMinecraftApp*))0x02F4EEB8)(this);
    }
    int LocaleAndLanguageInit()
    {
        return ((int(*)(CMinecraftApp*))0x02F5243C)(this);
    }
    int HandleButtonPresses()
    {
        return ((int(*)(CMinecraftApp*))0x02F583D8)(this);
    }
    int IsConsoleChatCensored()
    {
        return ((int(*)(CMinecraftApp*))0x02F5B52C)(this);
    }
    int StartReloadingTexturePack()
    {
        return ((int(*)(CMinecraftApp*))0x02F5BAF8)(this);
    }
    int GetXuiServerActionParam(int arg0)
    {
        return ((int(*)(CMinecraftApp*,int))0x02F5BB8C)(this,arg0);
    }
    int GetLoadSavesFromFolderEnabled()
    {
        return ((int(*)(CMinecraftApp*))0x02F5BBA4)(this);
    }
    int GetOpacityTimer(int arg0)
    {
        return ((int(*)(CMinecraftApp*,int))0x02F5BBAC)(this,arg0);
    }
    int SetOpacityTimer(int arg0)
    {
        return ((int(*)(CMinecraftApp*,int))0x02F5BBBC)(this,arg0);
    }
    int TickOpacityTimer(int arg0)
    {
        return ((int(*)(CMinecraftApp*,int))0x02F5BBD0)(this,arg0);
    }
    int IsLocalMultiplayerAvailable()
    {
        return ((int(*)(CMinecraftApp*))0x02F5BBF0)(this);
    }
    int SetLiveLinkRequired(bool arg0)
    {
        return ((int(*)(CMinecraftApp*,bool))0x02F5C7CC)(this,arg0);
    }
    int GetDebugRootPath()
    {
        return ((int(*)(CMinecraftApp*))0x02F5C7D4)(this);
    }
    int DebugSettingsOn()
    {
        return ((int(*)(CMinecraftApp*))0x02F5C86C)(this);
    }
    int DebugArtToolsOn()
    {
        return ((int(*)(CMinecraftApp*))0x02F5C874)(this);
    }
    int DebugDevToolsOn()
    {
        return ((int(*)(CMinecraftApp*))0x02F5C87C)(this);
    }
    int DebugUIFocussed()
    {
        return ((int(*)(CMinecraftApp*))0x02F5C884)(this);
    }
    int SetDebugUIFocussed(bool arg0)
    {
        return ((int(*)(CMinecraftApp*,bool))0x02F5C88C)(this,arg0);
    }
    int SetDebugSequence(void* arg0)
    {
        return ((int(*)(CMinecraftApp*,void*))0x02F5C91C)(this,arg0);
    }
    int DLCInstallPending()
    {
        return ((int(*)(CMinecraftApp*))0x02F5C940)(this);
    }
    int SetNewDLCAvailable(bool arg0)
    {
        return ((int(*)(CMinecraftApp*,bool))0x02F5C948)(this,arg0);
    }
    int StoreLaunchData()
    {
        return ((int(*)(CMinecraftApp*))0x02F5C9FC)(this);
    }
    int ExitGame()
    {
        return ((int(*)(CMinecraftApp*))0x02F5CA00)(this);
    }
    int GetTPD(int arg0,unsigned char* arg1,unsigned int* arg2)
    {
        return ((int(*)(CMinecraftApp*,int,unsigned char*,unsigned int*))0x02F5E268)(this,arg0,arg1,arg2);
    }
    int DefaultCapeExists()
    {
        return ((int(*)(CMinecraftApp*))0x02F5E308)(this);
    }
    int SetUniqueMapName(void* arg0)
    {
        return ((int(*)(CMinecraftApp*,void*))0x02F5E9F8)(this,arg0);
    }
    int SetTrialTimerStart()
    {
        return ((int(*)(CMinecraftApp*))0x02F5EB4C)(this);
    }
    int getTrialTimer()
    {
        return ((int(*)(CMinecraftApp*))0x02F5EB64)(this);
    }
    int GetSingleActionReplacement(int arg0,unsigned int arg1)
    {
        return ((int(*)(CMinecraftApp*,int,unsigned int))0x02F5F02C)(this,arg0,arg1);
    }
    int GetActionReplacement(int arg0,unsigned char arg1)
    {
        return ((int(*)(CMinecraftApp*,int,unsigned char))0x02F5FC54)(this,arg0,arg1);
    }
    int GetVKReplacement(int arg0,unsigned int arg1,bool arg2)
    {
        return ((int(*)(CMinecraftApp*,int,unsigned int,bool))0x02F5FEF0)(this,arg0,arg1,arg2);
    }
    int GetIconReplacement(unsigned int arg0)
    {
        return ((int(*)(CMinecraftApp*,unsigned int))0x02F607DC)(this,arg0);
    }
    int getAppTime()
    {
        return ((int(*)(CMinecraftApp*))0x02F65630)(this);
    }
    int GetBanListCheck(int arg0)
    {
        return ((int(*)(CMinecraftApp*,int))0x02F65DF0)(this,arg0);
    }
    int AutosaveDue()
    {
        return ((int(*)(CMinecraftApp*))0x02F65DFC)(this);
    }
    int SecondsToAutosave()
    {
        return ((int(*)(CMinecraftApp*))0x02F65E44)(this);
    }
    int SetResetNether(bool arg0)
    {
        return ((int(*)(CMinecraftApp*,bool))0x02F65F74)(this,arg0);
    }
    int GetResetNether()
    {
        return ((int(*)(CMinecraftApp*))0x02F65F7C)(this);
    }
    int SetResetEnd(bool arg0)
    {
        return ((int(*)(CMinecraftApp*,bool))0x02F65F84)(this,arg0);
    }
    int GetResetEnd()
    {
        return ((int(*)(CMinecraftApp*))0x02F65F8C)(this);
    }
    int processSchematics(void* arg0)
    {
        return ((int(*)(CMinecraftApp*,void*))0x02F671B8)(this,arg0);
    }
    int processSchematicsLighting(void* arg0)
    {
        return ((int(*)(CMinecraftApp*,void*))0x02F671CC)(this,arg0);
    }
    int loadDefaultGameRules()
    {
        return ((int(*)(CMinecraftApp*))0x02F671E0)(this);
    }
    int getLevelRules()
    {
        return ((int(*)(CMinecraftApp*))0x02F671F4)(this);
    }
    int getGameRuleDefinitions()
    {
        return ((int(*)(CMinecraftApp*))0x02F671FC)(this);
    }
    int getLevelGenerationOptions()
    {
        return ((int(*)(CMinecraftApp*))0x02F67210)(this);
    }
    int ShouldCollideWith(void* arg0)
    {
        return ((int(*)(CMinecraftApp*,void*))0x02F67238)(this,arg0);
    }
    int GetPlayerPrivileges(unsigned char arg0)
    {
        return ((int(*)(CMinecraftApp*,unsigned char))0x02F6743C)(this,arg0);
    }
    int GetPlayerGameType(unsigned char arg0)
    {
        return ((int(*)(CMinecraftApp*,unsigned char))0x02F674E4)(this,arg0);
    }
    int RetrieveNextDLCContent()
    {
        return ((int(*)(CMinecraftApp*))0x02F693D4)(this);
    }
    int SetCorruptSaveDeleted(bool arg0)
    {
        return ((int(*)(CMinecraftApp*,bool))0x02F6955C)(this,arg0);
    }
    int GetCorruptSaveDeleted()
    {
        return ((int(*)(CMinecraftApp*))0x02F69564)(this);
    }
    int GetAdditionalModelParts(unsigned int arg0)
    {
        return ((int(*)(CMinecraftApp*,unsigned int))0x02F6BCC0)(this,arg0);
    }
    int GetAdditionalSkinBoxes(unsigned int arg0)
    {
        return ((int(*)(CMinecraftApp*,unsigned int))0x02F6BD54)(this,arg0);
    }
    int GetSkinAdjustments(unsigned int arg0)
    {
        return ((int(*)(CMinecraftApp*,unsigned int))0x02F6C720)(this,arg0);
    }
    int GetTMSGlobalFileListRead()
    {
        return ((int(*)(CMinecraftApp*))0x02F6D568)(this);
    }
    int GetTMSDLCInfoRead()
    {
        return ((int(*)(CMinecraftApp*))0x02F6D570)(this);
    }
    int GetTMSXUIDsFileRead()
    {
        return ((int(*)(CMinecraftApp*))0x02F6D578)(this);
    }
    int SetRequiredTexturePackID(unsigned int arg0)
    {
        return ((int(*)(CMinecraftApp*,unsigned int))0x02F6D580)(this,arg0);
    }
    int GetFirstMiniGameType()
    {
        return ((int(*)(CMinecraftApp*))0x02F6E90C)(this);
    }
    int ProcessFakePadValueA()
    {
        return ((int(*)(CMinecraftApp*))0x02F6E914)(this);
    }
    int IsVoiceChatEnabled()
    {
        return ((int(*)(CMinecraftApp*))0x02F6EBE4)(this);
    }
    int CaptureScreenshot(int arg0)
    {
        return ((int(*)(CMinecraftApp*,int))0x02FC7E04)(this,arg0);
    }
    int RunFrame()
    {
        return ((int(*)(CMinecraftApp*))0x02FC7E08)(this);
    }
    void GetMemFileDetails(const mstd::wstring &path, unsigned char **outData, unsigned int *size)
    {
        ((void(*)(CMinecraftApp*,const mstd::wstring&,unsigned char**,unsigned int*))0x02F5E084)(this, path, outData, size);
    }
    static const mstd::wstring &getSkinPathFromId(unsigned int skinId)
    {
        return ((const mstd::wstring&(*)(void*,unsigned int))0x02F6D438)(nullptr, skinId);
    }
};

} // namespace mc
