#pragma once

#include "CommonMasterGameMode.hpp"
#include <libs/mc/entity/player/PlayerUID.hpp>

namespace mc
{

class ClientboundChatPacket;
class GameModeTransitionParams;
class LevelGenerationOptions;
class Player;
class SoundEvent;
class StatsUID;
class Vec3;

enum class EGameModeState
{
    INIT = 0,
    ROUND_ENDING_TO_LOBBY = 2,
    FINISH_VOTING = 3,
    ROUND_WAITING_TO_START = 5,
    ROUND_START = 6,
    ROUND_PLAY = 7,
    ROUND_ENDING = 9,
    NEXT_ROUND = 10
};

class ClientMasterGameMode : public CommonMasterGameMode
{
public:
    class MapSelectInfo
    {
    public:
        static MapSelectInfo *__ct(MapSelectInfo *ptr, MapSelectInfo const &arg2)
        {
            return ((MapSelectInfo*(*)(MapSelectInfo*,MapSelectInfo const&))0x02BFAD74)(ptr, arg2);
        }
    };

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

    bool IsRoundRestarting()
    {
        return ((bool(*)(ClientMasterGameMode*))0x02BA5970)(this);
    }
    void ResetReadyStates()
    {
        ((void(*)(ClientMasterGameMode*))0x02BF786C)(this);
    }
    static ClientMasterGameMode *__ct(ClientMasterGameMode *ptr)
    {
        return ((ClientMasterGameMode*(*)(ClientMasterGameMode*))0x02BF7884)(ptr);
    }
    void __dt(bool disposing = true)
    {
        ((void(*)(ClientMasterGameMode*,bool))0x02BF8280)(this, disposing);
    }
    void Reset()
    {
        ((void(*)(ClientMasterGameMode*))0x02BF83A0)(this);
    }
    void PlaySound(SoundEvent const *arg1, float arg2, float arg3)
    {
        ((void(*)(ClientMasterGameMode*,SoundEvent const*,float,float))0x02BF847C)(this, arg1, arg2, arg3);
    }
    void OnRoundPlay()
    {
        ((void(*)(ClientMasterGameMode*))0x02BF8508)(this);
    }
    void OnRoundEnding()
    {
        ((void(*)(ClientMasterGameMode*))0x02BF9774)(this);
    }
    void OnRoundWaitingToStart()
    {
        ((void(*)(ClientMasterGameMode*))0x02BF9D20)(this);
    }
    void OnRoundStart()
    {
        ((void(*)(ClientMasterGameMode*))0x02BFA004)(this);
    }
    void OnRoundEndingToLobby()
    {
        ((void(*)(ClientMasterGameMode*))0x02BFA740)(this);
    }
    void OnStateChange(EGameModeState arg1)
    {
        ((void(*)(ClientMasterGameMode*,EGameModeState))0x02BFA788)(this, arg1);
    }
    void OnExitedGame()
    {
        ((void(*)(ClientMasterGameMode*))0x02BFAC70)(this);
    }
    void ClearPlaylist()
    {
        ((void(*)(ClientMasterGameMode*))0x02BFACC0)(this);
    }
    void AddMapToPlaylist(int arg1, mstd::wstring const &arg2, int arg3)
    {
        ((void(*)(ClientMasterGameMode*,int,mstd::wstring const&,int))0x02BFB6F0)(this, arg1, arg2, arg3);
    }
    void SetMapVote(int arg1, int arg2, bool arg3)
    {
        ((void(*)(ClientMasterGameMode*,int,int,bool))0x02BFB79C)(this, arg1, arg2, arg3);
    }
    void GetMapVote(int arg1, int arg2)
    {
        ((void(*)(ClientMasterGameMode*,int,int))0x02BFB914)(this, arg1, arg2);
    }
    void GetUniquePlaylist(mstd::vector<MapSelectInfo> &arg1)
    {
        ((void(*)(ClientMasterGameMode*,mstd::vector<MapSelectInfo>&))0x02BFC6C4)(this, arg1);
    }
    void GetCurrentMapVotesText(mstd::vector<HtmlString> &arg1)
    {
        ((void(*)(ClientMasterGameMode*,mstd::vector<HtmlString>&))0x02BFD1B8)(this, arg1);
    }
    void GetCurrentVariantVotesText(mstd::vector<HtmlString> &arg1)
    {
        ((void(*)(ClientMasterGameMode*,mstd::vector<HtmlString>&))0x02BFD7F0)(this, arg1);
    }
    void SetKickVote(int arg1, unsigned char arg2, bool arg3)
    {
        ((void(*)(ClientMasterGameMode*,int,unsigned char,bool))0x02BFDB40)(this, arg1, arg2, arg3);
    }
    void GetKickVote(int arg1, unsigned char arg2)
    {
        ((void(*)(ClientMasterGameMode*,int,unsigned char))0x02BFDD54)(this, arg1, arg2);
    }
    void SetBuildOffScoringVote(int arg1, int arg2, int arg3)
    {
        ((void(*)(ClientMasterGameMode*,int,int,int))0x02BFDEF8)(this, arg1, arg2, arg3);
    }
    void GetBuildOffTeamIndexToScore(int arg1)
    {
        ((void(*)(ClientMasterGameMode*,int))0x02BFE060)(this, arg1);
    }
    void GetBuildOffScoringVote(int arg1, int arg2)
    {
        ((void(*)(ClientMasterGameMode*,int,int))0x02BFE278)(this, arg1, arg2);
    }
    void SetBuildOffThemeVote(int arg1, int arg2, int arg3)
    {
        ((void(*)(ClientMasterGameMode*,int,int,int))0x02BFE3C4)(this, arg1, arg2, arg3);
    }
    void GetBuildOffThemeVote(int arg1)
    {
        ((void(*)(ClientMasterGameMode*,int))0x02BFE540)(this, arg1);
    }
    void GetString(int const &arg1)
    {
        ((void(*)(ClientMasterGameMode*,int const&))0x02BFE680)(this, arg1);
    }
    void GetCurrentThemeVotesText(mstd::vector<HtmlString> &arg1)
    {
        ((void(*)(ClientMasterGameMode*,mstd::vector<HtmlString>&))0x02BFE698)(this, arg1);
    }
    void GetTransitionTextOverride()
    {
        ((void(*)(ClientMasterGameMode*))0x02BFEA0C)(this);
    }
    void SetPlayerReady(unsigned int arg1, bool arg2)
    {
        ((void(*)(ClientMasterGameMode*,unsigned int,bool))0x02BFEC2C)(this, arg1, arg2);
    }
    bool IsPlayerReady(unsigned int arg1)
    {
        return ((bool(*)(ClientMasterGameMode*,unsigned int))0x02BFEC40)(this, arg1);
    }
    void SetCurrentTheme(int arg1, int arg2)
    {
        ((void(*)(ClientMasterGameMode*,int,int))0x02BFEC5C)(this, arg1, arg2);
    }
    void SetCurrentUniqueId(int arg1)
    {
        ((void(*)(ClientMasterGameMode*,int))0x02BFEC70)(this, arg1);
    }
    void GetCurrentThemeId()
    {
        ((void(*)(ClientMasterGameMode*))0x02BFEC9C)(this);
    }
    void GetCurrentUniqueId()
    {
        ((void(*)(ClientMasterGameMode*))0x02BFECB0)(this);
    }
    void SetNextLevelGenerationOptions(LevelGenerationOptions *arg1, bool arg2)
    {
        ((void(*)(ClientMasterGameMode*,LevelGenerationOptions*,bool))0x02BFECC4)(this, arg1, arg2);
    }
    void OnShowdown()
    {
        ((void(*)(ClientMasterGameMode*))0x02BFED40)(this);
    }
    void OnChestRefill()
    {
        ((void(*)(ClientMasterGameMode*))0x02BFEEC8)(this);
    }
    void OnDeath(Vec3 const *arg1)
    {
        ((void(*)(ClientMasterGameMode*,Vec3 const*))0x02BFEF64)(this, arg1);
    }
    void DoLobbyTickSound(int arg1, MiniGameDef::SoundSpec const &arg2)
    {
        ((void(*)(ClientMasterGameMode*,int,MiniGameDef::SoundSpec const&))0x02BFF2B4)(this, arg1, arg2);
    }
    void DoRoundStartTickSound(int arg1, MiniGameDef::SoundSpec const &arg2)
    {
        ((void(*)(ClientMasterGameMode*,int,MiniGameDef::SoundSpec const&))0x02BFF3DC)(this, arg1, arg2);
    }
    void OnRoundStartTimerTick(int arg1)
    {
        ((void(*)(ClientMasterGameMode*,int))0x02BFF4DC)(this, arg1);
    }
    void DoGraceTickSound(int arg1, MiniGameDef::SoundSpec const &arg2)
    {
        ((void(*)(ClientMasterGameMode*,int,MiniGameDef::SoundSpec const&))0x02BFF66C)(this, arg1, arg2);
    }
    void OnChatPacket(mc_boost::shared_ptr<ClientboundChatPacket> arg1)
    {
        ((void(*)(ClientMasterGameMode*,mc_boost::shared_ptr<ClientboundChatPacket>))0x02BFF74C)(this, arg1);
    }
    void SetGeneratorSeed(long long arg1, float arg2)
    {
        ((void(*)(ClientMasterGameMode*,long long,float))0x02BFFB4C)(this, arg1, arg2);
    }
    bool IsWaitingToStart()
    {
        return ((bool(*)(ClientMasterGameMode*))0x02BFFB98)(this);
    }
    bool IsRoundStarting()
    {
        return ((bool(*)(ClientMasterGameMode*))0x02BFFBAC)(this);
    }
    bool IsWaitingForMusicStartEvent()
    {
        return ((bool(*)(ClientMasterGameMode*))0x02BFFBC0)(this);
    }
    bool IsRoundEnding()
    {
        return ((bool(*)(ClientMasterGameMode*))0x02BFFC44)(this);
    }
    bool IsRoundPlaying()
    {
        return ((bool(*)(ClientMasterGameMode*))0x02BFFC58)(this);
    }
    bool IsInScoringState()
    {
        return ((bool(*)(ClientMasterGameMode*))0x02BFFC6C)(this);
    }
    bool IsInLobbyState()
    {
        return ((bool(*)(ClientMasterGameMode*))0x02BFFCD4)(this);
    }
    bool IsInActiveRoundState()
    {
        return ((bool(*)(ClientMasterGameMode*))0x02BFFCEC)(this);
    }
    bool IsInTrasitionFromLobby()
    {
        return ((bool(*)(ClientMasterGameMode*))0x02BFFD0C)(this);
    }
    void CheckLocalChunksLoaded()
    {
        ((void(*)(ClientMasterGameMode*))0x02BFFD38)(this);
    }
    void FireGameRoundStats()
    {
        ((void(*)(ClientMasterGameMode*))0x02C004B8)(this);
    }
    void updateProgressRenderer()
    {
        ((void(*)(ClientMasterGameMode*))0x02C008F4)(this);
    }
    void Tick()
    {
        ((void(*)(ClientMasterGameMode*))0x02C00CEC)(this);
    }
    bool isNewLevelDataPending()
    {
        return ((bool(*)(ClientMasterGameMode*))0x02C01208)(this);
    }
    bool isWaitingToTransition()
    {
        return ((bool(*)(ClientMasterGameMode*))0x02C01210)(this);
    }
    void popTransition()
    {
        ((void(*)(ClientMasterGameMode*))0x02C01328)(this);
    }
    void queueTransition(GameModeTransitionParams *arg1)
    {
        ((void(*)(ClientMasterGameMode*,GameModeTransitionParams*))0x02C01944)(this, arg1);
    }
    void dropAllTransitions()
    {
        ((void(*)(ClientMasterGameMode*))0x02C01C10)(this);
    }
    void onChangeCustomGameMode()
    {
        ((void(*)(ClientMasterGameMode*))0x02C01C7C)(this);
    }
    void SetServerIsWaitingOnChunkLoading()
    {
        ((void(*)(ClientMasterGameMode*))0x02C01DF0)(this);
    }
    void ServerIsWaitingOnUsLoading()
    {
        ((void(*)(ClientMasterGameMode*))0x02C01DFC)(this);
    }
    void RecievedBRUP()
    {
        ((void(*)(ClientMasterGameMode*))0x02C01E04)(this);
    }
    void SetBRUPSToWaitOn(int arg1)
    {
        ((void(*)(ClientMasterGameMode*,int))0x02C01E1C)(this, arg1);
    }
    bool IsValidStateForItemUse()
    {
        return ((bool(*)(ClientMasterGameMode*))0x02C01E28)(this);
    }
    void GetGameModeState()
    {
        ((void(*)(ClientMasterGameMode*))0x02C01EC0)(this);
    }
    void GeneratorTargetLevel()
    {
        ((void(*)(ClientMasterGameMode*))0x02C01EC8)(this);
    }
    void getScoreboard()
    {
        ((void(*)(ClientMasterGameMode*))0x02C01EFC)(this);
    }
    void GetPlayerMapProgress(PlayerUID arg1)
    {
        ((void(*)(ClientMasterGameMode*,PlayerUID))0x02C02070)(this, arg1);
    }
    void OnProgressMade(mc_boost::shared_ptr<Player> const &arg1, double arg2)
    {
        ((void(*)(ClientMasterGameMode*,mc_boost::shared_ptr<Player> const&,double))0x02C02BA0)(this, arg1, arg2);
    }
    void ResetMapDistances()
    {
        ((void(*)(ClientMasterGameMode*))0x02C02D68)(this);
    }
    void convertCheckpointIDToSpawnableID(int arg1)
    {
        ((void(*)(ClientMasterGameMode*,int))0x02C02DC8)(this, arg1);
    }
    void SetLocalRoundTimeStart(long long arg1)
    {
        ((void(*)(ClientMasterGameMode*,long long))0x02C02F24)(this, arg1);
    }
    void SetLocalRoundTimeStartOverride(long long arg1)
    {
        ((void(*)(ClientMasterGameMode*,long long))0x02C0327C)(this, arg1);
    }
    void GetLocalRoundTimeStart()
    {
        ((void(*)(ClientMasterGameMode*))0x02C03288)(this);
    }
    void GetSweptVolumeFromLastKnownPosition(mc_boost::shared_ptr<Player> arg1)
    {
        ((void(*)(ClientMasterGameMode*,mc_boost::shared_ptr<Player>))0x02C03294)(this, arg1);
    }
    void GetLastCheckpointID(StatsUID const &arg1)
    {
        ((void(*)(ClientMasterGameMode*,StatsUID const&))0x02C0343C)(this, arg1);
    }
    void SetLastCheckpointID(StatsUID const &arg1, int arg2, bool arg3)
    {
        ((void(*)(ClientMasterGameMode*,StatsUID const&,int,bool))0x02C03F68)(this, arg1, arg2, arg3);
    }
};
MC_CHECK_SIZE(ClientMasterGameMode, 0x220);

} // namespace mc
