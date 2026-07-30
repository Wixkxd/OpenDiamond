#pragma once

#include <libs/mc/internal/std/string.hpp>

#include <cstdarg>

namespace mc
{

typedef std::va_list *_va_struct;

class MiiDataEntry;

class CConsoleMinecraftApp
{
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
    unsigned int field_0x19C;
    unsigned int field_0x1A0;
    unsigned int field_0x1A4;
    unsigned int field_0x1A8;
    unsigned int field_0x1AC;
    unsigned int field_0x1B0;
    unsigned int field_0x1B4;
    unsigned int field_0x1B8;
    unsigned int field_0x1BC;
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
    unsigned int field_0x244;
    unsigned int field_0x248;
    unsigned int field_0x24C;
    unsigned int field_0x250;
    unsigned int field_0x254;
    unsigned int field_0x258;
    unsigned int field_0x25C;
    unsigned int field_0x260;
    unsigned int field_0x264;
    unsigned int field_0x268;
    unsigned int field_0x26C;
    unsigned int field_0x270;
    unsigned int field_0x274;
    unsigned int field_0x278;
    unsigned int field_0x27C;
    unsigned int field_0x280;
    unsigned int field_0x284;
    unsigned int field_0x288;
    unsigned int field_0x28C;
    unsigned int field_0x290;
    unsigned int field_0x294;
    unsigned int field_0x298;
    unsigned int field_0x29C;
    unsigned int field_0x2A0;
    unsigned int field_0x2A4;
    unsigned int field_0x2A8;
    unsigned int field_0x2AC;
    unsigned int field_0x2B0;
    unsigned int field_0x2B4;
    unsigned int field_0x2B8;
    unsigned int field_0x2BC;
    unsigned int field_0x2C0;
    unsigned int field_0x2C4;
    unsigned int field_0x2C8;
    unsigned int field_0x2CC;
    unsigned int field_0x2D0;
    unsigned int field_0x2D4;
    unsigned int field_0x2D8;
    unsigned int field_0x2DC;
    unsigned int field_0x2E0;
    unsigned int field_0x2E4;
    unsigned int field_0x2E8;
    unsigned int field_0x2EC;
    unsigned int field_0x2F0;
    unsigned int field_0x2F4;
    unsigned int field_0x2F8;
    unsigned int field_0x2FC;
    unsigned int field_0x300;
    unsigned int field_0x304;
    unsigned int field_0x308;
    unsigned int field_0x30C;
    unsigned int field_0x310;
    unsigned int field_0x314;
    unsigned int field_0x318;
    unsigned int field_0x31C;
    unsigned int field_0x320;
    unsigned int field_0x324;
    unsigned int field_0x328;
    unsigned int field_0x32C;
    unsigned int field_0x330;
    unsigned int field_0x334;
    unsigned int field_0x338;
    unsigned int field_0x33C;
    unsigned int field_0x340;
    unsigned int field_0x344;
    unsigned int field_0x348;
    unsigned int field_0x34C;
    unsigned int field_0x350;
    unsigned int field_0x354;
    unsigned int field_0x358;
    unsigned int field_0x35C;
    unsigned int field_0x360;
    unsigned int field_0x364;
    unsigned int field_0x368;
    unsigned int field_0x36C;
    unsigned int field_0x370;
    unsigned int field_0x374;
    unsigned int field_0x378;
    unsigned int field_0x37C;
    unsigned int field_0x380;
    unsigned int field_0x384;
    unsigned int field_0x388;
    unsigned int field_0x38C;
    unsigned int field_0x390;
    unsigned int field_0x394;
    unsigned int field_0x398;
    unsigned int field_0x39C;
    unsigned int field_0x3A0;
    unsigned int field_0x3A4;
    unsigned int field_0x3A8;
    unsigned int field_0x3AC;
    unsigned int field_0x3B0;
    unsigned int field_0x3B4;
    unsigned int field_0x3B8;
    unsigned int field_0x3BC;
    unsigned int field_0x3C0;
    unsigned int field_0x3C4;
    unsigned int field_0x3C8;
    unsigned int field_0x3CC;
    unsigned int field_0x3D0;
    unsigned int field_0x3D4;
    unsigned int field_0x3D8;
    unsigned int field_0x3DC;
    unsigned int field_0x3E0;
    unsigned int field_0x3E4;
    unsigned int field_0x3E8;
    unsigned int field_0x3EC;
    unsigned int field_0x3F0;
    unsigned int field_0x3F4;
    unsigned int field_0x3F8;
    unsigned int field_0x3FC;
    unsigned int field_0x400;
    unsigned int field_0x404;
    unsigned int field_0x408;
    unsigned int field_0x40C;
    unsigned int field_0x410;
    unsigned int field_0x414;
    unsigned int field_0x418;
    unsigned int field_0x41C;
    unsigned int field_0x420;
    unsigned int field_0x424;
    unsigned int field_0x428;
    unsigned int field_0x42C;
    unsigned int field_0x430;
    unsigned int field_0x434;
    unsigned int field_0x438;
    unsigned int field_0x43C;
    unsigned int field_0x440;
    unsigned int field_0x444;
    unsigned int field_0x448;
    unsigned int field_0x44C;
    unsigned int field_0x450;
    unsigned int field_0x454;
    unsigned int field_0x458;
    unsigned int field_0x45C;
    unsigned int field_0x460;
    unsigned int field_0x464;
    unsigned int field_0x468;
    unsigned int field_0x46C;
    unsigned int field_0x470;
    unsigned int field_0x474;
    unsigned int field_0x478;
    unsigned int field_0x47C;
    unsigned int field_0x480;
    unsigned int field_0x484;
    unsigned int field_0x488;
    unsigned int field_0x48C;
    unsigned int field_0x490;
    unsigned int field_0x494;
    unsigned int field_0x498;
    unsigned int field_0x49C;
    unsigned int field_0x4A0;
    unsigned int field_0x4A4;
    unsigned int field_0x4A8;
    unsigned int field_0x4AC;
    unsigned int field_0x4B0;
    unsigned int field_0x4B4;
    unsigned int field_0x4B8;
    unsigned int field_0x4BC;
    unsigned int field_0x4C0;
    unsigned int field_0x4C4;
    unsigned int field_0x4C8;
    unsigned int field_0x4CC;
    unsigned int field_0x4D0;
    unsigned int field_0x4D4;
    unsigned int field_0x4D8;
    unsigned int field_0x4DC;
    unsigned int field_0x4E0;
    unsigned int field_0x4E4;
    unsigned int field_0x4E8;
    unsigned int field_0x4EC;
    unsigned int field_0x4F0;
    unsigned int field_0x4F4;
    unsigned int field_0x4F8;
    unsigned int field_0x4FC;
    unsigned int field_0x500;
    unsigned int field_0x504;
    unsigned int field_0x508;
    unsigned int field_0x50C;
    unsigned int field_0x510;
    unsigned int field_0x514;
    unsigned int field_0x518;
    unsigned int field_0x51C;
    unsigned int field_0x520;
    unsigned int field_0x524;
    unsigned int field_0x528;
    unsigned int field_0x52C;
    unsigned int field_0x530;
    unsigned int field_0x534;
    unsigned int field_0x538;
    unsigned int field_0x53C;
    unsigned int field_0x540;
    unsigned int field_0x544;
    unsigned int field_0x548;
    unsigned int field_0x54C;
    unsigned int field_0x550;
    unsigned int field_0x554;
    unsigned int field_0x558;
    unsigned int field_0x55C;
    unsigned int field_0x560;
    unsigned int field_0x564;
    unsigned int field_0x568;
    unsigned int field_0x56C;
    unsigned int field_0x570;
    unsigned int field_0x574;
    unsigned int field_0x578;
    unsigned int field_0x57C;
    unsigned int field_0x580;
    unsigned int field_0x584;
    unsigned int field_0x588;
    unsigned int field_0x58C;
    unsigned int field_0x590;
    unsigned int field_0x594;
    unsigned int field_0x598;
    unsigned int field_0x59C;
    unsigned int field_0x5A0;
    unsigned int field_0x5A4;
    unsigned int field_0x5A8;
    unsigned int field_0x5AC;
    unsigned int field_0x5B0;
    unsigned int field_0x5B4;
    unsigned int field_0x5B8;
    unsigned int field_0x5BC;
    unsigned int field_0x5C0;
    unsigned int field_0x5C4;
    unsigned int field_0x5C8;
    unsigned int field_0x5CC;
    unsigned int field_0x5D0;
    unsigned int field_0x5D4;
    unsigned int field_0x5D8;
    unsigned int field_0x5DC;
    unsigned int field_0x5E0;
    unsigned int field_0x5E4;
    unsigned int field_0x5E8;
    unsigned int field_0x5EC;
    unsigned int field_0x5F0;
    unsigned int field_0x5F4;
    unsigned int field_0x5F8;
    unsigned int field_0x5FC;
    unsigned int field_0x600;
    unsigned int field_0x604;
    unsigned int field_0x608;
    unsigned int field_0x60C;
    unsigned int field_0x610;
    unsigned int field_0x614;
    unsigned int field_0x618;
    unsigned int field_0x61C;
    unsigned int field_0x620;
    unsigned int field_0x624;
    unsigned int field_0x628;
    unsigned int field_0x62C;
    unsigned int field_0x630;
    unsigned int field_0x634;
    unsigned int field_0x638;
    unsigned int field_0x63C;
    unsigned int field_0x640;
    unsigned int field_0x644;
    unsigned int field_0x648;
    unsigned int field_0x64C;
    unsigned int field_0x650;
    unsigned int field_0x654;
    unsigned int field_0x658;
    unsigned int field_0x65C;
    unsigned int field_0x660;
    unsigned int field_0x664;
    unsigned int field_0x668;
    unsigned int field_0x66C;
    unsigned int field_0x670;
    unsigned int field_0x674;
    unsigned int field_0x678;
    unsigned int field_0x67C;
    unsigned int field_0x680;
    unsigned int field_0x684;
    unsigned int field_0x688;
    unsigned int field_0x68C;
    unsigned int field_0x690;
    unsigned int field_0x694;
    unsigned int field_0x698;
    unsigned int field_0x69C;
    unsigned int field_0x6A0;
    unsigned int field_0x6A4;
    unsigned int field_0x6A8;
    unsigned int field_0x6AC;
    unsigned int field_0x6B0;
    unsigned int field_0x6B4;
    unsigned int field_0x6B8;
    unsigned int field_0x6BC;
    unsigned int field_0x6C0;
    unsigned int field_0x6C4;
    unsigned int field_0x6C8;
    unsigned int field_0x6CC;
    unsigned int field_0x6D0;
    unsigned int field_0x6D4;
    unsigned int field_0x6D8;
    unsigned int field_0x6DC;
    unsigned int field_0x6E0;
    unsigned int field_0x6E4;
    unsigned int field_0x6E8;
    unsigned int field_0x6EC;
    unsigned int field_0x6F0;
    unsigned int field_0x6F4;
    unsigned int field_0x6F8;
    unsigned int field_0x6FC;
    unsigned int field_0x700;
    unsigned int field_0x704;
    unsigned int field_0x708;
    unsigned int field_0x70C;
    unsigned int field_0x710;
    unsigned int field_0x714;
    unsigned int field_0x718;
    unsigned int field_0x71C;
    unsigned int field_0x720;
    unsigned int field_0x724;
    unsigned int field_0x728;
    unsigned int field_0x72C;
    unsigned int field_0x730;
    unsigned int field_0x734;
    unsigned int field_0x738;
    unsigned int field_0x73C;
    unsigned int field_0x740;
    unsigned int field_0x744;

