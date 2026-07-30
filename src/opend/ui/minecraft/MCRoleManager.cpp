#include "OpenDiamondConfig.h"
#ifndef MICRO_DIAMOND_ENABLED

#include "MCRoleManager.h"
#include <opend/ui/ghui/ghui.h>
#include <libs/mc/rendering/BufferedImage.hpp>
#include <libs/mc/rendering/GlStateManager.hpp>
#include <libs/mc/rendering/BufferBuilder.hpp>
#include <libs/mc/rendering/Textures.hpp>
#include <libs/mc/client/Minecraft.hpp>
#include <libs/mc/client/app/CProfile.hpp>
#include <utils/kernel.hpp>
#include <map>
#include <algorithm>// for std::find
#include <tuple>
#include <sstream>// for std::stringstream
#include <vector>// For std::vector

const std::map<UserRole, std::string> MCRoleManager::roleToStringMap = {
    {UserRole::DEV, "dev"},
    {UserRole::PRO, "pro"},
    {UserRole::PREMIUM, "premium"},
    {UserRole::FREE, "free"},
};

const std::map<std::string, UserRole> MCRoleManager::stringToRoleMap = {
    {"dev", UserRole::DEV},
    {"pro", UserRole::PRO},
    {"premium", UserRole::PREMIUM},
    {"free", UserRole::FREE},
};

const std::map<UserRole, int> MCRoleManager::rolePriorityMap = {
    {UserRole::DEV, 1},
    {UserRole::PRO, 2},
    {UserRole::PREMIUM, 3},
    {UserRole::FREE, 4},
};

const std::map<UserRole, std::string> MCRoleManager::roleIconPathMap = {
    {UserRole::DEV, "OpenDiamond/res/Icons/Dev.png"},
    {UserRole::PRO, "OpenDiamond/res/Icons/OpenD_Logo.png"},
    {UserRole::PREMIUM, "OpenDiamond/res/Icons/OpenD_Logo.png"},
    {UserRole::FREE, "OpenDiamond/res/Icons/OpenD_Logo.png"},
};

const std::map<UserRole, EOpenDTextureId> MCRoleManager::roleIconIDMap = {
    {UserRole::DEV, OPEN_D_TEXTURE_ROLE_DEV},
    {UserRole::PRO, OPEN_D_TEXTURE_OPEN_D_LOGO},
    {UserRole::PREMIUM, OPEN_D_TEXTURE_OPEN_D_LOGO},
    {UserRole::FREE, OPEN_D_TEXTURE_OPEN_D_LOGO},
};

// --- Role string conversion helpers implementation ---
std::string MCRoleManager::roleToString(UserRole role) {
    auto it = roleToStringMap.find(role);
    if (it != roleToStringMap.end()) {
        return it->second;
    }
    return "";
}

UserRole MCRoleManager::stringToRole(const std::string& roleStr) {
    auto it = stringToRoleMap.find(roleStr);
    if (it != stringToRoleMap.end()) {
        return it->second;
    }
    return UserRole::NONE;
}

// --- MCRoleManager implementation ---
MCRoleManager* MCRoleManager::getInstance() {
    static MCRoleManager instance;
    return &instance;
}

MCRoleManager::MCRoleManager() : rolesVisible(true), editionRole(UserRole::NONE) {
#if defined(OPEND_EDITION)
    switch (OPEND_EDITION) {
        case OPEND_EDITION_DEV:
            this->editionRole = UserRole::DEV;
            break;
        case OPEND_EDITION_PRO:
            this->editionRole = UserRole::PRO;
            break;
        case OPEND_EDITION_PREMIUM:
            this->editionRole = UserRole::PREMIUM;
            break;
        case OPEND_EDITION_FREE:
            this->editionRole = UserRole::FREE;
            break;
        default:
            this->editionRole = UserRole::NONE;
            break;
    }
#endif
    initialize();
    initializeRoleIcons();
}

MCRoleManager::~MCRoleManager() {
    std::lock_guard<std::mutex> lock(iconMutex);
    for (auto& pair : roleIconDataMap) {
        pair.second.cleanupImage();
    }
}

void MCRoleManager::sortRolesByPriority(std::vector<UserRole>& roles) {
    std::sort(roles.begin(), roles.end(),
        [](UserRole a, UserRole b) {
            auto it_a = rolePriorityMap.find(a);
            auto it_b = rolePriorityMap.find(b);
            int priority_a = (it_a != rolePriorityMap.end()) ? it_a->second : 999;
            int priority_b = (it_b != rolePriorityMap.end()) ? it_b->second : 999;
            return priority_a < priority_b;
        });
}

void MCRoleManager::initialize() {
    this->currentRoles.clear();
    std::string nameToParse = getMiiName();

    while (true) {
        size_t separatorPos = nameToParse.find(ROLE_SEPARATOR);
        if (separatorPos == std::string::npos) {
            this->originalName = nameToParse;
            break;
        }

        std::string roleStr = nameToParse.substr(0, separatorPos);
        UserRole role = stringToRole(roleStr);

        if (role != UserRole::NONE) {
            this->currentRoles.push_back(role);
            nameToParse = nameToParse.substr(separatorPos + 1);
        } else {
            this->originalName = nameToParse;
            break;
        }
    }

    if (this->editionRole != UserRole::NONE) {
        bool found = false;
        for (const auto& role : this->currentRoles) {
            if (role == this->editionRole) {
                found = true;
                break;
            }
        }
        if (!found) {
            this->currentRoles.push_back(this->editionRole);
        }
    }
}

