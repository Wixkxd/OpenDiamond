#pragma once

#include "../GameModeOptions.hpp"
#include <libs/mc/entity/EquipmentSlot.hpp>
#include <libs/mc/util/ArrayWithLength.hpp>
#include <libs/mc/internal/boost/shared_ptr.hpp>
#include <libs/mc/internal/std/string.hpp>

namespace mstd { template <typename T> class vector; }

namespace mc
{

class ChestKitInfo;
class Container;
class HtmlString;
class ItemInstance;
class ItemInstanceContainer;
class LaunchMoreOptionsMenuInitData;
class MiniGamePlayerSettings;
class PlayerEquipmentInfo;
class ServerPlayer;
class XmlObject;

enum class EMiniGameId
{
    LOBBY = 0,
    BATTLE = 1,
    TUMBLE = 2,
    GLIDE = 3,
    BUILD_OFF = 4,
    NORMAL_WORLD = 15
};

// 未解析の部分多いです
class MiniGameDef
{
public:
    class ModeVariationLootGroup
    {
    public:
        static ModeVariationLootGroup *__ct(ModeVariationLootGroup *ptr)
        {
            return ((ModeVariationLootGroup*(*)(ModeVariationLootGroup*))0x02C2EC18)(ptr);
        }
        static ModeVariationLootGroup *__ct(ModeVariationLootGroup *ptr, ModeVariationLootGroup const &arg2)
        {
            return ((ModeVariationLootGroup*(*)(ModeVariationLootGroup*,ModeVariationLootGroup const&))0x02C3843C)(ptr, arg2);
        }
        void GetChestItems()
        {
            ((void(*)(ModeVariationLootGroup*))0x02C500B4)(this);
        }
        void GetAllChestItems()
        {
            ((void(*)(ModeVariationLootGroup*))0x02C55374)(this);
        }
        void GetAllKits()
        {
            ((void(*)(ModeVariationLootGroup*))0x02C55378)(this);
        }
        void GetChestKPScore()
        {
            ((void(*)(ModeVariationLootGroup*))0x02C55380)(this);
        }
        void GetWeightedChestItems()
        {
            ((void(*)(ModeVariationLootGroup*))0x02C558C4)(this);
        }
        void GetPlayerEquipment()
        {
            ((void(*)(ModeVariationLootGroup*))0x02C55DC4)(this);
        }
        void __dt(bool disposing = true)
        {
            ((void(*)(ModeVariationLootGroup*,bool))0x02CDF114)(this, disposing);
        }
    };

    class ChestRefill
    {
    public:
        static ChestRefill *__ct(ChestRefill *ptr)
        {
            return ((ChestRefill*(*)(ChestRefill*))0x02C2FFA8)(ptr);
        }
    };

    class BlockData
    {
    public:
        static BlockData *__ct(BlockData *ptr)
        {
            return ((BlockData*(*)(BlockData*))0x02C301A4)(ptr);
        }
    };

    class TimerSpec
    {
    public:
        static TimerSpec *__ct(TimerSpec *ptr)
        {
            return ((TimerSpec*(*)(TimerSpec*))0x02C30728)(ptr);
        }
        static TimerSpec *__ct(TimerSpec *ptr, XmlObject const &arg2)
        {
            return ((TimerSpec*(*)(TimerSpec*,XmlObject const&))0x02C312B8)(ptr, arg2);
        }
        void SetDurationS(int arg1)
        {
            ((void(*)(TimerSpec*,int))0x02C60508)(this, arg1);
        }
        void TotalDurationS()
        {
            ((void(*)(TimerSpec*))0x02C60518)(this);
        }
        void TotalDurationMs()
        {
            ((void(*)(TimerSpec*))0x02C60534)(this);
        }
        void AnnounceEveryS(bool arg1)
        {
            ((void(*)(TimerSpec*,bool))0x02C60570)(this, arg1);
        }
        void AnnounceEveryMs(bool arg1)
        {
            ((void(*)(TimerSpec*,bool))0x02C605A8)(this, arg1);
        }
        void ChangeAnnounceAfterS()
        {
            ((void(*)(TimerSpec*))0x02C605E4)(this);
        }
        void ChangeAnnounceAfterMs()
        {
            ((void(*)(TimerSpec*))0x02C6065C)(this);
        }
    };

    class SoundSpec
    {
    public:
        static SoundSpec *__ct(SoundSpec *ptr)
        {
            return ((SoundSpec*(*)(SoundSpec*))0x02C318F0)(ptr);
        }
        static SoundSpec *__ct(SoundSpec *ptr, XmlObject const &arg2)
        {
            return ((SoundSpec*(*)(SoundSpec*,XmlObject const&))0x02C32470)(ptr, arg2);
        }
        void ForLast()
        {
            ((void(*)(SoundSpec*))0x02C60698)(this);
        }
        void Volume()
        {
            ((void(*)(SoundSpec*))0x02C606B8)(this);
        }
    };

    class FoodBalance
    {
    public:
        static FoodBalance *__ct(FoodBalance *ptr)
        {
            return ((FoodBalance*(*)(FoodBalance*))0x02C3368C)(ptr);
        }
        static FoodBalance *__ct(FoodBalance *ptr, FoodBalance const &arg2)
        {
            return ((FoodBalance*(*)(FoodBalance*,FoodBalance const&))0x02C33780)(ptr, arg2);
        }
    };