    bool IsAmericanSKU()
    {
        return ((bool(*)(CConsoleMinecraftApp*))0x02F22DA4)(this);
    }
    void GetCommerceInstance()
    {
        ((void(*)(CConsoleMinecraftApp*))0x02F24EA0)(this);
    }
    static void RequestToBackground()
    {
        ((void(*)())0x02F24FB0)();
    }
    static void ReadyToBackground()
    {
        ((void(*)())0x02F24FC0)();
    }
    void GetDRCIconEnabled()
    {
        ((void(*)(CConsoleMinecraftApp*))0x02F25814)(this);
    }
    void SetDRCOuputEnabled(bool arg1)
    {
        ((void(*)(CConsoleMinecraftApp*,bool))0x02F2581C)(this, arg1);
    }
    void GetDRCOutputEnabled()
    {
        ((void(*)(CConsoleMinecraftApp*))0x02F2590C)(this);
    }
    void GetDRCCheckPlayerCountEnabled()
    {
        ((void(*)(CConsoleMinecraftApp*))0x02F25914)(this);
    }
    void FatalLoadError(wchar_t const *arg1, ...)
    {
        std::va_list args;
        va_start(args, arg1);
        ((void(*)(CConsoleMinecraftApp*,wchar_t const*,_va_struct*))0x02F25AF8)(this, arg1, (_va_struct*)&args);
        va_end(args);
    }
    void InitialiseDLCInfo()
    {
        ((void(*)(CConsoleMinecraftApp*))0x02F26DD8)(this);
    }
    void ReadProductCodes()
    {
        ((void(*)(CConsoleMinecraftApp*))0x02F26E18)(this);
    }
    void GetProductSKU()
    {
        ((void(*)(CConsoleMinecraftApp*))0x02F271F0)(this);
    }
    void CommerceInit()
    {
        ((void(*)(CConsoleMinecraftApp*))0x02F27D3C)(this);
    }
    static void RequestSignInUIChoices(int arg1)
    {
        ((void(*)(int))0x02F27E50)(arg1);
    }
    static void DisplaySavingMessageWiiU(void *arg1, MC_UNDEFINED_TYPE(C4JStorage::ESavingMessage) arg2, int arg3)
    {
        ((void(*)(void*,MC_UNDEFINED_TYPE(C4JStorage::ESavingMessage),int))0x02F27EA8)(arg1, arg2, arg3);
    }
    void SetNoSpaceForSaveQuota(bool arg1)
    {
        ((void(*)(CConsoleMinecraftApp*,bool))0x02F27F0C)(this, arg1);
    }
    static void Callback_SaveGameIncompleteMessageBoxReturned(void *arg1, int arg2, MC_UNDEFINED_TYPE(C4JStorage::EMessageResult) arg3)
    {
        ((void(*)(void*,int,MC_UNDEFINED_TYPE(C4JStorage::EMessageResult)))0x02F2A0D4)(arg1, arg2, arg3);
    }
    static void Callback_SaveGameIncomplete(void *arg1, MC_UNDEFINED_TYPE(C4JStorage::ESaveIncompleteType) arg2)
    {
        ((void(*)(void*,MC_UNDEFINED_TYPE(C4JStorage::ESaveIncompleteType)))0x02F2A1A8)(arg1, arg2);
    }
    void GetDLCInfoInstance()
    {
        ((void(*)(CConsoleMinecraftApp*))0x02F2B2D0)(this);
    }
    void HandleDLCLicenseChange(mstd::wstring &arg1)
    {
        ((void(*)(CConsoleMinecraftApp*,mstd::wstring&))0x02F2B878)(this, arg1);
    }
    void SetDRCIconEnabled(bool arg1)
    {
        ((void(*)(CConsoleMinecraftApp*,bool))0x02F2BF64)(this, arg1);
    }
    void SetRichPresenceContext(int arg1, int arg2)
    {
        ((void(*)(CConsoleMinecraftApp*,int,int))0x02F2CA4C)(this, arg1, arg2);
    }
    bool HasNoSpaceForSaveQuota()
    {
        return ((bool(*)(CConsoleMinecraftApp*))0x02F2E2F0)(this);
    }
    void SetDRCCheckPlayerCountEnabled(bool arg1)
    {
        ((void(*)(CConsoleMinecraftApp*,bool))0x02F491F0)(this, arg1);
    }
    void getIgnoreMainMenuInputDuringInvite()
    {
        ((void(*)(CConsoleMinecraftApp*))0x02F4A430)(this);
    }
    void ReleaseSaveThumbnail()
    {
        ((void(*)(CConsoleMinecraftApp*))0x02F4E47C)(this);
    }
    void ExitGame()
    {
        ((void(*)(CConsoleMinecraftApp*))0x02F50028)(this);
    }
    static CConsoleMinecraftApp *__ct(CConsoleMinecraftApp *ptr)
    {
        return ((CConsoleMinecraftApp*(*)(CConsoleMinecraftApp*))0x02F6EC68)(ptr);
    }
    void StoreLaunchData()
    {
        ((void(*)(CConsoleMinecraftApp*))0x02F6ED08)(this);
    }
    void CaptureSaveThumbnail()
    {
        ((void(*)(CConsoleMinecraftApp*))0x02F6ED0C)(this);
    }
    void GetSaveThumbnail(unsigned char * *arg1, unsigned int *arg2)
    {
        ((void(*)(CConsoleMinecraftApp*,unsigned char**,unsigned int*))0x02F6ED28)(this, arg1, arg2);
    }
    void GetScreenshot(int arg1, unsigned char * *arg2, unsigned int *arg3)
    {
        ((void(*)(CConsoleMinecraftApp*,int,unsigned char**,unsigned int*))0x02F6EE44)(this, arg1, arg2, arg3);
    }
    void LoadLocalTMSFile(wchar_t *arg1)
    {
        ((void(*)(CConsoleMinecraftApp*,wchar_t*))0x02F6EE48)(this, arg1);
    }
    void LoadLocalTMSFile(wchar_t *arg1, MC_UNDEFINED_TYPE(eFileExtensionType) arg2)
    {
        ((void(*)(CConsoleMinecraftApp*,wchar_t*,MC_UNDEFINED_TYPE(eFileExtensionType)))0x02F6EE50)(this, arg1, arg2);
    }
    void FreeLocalTMSFiles(MC_UNDEFINED_TYPE(eTMSFileType) arg1)
    {
        ((void(*)(CConsoleMinecraftApp*,MC_UNDEFINED_TYPE(eTMSFileType)))0x02F6EE58)(this, arg1);
    }
    void GetLocalTMSFileIndex(wchar_t *arg1, bool arg2, MC_UNDEFINED_TYPE(eFileExtensionType) arg3)
    {
        ((void(*)(CConsoleMinecraftApp*,wchar_t*,bool,MC_UNDEFINED_TYPE(eFileExtensionType)))0x02F6EE5C)(this, arg1, arg2, arg3);
    }
    void TemporaryCreateGameStart()
    {
        ((void(*)(CConsoleMinecraftApp*))0x02F6EE64)(this);
    }
    void UpgradeTrial()
    {
        ((void(*)(CConsoleMinecraftApp*))0x02F6EE68)(this);
    }
    void RequestSignInUIWiiUReturnedSelected(MiiDataEntry *arg1, int arg2, int arg3)
    {
        ((void(*)(CConsoleMinecraftApp*,MiiDataEntry*,int,int))0x02F6EF44)(this, arg1, arg2, arg3);
    }
    bool IsDrcPreventingSplitscreen()
    {
        return ((bool(*)(CConsoleMinecraftApp*))0x02F6EFFC)(this);
    }
    void setIgnoreMainMenuInputDuringInvite(bool arg1)
    {
        ((void(*)(CConsoleMinecraftApp*,bool))0x02F6F004)(this, arg1);
    }
    void LoadLocalDLCImages()
    {
        ((void(*)(CConsoleMinecraftApp*))0x02F6F00C)(this);
    }
    void FreeLocalDLCImages()
    {
        ((void(*)(CConsoleMinecraftApp*))0x02F6F020)(this);
    }
    void ReadBannedList(int arg1, MC_UNDEFINED_TYPE(eTMSAction) arg2, bool arg3)
    {
        ((void(*)(CConsoleMinecraftApp*,int,MC_UNDEFINED_TYPE(eTMSAction),bool))0x02FC7E0C)(this, arg1, arg2, arg3);
    }
    void __dt(bool disposing = true)
    {
        ((void(*)(CConsoleMinecraftApp*,bool))0x02FC7E10)(this, disposing);
    }
};
MC_CHECK_SIZE(CConsoleMinecraftApp, 0x748);

} // namespace mc
