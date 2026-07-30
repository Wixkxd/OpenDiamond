#include "MCPlayerInfoList.h"

#include <algorithm>

#include <utils/logger.h>

#ifdef __COMPILE_ELF__
extern bool gOpenDSdAvailable;
#endif

namespace
{
    constexpr size_t MAX_PLAYER_INFO_LIST_SIZE = 512;

    bool IsPlayerInfoStorageAvailable()
    {
#ifdef __COMPILE_ELF__
        return gOpenDSdAvailable;
#else
        return true;
#endif
    }
}

MCPlayerInfoList::MCPlayerInfoList(const char *saveFolderPath)
    : saveFolderPath(saveFolderPath)
{
    //loadSaveFiles(saveFolderPath);
}

void MCPlayerInfoList::clear()
{
    mcPlayerInfos.clear();
}

std::vector<MCPlayerInfo>::iterator MCPlayerInfoList::erase(std::vector<MCPlayerInfo>::iterator itr)
{
    return mcPlayerInfos.erase(itr);
}

void MCPlayerInfoList::loadSaveFiles(const char *path)
{
    if (!path)
        return;
    if (!IsPlayerInfoStorageAvailable())
        return;

    try
    {
        std::error_code ec;
        std::filesystem::create_directories(path, ec);
        if (ec)
            return;
        if (!std::filesystem::exists(path, ec) || ec)
            return;
        if (!std::filesystem::is_directory(path, ec) || ec)
            return;
        for (const auto &entry : std::filesystem::directory_iterator(path, std::filesystem::directory_options::skip_permission_denied))
        {
            if (mcPlayerInfos.size() >= MAX_PLAYER_INFO_LIST_SIZE)
                break;

            std::error_code entryEc;
            if (!entry.is_regular_file(entryEc) || entryEc)
                continue;

            auto entryPath = entry.path().string();
            DEBUG_FUNCTION_LINE("%s", entryPath.c_str());
            MCPlayerInfo data;

            data.loadSaveData(entryPath.c_str());
            data.setSaveFolderPath(path);

            mcPlayerInfos.emplace_back(data);
        }
    }
    catch (const std::filesystem::filesystem_error &e)
    {
        DEBUG_FUNCTION_LINE("MCPlayerInfoList filesystem_error: %s", e.what());
    }
    catch (const std::exception &e)
    {
        DEBUG_FUNCTION_LINE("MCPlayerInfoList load failed: %s", e.what());
    }
}

void MCPlayerInfoList::save()
{
    for (auto &p : mcPlayerInfos)
    {
        p.save();
    }
}

void MCPlayerInfoList::save_back()
{
    if (mcPlayerInfos.empty())
        return;
    mcPlayerInfos.back().save();
}

std::vector<MCPlayerInfo>::iterator MCPlayerInfoList::begin()
{
    return mcPlayerInfos.begin();
}

std::vector<MCPlayerInfo>::iterator MCPlayerInfoList::end()
{
    return mcPlayerInfos.end();
}

unsigned int MCPlayerInfoList::size()
{
    return mcPlayerInfos.size();
}

void MCPlayerInfoList::operator+=(MCPlayerInfo playerInfo)
{
    if (mcPlayerInfos.size() >= MAX_PLAYER_INFO_LIST_SIZE)
        return;
    if (*this == playerInfo)
        return;
    playerInfo.setSaveFolderPath(saveFolderPath);
    mcPlayerInfos.emplace_back(playerInfo);
}

void MCPlayerInfoList::operator-=(MCPlayerInfo playerInfo)
{
    for (auto itr = mcPlayerInfos.begin(); itr != mcPlayerInfos.end(); itr++)
    {
        if (*itr == playerInfo)
        {
            itr->save_remove();
            mcPlayerInfos.erase(itr);
            break;
        }
    }
}

void MCPlayerInfoList::operator+=(const wchar_t *nnid)
{
    if (mcPlayerInfos.size() >= MAX_PLAYER_INFO_LIST_SIZE)
        return;
    if (*this == nnid)
        return;
    MCPlayerInfo playerInfo = nnid;
    playerInfo.setSaveFolderPath(saveFolderPath);
    mcPlayerInfos.emplace_back(playerInfo);
}

void MCPlayerInfoList::operator-=(const wchar_t *nnid)
{
    for (auto itr = mcPlayerInfos.begin(); itr != mcPlayerInfos.end(); itr++)
    {
        if (*itr == nnid)
        {
            itr->save_remove();
            mcPlayerInfos.erase(itr);
            break;
        }
    }
}

void MCPlayerInfoList::operator+=(unsigned int xuid[4])
{
    if (mcPlayerInfos.size() >= MAX_PLAYER_INFO_LIST_SIZE)
        return;
    if (*this == xuid)
        return;
    MCPlayerInfo playerInfo = xuid;
    playerInfo.setSaveFolderPath(saveFolderPath);
    mcPlayerInfos.emplace_back(playerInfo);
}