    class ChestItemsInfo
    {
    public:
        static ChestItemsInfo *__ct(ChestItemsInfo *ptr, ChestItemsInfo const &arg2)
        {
            return ((ChestItemsInfo*(*)(ChestItemsInfo*,ChestItemsInfo const&))0x02C37CE8)(ptr, arg2);
        }
        ChestItemsInfo &operator=(ChestItemsInfo const &arg1)
        {
            return ((ChestItemsInfo&(*)(ChestItemsInfo*,ChestItemsInfo const&))0x02C4182C)(this, arg1);
        }
    };

    class LootSetDef
    {
    public:
        static LootSetDef *__ct(LootSetDef *ptr)
        {
            return ((LootSetDef*(*)(LootSetDef*))0x02C3A218)(ptr);
        }
        void getLootGroup(const mstd::wstring &arg1)
        {
            ((void(*)(LootSetDef*,const mstd::wstring&))0x02C4ECF8)(this, arg1);
        }
        void getAttribute(const mstd::wstring &arg1, mstd::wstring &arg2)
        {
            ((void(*)(LootSetDef*,const mstd::wstring&,mstd::wstring&))0x02C5EEF4)(this, arg1, arg2);
        }
        void __dt(bool disposing = true)
        {
            ((void(*)(LootSetDef*,bool))0x02CDF640)(this, disposing);
        }
    };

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
    EMiniGameId minigameId;
    void *field_0xF0;
    void *field_0xF4;
    void *field_0xF8;
    void *field_0xFC;
    unsigned short field_0x100;
    unsigned short field_0x102;
    unsigned int field_0x104;
    bool field_0x108;
    bool field_0x109;
    bool field_0x10A;
    unsigned int field_0x10C;
    unsigned int field_0x110;
    unsigned int field_0x114;
    unsigned int field_0x118;
    void *field_0x11C;
    void *field_0x120;
    unsigned int field_0x124;
    bool canCraft;
    bool field_0x129;
    bool field_0x12A;
    bool field_0x12B;
    bool field_0x12C;
    bool field_0x12D;
    void *field_0x130;
    void *field_0x134;
    void *field_0x138;
    void *field_0x13C;
    void *field_0x140;
    void *field_0x144;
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
    bool field_0x188;
    bool field_0x189;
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

