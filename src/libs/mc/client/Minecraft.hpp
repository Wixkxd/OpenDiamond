#pragma once

#include <libs/mc/client/file/File.hpp>
#include <libs/mc/world/gamemode/minigames/MiniGameDef.hpp>
#include <libs/mc/internal/boost/shared_ptr.hpp>
#include <libs/mc/internal/std/string.hpp>

#include <cstdint>

#define operation_prohibited *(bool *) 0x10A09370 // TODO: 将来的にリファクタリング

namespace mc
{

class BlockColors;
class BlockEntity;
class BlockRenderer;
class Canvas;
class ClientMasterGameMode;
class ClientPacketListener;
class ColourTable;
class Component;
class DataFixUpper;
class Entity;
class EntityRenderDispatcher;
class Font;
class GameMode;
class GameRenderer;
class GhostController;
class Gui;
class HitResult;
class ItemColors;
class ItemInHandRenderer;
class ItemInstance;
class ItemRenderer;
class Level;
class LevelRenderer;
class LevelSource;
class MaterialTable;
class MinecraftApplet;
class MiniGameDef;
class MultiPlayerGameMode;
class MultiPlayerLevel;
class MultiplayerLocalPlayer;
class Options;
class Player;
class Screen;
class SoundEngine;
class StructureManager;
class TexturePackRepository;
class Textures;
class Timer;

class Minecraft
{
public:
    DataFixUpper *dataFixer;
    MultiPlayerGameMode *multiPlayerGameMode;
    unsigned int field_0x8;
    unsigned int field_0xC;
    unsigned int field_0x10;
    unsigned int field_0x14;
    unsigned int field_0x18;
    unsigned int field_0x1C;
    Timer *timer;
    unsigned int field_0x24;
    unsigned int field_0x28;
    Level *overworld;
    LevelRenderer *levelRenderer;
    mc_boost::shared_ptr<MultiplayerLocalPlayer> thePlayer;
    Level **levels; // 0~2
    unsigned int field_0x40;
    mc_boost::shared_ptr<MultiplayerLocalPlayer> mpLocalPlayers[4];
    MultiPlayerGameMode *gameModes[4];
    unsigned int localPlayerIdx;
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
    mc_boost::shared_ptr<Entity> cameraEntity;
    mc_boost::shared_ptr<Entity> targetEntity;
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
    Textures *textures;
    Font *font;
    unsigned int field_0x108;
    unsigned int field_0x10C;
    unsigned int field_0x110;
    GameRenderer *gameRenderer;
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
    HitResult *hitResult;
    Options *options;
    unsigned int field_0x154;
    SoundEngine *soundEngine;
    unsigned int field_0x15C;
    TexturePackRepository *texturePackRepository;
    File file;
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
    unsigned int currentLevelId;
    unsigned int field_0x244;
    unsigned int field_0x248;
    unsigned int field_0x24C;
    ClientMasterGameMode *clientMasterGameMode;
    unsigned int field_0x254;
    unsigned int field_0x258;
    unsigned int field_0x25C;
    unsigned int field_0x260;
    unsigned int field_0x264;

