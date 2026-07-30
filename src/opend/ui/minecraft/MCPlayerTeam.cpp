#include "MCPlayerTeam.h"

#include <random>
#include <algorithm>

#include <utils/strUtils.h>

#include <libs/mc/internal/boost/shared_ptr.hpp>
#include <libs/mc/internal/std/string.hpp>
#include <libs/mc/entity/player/ServerPlayer.hpp>
#include <libs/mc/network/server/MinecraftServer.hpp>
#include <libs/mc/network/server/PlayerList.hpp>
#include <libs/mc/network/packet/clientbound/ClientboundChatPacket.hpp>
#include <libs/mc/util/DamageSource.hpp>

namespace
{
    constexpr size_t MAX_TEAM_COUNT = 16;
    constexpr size_t MAX_TEAM_PLAYERS = 32;
}

MCPlayerTeam::MCPlayerTeam()
{

}

MCPlayerTeam::~MCPlayerTeam()
{
    DeleteAllTeam();
}

void MCPlayerTeam::SendMessage(const std::string& msg)
{
    auto mcServer = mc::MinecraftServer::GetInstance();

    if(!mcServer) return;

    auto playerList = mcServer->playerList;

    if(!playerList) return;

    mc_boost::shared_ptr<mc::Packet> p(mc::ClientboundChatPacket::__ct(nullptr, *mstd::wstring::__ct(nullptr, UTF8ToUCS2(msg.c_str()).c_str()), mc::ClientboundChatPacket::EChatPacketMessage::unk_0, 0));

    mcServer->playerList->broadcastAll(p);
}

std::shared_ptr<MCPlayerTeam::TeamInfo> MCPlayerTeam::GetTeam(const std::string& teamName)
{
    size_t checked = 0;
    for(const auto& teamInfo : teamInfos)
    {
        if (checked++ >= MAX_TEAM_COUNT)
            break;
        if (!teamInfo)
            continue;
        if(teamInfo->name == teamName)
        {
            return teamInfo;
        }
    }
    return nullptr;
}

void MCPlayerTeam::AddTeam(const std::string& teamName, unsigned int color)
{
    if (teamName.empty())
    {
        return;
    }
    if (GetTeam(teamName))
    {
        return;
    }
    if (teamInfos.size() >= MAX_TEAM_COUNT)
    {
        return;
    }
    teamInfos.emplace_back(std::make_shared<TeamInfo>(teamName, color));
}

void MCPlayerTeam::DeleteTeam(const std::string& teamName)
{
    auto teamInfo = GetTeam(teamName);
    if (!teamInfo)
    {
        return;
    }

    // Remove players from the team
    auto itPlayers = std::remove_if(teamPlayers.begin(), teamPlayers.end(),
        [&](const auto& teamPlayer) {
            if (teamPlayer->team == teamInfo) {
                return true;
            }
            return false;
        });
    teamPlayers.erase(itPlayers, teamPlayers.end());

    // Remove the team
    auto itInfo = std::remove_if(teamInfos.begin(), teamInfos.end(),
        [&](const auto& info) {
            return info == teamInfo;
        });
    teamInfos.erase(itInfo, teamInfos.end());
}

void MCPlayerTeam::DeleteAllTeam()
{
    teamPlayers.clear();
    teamInfos.clear();
}

void MCPlayerTeam::DivideIntoTeams(const std::vector<std::string>& teamNames, int maximum, std::vector<MCPlayerInfo> exclusion)
{
    auto mcServer = mc::MinecraftServer::GetInstance();

    if(!mcServer)
    {
        return;
    }
    auto playerList = mcServer->playerList;

    if(!playerList)
    {
        return;
    }
    std::vector<mc::ServerPlayer*> players;

    for(auto &player : playerList->players)
    {
        if (players.size() >= MAX_TEAM_PLAYERS)
            break;
        bool isExclusion{false};

        for(auto e : exclusion) if(e == player->firstUid.uid) isExclusion = true;
        if(isExclusion) continue;
        players.emplace_back(player.get());
    }

    static std::random_device rd;
    static std::mt19937 g(rd());
    
    std::shuffle(players.begin(), players.end(), g);

    for(const auto& teamName : teamNames)
    {
        auto color = GetTeamColor(teamName);
        DeleteTeam(teamName);
        AddTeam(teamName, color);
    }

    size_t teamCount = teamNames.size();
    if (teamCount == 0) return;
    for (size_t i = 0; i < (players.size() > size_t(maximum) ? size_t(maximum) : players.size()); ++i)
    {
        JoinTeam(players[i]->firstUid.uid, teamNames[i % teamCount]);
    }
}