// === 画像管理関連の実装 ===

void MCRoleManager::initializeRoleIcons() {
    // MCHPIndicator用のアイコンデータを初期化
    for (const auto& pair : roleIconPathMap) {
        UserRole role = pair.first;
        const std::string& path = pair.second;

        if (roleIconDataMap.find(role) != roleIconDataMap.end())
            continue;

        roleIconDataMap.emplace(
            std::piecewise_construct,
            std::forward_as_tuple(role),
            std::forward_as_tuple(path, 0, nullptr, true, false, false));
    }
}

std::string MCRoleManager::getRoleIconPath(UserRole role) const {
    auto it = roleIconPathMap.find(role);
    if (it != roleIconPathMap.end()) {
        return it->second;
    }
    return "";
}

void MCRoleManager::loadRoleIconAsync(UserRole role) {
    std::lock_guard<std::mutex> lock(iconMutex);

    auto it = roleIconDataMap.find(role);
    if (it == roleIconDataMap.end()) {
        return;
    }

    RoleIconData& iconData = it->second;

    // 既に読み込み済み、または読み込み中の場合はスキップ
    if (!iconData.empty || iconData.loadingRequested) {
        return;
    }

    iconData.loadingRequested = true;
    std::string iconPath = iconData.path;

    // MCFileReaderを使用した非同期読み込み
    MCFileReader::getInstance()->loadFileAsync(
        iconPath,
        // 成功時のコールバック
        [this, role](const std::string& filepath, MCFileReader::FileData&& data) {
            this->onIconLoadSuccess(role, std::move(data));
        },
        // エラー時のコールバック
        [this, role](const std::string& filepath, const std::string& error) {
            this->onIconLoadError(role, filepath, error);
        }
    );
}

void MCRoleManager::onIconLoadSuccess(UserRole role, MCFileReader::FileData&& data) {
    // BufferedImageを作成
    mc::BufferedImage* bufferedImage = mc::BufferedImage::Ctor(nullptr,
        data.as<unsigned char>(), data.size);

    if (!bufferedImage) {
        onIconLoadError(role, "", "Failed to create BufferedImage");
        return;
    }

    // アイコンデータを更新
    std::lock_guard<std::mutex> lock(iconMutex);
    auto it = roleIconDataMap.find(role);
    if (it != roleIconDataMap.end()) {
        RoleIconData& iconData = it->second;

        // 古い画像をクリーンアップ
        iconData.cleanupImage();

        // 新しい画像を設定
        iconData.image = bufferedImage;
        iconData.loadedImage = true;
        iconData.loadingRequested = false;
        // empty は getRoleIconTexture でテクスチャ生成時に false になる
    }

    // data は自動的に解放される
}

void MCRoleManager::onIconLoadError(UserRole role, const std::string& filepath, const std::string& error) {
    // エラーログ出力（必要に応じて実装）
    // std::cout << "Failed to load role icon: " << filepath << " - " << error << std::endl;

    std::lock_guard<std::mutex> lock(iconMutex);
    auto it = roleIconDataMap.find(role);
    if (it != roleIconDataMap.end()) {
        it->second.loadingRequested = false;
        it->second.loadedImage = false;
    }
}

void MCRoleManager::loadAllRoleIconsAsync() {
    for (const auto& pair : roleIconPathMap) {
        loadRoleIconAsync(pair.first);
    }
}

bool MCRoleManager::getRoleIconTexture(UserRole role, int& texId) {
    std::lock_guard<std::mutex> lock(iconMutex);

    auto it = roleIconDataMap.find(role);
    if (it == roleIconDataMap.end()) {
        return false;
    }

    RoleIconData& iconData = it->second;

    // 画像が読み込まれているがテクスチャが未生成の場合、テクスチャを生成
    if (iconData.loadedImage && iconData.empty && iconData.image) {
        int textureId = mc::GlStateManager::genTexture();
        iconData.texId = textureId;

        mc::Minecraft::GetInstance()->textures->loadTexture(iconData.image, textureId);

        // BufferedImageは不要になったので解放
        mc::BufferedImage::Dtor(iconData.image, true);
        iconData.image = nullptr;
        iconData.empty = false;
        iconData.loadedImage = false;
    }

    bool hasTexture = !iconData.empty;
    if (hasTexture) {
        texId = iconData.texId;
    }

    return hasTexture;
}

EOpenDTextureId MCRoleManager::getRoleTexture(UserRole role) {
    auto it = roleIconIDMap.find(role);
    if (it != roleIconIDMap.end()) {
        return it->second;
    }
    return OPEN_D_TEXTURE_OPEN_D_LOGO;
}

// === 既存のメソッド実装 ===