    void GetHostOption(eCustomGameModeHostOption arg1)
    {
        ((void(*)(MiniGameDef*,eCustomGameModeHostOption))0x02C226E0)(this, arg1);
    }
    int GetRoundCount()
    {
        return ((int(*)(MiniGameDef*))0x02C22738)(this);
    }
    void GetFinalRoundIndex()
    {
        ((void(*)(MiniGameDef*))0x02C22794)(this);
    }
    void GetGameVariant()
    {
        ((void(*)(MiniGameDef*))0x02C227D0)(this);
    }
    void HostOption_Bool(eCustomGameModeHostOption arg1, unsigned int arg2)
    {
        ((void(*)(MiniGameDef*,eCustomGameModeHostOption,unsigned int))0x02C2C1BC)(this, arg1, arg2);
    }
    void HostOption_Bool(eCustomGameModeHostOption arg1)
    {
        ((void(*)(MiniGameDef*,eCustomGameModeHostOption))0x02C2C1C8)(this, arg1);
    }
    void ArePointsActive()
    {
        ((void(*)(MiniGameDef*))0x02C2C228)(this);
    }
    void ArePowerupsActive()
    {
        ((void(*)(MiniGameDef*))0x02C2C23C)(this);
    }
    static void parseTimer(mstd::wstring &arg1)
    {
        ((void(*)(mstd::wstring&))0x02C2D998)(arg1);
    }
    static void parseSound(mstd::wstring &arg1)
    {
        ((void(*)(mstd::wstring&))0x02C2DE70)(arg1);
    }
    void parseFoodBalance(XmlObject const &arg1, FoodBalance *arg2)
    {
        ((void(*)(MiniGameDef*,XmlObject const&,FoodBalance*))0x02C34588)(this, arg1, arg2);
    }
    void parsePermissions(XmlObject const &arg1)
    {
        ((void(*)(MiniGameDef*,XmlObject const&))0x02C36010)(this, arg1);
    }
    void parseChestRefill(XmlObject const &arg1)
    {
        ((void(*)(MiniGameDef*,XmlObject const&))0x02C368FC)(this, arg1);
    }
    static void parseDistributionMethod(mstd::wstring &arg1)
    {
        ((void(*)(mstd::wstring&))0x02C3AC80)(arg1);
    }
    static void parseItemInstance(XmlObject const &arg1, int *arg2)
    {
        ((void(*)(XmlObject const&,int*))0x02C3CF58)(arg1, arg2);
    }
    static void parseKit(mstd::vector<ChestKitInfo> *arg1, XmlObject const &arg2)
    {
        ((void(*)(mstd::vector<ChestKitInfo>*,XmlObject const&))0x02C40D88)(arg1, arg2);
    }
    static void parseEquipment(PlayerEquipmentInfo &arg1, XmlObject const &arg2)
    {
        ((void(*)(PlayerEquipmentInfo&,XmlObject const&))0x02C41368)(arg1, arg2);
    }
    static void parseChestItem(mstd::vector<ChestItemsInfo> *arg1, XmlObject const &arg2)
    {
        ((void(*)(mstd::vector<ChestItemsInfo>*,XmlObject const&))0x02C421DC)(arg1, arg2);
    }
    void parseItemOverrideMap(int arg1, XmlObject const &arg2)
    {
        ((void(*)(MiniGameDef*,int,XmlObject const&))0x02C451EC)(this, arg1, arg2);
    }
    static void GetOptionType(eCustomGameModeHostOption arg1)
    {
        ((void(*)(eCustomGameModeHostOption))0x02C45A60)(arg1);
    }
    void parseMatchmakingFilter(XmlObject const &arg1)
    {
        ((void(*)(MiniGameDef*,XmlObject const&))0x02C48A84)(this, arg1);
    }
    void parseHostOptionSettings(XmlObject const &arg1)
    {
        ((void(*)(MiniGameDef*,XmlObject const&))0x02C48E48)(this, arg1);
    }
    void GetOptionsDefault(eCustomGameModeHostOption arg1)
    {
        ((void(*)(MiniGameDef*,eCustomGameModeHostOption))0x02C493E8)(this, arg1);
    }
    static MiniGameDef *__ct(MiniGameDef *ptr, XmlObject const &arg2)
    {
        return ((MiniGameDef*(*)(MiniGameDef*,XmlObject const&))0x02C49684)(ptr, arg2);
    }
    static MiniGameDef *__ct(MiniGameDef *ptr, EMiniGameId arg2)
    {
        return ((MiniGameDef*(*)(MiniGameDef*,EMiniGameId))0x02C4C958)(ptr, arg2);
    }
    static void parseMiniGameDef(XmlObject *arg1)
    {
        ((void(*)(XmlObject*))0x02C4CD18)(arg1);
    }
    static void MakeCRCTable()
    {
        ((void(*)())0x02C4CEF8)();
    }
    static void UpdateCRC(unsigned int arg1, unsigned char *arg2, int arg3)
    {
        ((void(*)(unsigned int,unsigned char*,int))0x02C4D1C0)(arg1, arg2, arg3);
    }
    static void CRC(unsigned char *arg1, int arg2)
    {
        ((void(*)(unsigned char*,int))0x02C4D340)(arg1, arg2);
    }
    void setCRC(unsigned int arg1)
    {
        ((void(*)(MiniGameDef*,unsigned int))0x02C4D37C)(this, arg1);
    }
    static void parseMiniGameDef(arrayWithLength<unsigned char> arg1)
    {
        ((void(*)(arrayWithLength<unsigned char>))0x02C4D384)(arg1);
    }
    static void parseMiniGameDef(mstd::wstring &arg1)
    {
        ((void(*)(mstd::wstring&))0x02C4D420)(arg1);
    }
    static void SetPlayerSettings(MiniGamePlayerSettings const &arg1)
    {
        ((void(*)(MiniGamePlayerSettings const&))0x02C4D830)(arg1);
    }
    static void GetPlayerSettings(MiniGamePlayerSettings &arg1)
    {
        ((void(*)(MiniGamePlayerSettings&))0x02C4D8B4)(arg1);
    }
    static void GetCustomGameModeReferenceById(EMiniGameId arg1)
    {
        ((void(*)(EMiniGameId))0x02C4D938)(arg1);
    }
    EMiniGameId GetId()
    {
        return ((EMiniGameId(*)(MiniGameDef*))0x02C4D960)(this);
    }
    void cleanUp()
    {
        ((void(*)(MiniGameDef*))0x02C4D968)(this);
    }
    void __dt(bool disposing = true)
    {
        ((void(*)(MiniGameDef*,bool))0x02C4E45C)(this, disposing);
    }
    static void StaticCtor()
    {
        ((void(*)())0x02C4E7CC)();
    }
    static void GetCustomGameModeById(EMiniGameId arg1, bool arg2)
    {
        ((void(*)(EMiniGameId,bool))0x02C4EA54)(arg1, arg2);
    }
    void getCurrentLootSet()
    {
        ((void(*)(MiniGameDef*))0x02C4EBF4)(this);
    }
    bool HasLootGroup(const mstd::wstring &arg1)
    {
        return ((bool(*)(MiniGameDef*,const mstd::wstring&))0x02C4ECA0)(this, arg1);
    }
    void PopulateContainers(mstd::vector<mc_boost::shared_ptr<Container>> const *arg1, const mstd::wstring &arg2)
    {
        ((void(*)(MiniGameDef*,mstd::vector<mc_boost::shared_ptr<Container>> const*,const mstd::wstring&))0x02C55AE4)(this, arg1, arg2);
    }
    void EquipPlayers(mstd::vector<mc_boost::shared_ptr<ServerPlayer>> *arg1)
    {
        ((void(*)(MiniGameDef*,mstd::vector<mc_boost::shared_ptr<ServerPlayer>>*))0x02C55DCC)(this, arg1);
    }
    static bool IsCustomGame(EMiniGameId arg1, MiniGamePlayerSettings const &arg2)
    {
        return ((bool(*)(EMiniGameId,MiniGamePlayerSettings const&))0x02C561EC)(arg1, arg2);
    }
    bool IsCustomGame()
    {
        return ((bool(*)(MiniGameDef*))0x02C56270)(this);
    }
    int GetOptionsCount(eCustomGameModeHostOption arg1)
    {
        return ((int(*)(MiniGameDef*,eCustomGameModeHostOption))0x02C56484)(this, arg1);
    }
    int GetGameVariantCount()
    {
        return ((int(*)(MiniGameDef*))0x02C56554)(this);
    }
    int GetLootSetCount()
    {
        return ((int(*)(MiniGameDef*))0x02C56568)(this);
    }
    void GetLootSetId()
    {
        ((void(*)(MiniGameDef*))0x02C5659C)(this);
    }
    void SetLootSet(int arg1)
    {
        ((void(*)(MiniGameDef*,int))0x02C565AC)(this, arg1);
    }
    void GetLootSetText(int arg1)
    {
        ((void(*)(MiniGameDef*,int))0x02C565C0)(this, arg1);
    }
    void GetLootSetText()
    {
        ((void(*)(MiniGameDef*))0x02C56CD8)(this);
    }
    void GetLootSetDescription(int arg1)
    {
        ((void(*)(MiniGameDef*,int))0x02C56D38)(this, arg1);
    }
    void GetDefaultPlayerSettings()
    {
        ((void(*)(MiniGameDef*))0x02C57450)(this);
    }
    void GetPlayerSettingsPacket()
    {
        ((void(*)(MiniGameDef*))0x02C57478)(this);
    }
    void getVersionString()
    {
        ((void(*)(MiniGameDef*))0x02C57A7C)(this);
    }
    bool IsCRCValid()
    {
        return ((bool(*)(MiniGameDef*))0x02C57C70)(this);
    }
    bool HasPermission(MC_UNDEFINED_TYPE(EBuildMode) arg1, mstd::vector<int> const &arg2, int arg3)
    {
        return ((bool(*)(MiniGameDef*,MC_UNDEFINED_TYPE(EBuildMode),mstd::vector<int> const&,int))0x02C57CC4)(this, arg1, arg2, arg3);
    }
    bool MayPlace(int arg1)
    {
        return ((bool(*)(MiniGameDef*,int))0x02C57D2C)(this, arg1);
    }
    bool MayDestroy(int arg1)
    {
        return ((bool(*)(MiniGameDef*,int))0x02C57D8C)(this, arg1);
    }
    bool MayUse(int arg1)
    {
        return ((bool(*)(MiniGameDef*,int))0x02C57DEC)(this, arg1);
    }
    bool MayUseBlock(int arg1)
    {
        return ((bool(*)(MiniGameDef*,int))0x02C57E4C)(this, arg1);
    }
    bool CanAutoStart()
    {
        return ((bool(*)(MiniGameDef*))0x02C57EAC)(this);
    }
    void ShowInvulnerableEffect()
    {
        ((void(*)(MiniGameDef*))0x02C57EB4)(this);
    }
    void LockedInventory()
    {
        ((void(*)(MiniGameDef*))0x02C57EBC)(this);
    }
    void ShowdownAnnouncements()
    {
        ((void(*)(MiniGameDef*))0x02C57EC4)(this);
    }
    void AllowPvP()
    {
        ((void(*)(MiniGameDef*))0x02C57ECC)(this);
    }
    void GetTutorialsEnabled()
    {
        ((void(*)(MiniGameDef*))0x02C57ED4)(this);
    }
    void GetShowNametags()
    {
        ((void(*)(MiniGameDef*))0x02C57EDC)(this);
    }
    void GetDamageIndicatorDelay()
    {
        ((void(*)(MiniGameDef*))0x02C57EEC)(this);
    }
    void LoadOnlyActiveAreaChunks()
    {
        ((void(*)(MiniGameDef*))0x02C57EF4)(this);
    }
    void GetLivesPerRound()
    {
        ((void(*)(MiniGameDef*))0x02C57EFC)(this);
    }
    int GetTeamCount()
    {
        return ((int(*)(MiniGameDef*))0x02C57F0C)(this);
    }
    bool IsTeamBasedSpawn()
    {
        return ((bool(*)(MiniGameDef*))0x02C57F1C)(this);
    }
    bool IsCheckpointBasedSpawn()
    {
        return ((bool(*)(MiniGameDef*))0x02C57F2C)(this);
    }
    bool HasSpectatorParticipation()
    {
        return ((bool(*)(MiniGameDef*))0x02C57F3C)(this);
    }
    bool IsSmallInventoryEnabled()
    {
        return ((bool(*)(MiniGameDef*))0x02C57F90)(this);
    }
    void GetMaxPlayersForSmallMaps()
    {
        ((void(*)(MiniGameDef*))0x02C57FA0)(this);
    }
    bool IsTakeEverythingEnabled()
    {
        return ((bool(*)(MiniGameDef*))0x02C57FA8)(this);
    }
    bool IsChestRefillEnabled()
    {
        return ((bool(*)(MiniGameDef*))0x02C57FB8)(this);
    }
    void ForceSpectateModeFollow()
    {
        ((void(*)(MiniGameDef*))0x02C57FC8)(this);
    }
    void SupressGameModeMessages()
    {
        ((void(*)(MiniGameDef*))0x02C58000)(this);
    }
    void GetFoodBalance()
    {
        ((void(*)(MiniGameDef*))0x02C5819C)(this);
    }
    void getMaxFood(int arg1)
    {
        ((void(*)(MiniGameDef*,int))0x02C5821C)(this, arg1);
    }
    void getMaxSaturation(float arg1)
    {
        ((void(*)(MiniGameDef*,float))0x02C5826C)(this, arg1);
    }
    void getStartSaturation(float arg1)
    {
        ((void(*)(MiniGameDef*,float))0x02C582CC)(this, arg1);
    }
    void getExhaustionDrop(float arg1)
    {
        ((void(*)(MiniGameDef*,float))0x02C5832C)(this, arg1);
    }
    int getHealthTickCount(int arg1)
    {
        return ((int(*)(MiniGameDef*,int))0x02C5838C)(this, arg1);
    }
    void getHealthTickCountSaturated(int arg1)
    {
        ((void(*)(MiniGameDef*,int))0x02C583DC)(this, arg1);
    }
    void getHealLevel(int arg1)
    {
        ((void(*)(MiniGameDef*,int))0x02C5842C)(this, arg1);
    }
    void getStarveLevel(int arg1)
    {
        ((void(*)(MiniGameDef*,int))0x02C5847C)(this, arg1);
    }
    void getSprintLevel(int arg1)
    {
        ((void(*)(MiniGameDef*,int))0x02C584CC)(this, arg1);
    }
    void getExhaustionHeal(float arg1)
    {
        ((void(*)(MiniGameDef*,float))0x02C5851C)(this, arg1);
    }
    void getExhaustionJump(float arg1)
    {
        ((void(*)(MiniGameDef*,float))0x02C5857C)(this, arg1);
    }
    void getExhaustionSprintJump(float arg1)
    {
        ((void(*)(MiniGameDef*,float))0x02C585DC)(this, arg1);
    }
    void getExhaustionMine(float arg1)
    {
        ((void(*)(MiniGameDef*,float))0x02C5863C)(this, arg1);
    }
    void getExhaustionAttack(float arg1)
    {
        ((void(*)(MiniGameDef*,float))0x02C5869C)(this, arg1);
    }
    void getExhaustionWalk(float arg1)
    {
        ((void(*)(MiniGameDef*,float))0x02C586FC)(this, arg1);
    }
    void getExhaustionSprint(float arg1)
    {
        ((void(*)(MiniGameDef*,float))0x02C5875C)(this, arg1);
    }
    void getExhaustionSneak(float arg1)
    {
        ((void(*)(MiniGameDef*,float))0x02C587BC)(this, arg1);
    }
    void getExhaustionSwim(float arg1)
    {
        ((void(*)(MiniGameDef*,float))0x02C5881C)(this, arg1);
    }
    void getExhaustionIdle(float arg1)
    {
        ((void(*)(MiniGameDef*,float))0x02C5887C)(this, arg1);
    }
    void getCentralRefillChance()
    {
        ((void(*)(MiniGameDef*))0x02C588DC)(this);
    }
    void getOuterRefillChance()
    {
        ((void(*)(MiniGameDef*))0x02C588F8)(this);
    }
    void getHVRefillChance()
    {
        ((void(*)(MiniGameDef*))0x02C58914)(this);
    }
    void getNumberOfChestsToRefill()
    {
        ((void(*)(MiniGameDef*))0x02C58930)(this);
    }
    void getMinPlayerDistanceToEffectChance()
    {
        ((void(*)(MiniGameDef*))0x02C5894C)(this);
    }
    void getMaxPlayerDistanceToEffectChance()
    {
        ((void(*)(MiniGameDef*))0x02C58968)(this);
    }
    void getCentralLootGroup()
    {
        ((void(*)(MiniGameDef*))0x02C58984)(this);
    }
    void getOuterLootGroup()
    {
        ((void(*)(MiniGameDef*))0x02C58A98)(this);
    }
    void getHVLootGroup()
    {
        ((void(*)(MiniGameDef*))0x02C58BAC)(this);
    }
    void getEquipmentForSlot(EquipmentSlot::EIndex arg1)
    {
        ((void(*)(MiniGameDef*,EquipmentSlot::EIndex))0x02C58CC0)(this, arg1);
    }
    void GetStartConditions()
    {
        ((void(*)(MiniGameDef*))0x02C58E8C)(this);
    }
    void GetEndConditions()
    {
        ((void(*)(MiniGameDef*))0x02C58E94)(this);
    }
    void GetPostGameConditions()
    {
        ((void(*)(MiniGameDef*))0x02C58E9C)(this);
    }
    void GetShowdownConditions()
    {
        ((void(*)(MiniGameDef*))0x02C58EA4)(this);
    }
    void GetOptionsList(eCustomGameModeHostOption arg1)
    {
        ((void(*)(MiniGameDef*,eCustomGameModeHostOption))0x02C58EAC)(this, arg1);
    }
    void HostOption_Category(eCustomGameModeHostOption arg1, unsigned int arg2)
    {
        ((void(*)(MiniGameDef*,eCustomGameModeHostOption,unsigned int))0x02C58EE4)(this, arg1, arg2);
    }
    void HostOption_Category(eCustomGameModeHostOption arg1)
    {
        ((void(*)(MiniGameDef*,eCustomGameModeHostOption))0x02C58F28)(this, arg1);
    }
    void GetSpectateMode()
    {
        ((void(*)(MiniGameDef*))0x02C58F88)(this);
    }
    void GetSpectateEntity()
    {
        ((void(*)(MiniGameDef*))0x02C58FB0)(this);
    }
    void getDifficulty()
    {
        ((void(*)(MiniGameDef*))0x02C59018)(this);
    }
    void getPlayerGameType()
    {
        ((void(*)(MiniGameDef*))0x02C5907C)(this);
    }
    void getPlayerAbilities()
    {
        ((void(*)(MiniGameDef*))0x02C590DC)(this);
    }
    void getTimerSpec(int arg1)
    {
        ((void(*)(MiniGameDef*,int))0x02C59280)(this, arg1);
    }
    void getSoundSpec(MC_UNDEFINED_TYPE(EGameModeSound) arg1)
    {
        ((void(*)(MiniGameDef*,MC_UNDEFINED_TYPE(EGameModeSound)))0x02C594AC)(this, arg1);
    }
    void getBaseDamage(int arg1, double arg2)
    {
        ((void(*)(MiniGameDef*,int,double))0x02C596D4)(this, arg1, arg2);
    }
    void getNutrition(int arg1, int arg2)
    {
        ((void(*)(MiniGameDef*,int,int))0x02C596E8)(this, arg1, arg2);
    }
    void getSaturationModifier(int arg1, float arg2)
    {
        ((void(*)(MiniGameDef*,int,float))0x02C59890)(this, arg1, arg2);
    }
    void getPotionDuration(int arg1, int arg2)
    {
        ((void(*)(MiniGameDef*,int,int))0x02C598A4)(this, arg1, arg2);
    }
    void getLingeringDuration(int arg1, int arg2)
    {
        ((void(*)(MiniGameDef*,int,int))0x02C598B8)(this, arg1, arg2);
    }
    void getThrowPower(unsigned long long arg1, double arg2)
    {
        ((void(*)(MiniGameDef*,unsigned long long,double))0x02C598CC)(this, arg1, arg2);
    }
    void getThrowAngle(unsigned long long arg1, double arg2)
    {
        ((void(*)(MiniGameDef*,unsigned long long,double))0x02C59AAC)(this, arg1, arg2);
    }
    bool shouldTickBlocks()
    {
        return ((bool(*)(MiniGameDef*))0x02C59BCC)(this);
    }
    bool shouldTickBlock(int arg1)
    {
        return ((bool(*)(MiniGameDef*,int))0x02C59D7C)(this, arg1);
    }
    bool canLavaConvertWater()
    {
        return ((bool(*)(MiniGameDef*))0x02C59DA4)(this);
    }
    bool canTntDestroyBlocks()
    {
        return ((bool(*)(MiniGameDef*))0x02C59DC0)(this);
    }
    void CurrentHostOptionVersion()
    {
        ((void(*)(MiniGameDef*))0x02C59E18)(this);
    }
    void HostOption_Time(eCustomGameModeHostOption arg1, unsigned int arg2)
    {
        ((void(*)(MiniGameDef*,eCustomGameModeHostOption,unsigned int))0x02C59E20)(this, arg1, arg2);
    }
    void GetValueText(eCustomGameModeHostOption arg1, int arg2)
    {
        ((void(*)(MiniGameDef*,eCustomGameModeHostOption,int))0x02C59E64)(this, arg1, arg2);
    }
    static void getComparisonImageForGameMode(EMiniGameId arg1)
    {
        ((void(*)(EMiniGameId))0x02C5B9A0)(arg1);
    }
    static void GetVariantIconPath(EMiniGameId arg1, unsigned int arg2)
    {
        ((void(*)(EMiniGameId,unsigned int))0x02C5BBA0)(arg1, arg2);
    }
    void SetHostOption(eCustomGameModeHostOption arg1, unsigned int arg2)
    {
        ((void(*)(MiniGameDef*,eCustomGameModeHostOption,unsigned int))0x02C5BC80)(this, arg1, arg2);
    }
    void HostOption_Time(eCustomGameModeHostOption arg1)
    {
        ((void(*)(MiniGameDef*,eCustomGameModeHostOption))0x02C5BD38)(this, arg1);
    }
    void GetHostOptionIndexFrom_Time(eCustomGameModeHostOption arg1, int arg2)
    {
        ((void(*)(MiniGameDef*,eCustomGameModeHostOption,int))0x02C5BEA8)(this, arg1, arg2);
    }
    void GetHostOptionIndexFrom_Category(eCustomGameModeHostOption arg1, int arg2)
    {
        ((void(*)(MiniGameDef*,eCustomGameModeHostOption,int))0x02C5BF78)(this, arg1, arg2);
    }
    void GetHostOptionIndexFrom_Bool(eCustomGameModeHostOption arg1, bool arg2)
    {
        ((void(*)(MiniGameDef*,eCustomGameModeHostOption,bool))0x02C5C048)(this, arg1, arg2);
    }
    void GetHostOptionIndexFromValue(eCustomGameModeHostOption arg1, int arg2)
    {
        ((void(*)(MiniGameDef*,eCustomGameModeHostOption,int))0x02C5C050)(this, arg1, arg2);
    }
    void GetOptionMin(eCustomGameModeHostOption arg1, bool arg2)
    {
        ((void(*)(MiniGameDef*,eCustomGameModeHostOption,bool))0x02C5C168)(this, arg1, arg2);
    }
    void GetOptionMax(eCustomGameModeHostOption arg1)
    {
        ((void(*)(MiniGameDef*,eCustomGameModeHostOption))0x02C5C190)(this, arg1);
    }
    void AllowSmallSkins()
    {
        ((void(*)(MiniGameDef*))0x02C5C1F0)(this);
    }
    void GetFoodBalanceIndexText(int arg1)
    {
        ((void(*)(MiniGameDef*,int))0x02C5C264)(this, arg1);
    }
    void GetFoodBalanceIndexDescription(int arg1)
    {
        ((void(*)(MiniGameDef*,int))0x02C5C764)(this, arg1);
    }
    void SetDisabledEditActions(bool arg1)
    {
        ((void(*)(MiniGameDef*,bool))0x02C5CC64)(this, arg1);
    }
    void EditActionsDisabled()
    {
        ((void(*)(MiniGameDef*))0x02C5CC6C)(this);
    }
    void GetItemRespawnTime()
    {
        ((void(*)(MiniGameDef*))0x02C5CC74)(this);
    }
    bool IsShowdownEnabled()
    {
        return ((bool(*)(MiniGameDef*))0x02C5CC7C)(this);
    }
    bool CanCraft()
    {
        return ((bool(*)(MiniGameDef*))0x02C5CC84)(this);
    }
    bool HasMultipleRounds()
    {
        return ((bool(*)(MiniGameDef*))0x02C5CC8C)(this);
    }
    static void addWeightedChestItem(mstd::vector<ChestItemsInfo> *arg1, mc_boost::shared_ptr<ItemInstance> arg2, unsigned int arg3, unsigned int arg4, unsigned int arg5)
    {
        ((void(*)(mstd::vector<ChestItemsInfo>*,mc_boost::shared_ptr<ItemInstance>,unsigned int,unsigned int,unsigned int))0x02C5CCC4)(arg1, arg2, arg3, arg4, arg5);
    }
    static void addChestItem(mstd::vector<ChestItemsInfo> *arg1, mc_boost::shared_ptr<ItemInstance> arg2, unsigned int arg3, unsigned int arg4, unsigned int arg5, unsigned int arg6, unsigned int arg7)
    {
        ((void(*)(mstd::vector<ChestItemsInfo>*,mc_boost::shared_ptr<ItemInstance>,unsigned int,unsigned int,unsigned int,unsigned int,unsigned int))0x02C5CE94)(arg1, arg2, arg3, arg4, arg5, arg6, arg7);
    }
    int GetName()
    {
        return ((int(*)(MiniGameDef*))0x02C5D9C4)(this);
    }
    static void GetHostOptionStringId(eCustomGameModeHostOption arg1)
    {
        ((void(*)(eCustomGameModeHostOption))0x02C5D9F4)(arg1);
    }
    void AddLabelForOption(mstd::vector<HtmlString> &arg1, eCustomGameModeHostOption arg2, unsigned int arg3)
    {
        ((void(*)(MiniGameDef*,mstd::vector<HtmlString>&,eCustomGameModeHostOption,unsigned int))0x02C5DA48)(this, arg1, arg2, arg3);
    }
    void GetGameSettingsDescription(mstd::vector<HtmlString> &arg1, unsigned int arg2)
    {
        ((void(*)(MiniGameDef*,mstd::vector<HtmlString>&,unsigned int))0x02C5DC1C)(this, arg1, arg2);
    }
    void SetDefaultMatchmakingSearchData(bool arg1, LaunchMoreOptionsMenuInitData *arg2)
    {
        ((void(*)(MiniGameDef*,bool,LaunchMoreOptionsMenuInitData*))0x02C5DF5C)(this, arg1, arg2);
    }
    bool HasFeatureSeasonalMaps()
    {
        return ((bool(*)(MiniGameDef*))0x02C5E130)(this);
    }
    bool HasFeatureKeepInventory()
    {
        return ((bool(*)(MiniGameDef*))0x02C5E144)(this);
    }
    void SetGameSettingsFromMatchmakingFilter(LaunchMoreOptionsMenuInitData *arg1)
    {
        ((void(*)(MiniGameDef*,LaunchMoreOptionsMenuInitData*))0x02C5E158)(this, arg1);
    }
    void CalculateMatchmakingData(bool arg1, LaunchMoreOptionsMenuInitData *arg2, unsigned int **arg3, unsigned int **arg4)
    {
        ((void(*)(MiniGameDef*,bool,LaunchMoreOptionsMenuInitData*,unsigned int**,unsigned int**))0x02C5E7A8)(this, arg1, arg2, arg3, arg4);
    }
    void CalculateJoiningMatchmakingData(LaunchMoreOptionsMenuInitData *arg1, unsigned int **arg2, unsigned int **arg3)
    {
        ((void(*)(MiniGameDef*,LaunchMoreOptionsMenuInitData*,unsigned int**,unsigned int**))0x02C5E8C4)(this, arg1, arg2, arg3);
    }
    void CalculateHostingMatchmakingData(LaunchMoreOptionsMenuInitData *arg1, unsigned int **arg2)
    {
        ((void(*)(MiniGameDef*,LaunchMoreOptionsMenuInitData*,unsigned int**))0x02C5E8E4)(this, arg1, arg2);
    }
    void AllowsUGC()
    {
        ((void(*)(MiniGameDef*))0x02C5E928)(this);
    }
    bool HasMultipleMaps()
    {
        return ((bool(*)(MiniGameDef*))0x02C5EB54)(this);
    }
    bool HasMultipleVariants()
    {
        return ((bool(*)(MiniGameDef*))0x02C5ECBC)(this);
    }
    void VotableType()
    {
        ((void(*)(MiniGameDef*))0x02C5ED6C)(this);
    }
    bool HasRoundLengthOption()
    {
        return ((bool(*)(MiniGameDef*))0x02C5EE14)(this);
    }
    bool HasGameVariants()
    {
        return ((bool(*)(MiniGameDef*))0x02C5EE50)(this);
    }
    bool HasCentralSpawnOption()
    {
        return ((bool(*)(MiniGameDef*))0x02C5EE8C)(this);
    }
    bool HasTeamGameOption()
    {
        return ((bool(*)(MiniGameDef*))0x02C5EEA0)(this);
    }
    bool IsHUDDisabled()
    {
        return ((bool(*)(MiniGameDef*))0x02C5EEB4)(this);
    }
    void ArePortalsDisabled()
    {
        ((void(*)(MiniGameDef*))0x02C5EED8)(this);
    }
    bool IsBatSqueakDisabled()
    {
        return ((bool(*)(MiniGameDef*))0x02C5EEE0)(this);
    }
    int GetLayerCount()
    {
        return ((int(*)(MiniGameDef*))0x02C5F000)(this);
    }
    void GetLayerScale(float arg1)
    {
        ((void(*)(MiniGameDef*,float))0x02C5F160)(this, arg1);
    }
    void GetMapSizeOverride()
    {
        ((void(*)(MiniGameDef*))0x02C5F1C8)(this);
    }
    void GetMapSizeOverrideText(int arg1)
    {
        ((void(*)(MiniGameDef*,int))0x02C5F210)(this, arg1);
    }
    void getTextureName()
    {
        ((void(*)(MiniGameDef*))0x02C5F458)(this);
    }
    void getIcon()
    {
        ((void(*)(MiniGameDef*))0x02C5F65C)(this);
    }
    bool HasFeatureLookBack()
    {
        return ((bool(*)(MiniGameDef*))0x02C5F7E8)(this);
    }
    bool HasFeatureStartCameraAnimation()
    {
        return ((bool(*)(MiniGameDef*))0x02C5F7FC)(this);
    }
    bool HasFeatureFinishLineSoundEffect()
    {
        return ((bool(*)(MiniGameDef*))0x02C5F810)(this);
    }
    bool HasFeatureCheckpoints()
    {
        return ((bool(*)(MiniGameDef*))0x02C5F824)(this);
    }
    bool HasFeatureClouds()
    {
        return ((bool(*)(MiniGameDef*))0x02C5F838)(this);
    }
    bool HasFeatureCustomBeacons()
    {
        return ((bool(*)(MiniGameDef*))0x02C5F84C)(this);
    }
    bool HasFeatureDirectionalFireworks()
    {
        return ((bool(*)(MiniGameDef*))0x02C5F860)(this);
    }
    bool HasFeatureFairExplosions()
    {
        return ((bool(*)(MiniGameDef*))0x02C5F874)(this);
    }
    bool HasFeatureReducedKnockback()
    {
        return ((bool(*)(MiniGameDef*))0x02C5F888)(this);
    }
    bool HasFeatureArrowCanKnockback()
    {
        return ((bool(*)(MiniGameDef*))0x02C5FA14)(this);
    }
    bool HasFeatureSplashLevitatePotions()
    {
        return ((bool(*)(MiniGameDef*))0x02C5FBA0)(this);
    }
    bool HasFeatureShorterHitbox()
    {
        return ((bool(*)(MiniGameDef*))0x02C5FD2C)(this);
    }
    bool HasFeatureGhostThroughProjectiles()
    {
        return ((bool(*)(MiniGameDef*))0x02C5FD40)(this);
    }
    bool HasFeatureProjectilesBreakBlocks()
    {
        return ((bool(*)(MiniGameDef*))0x02C5FFEC)(this);
    }
    bool HasFeatureThrownProjectilesAreFireImmune()
    {
        return ((bool(*)(MiniGameDef*))0x02C60000)(this);
    }
    bool HasFeatureAutoElytraFly()
    {
        return ((bool(*)(MiniGameDef*))0x02C60014)(this);
    }
    bool HasFeatureInvertedExplodingGrenades()
    {
        return ((bool(*)(MiniGameDef*))0x02C601A0)(this);
    }
    bool HasFeatureLessExplosionParticles()
    {
        return ((bool(*)(MiniGameDef*))0x02C6032C)(this);
    }
    bool HasFeatureElytraFlyingOnSpawn()
    {
        return ((bool(*)(MiniGameDef*))0x02C60340)(this);
    }
    bool HasFeatureOverrideHandSwing()
    {
        return ((bool(*)(MiniGameDef*))0x02C60354)(this);
    }
    bool HasFeatureReducedParticles()
    {
        return ((bool(*)(MiniGameDef*))0x02C60368)(this);
    }
    bool HasFeatureSnowballAwards()
    {
        return ((bool(*)(MiniGameDef*))0x02C6037C)(this);
    }
};
MC_CHECK_SIZE(MiniGameDef, 0x330);

} // namespace mc