void MCPlayerInfoList::operator-=(unsigned int xuid[4])
{
    for (auto itr = mcPlayerInfos.begin(); itr != mcPlayerInfos.end(); itr++)
    {
        if (*itr == xuid)
        {
            itr->save_remove();
            mcPlayerInfos.erase(itr);
            break;
        }
    }
}

void MCPlayerInfoList::operator+=(unsigned int pid)
{
    if (mcPlayerInfos.size() >= MAX_PLAYER_INFO_LIST_SIZE)
        return;
    if (*this == pid)
        return;
    MCPlayerInfo playerInfo = pid;
    playerInfo.setSaveFolderPath(saveFolderPath);
    mcPlayerInfos.emplace_back(playerInfo);
}

void MCPlayerInfoList::operator-=(unsigned int pid)
{
    for (auto itr = mcPlayerInfos.begin(); itr != mcPlayerInfos.end(); itr++)
    {
        if (*itr == pid)
        {
            itr->save_remove();
            mcPlayerInfos.erase(itr);
            break;
        }
    }
}

void MCPlayerInfoList::operator+=(nn::NQRNetworkPlayer *networkPlayer)
{
    if (mcPlayerInfos.size() >= MAX_PLAYER_INFO_LIST_SIZE)
        return;
    if (*this == networkPlayer)
        return;
    MCPlayerInfo playerInfo = networkPlayer;
    playerInfo.setSaveFolderPath(saveFolderPath);
    mcPlayerInfos.emplace_back(playerInfo);
}

void MCPlayerInfoList::operator-=(nn::NQRNetworkPlayer *networkPlayer)
{
    for (auto itr = mcPlayerInfos.begin(); itr != mcPlayerInfos.end(); itr++)
    {
        if (*itr == networkPlayer)
        {
            itr->save_remove();
            mcPlayerInfos.erase(itr);
            break;
        }
    }
}

bool MCPlayerInfoList::operator==(const MCPlayerInfo &other)
{
    for (auto &playerInfo : mcPlayerInfos)
    {
        if (playerInfo == other)
            return true;
    }
    return false;
}

bool MCPlayerInfoList::operator!=(const MCPlayerInfo &other)
{
    return !operator==(other);
}

bool MCPlayerInfoList::operator==(const wchar_t *nnid)
{
    for (auto &playerInfo : mcPlayerInfos)
    {
        if (playerInfo == nnid)
            return true;
    }
    return false;
}

bool MCPlayerInfoList::operator!=(const wchar_t *nnid)
{
    return !operator==(nnid);
}

bool MCPlayerInfoList::operator==(unsigned int xuid[4])
{
    for (auto &playerInfo : mcPlayerInfos)
    {
        if (playerInfo == xuid)
            return true;
    }
    return false;
}

bool MCPlayerInfoList::operator!=(unsigned int xuid[4])
{
    return !operator==(xuid);
}

bool MCPlayerInfoList::operator==(unsigned int pid)
{
    for (auto &playerInfo : mcPlayerInfos)
    {
        if (playerInfo == pid)
            return true;
    }
    return false;
}

bool MCPlayerInfoList::operator!=(unsigned int pid)
{
    return !operator==(pid);
}

bool MCPlayerInfoList::operator==(nn::NQRNetworkPlayer *networkPlayer)
{
    for (auto &playerInfo : mcPlayerInfos)
    {
        if (playerInfo == networkPlayer)
            return true;
    }
    return false;
}

bool MCPlayerInfoList::operator!=(nn::NQRNetworkPlayer *networkPlayer)
{
    return !operator==(networkPlayer);
}

MCPlayerInfo MCPlayerInfoList::operator[](const MCPlayerInfo &other)
{
    for (auto &playerInfo : mcPlayerInfos)
    {
        if (playerInfo == other.nnid || playerInfo == other.xuid || playerInfo == other.pid)
            return playerInfo;
    }
    return MCPlayerInfo();
}

MCPlayerInfo MCPlayerInfoList::operator[](const wchar_t *nnid)
{
    for (auto &playerInfo : mcPlayerInfos)
    {
        if (playerInfo == nnid)
            return playerInfo;
    }
    return MCPlayerInfo();
}

MCPlayerInfo MCPlayerInfoList::operator[](unsigned int xuid[4])
{
    for (auto &playerInfo : mcPlayerInfos)
    {
        if (playerInfo == xuid)
            return playerInfo;
    }
    return MCPlayerInfo();
}

//MCPlayerInfo MCPlayerInfoList::operator[](unsigned int pid)
//{
//    for(auto &playerInfo : mcPlayerInfos)
//    {
//        if(playerInfo == pid) return playerInfo;
//    }
//    return MCPlayerInfo();
//}

MCPlayerInfo MCPlayerInfoList::operator[](unsigned int index)
{
    if (index >= mcPlayerInfos.size())
        return MCPlayerInfo();
    return mcPlayerInfos[index];
}
