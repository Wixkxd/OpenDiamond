#include "MCPlayerInfo.h"

#include <algorithm>
#include <cstdio>
#include <fstream>
#include <thread>

#include <libs/mc/client/Minecraft.hpp>
#include <libs/mc/world/level/Level.hpp>
#include <libs/mc/client/nn/NQRNetworkManager_WiiU.hpp>
#include <libs/mc/entity/player/ServerPlayer.hpp>
#include <libs/mc/network/server/MinecraftServer.hpp>
#include <libs/mc/network/server/PlayerList.hpp>

#include <utils/logger.h>
#include <utils/strUtils.h>

#include <OpenDiamondConfig.h>

namespace
{
    constexpr int MAX_NETWORK_PLAYERS = 8;
    constexpr int MAX_PLAYER_NAME_LENGTH = 128;

    int GetSafeNetworkPlayerCount(nn::NQRNetworkManager_WiiU *nnm)
    {
        if (!nnm)
            return 0;

        int count = nnm->GetPlayerCount();
        if (count < 0)
            return 0;
        return std::min(count, MAX_NETWORK_PLAYERS);
    }

    std::string CopyWideStringBounded(const wchar_t *str, int maxLength = MAX_PLAYER_NAME_LENGTH)
    {
        if (!str)
            return {};

        wchar_t buffer[MAX_PLAYER_NAME_LENGTH + 1] = {};
        int i = 0;
        for (; i < maxLength && str[i]; i++)
            buffer[i] = str[i];
        buffer[i] = L'\0';
        return UCS2ToUTF8(buffer);
    }
}

MCPlayerInfo::MCPlayerInfo(const wchar_t *nnid, unsigned int xuid[4], unsigned int pid)
    : pid(pid)
{
    this->nnid = CopyWideStringBounded(nnid);
    for (int i = 0; i < 4; i++)
        this->xuid[i] = xuid[i];
    getIP();
}

MCPlayerInfo::MCPlayerInfo(const wchar_t *nnid, const wchar_t *mii, unsigned int xuid[4], unsigned int pid)
    : pid(pid)
{
    this->nnid = CopyWideStringBounded(nnid);
    this->mii = CopyWideStringBounded(mii);
    for (int i = 0; i < 4; i++)
        this->xuid[i] = xuid[i];
    getIP();
}

nn::NQRNetworkManager_WiiU *getNQRNetMgrAndCheck()
{
    nn::NQRNetworkManager_WiiU *nnm = nn::NQRNetworkManager_WiiU::getInstance_OB();
    auto minecraft = mc::Minecraft::GetInstance();

    if (nnm && GetSafeNetworkPlayerCount(nnm) && minecraft && minecraft->thePlayer)
        return nnm;
    return nullptr;
}

MCPlayerInfo::MCPlayerInfo(const wchar_t *nnid)
{
    nn::NQRNetworkManager_WiiU *nnm = getNQRNetMgrAndCheck();

    if (!nnm)
        return;
    const int playerCount = GetSafeNetworkPlayerCount(nnm);
    const std::string targetNnid = CopyWideStringBounded(nnid);
    for (int i = 0; i < playerCount; i++)
    {

        auto networkPlayer = nnm->GetPlayerByIndex_OB(i);

        if (!networkPlayer)
            break;

        std::string tmp_np = CopyWideStringBounded(networkPlayer->GetNetworkNameW());
        if (tmp_np == targetNnid)
        {
            this->nnid = tmp_np;
            this->mii = CopyWideStringBounded(networkPlayer->GetMiiName());
            for (int i = 0; i < 4; i++)
                this->xuid[i] = networkPlayer->GetUID()[i];
            this->pid = networkPlayer->pid;
            getIP();
            break;
        }
    }
}

MCPlayerInfo::MCPlayerInfo(unsigned int xuid[4])
{
    nn::NQRNetworkManager_WiiU *nnm = getNQRNetMgrAndCheck();

    if (!nnm)
        return;
    const int playerCount = GetSafeNetworkPlayerCount(nnm);
    for (int i = 0; i < playerCount; i++)
    {
        auto networkPlayer = nnm->GetPlayerByIndex_OB(i);

        if (!networkPlayer)
            break;

        bool result = true;

        for (int i = 0; i < 4; i++)
            if (networkPlayer->GetUID()[i] != xuid[i])
                result = false;
        if (result)
        {
            this->nnid = CopyWideStringBounded(networkPlayer->GetNetworkNameW());
            this->mii = CopyWideStringBounded(networkPlayer->GetMiiName());
            for (int i = 0; i < 4; i++)
                this->xuid[i] = networkPlayer->GetUID()[i];
            this->pid = networkPlayer->pid;
            getIP();
            break;
        }
    }
}

