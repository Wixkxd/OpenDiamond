#pragma once

#include <libs/mc/internal/std/string.hpp>
#include <utils/InstanceAddress.h>

#include <cstdint>

namespace mc
{

class CProfile
{
public:
    #pragma pack(push, 1)
    class PROFILE_DETAILS
    {
    public:
        unsigned int field_0x0;
        unsigned int field_0x4;
        wchar_t miiName[10];
        unsigned int field_0x1C;
        unsigned int field_0x20;
        unsigned int field_0x24;
        bool field_0x28;
        bool field_0x29;
        unsigned int xuid[4];
        unsigned int field_0x3A;
        unsigned int field_0x3E;
        unsigned int field_0x42;
        unsigned int field_0x46;
        unsigned int field_0x4A;
        unsigned short field_0x4E;
    
        static PROFILE_DETAILS *__ct(PROFILE_DETAILS *ptr)
        {
            return ((PROFILE_DETAILS*(*)(PROFILE_DETAILS*))0x0340F72C)(ptr);
        }
        const wchar_t *getMiiName()
        {
            return miiName;
        }
        unsigned int *getXuid()
        {
            return xuid;
        }
        void setMiiName(const wchar_t *miiName)
        {
            if (!miiName)
            {
                this->miiName[0] = L'\0';
                return;
            }
            int i = 0;
            for( ; miiName[i] && i < 9 && miiName[i]; i++) this->miiName[i] = miiName[i];
            this->miiName[i] = L'\0';
        }
        bool sameXuid(unsigned int *xuid)
        {
            for(int i = 0; i < 4; i++) if(this->xuid[i] != xuid[i]) return false;
            return true;
        }
        void setXuid(unsigned int *xuid)
        {
            for(int i = 0; i < 4; i++) this->xuid[i] = xuid[i];
        }
        void setMiiName_OB(const wchar_t *miiName)
        {
            if (!miiName)
            {
                this->miiName[0] = L'\0';
                return;
            }
            int i = 0;
            for( ; miiName[i] && i < 9 && miiName[i]; i++) this->miiName[i] = miiName[i];
            this->miiName[i] = L'\0';
        }
        void setXuid_OB(unsigned int *xuid)
        {
            for(int i = 0; i < 4; i++) this->xuid[i] = xuid[i];
        }
    };
    #pragma pack( pop )
    MC_CHECK_SIZE(PROFILE_DETAILS, 0x50);

    class CONTEXTVAL
    {
        static CONTEXTVAL *__ct(CONTEXTVAL *ptr)
        {
            return ((CONTEXTVAL*(*)(CONTEXTVAL*))0x0340F774)(ptr);
        }
    };

    unsigned int field_0x0;
    unsigned int field_0x4;
    unsigned int field_0x8;
    unsigned int field_0xC;
    unsigned int field_0x10;
    unsigned int field_0x14;
    unsigned int xuid[4];
    unsigned int field_0x28;
    unsigned int field_0x2C;
    unsigned int field_0x30;
    unsigned int field_0x34;
    unsigned int field_0x38;
    unsigned int field_0x3C;
    unsigned int field_0x40;
    bool field_0x44;
    bool field_0x45;
    bool field_0x46;
    bool field_0x47;
    PROFILE_DETAILS *profileDetails;
    unsigned int field_0x4C;
    wchar_t nnid[0xA0];