std::string MCPlayerTeam::GetJoiningTeam(MCPlayerInfo player)
{
    size_t checked = 0;
    for(const auto& teamPlayer : teamPlayers)
    {
        if (checked++ >= MAX_TEAM_PLAYERS)
            break;
        if (!teamPlayer || !teamPlayer->team)
            continue;
        if(teamPlayer->player == player.getPid())
        {
            return teamPlayer->team->name;
        }
    }
    return {};
}

unsigned int MCPlayerTeam::GetTeamColor(const std::string& teamName)
{
    auto teamInfo = GetTeam(teamName);
    if (teamInfo)
    {
        return teamInfo->color;
    }
    return 0;
}

std::vector<std::string> MCPlayerTeam::GetTeamNames()
{
    std::vector<std::string> result;
    result.reserve(std::min(teamInfos.size(), MAX_TEAM_COUNT));
    size_t checked = 0;
    for(const auto& t : teamInfos)
    {
        if (checked++ >= MAX_TEAM_COUNT)
            break;
        if (!t)
            continue;
        result.emplace_back(t->name);
    }
    
    return result;
}

std::vector<mc::ServerPlayer*> MCPlayerTeam::GetTeamPlayers(const std::string& teamName)
{
    std::vector<mc::ServerPlayer*> result;

    size_t checked = 0;
    for(const auto& t : teamPlayers)
    {
        if (checked++ >= MAX_TEAM_PLAYERS)
            break;
        if (!t || !t->team)
            continue;
        if(t->team->name == teamName)
        {
            auto splayer = t->player.getServerPlayer();
            if(splayer) result.emplace_back(splayer.get());
        }
    }
    
    return result;
}

void MCPlayerTeam::JoinTeam(MCPlayerInfo player, const std::string& teamName)
{
    auto teamInfo = GetTeam(teamName);
    if (!teamInfo)
    {
        return;
    }
    auto pid = player.getPid();
    auto it = std::remove_if(teamPlayers.begin(), teamPlayers.end(),
        [&](const auto& teamPlayer) {
            return teamPlayer->player == pid;
        });
    teamPlayers.erase(it, teamPlayers.end());
    if (teamPlayers.size() >= MAX_TEAM_PLAYERS)
    {
        return;
    }
    teamPlayers.emplace_back(std::make_unique<TeamPlayer>(player, teamInfo));
}

void MCPlayerTeam::LeaveTeam(MCPlayerInfo player)
{
    auto pid = player.getPid();
    auto it = std::remove_if(teamPlayers.begin(), teamPlayers.end(),
        [&](const auto& teamPlayer) {
            return teamPlayer->player == pid;
        });
    teamPlayers.erase(it, teamPlayers.end());
}

void MCPlayerTeam::ServerPlayer_hurt_Hook_GetArg(mc::ServerPlayer *this__, mc::DamageSource *damageSource, float damage)
{
#if false
    mc::ServerPlayer *target = this__;

    mc_boost::shared_ptr<mc::Entity> sourceEntity;
    damageSource->invoke_getEntity(sourceEntity);

    if (!sourceEntity)
    {
        return;
    }

    auto mcServer = mc::MinecraftServer::GetInstance();
    if (!mcServer)
    {
        return;
    }

    auto playerList = mcServer->playerList;
    if (!playerList)
    {
        return;
    }

    mc::ServerPlayer *source = nullptr;
    for (auto &player : playerList->players)
    {
        if (player.get() == sourceEntity.get())
        {
            source = player.get();
            break;
        }
    }

    if (!source)
    {
        return;
    }

    auto sourceTeamName = GetJoiningTeam(source->firstUid.uid);
    auto targetTeamName = GetJoiningTeam(target->firstUid.uid);

    if (!sourceTeamName.empty() && sourceTeamName == targetTeamName)
    {
        skipHurt = true;
    }
#endif
}