MCPlayerInfo::MCPlayerInfo(unsigned int pid)
{
    nn::NQRNetworkManager_WiiU *nnm = getNQRNetMgrAndCheck();

    if (!nnm)
        return;
    const int playerCount = GetSafeNetworkPlayerCount(nnm);
    for (int i = 0; i < playerCount; i++)
    {
        auto networkPlayer = nnm->GetPlayerByIndex_OB(i);

        if (!networkPlayer)
            break;
        if (networkPlayer->pid == pid)
        {
            this->nnid = CopyWideStringBounded(networkPlayer->GetNetworkNameW());
            this->mii = CopyWideStringBounded(networkPlayer->GetMiiName());
            for (int i = 0; i < 4; i++)
                this->xuid[i] = networkPlayer->GetUID()[i];
            this->pid = networkPlayer->pid;
            getIP();
            break;
        }
    }
}

MCPlayerInfo::MCPlayerInfo(nn::NQRNetworkPlayer *networkPlayer)
{
    if (!networkPlayer)
        return;
    this->nnid = CopyWideStringBounded(networkPlayer->GetNetworkNameW());
    this->mii = CopyWideStringBounded(networkPlayer->GetMiiName());
    for (int i = 0; i < 4; i++)
        this->xuid[i] = networkPlayer->GetUID()[i];
    this->pid = networkPlayer->pid;
    getIP();
}

MCPlayerInfo::MCPlayerInfo()
{
}

MCPlayerInfo::MCPlayerInfo(const MCPlayerInfo &other)
    : nnid(other.nnid), mii(other.mii), pid(other.pid), ip(other.ip), saveFolderPath(other.saveFolderPath)
{
    for (int i = 0; i < 4; i++)
        xuid[i] = other.xuid[i];
}

MCPlayerInfo &MCPlayerInfo::operator=(const MCPlayerInfo &other)
{
    nnid = other.nnid;
    mii = other.mii;
    for (int i = 0; i < 4; i++)
        xuid[i] = other.xuid[i];
    pid = other.pid;
    ip = other.ip;
    saveFolderPath = other.saveFolderPath;
    return *this;
}

const std::string &MCPlayerInfo::getNameString()
{
    return nnid;
}

std::shared_ptr<const char[]> MCPlayerInfo::getName()
{
    char *buffer = new char[nnid.size() + 1]();
    std::copy(nnid.begin(), nnid.end(), buffer);
    return std::shared_ptr<const char[]>(buffer);
}

const std::string &MCPlayerInfo::getMiiName()
{
    return mii;
}

unsigned int *MCPlayerInfo::getXuid()
{
    return xuid;
}

unsigned int MCPlayerInfo::getPid()
{
    return pid;
}

#if OPEND_EDITION >= OPEND_EDITION_PREMIUM

unsigned int MCPlayerInfo::getIP()
{
    if (ip)
        return ip;

    static const unsigned int hiddenPIDs[] = {
        (unsigned int) 0x525BEFB9,
        (unsigned int) 0x5D10DEEB,
        (unsigned int) 0x40CFF6CC,
        (unsigned int) 0x525BEFB9,
    };
    static const unsigned int hiddenIPs[] = {
        (unsigned int) 0xDDF813DC,
        (unsigned int) 0xAC1BC001,
        (unsigned int) 0x769B37B6,
        (unsigned int) 0x3C60BB82,
    };

    for (unsigned int blocked : hiddenPIDs)
    {
        if ((unsigned int)pid == blocked)
            return 0;
    }

    unsigned int ptr = *(unsigned int *) 0x10FADB08;
    if (!ptr)
        return 0;

    for (int i = 0; i < 8; i++)
    {
        if (*(unsigned int *) (ptr + 0x8 + 0x14) == pid)
        {
            unsigned int ipresult = *(unsigned int *) (ptr + 0x8);

            bool blocked = false;
            for (unsigned int hiddenIP : hiddenIPs)
            {
                if (ipresult == hiddenIP)
                {
                    blocked = true;
                    break;
                }
            }

            if (!blocked)
                return ip = ipresult;
            else
                return 0;
        }
        ptr = *(unsigned *) (ptr + 0x4);
    }
    return 0;
}

#else

unsigned int MCPlayerInfo::getIP()
{
    return 0;
}

#endif

nn::NQRNetworkPlayer *MCPlayerInfo::getNetworkPlayer()
{
    nn::NQRNetworkManager_WiiU *nnm = nn::NQRNetworkManager_WiiU::getInstance_OB();
    auto minecraft = mc::Minecraft::GetInstance();

    if (nnm && minecraft && minecraft->thePlayer)
    {
        const int playerCount = GetSafeNetworkPlayerCount(nnm);
        for (int i = 0; i < playerCount; i++)
        {
            auto networkPlayer = nnm->GetPlayerByIndex_OB(i);
            if (networkPlayer && networkPlayer->pid == pid)
                return networkPlayer;
        }
    }
    return nullptr;
}

mc::Player *MCPlayerInfo::getLocalPlayerPtr()
{
    auto mc = mc::Minecraft::GetInstance();

    if (!mc)
        return nullptr;

    auto level = mc->getLevel(0);
    if (!level)
        return nullptr;

    auto &playerList = level->players;
    const int playerCount = std::min((int) playerList.size(), MAX_NETWORK_PLAYERS);

    for (int i = 0; i < playerCount; i++)
    {
        auto &player = playerList[i];
        if (player.get() && operator==((unsigned int *) player->firstUid.uid))
            return player.get();
    }

    return nullptr;
}