    static CProfile *getInstance()
    {
        return *(CProfile**)0x10AD1C58_IA;
    }
    static CProfile *getInstance_OB()
    {
        return *(CProfile**)0x10AD1C58_IA;
    }
    PROFILE_DETAILS *getProfileDetails()
    {
        return this->profileDetails;
    }
    static CProfile *__ct(CProfile *ptr)
    {
        return ((CProfile*(*)(CProfile*))0x0340C2BC)(ptr);
    }
    void CreatePresenceString(int32_t id, const mstd::wstring &wcstr)
    {
        return ((void(*)(CProfile*, int32_t, const mstd::wstring&))0x0341118C)(this, id, wcstr);
    }
    void SetPresenceString(int32_t id)
    {
        return ((void(*)(CProfile*, int32_t))0x034114F4)(this, id);
    }
    void ShowSigninUI()
    {
        return ((void(*)(CProfile*))0x0340F4FC)(this);
    }
    const wchar_t *getNNID()
    {
        return nnid;
    }
    void setNNID(const wchar_t *nnid)
    {
        if (!nnid)
        {
            this->nnid[0] = L'\0';
            return;
        }

        int i = 0;
        for (; nnid[i] && i < 0x9F; i++)
            this->nnid[i] = nnid[i];
        this->nnid[i] = L'\0';
    }
    int SetSignInChange(bool arg0)
    {
        return ((int(*)(CProfile*,bool))0x0340BF60)(this,arg0);
    }
    int GetLockedProfile()
    {
        return ((int(*)(CProfile*))0x0340C834)(this);
    }
    int SetLockedProfile(int arg0)
    {
        return ((int(*)(CProfile*,int))0x0340C83C)(this,arg0);
    }
    int IsSignedIn(int arg0)
    {
        return ((int(*)(CProfile*,int))0x0340C8A0)(this,arg0);
    }
    int IsSignedInLive(int arg0)
    {
        return ((int(*)(CProfile*,int))0x0340C8CC)(this,arg0);
    }
    int IsSigningIn(int arg0)
    {
        return ((int(*)(CProfile*,int))0x0340C908)(this,arg0);
    }
    int IsGuest(int arg0)
    {
        return ((int(*)(CProfile*,int))0x0340C918)(this,arg0);
    }
    int checkParentalControl(int arg0)
    {
        return ((int(*)(CProfile*,int))0x0340C9CC)(this,arg0);
    }
    int SignInUser(void *arg0,int arg1)
    {
        return ((int(*)(CProfile*,void*,int))0x0340CAC8)(this,arg0,arg1);
    }
    int SignOutUser(int arg0)
    {
        return ((int(*)(CProfile*,int))0x0340D2E4)(this,arg0);
    }
    int SetUserSigningIn(int arg0,bool arg1)
    {
        return ((int(*)(CProfile*,int,bool))0x0340D33C)(this,arg0,arg1);
    }
    int SetPrimaryPlayerChanged(bool arg0)
    {
        return ((int(*)(CProfile*,bool))0x0340D3B8)(this,arg0);
    }
    int QuerySigninStatus()
    {
        return ((int(*)(CProfile*))0x0340D3C0)(this);
    }
    int QuadrantOfflineXUID(int arg0)
    {
        return ((int(*)(CProfile*,int))0x0340D428)(this,arg0);
    }
    int QuadrantOnlineXUID(int arg0)
    {
        return ((int(*)(CProfile*,int))0x0340D620)(this,arg0);
    }
    int GetXUID(int arg0,void *arg1,bool arg2)
    {
        return ((int(*)(CProfile*,int,void*,bool))0x0340D6BC)(this,arg0,arg1,arg2);
    }
    int AllowedToPlayMultiplayer(int arg0)
    {
        return ((int(*)(CProfile*,int))0x0340D70C)(this,arg0);
    }
    int StartTrialGame()
    {
        return ((int(*)(CProfile*))0x0340D71C)(this);
    }
    int CanViewPlayerCreatedContent(int arg0,bool arg1,void *arg2,unsigned int arg3)
    {
        return ((int(*)(CProfile*,int,bool,void*,unsigned int))0x0340D98C)(this,arg0,arg1,arg2,arg3);
    }
    int CancelProfileAvatarRequest()
    {
        return ((int(*)(CProfile*))0x0340E2EC)(this);
    }
    int SetGetStringFunc(void *arg0)
    {
        return ((int(*)(CProfile*,void*))0x0340E2F0)(this,arg0);
    }
    int SetPlayerListTitleID(int arg0)
    {
        return ((int(*)(CProfile*,int))0x0340E2F8)(this,arg0);
    }
    int SetFatalTrophyErrorID(int arg0)
    {
        return ((int(*)(CProfile*,int))0x0340E300)(this,arg0);
    }
    int GetMiiName(int arg0)
    {
        return ((int(*)(CProfile*,int))0x0340E308)(this,arg0);
    }
    int GetGamertag(int arg0)
    {
        return ((int(*)(CProfile*,int))0x0340E330)(this,arg0);
    }
    int GetDisplayName(int arg0)
    {
        return ((int(*)(CProfile*,int))0x0340EB3C)(this,arg0);
    }
    int GetNetworkAccountID()
    {
        return ((int(*)(CProfile*))0x0340EBEC)(this);
    }
    int ResetProfileProcessState()
    {
        return ((int(*)(CProfile*))0x0340EC0C)(this);
    }
    int GetSignInChange()
    {
        return ((int(*)(CProfile*))0x0340EC6C)(this);
    }
    int CheckForSignInChange()
    {
        return ((int(*)(CProfile*))0x0340EC74)(this);
    }
    int PrimaryPlayerChanged()
    {
        return ((int(*)(CProfile*))0x0340EDEC)(this);
    }
    int PrimaryPlayerHasSignedOutDialogBox(bool arg0)
    {
        return ((int(*)(CProfile*,bool))0x0340EDF4)(this,arg0);
    }
    int Tick()
    {
        return ((int(*)(CProfile*))0x0340EE04)(this);
    }
    int SetFriendPresenceOnline(bool arg0)
    {
        return ((int(*)(CProfile*,bool))0x0340F1D8)(this,arg0);
    }
    int SetNetworkStatus(bool arg0)
    {
        return ((int(*)(CProfile*,bool))0x0340F1E0)(this,arg0);
    }
    int SetNetworkStatusWithoutSigninChange(bool arg0)
    {
        return ((int(*)(CProfile*,bool))0x0340F210)(this,arg0);
    }
    int TryToConnectOnline()
    {
        return ((int(*)(CProfile*))0x0340F22C)(this);
    }
    int GetSignedInUsersMask()
    {
        return ((int(*)(CProfile*))0x0340F230)(this);
    }
    int RefreshChatAndContentRestrictions(void *arg0,void *arg1)
    {
        return ((int(*)(CProfile*,void*,void*))0x0340F238)(this,arg0,arg1);
    }
    int SetServiceID(void *arg0)
    {
        return ((int(*)(CProfile*,void*))0x0340F28C)(this,arg0);
    }
    int HandleNetworkTicket(int arg0,void *arg1)
    {
        return ((int(*)(CProfile*,int,void*))0x0340F294)(this,arg0,arg1);
    }
    int SetMinimumAge(int arg0)
    {
        return ((int(*)(CProfile*,int))0x0340F298)(this,arg0);
    }
    int getUserID(int arg0)
    {
        return ((int(*)(CProfile*,int))0x0340F2A0)(this,arg0);
    }
    int SetSignInChoicesCallback(void *arg0)
    {
        return ((int(*)(CProfile*,void*))0x0340F2B0)(this,arg0);
    }
    int GetSignInEntries()
    {
        return ((int(*)(CProfile*))0x0340F2B8)(this);
    }
    int LoadAllMiiData()
    {
        return ((int(*)(CProfile*))0x0340F2C0)(this);
    }
    int FreeAllMiiData()
    {
        return ((int(*)(CProfile*))0x0340F3C0)(this);
    }
    int GetNumSysUserMiis()
    {
        return ((int(*)(CProfile*))0x0340F3D4)(this);
    }
    int GetNumFavouriteMiis()
    {
        return ((int(*)(CProfile*))0x0340F40C)(this);
    }
    int GetNumGuestMiis()
    {
        return ((int(*)(CProfile*))0x0340F448)(this);
    }
    int GetSysUserMiiData(int arg0)
    {
        return ((int(*)(CProfile*,int))0x0340F484)(this,arg0);
    }
    int GetFavouriteMiiData(int arg0)
    {
        return ((int(*)(CProfile*,int))0x0340F498)(this,arg0);
    }
    int GetGuestMiiData(int arg0)
    {
        return ((int(*)(CProfile*,int))0x0340F4AC)(this,arg0);
    }
    int IsHasAchievementsFile(int arg0)
    {
        return ((int(*)(CProfile*,int))0x0340F4C0)(this,arg0);
    }
    int GetNumSignedInUsers()
    {
        return ((int(*)(CProfile*))0x0340F5A4)(this);
    }
    int ProcessSignIn()
    {
        return ((int(*)(CProfile*))0x0340F5AC)(this);
    }
    int IsValidPlayer(int arg0)
    {
        return ((int(*)(CProfile*,int))0x0340F6BC)(this,arg0);
    }
    int GetLocalPlayerInfo(void *arg0,int arg1)
    {
        return ((int(*)(CProfile*,void*,int))0x0340F6D8)(this,arg0,arg1);
    }
    int Terminate()
    {
        return ((int(*)(CProfile*))0x0340F7E4)(this);
    }
    int getStringFromID(int arg0)
    {
        return ((int(*)(CProfile*,int))0x034105C0)(this,arg0);
    }
    int SetRichPresenceSettingFn()
    {
        return ((int(*)(CProfile*))0x03411B04)(this);
    }
    int SetFriendPresenceChangeCallback(void *arg0,void *arg1,void *arg2)
    {
        return ((int(*)(CProfile*,void*,void*,void*))0x03411C28)(this,arg0,arg1,arg2);
    }
    int SetRichPresenceGetStringCallback(void *arg0)
    {
        return ((int(*)(CProfile*,void*))0x03411C34)(this,arg0);
    }
    int RichPresenceOnCreate()
    {
        return ((int(*)(CProfile*))0x03411C3C)(this);
    }
    int TickRichPresence()
    {
        return ((int(*)(CProfile*))0x03411C50)(this);
    }
    int GetPrimaryPad()
    {
        return ((int(*)(CProfile*))0x03411DD4)(this);
    }
    int SetPrimaryPad(int arg0)
    {
        return ((int(*)(CProfile*,int))0x03411DDC)(this,arg0);
    }
    int ClearGameUsers()
    {
        return ((int(*)(CProfile*))0x03411E28)(this);
    }
    int IsFullVersion()
    {
        return ((int(*)(CProfile*))0x03411F14)(this);
    }
    int SetFullVersion(bool arg0)
    {
        return ((int(*)(CProfile*,bool))0x03411F1C)(this,arg0);
    }
    int RegionIsNorthAmerica()
    {
        return ((int(*)(CProfile*))0x03411F3C)(this);
    }
    int LocaleIsUSorCanada()
    {
        return ((int(*)(CProfile*))0x03411F44)(this);
    }
    int GetLiveConnectionStatus()
    {
        return ((int(*)(CProfile*))0x03411F4C)(this);
    }
    int IsSystemUIDisplayed()
    {
        return ((int(*)(CProfile*))0x03411F54)(this);
    }
    int SetProfileReadErrorCallback(void *arg0, void *arg1)
    {
        return ((int(*)(CProfile*,void*,void*))0x03411F5C)(this, arg0, arg1);
    }
    int SetDebugFullOverride(bool arg0)
    {
        return ((int(*)(CProfile*,bool))0x03411FF8)(this, arg0);
    }
    int SystemOnCreate()
    {
        return ((int(*)(CProfile*))0x03412050)(this);
    }
    int SetSysUIShowing(bool arg0)
    {
        return ((int(*)(CProfile*,bool))0x03412064)(this, arg0);
    }
    int CheckForSystemNotifications()
    {
        return ((int(*)(CProfile*))0x0341206C)(this);
    }
    int SetLeaderboardDisable(bool arg0)
    {
        return ((int(*)(CProfile*,bool))0x03412070)(this, arg0);
    }
    int CallSignInChangeCallback(bool arg0)
    {
        return ((int(*)(CProfile*,bool))0x03412078)(this, arg0);
    }
    int TickSystem()
    {
        return ((int(*)(CProfile*))0x034120EC)(this);
    }
    int AddAwardManagerTask(void *arg0)
    {
        return ((int(*)(CProfile*,void*))0x034257D4)(this, arg0);
    }
    int GetAwardId(int arg0)
    {
        return ((int(*)(CProfile*,int))0x034273CC)(this, arg0);
    }
    int GetAwardType(int arg0)
    {
        return ((int(*)(CProfile*,int))0x034273D4)(this, arg0);
    }
    int OnSignout(int arg0)
    {
        return ((int(*)(CProfile*,int))0x03427A60)(this, arg0);
    }
    int OnSignin(int arg0)
    {
        return ((int(*)(CProfile*,int))0x03427AF0)(this, arg0);
    }
    int getAchievements(int arg0)
    {
        return ((int(*)(CProfile*,int))0x03427C40)(this, arg0);
    }
    int nextAwardManagerTask()
    {
        return ((int(*)(CProfile*))0x0342816C)(this);
    }
    int EnterInitSaveDirCS()
    {
        return ((int(*)(CProfile*))0x03428770)(this);
    }
    int LeaveInitSaveDirCS()
    {
        return ((int(*)(CProfile*))0x03428784)(this);
    }
    int initSaveDirectory(unsigned char arg0)
    {
        return ((int(*)(CProfile*,unsigned char))0x03428798)(this, arg0);
    }
    int closeAwardManagerFile(int &arg0)
    {
        return ((int(*)(CProfile*,int&))0x034288EC)(this, arg0);
    }
    int flushSaveDirectory(unsigned char arg0)
    {
        return ((int(*)(CProfile*,unsigned char))0x03428918)(this, arg0);
    }
    int AwardManagerOnCreate()
    {
        return ((int(*)(CProfile*))0x03428D28)(this);
    }
    int AwardManagerTick()
    {
        return ((int(*)(CProfile*))0x034296D0)(this);
    }
    int initSaveDirectoryForQuadrant(int arg0, unsigned char *arg1)
    {
        return ((int(*)(CProfile*,int,unsigned char*))0x03429D88)(this, arg0, arg1);
    }
};

} // namespace mc
