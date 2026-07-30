#pragma once

#include <filesystem>
#include <vector>

#include "MCPlayerInfo.h"

class MCPlayerInfoList
{
    std::vector<MCPlayerInfo> mcPlayerInfos;
    const char *saveFolderPath;

public:
    MCPlayerInfoList(const char *saveFolderPath = nullptr);
    void clear();
    std::vector<MCPlayerInfo>::iterator erase(std::vector<MCPlayerInfo>::iterator itr);
    void loadSaveFiles(const char *saveFolderPath);
    void save();
    void save_back();
    std::vector<MCPlayerInfo>::iterator begin();
    std::vector<MCPlayerInfo>::iterator end();
    unsigned int size();

    void operator+=(MCPlayerInfo playerInfo);
    void operator-=(MCPlayerInfo playerInfo);
    void operator+=(const wchar_t *nnid);
    void operator-=(const wchar_t *nnid);
    void operator+=(unsigned int xuid[4]);
    void operator-=(unsigned int xuid[4]);
    void operator+=(unsigned int pid);
    void operator-=(unsigned int pid);
    void operator+=(nn::NQRNetworkPlayer *networkPlayer);
    void operator-=(nn::NQRNetworkPlayer *networkPlayer);
    bool operator==(const MCPlayerInfo &other);
    bool operator!=(const MCPlayerInfo &other);
    bool operator==(const wchar_t *nnid);
    bool operator!=(const wchar_t *nnid);
    bool operator==(unsigned int xuid[4]);
    bool operator!=(unsigned int xuid[4]);
    bool operator==(unsigned int pid);
    bool operator!=(unsigned int pid);
    bool operator==(nn::NQRNetworkPlayer *networkPlayer);
    bool operator!=(nn::NQRNetworkPlayer *networkPlayer);
    MCPlayerInfo operator[](const MCPlayerInfo &other);
    MCPlayerInfo operator[](const wchar_t *nnid);
    MCPlayerInfo operator[](unsigned int xuid[4]);
    //MCPlayerInfo operator[](unsigned int pid);
    MCPlayerInfo operator[](nn::NQRNetworkPlayer *networkPlayer);
    MCPlayerInfo operator[](unsigned int index);
};