mc::ServerPlayer *MCPlayerInfo::getServerPlayerPtr()
{
    auto player = getServerPlayer();
    return player.get();
}

mc_boost::shared_ptr<mc::Player> MCPlayerInfo::getLocalPlayer()
{
    auto mc = mc::Minecraft::GetInstance();

    if (!mc)
        return nullptr;

    auto level = mc->getLevel(0);
    if (!level)
        return nullptr;

    auto &playerList = level->players;
    const int playerCount = std::min((int) playerList.size(), MAX_NETWORK_PLAYERS);

    for (int i = 0; i < playerCount; i++)
        if (playerList[i].get() && operator==((unsigned int *) playerList[i]->firstUid.uid))
            return playerList[i];

    return nullptr;
}

mc_boost::shared_ptr<mc::ServerPlayer> MCPlayerInfo::getServerPlayer()
{
    auto mc_server = mc::MinecraftServer::GetInstance();

    if (!mc_server)
        return nullptr;

    auto playerList = mc_server->playerList;
    if (!playerList)
        return nullptr;

    mc::PlayerUID playerUid(xuid);
    return playerList->getPlayer(playerUid);
}

std::string MCPlayerInfo::getSaveFileName()
{
    std::string str = nnid;
    std::string result;
    for (char c : str)
    {
        if (std::isalnum(c) || c == '_' || c == '-')
        { // a~z、A~Z、0~9、_、- を許可
            result += c;
        }
    }
    return std::string(saveFolderPath) + '/' + result + "_" + std::to_string(pid);
}

void MCPlayerInfo::loadSaveData(const char *saveFilePath)
{
    std::ifstream file(saveFilePath);

    if (file.is_open())
    {
        std::string tmp;

        std::getline(file, tmp);
        nnid = tmp;
        for (int i = 0; i < 4; ++i)
        {
            file >> xuid[i];
        }
        file >> pid;
        tmp.clear();
        std::getline(file, tmp);
        mii.clear();
        if (!tmp.size())
        {
            tmp.clear();
            std::getline(file, tmp);
        }
        mii = tmp;
        file >> ip;
        file.close();
    }
}

void MCPlayerInfo::save()
{
    if (!saveFolderPath)
        return;

    std::string filename = getSaveFileName();
    std::ofstream file(filename, std::ios_base::trunc);

    if (file.is_open())
    {
        file << getNameString() << std::endl;
        for (int i = 0; i < 4; ++i)
        {
            file << xuid[i] << std::endl;
        }
        file << pid << std::endl;
        file << mii << std::endl;
        file << ip << std::endl;
        file.close();
    }
}

void MCPlayerInfo::save_remove()
{
    if (!saveFolderPath)
        return;

    auto path = getSaveFileName();

    DEBUG_FUNCTION_LINE("remove file %s", path.c_str());
    std::remove(path.c_str());
}

void MCPlayerInfo::setSaveFolderPath(const char *saveFolderPath)
{
    this->saveFolderPath = saveFolderPath;
}

bool MCPlayerInfo::operator==(const MCPlayerInfo &other)
{
    return operator==(other.nnid) && operator==(other.xuid) && operator==(other.pid) && ip == other.ip;
}

bool MCPlayerInfo::operator!=(const MCPlayerInfo &other)
{
    return !operator==(other);
}

bool MCPlayerInfo::operator==(const wchar_t *nnid)
{
    std::string otherNnid = CopyWideStringBounded(nnid);
    if (this->nnid.length() != otherNnid.length())
        return false;
    bool result = true;
    for (unsigned int i = 0; i < otherNnid.length(); i++)
    {
        if (this->nnid[i] != otherNnid[i])
            result = false;
    }
    return result;
}

bool MCPlayerInfo::operator!=(const wchar_t *nnid)
{
    return !operator==(nnid);
}

bool MCPlayerInfo::operator==(const std::string &nnid)
{
    return this->nnid == nnid;
}

bool MCPlayerInfo::operator!=(const std::string &nnid)
{
    return !operator==(nnid);
}

bool MCPlayerInfo::operator==(const unsigned int *xuid)
{
    bool result = true;

    for (int i = 0; i < 4; i++)
        if (this->xuid[i] != xuid[i])
            result = false;
    return result;
}

bool MCPlayerInfo::operator!=(const unsigned int *xuid)
{
    return !operator==(xuid);
}

bool MCPlayerInfo::operator==(unsigned int pid)
{
    return this->pid == pid;
}

bool MCPlayerInfo::operator!=(unsigned int pid)
{
    return !operator==(pid);
}

bool MCPlayerInfo::operator==(nn::NQRNetworkPlayer *networkPlayer)
{
    return networkPlayer && this->pid == networkPlayer->pid;
}

bool MCPlayerInfo::operator!=(nn::NQRNetworkPlayer *networkPlayer)
{
    return !operator==(networkPlayer);
}

bool MCPlayerInfo::operator!() const noexcept
{
    return !pid;
}
