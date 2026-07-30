#pragma once

#include <string>
#include <vector>
#include <map>
#include <mutex>
#include <atomic>
#include <libs/mc/rendering/BufferedImage.hpp>
#include <opend/ui/ghui/ghui.h>
#include <utils/strUtils.h>
#include <opend/ui/OpenD.h>
#include "MCFileReader.h"



enum class UserRole {
    NONE,
    DEV,
    PRO,
    PREMIUM,
    FREE,
};

class MCRoleManager {
private:
    struct RoleIconData {
        std::string path{};
        mc::BufferedImage* image{nullptr};
        int texId{0};
        bool empty{true}; // This is now a regular bool
        std::atomic_bool loadingRequested{false};
        std::atomic_bool loadedImage{false};
        MCFileReader::FileData imageData{};

        RoleIconData() = default;

        // A custom constructor to use with emplace.
        RoleIconData(const std::string& p, int t, mc::BufferedImage* img, bool e, bool req, bool loaded)
            : path(p), image(img), texId(t), empty(e), loadingRequested(req), loadedImage(loaded) {}

        // Explicitly deleted copy constructor and assignment operator.
        RoleIconData(const RoleIconData&) = delete;
        RoleIconData& operator=(const RoleIconData&) = delete;

        // Move constructor.
        RoleIconData(RoleIconData&& other) noexcept
            : path(std::move(other.path)),
              image(other.image),
              texId(other.texId),
              empty(other.empty),
              loadingRequested(other.loadingRequested.load()),
              loadedImage(other.loadedImage.load()),
              imageData(std::move(other.imageData))
        {
            other.image = nullptr;
            other.texId = 0;
            other.empty = true;
            other.loadingRequested = false;
            other.loadedImage = false;
        }

        // Move assignment operator.
        RoleIconData& operator=(RoleIconData&& other) noexcept {
            if (this != &other) {
                cleanupImage();
                path = std::move(other.path);
                image = other.image;
                texId = other.texId;
                empty = other.empty;
                loadingRequested = other.loadingRequested.load();
                loadedImage = other.loadedImage.load();
                imageData = std::move(other.imageData);
                
                other.image = nullptr;
                other.texId = 0;
                other.empty = true;
                other.loadingRequested = false;
                other.loadedImage = false;
            }
            return *this;
        }

        ~RoleIconData() {
            cleanupImage();
        }

        void cleanupImage() {
            if (image) {
                mc::BufferedImage::Dtor(image, true);
                image = nullptr;
            }
            imageData.release();
            texId = 0;
            empty = true;
            loadingRequested = false;
            loadedImage = false;
        }
    };

    struct RoleTextureData {
        GHTextureID textureId{0};
        bool loaded{false};
    };
    std::vector<UserRole> currentRoles{};
    std::string originalName{};
    bool rolesVisible = true;
    UserRole editionRole = UserRole::NONE;
    
    std::map<UserRole, RoleIconData> roleIconDataMap{};
    std::mutex iconMutex{};
    
    std::map<UserRole, RoleTextureData> roleTextureDataMap{};
    std::mutex textureMutex{};

    MCRoleManager();
    MCRoleManager(const MCRoleManager&) = delete;
    MCRoleManager& operator=(const MCRoleManager&) = delete;
    MCRoleManager(MCRoleManager&&) = delete;
    MCRoleManager& operator=(MCRoleManager&&) = delete;
    
    void initialize();
    void updateMiiName();
    
    void initializeRoleIcons();
    std::string getRoleIconPath(UserRole role) const;
    
    void onIconLoadSuccess(UserRole role, MCFileReader::FileData&& data);
    void onIconLoadError(UserRole role, const std::string& filepath, const std::string& error);

    static const std::map<UserRole, std::string> roleToStringMap;
    static const std::map<std::string, UserRole> stringToRoleMap;
    static const std::map<UserRole, int> rolePriorityMap;
    static const std::map<UserRole, std::string> roleIconPathMap;
    static const std::map<UserRole, EOpenDTextureId> roleIconIDMap;

public:
    static constexpr char ROLE_SEPARATOR = '\x1F';
    static MCRoleManager* getInstance();
    ~MCRoleManager();
    void sortRolesByPriority(std::vector<UserRole>& roles);

    void setRoles(const std::vector<UserRole>& roles);
    void addRole(UserRole role);
    void removeRole(UserRole role);
    void clearRoles();
    const std::vector<UserRole>& getRoles() const;
    bool hasRole(UserRole role) const;
    
    void setRolesVisibility(bool visible);
    bool areRolesVisible() const;
    
    void setOriginalName(const std::string& newName);
    std::string getOriginalName() const;
    
    static std::string roleToString(UserRole role);
    static UserRole stringToRole(const std::string& roleStr);
    static std::string extractOriginalName(const std::string& miiNameWithRoles);
    static std::vector<UserRole> extractRoles(const std::string& miiNameWithRoles);
    
    void setMiiName(const std::string& name);
    std::string getMiiName();
    
    bool getRoleIconTexture(UserRole role, int& texId);
    void loadRoleIconAsync(UserRole role);
    void loadAllRoleIconsAsync();
    
    EOpenDTextureId getRoleTexture(UserRole role);
    UserRole getEditionRole() const { return editionRole; }
};