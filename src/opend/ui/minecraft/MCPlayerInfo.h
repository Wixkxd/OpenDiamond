#pragma once

#include <memory>
#include <string>

#include <libs/mc/internal/boost/shared_ptr.hpp>

namespace mc
{

class Player;
class ServerPlayer;

} // namespace mc

namespace nn
{

class NQRNetworkPlayer;
class NQRNetworkManager_WiiU;

} // namespace nn

class MCPlayerInfo
{
    friend class MCPlayerInfoList;
    std::string nnid;
    std::string mii;
    unsigned int xuid[4] = {};
    unsigned int pid = 0;
    unsigned int ip = 0;

    const char *saveFolderPath = nullptr;

public:
    MCPlayerInfo(const wchar_t *nnid, unsigned int xuid[4], unsigned int pid);
    MCPlayerInfo(const wchar_t *nnid, const wchar_t *mii, unsigned int xuid[4], unsigned int pid);
    MCPlayerInfo(const wchar_t *nnid);
    MCPlayerInfo(unsigned int xuid[4]);
    MCPlayerInfo(unsigned int pid);
    MCPlayerInfo(nn::NQRNetworkPlayer *networkPlayer);
    MCPlayerInfo();
    MCPlayerInfo(const MCPlayerInfo &other);
    MCPlayerInfo &operator=(const MCPlayerInfo &other);

    const std::string &getNameString();
    std::shared_ptr<const char[]> getName();
    const std::string &getMiiName();
    unsigned int *getXuid();
    unsigned int getPid();
    unsigned int getIP();
    nn::NQRNetworkPlayer *getNetworkPlayer();
    mc::Player *getLocalPlayerPtr();
    mc::ServerPlayer *getServerPlayerPtr();
    mc_boost::shared_ptr<mc::Player> getLocalPlayer();
    mc_boost::shared_ptr<mc::ServerPlayer> getServerPlayer();

    std::string getSaveFileName();
    void loadSaveData(const char *saveFilePath);
    void save();
    void save_remove();
    void setSaveFolderPath(const char *saveFolderPath);

    bool operator==(const MCPlayerInfo &other);
    bool operator!=(const MCPlayerInfo &other);
    bool operator==(const wchar_t *nnid);
    bool operator!=(const wchar_t *nnid);
    bool operator==(const std::string &nnid);
    bool operator!=(const std::string &nnid);
    bool operator==(const unsigned int *xuid);
    bool operator!=(const unsigned int *xuid);
    bool operator==(unsigned int pid);
    bool operator!=(unsigned int pid);
    bool operator==(nn::NQRNetworkPlayer *networkPlayer);
    bool operator!=(nn::NQRNetworkPlayer *networkPlayer);
    bool operator!() const noexcept;
};