    BlockRenderer *getBlockRenderer()
    {
        return ((BlockRenderer*(*)(Minecraft*))0x03166810)(this);
    }
    static Minecraft *GetInstance()
    {
        return ((Minecraft*(*)())0x03166818)();
    }
    static Minecraft *OB_GetInstance();
    ItemInHandRenderer *getItemInHandRenderer()
    {
        return ((ItemInHandRenderer*(*)(Minecraft*))0x03166DFC)(this);
    }
    static int64_t currentTimeMillis()
    {
        return ((int64_t(*)())0x03166E04)();
    }
    EntityRenderDispatcher *getEntityRenderDispatcher()
    {
        return ((EntityRenderDispatcher*(*)(Minecraft*))0x0316DF90)(this);
    }
    void getFrameTime()
    {
        ((void(*)(Minecraft*))0x031701B0)(this);
    }
    ItemRenderer *getItemRenderer()
    {
        return ((ItemRenderer*(*)(Minecraft*))0x03176FF8)(this);
    }
    ColourTable *getColourTable()
    {
        return ((ColourTable*(*)(Minecraft*))0x0317CFAC)(this);
    }
    static Minecraft *__ct(Minecraft *ptr, Component *arg2, Canvas *arg3, MinecraftApplet *arg4, int arg5, int arg6, bool arg7)
    {
        return ((Minecraft*(*)(Minecraft*,Component*,Canvas*,MinecraftApplet*,int,int,bool))0x03184BCC)(ptr, arg2, arg3, arg4, arg5, arg6, arg7);
    }
    DataFixUpper *getFixerUpper()
    {
        return ((DataFixUpper*(*)(Minecraft*))0x03185440)(this);
    }
    void setScreen(Screen *arg1)
    {
        ((void(*)(Minecraft*,Screen*))0x03189944)(this, arg1);
    }
    void init()
    {
        ((void(*)(Minecraft*))0x03189BF8)(this);
    }
    static void levelTickUpdateFunc(void *arg1)
    {
        ((void(*)(void*))0x0318A968)(arg1);
    }
    void checkViewportAssignment(int arg1)
    {
        ((void(*)(Minecraft*,int))0x0318B1C8)(this, arg1);
    }
    void updatePlayerViewportAssignments()
    {
        ((void(*)(Minecraft*))0x0318B7F0)(this);
    }
    void addLocalPlayer(int arg1)
    {
        ((void(*)(Minecraft*,int))0x0318C2C0)(this, arg1);
    }
    void addPendingLocalConnection(int arg1, ClientPacketListener *arg2)
    {
        ((void(*)(Minecraft*,int,ClientPacketListener*))0x0318C860)(this, arg1, arg2);
    }
    Level *getLevel(int levelId)
    {
        return ((Level*(*)(Minecraft*,int))0x0318C878)(this, levelId);
    }
    MiniGameDef *GetMiniGame()
    {
        return ((MiniGameDef*(*)(Minecraft*))0x0318D014)(this);
    }
    ClientMasterGameMode *GetClientMasterGameMode()
    {
        return ((ClientMasterGameMode*(*)(Minecraft*))0x0318D01C)(this);
    }
    static bool InMiniGame(EMiniGameId minigameId = EMiniGameId::NORMAL_WORLD, bool unk_b0 = true)
    {
        return ((bool(*)(EMiniGameId,bool))0x0318D024)(minigameId, unk_b0);
    }
    void playerStartedTutorial(int arg1)
    {
        ((void(*)(Minecraft*,int))0x0318D160)(this, arg1);
    }
    void getCameraEntity(mc_boost::shared_ptr<mc::Entity> &result)
    {
        ((void(*)(Minecraft*,mc_boost::shared_ptr<mc::Entity>&))0x0318E328)(this, result);
    }
    mc_boost::shared_ptr<mc::Entity> getCameraEntity()
    {
        mc_boost::shared_ptr<mc::Entity> result;
        getCameraEntity(result);
        return result;
    }
    void createExtraLocalPlayer(int arg1, const mstd::wstring &arg2, int arg3, int arg4, ClientPacketListener *arg5, MultiPlayerLevel *arg6, int arg7, int arg8)
    {
        ((void(*)(Minecraft*,int,const mstd::wstring&,int,int,ClientPacketListener*,MultiPlayerLevel*,int,int))0x0318F204)(this, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8);
    }
    void createPrimaryLocalPlayer(int arg1)
    {
        ((void(*)(Minecraft*,int))0x03190444)(this, arg1);
    }
    void setLocalPlayerIdx(int index)
    {
        ((void(*)(Minecraft*,int))0x03190654)(this, index);
    }
    int getLocalPlayerIdx()
    {
        return ((int(*)(Minecraft*))0x031909DC)(this);
    }
    void playerLeftTutorial(int arg1)
    {
        ((void(*)(Minecraft*,int))0x03190EF0)(this, arg1);
    }
    void removeLocalPlayerIdx(int arg1)
    {
        ((void(*)(Minecraft*,int))0x03191300)(this, arg1);
    }
    void storeExtraLocalPlayer(int arg1)
    {
        ((void(*)(Minecraft*,int))0x03191E10)(this, arg1);
    }
    void clearConnectionFailed()
    {
        ((void(*)(Minecraft*))0x0319211C)(this);
    }
    LevelSource *getLevelSource()
    {
        return ((LevelSource*(*)(Minecraft*))0x03192158)(this);
    }
    void forceStatsSave(int arg1)
    {
        ((void(*)(Minecraft*,int))0x03192160)(this, arg1);
    }
    void setLevel(MultiPlayerLevel *arg1, int arg2, mc_boost::shared_ptr<Player> arg3, bool arg4, bool arg5)
    {
        ((void(*)(Minecraft*,MultiPlayerLevel*,int,mc_boost::shared_ptr<Player>,bool,bool))0x03192324)(this, arg1, arg2, arg3, arg4, arg5);
    }
    void destroy()
    {
        ((void(*)(Minecraft*))0x03193D90)(this);
    }
    void run()
    {
        ((void(*)(Minecraft*))0x03193E94)(this);
    }
    bool isTutorial()
    {
        return ((bool(*)(Minecraft*))0x03193EAC)(this);
    }
    static bool InGame_SignInReturned(void *arg1, bool arg2, int arg3, int arg4)
    {
        return ((bool(*)(void*,bool,int,int))0x03193EBC)(arg1, arg2, arg3, arg4);
    }
    static void addCustomNbtData(mc_boost::shared_ptr<ItemInstance> arg1, mc_boost::shared_ptr<BlockEntity> arg2)
    {
        ((void(*)(mc_boost::shared_ptr<ItemInstance>,mc_boost::shared_ptr<BlockEntity>))0x03197EEC)(arg1, arg2);
    }
    void tickAllConnections()
    {
        ((void(*)(Minecraft*))0x031A4274)(this);
    }
    void tick(bool arg1, bool arg2)
    {
        ((void(*)(Minecraft*,bool,bool))0x031A44D4)(this, arg1, arg2);
    }
    void renderInfoBars()
    {
        ((void(*)(Minecraft*))0x031AABAC)(this);
    }
    void renderChunkInfoMap()
    {
        ((void(*)(Minecraft*))0x031AAC18)(this);
    }
    void run_middle()
    {
        ((void(*)(Minecraft*))0x031AAC84)(this);
    }
    void emergencySave()
    {
        ((void(*)(Minecraft*))0x031AE588)(this);
    }
    void stop()
    {
        ((void(*)(Minecraft*))0x031AE698)(this);
    }
    void reloadSound()
    {
        ((void(*)(Minecraft*))0x031AE6A4)(this);
    }
    bool isClientSide()
    {
        return ((bool(*)(Minecraft*))0x031AE710)(this);
    }
    void releaseLevel(int arg1)
    {
        ((void(*)(Minecraft*,int))0x031AE738)(this, arg1);
    }
    void forceaddLevel(MultiPlayerLevel *arg1)
    {
        ((void(*)(Minecraft*,MultiPlayerLevel*))0x031AE80C)(this, arg1);
    }
    void prepareLevel(int arg1)
    {
        ((void(*)(Minecraft*,int))0x031AE8BC)(this, arg1);
    }
    void respawnPlayer(int arg1, int arg2, int arg3, bool arg4)
    {
        ((void(*)(Minecraft*,int,int,int,bool))0x031AFF80)(this, arg1, arg2, arg3, arg4);
    }
    static void startAndConnectTo(const mstd::wstring &arg1, const mstd::wstring &arg2, const mstd::wstring &arg3)
    {
        ((void(*)(const mstd::wstring&,const mstd::wstring&,const mstd::wstring&))0x031B21B4)(arg1, arg2, arg3);
    }
    static void start(const mstd::wstring &arg1, const mstd::wstring &arg2)
    {
        ((void(*)(const mstd::wstring&,const mstd::wstring&))0x031B2594)(arg1, arg2);
    }
    ClientPacketListener *getConnection(int arg1)
    {
        return ((ClientPacketListener*(*)(Minecraft*,int))0x031B2654)(this, arg1);
    }
    static void main()
    {
        ((void(*)())0x031B26C0)();
    }
    static bool renderNames()
    {
        return ((bool(*)())0x031B2A94)();
    }
    static bool useFancyGraphics()
    {
        return ((bool(*)())0x031B2AC4)();
    }
    static bool useAmbientOcclusion()
    {
        return ((bool(*)())0x031B2AF4)();
    }
    static bool renderDebug()
    {
        return ((bool(*)())0x031B2B24)();
    }
    void setCameraEntity(mc_boost::shared_ptr<Entity> arg1)
    {
        ((void(*)(Minecraft*,mc_boost::shared_ptr<Entity>))0x031B2B54)(this, arg1);
    }
    static unsigned int getAverageFps()
    {
        return ((unsigned int(*)())0x031B2C4C)();
    }
    BlockColors *getBlockColors()
    {
        return ((BlockColors*(*)(Minecraft*))0x031B2C58)(this);
    }
    ItemColors *getItemColors()
    {
        return ((ItemColors*(*)(Minecraft*))0x031B2C60)(this);
    }
    void forceLeaderboardSave(int arg1)
    {
        ((void(*)(Minecraft*,int))0x031B2C68)(this, arg1);
    }
    void addPendingClientTextureRequest(const mstd::wstring &arg1)
    {
        ((void(*)(Minecraft*,const mstd::wstring&))0x031B2D30)(this, arg1);
    }
    void handleClientTextureReceived(const mstd::wstring &arg1)
    {
        ((void(*)(Minecraft*,const mstd::wstring&))0x031B2E1C)(this, arg1);
    }
    bool isUsingDefaultSkin()
    {
        return ((bool(*)(Minecraft*))0x031B2F78)(this);
    }
    unsigned int getCurrentTexturePackId()
    {
        return ((unsigned int(*)(Minecraft*))0x031B2FCC)(this);
    }
    MaterialTable *getMaterialTable()
    {
        return ((MaterialTable*(*)(Minecraft*))0x031B300C)(this);
    }
    StructureManager *getStructureManager()
    {
        return ((StructureManager*(*)(Minecraft*))0x031B306C)(this);
    }
    void fjReloadTexturePack()
    {
        ((void(*)(Minecraft*))0x031B30CC)(this);
    }
    void GetLocalPlayerByName(const mstd::wstring &arg1)
    {
        ((void(*)(Minecraft*,const mstd::wstring&))0x031B33BC)(this, arg1);
    }
    void GetPlayerByPlayerIndex(int arg1)
    {
        ((void(*)(Minecraft*,int))0x031B3644)(this, arg1);
    }
    int GetSpectateMode()
    {
        return ((int(*)(Minecraft*))0x031B38E8)(this);
    }
    unsigned int GetSpectateEntity()
    {
        return ((unsigned int(*)(Minecraft*))0x031B396C)(this);
    }
    static EMiniGameId GetMiniGameId()
    {
        return ((EMiniGameId(*)())0x031B3A48)();
    }
    void SetupMiniGameInstance(MiniGameDef const &arg1, int arg2)
    {
        ((void(*)(Minecraft*,MiniGameDef const&,int))0x031B3B00)(this, arg1, arg2);
    }
    void GetFirstMiniGame()
    {
        ((void(*)(Minecraft*))0x031B3B08)(this);
    }
    void showOnlyReducedInfo()
    {
        ((void(*)(Minecraft*))0x031B3B50)(this);
    }
    void GetGhostController()
    {
        ((void(*)(Minecraft*))0x031B3BA4)(this);
    }
    void SetGhostController(GhostController *arg1)
    {
        ((void(*)(Minecraft*,GhostController*))0x031B3D94)(this, arg1);
    }
    void SetJoiningFromFriendsTabOrInvite(bool arg1)
    {
        ((void(*)(Minecraft*,bool))0x031B3E44)(this, arg1);
    }
    bool IsJoiningFromFriendsTabOrInvite()
    {
        return ((bool(*)(Minecraft*))0x031B3E4C)(this);
    }


    //     mcTable.new_usertype<Minecraft>
    //     (
    //         "Minecraft",
    //         "GetInstance", &Minecraft::GetInstance,
    //         "currentTimeMillis", [](){ return std::to_string(Minecraft::currentTimeMillis()); },
    //         "getMultiplayerLocalPlayer", [](Minecraft *this__, int index){ return this__->mpLocalPlayers[index].get(); },
    //         "getLevel", &Minecraft::getLevel,
    //         "getLocalPlayer", [](Minecraft *this__){ return (LocalPlayer*)this__->thePlayer.get(); },
    //         "getTargetEntity", [](Minecraft *this__){ return this__->targetEntity.get(); },
    //         "hitResult", &Minecraft::hitResult
    //     );

};
MC_CHECK_SIZE(Minecraft, 0x268);

} // namespace mc