void MCRoleManager::updateMiiName() {
    if (originalName.empty()) {
        return;
    }

    if (!this->rolesVisible) {
        setMiiName(originalName);
        return;
    }

    sortRolesByPriority(this->currentRoles);

    std::stringstream newNameStream;
    for (const auto& role : currentRoles) {
        std::string roleStr = roleToString(role);
        if (!roleStr.empty()) {
            newNameStream << roleStr << ROLE_SEPARATOR;
        }
    }
    newNameStream << originalName;
    setMiiName(newNameStream.str());
}

void MCRoleManager::setRolesVisibility(bool visible) {
    if (this->rolesVisible != visible) {
        this->rolesVisible = visible;
        updateMiiName();
    }
}

bool MCRoleManager::areRolesVisible() const {
    return this->rolesVisible;
}

void MCRoleManager::setOriginalName(const std::string& newName) {
    this->originalName = newName;
    updateMiiName();
}

void MCRoleManager::setRoles(const std::vector<UserRole>& roles) {
    if (originalName.empty()) {
        initialize();
    }
    this->currentRoles = roles;

    std::sort(this->currentRoles.begin(), this->currentRoles.end());
    this->currentRoles.erase(std::unique(this->currentRoles.begin(), this->currentRoles.end()), this->currentRoles.end());
    auto it = std::remove(this->currentRoles.begin(), this->currentRoles.end(), UserRole::NONE);
    this->currentRoles.erase(it, this->currentRoles.end());

    if (this->editionRole != UserRole::NONE) {
        bool found = false;
        for (const auto& role : this->currentRoles) {
            if (role == this->editionRole) {
                found = true;
                break;
            }
        }
        if (!found) {
            this->currentRoles.push_back(this->editionRole);
        }
    }

    updateMiiName();
}

void MCRoleManager::addRole(UserRole role) {
    if (role == UserRole::NONE) return;
    if (originalName.empty()) {
        initialize();
    }

    if (!hasRole(role)) {
        this->currentRoles.push_back(role);
        updateMiiName();
    }
}

void MCRoleManager::removeRole(UserRole role) {
    if (role == UserRole::NONE || role == this->editionRole) return;
    if (originalName.empty()) {
        initialize();
    }

    auto it = std::remove(this->currentRoles.begin(), this->currentRoles.end(), role);
    if (it != this->currentRoles.end()) {
        this->currentRoles.erase(it, this->currentRoles.end());
        updateMiiName();
    }
}

void MCRoleManager::clearRoles() {
    if (originalName.empty()) {
        initialize();
    }
    this->currentRoles.clear();
    if (this->editionRole != UserRole::NONE) {
        this->currentRoles.push_back(this->editionRole);
    }
    updateMiiName();
}

const std::vector<UserRole>& MCRoleManager::getRoles() const {
    return currentRoles;
}

bool MCRoleManager::hasRole(UserRole role) const {
    for (const auto& r : currentRoles) {
        if (r == role) {
            return true;
        }
    }
    return false;
}

std::string MCRoleManager::getOriginalName() const {
    return originalName;
}

std::string MCRoleManager::extractOriginalName(const std::string& miiNameWithRoles) {
    std::string nameToParse = miiNameWithRoles;

    while (true) {
        size_t separatorPos = nameToParse.find(ROLE_SEPARATOR);
        if (separatorPos == std::string::npos) {
            return nameToParse;
        }

        std::string roleStr = nameToParse.substr(0, separatorPos);
        UserRole role = stringToRole(roleStr);

        if (role != UserRole::NONE) {
            nameToParse = nameToParse.substr(separatorPos + 1);
        } else {
            return nameToParse;
        }
    }
}

std::vector<UserRole> MCRoleManager::extractRoles(const std::string& miiNameWithRoles) {
    std::vector<UserRole> roles;
    std::string nameToParse = miiNameWithRoles;

    while (true) {
        size_t separatorPos = nameToParse.find(ROLE_SEPARATOR);
        if (separatorPos == std::string::npos) {
            break;
        }

        std::string roleStr = nameToParse.substr(0, separatorPos);
        UserRole role = stringToRole(roleStr);

        if (role != UserRole::NONE) {
            roles.push_back(role);
            nameToParse = nameToParse.substr(separatorPos + 1);
        } else {
            break;
        }
    }
    return roles;
}

void MCRoleManager::setMiiName(const std::string& name) {
    mc::CProfile* profileInstance = mc::CProfile::getInstance();
    if (!profileInstance) return;

    mc::CProfile::PROFILE_DETAILS* profile = profileInstance->getProfileDetails();
    if (!profile) return;
    profile->setMiiName(UCS1ToUCS2(name.c_str()).c_str());
}

std::string MCRoleManager::getMiiName() {
    mc::CProfile* profileInstance = mc::CProfile::getInstance();
    if (!profileInstance) return "";

    mc::CProfile::PROFILE_DETAILS* profile = profileInstance->getProfileDetails();
    if (!profile) return "";

    const wchar_t* name = profile->getMiiName();
    return UCS2ToUTF8(name);
}

#endif // MICRO_DIAMOND_ENABLED
