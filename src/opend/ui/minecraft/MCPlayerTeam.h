#pragma once

#include <vector>
#include <memory>
#include <string>
#include <utility>
#include <utils/logger.h>

#include "MCHookEvent.h"
#include "MCPlayerInfo.h"

namespace mc
{

class ServerPlayer;
class DamageSource;

} // namespace mc

class MCPlayerTeam : public MCHookEvent
{
    struct TeamInfo
    {
        TeamInfo(const std::string& name, unsigned int color) : name(name), color(color) {}
        std::string name;
        unsigned int color;
    };

    struct TeamPlayer
    {
        TeamPlayer(MCPlayerInfo player, std::shared_ptr<TeamInfo> team) : player(std::move(player)), team(std::move(team)) {}
        MCPlayerInfo player;
        std::shared_ptr<TeamInfo> team;
    };

    std::vector<std::shared_ptr<TeamInfo>> teamInfos;
    std::vector<std::unique_ptr<TeamPlayer>> teamPlayers;

    bool skipInteract{false};
    bool skipHurt{false};

    void SendMessage(const std::string& msg);
    std::shared_ptr<TeamInfo> GetTeam(const std::string& teamName);

public:
    MCPlayerTeam();
    virtual ~MCPlayerTeam();

    void AddTeam(const std::string& teamName, unsigned int color);
    void DeleteTeam(const std::string& teamName);
    void DeleteAllTeam();
    void DivideIntoTeams(const std::vector<std::string>& teamNames, int maximum = 8, std::vector<MCPlayerInfo> exclusion = {});
    std::string GetJoiningTeam(MCPlayerInfo player);
    unsigned int GetTeamColor(const std::string& teamName);
    std::vector<std::string> GetTeamNames();
    std::vector<mc::ServerPlayer*> GetTeamPlayers(const std::string& teamName);
    void JoinTeam(MCPlayerInfo player, const std::string& teamName);
    void LeaveTeam(MCPlayerInfo player);
    
    void ServerPlayer_hurt_Hook_GetArg(mc::ServerPlayer *this__, mc::DamageSource *damageSource, float damage) override;
    inline bool ServerPlayer_hurt_Hook_SkipReal() override
    {
        bool result = skipHurt;

        skipHurt = false;
        return result;
    }


};
