#pragma once

#include <functional>
#include <unordered_map>

#include <opend/grape_hyacinth/GHClientBase.h>
#include <opend/grape_hyacinth/GHFW.h>
#include <opend/grape_hyacinth/datas/GHResourceData.h>
#include <opend/grape_hyacinth/datas/GHTextureData.h>
#include <opend/infrastructure/OpenD_Device.h>
#include <opend/infrastructure/process/MinecraftInitProcess.h>
#include <opend/infrastructure/resource/TextureData.h>

#include <utils/logger.h>

#include "ghui/backends/ghui_impl_gx2.h"
#include "ghui/backends/ghui_impl_wiiu.h"
#include "ghui/ghui.h"
#include "ghui/ghui_internal.h"
#include "ghui/ghui_memory_editor.h"
#include "interfaces/OpenDNoticeUI.h"
#include "interfaces/OpenDShutdownUI.h"
#include "minecraft/MCBlockPacketAPI.h"
#include "minecraft/MCPlayerTeam.h"
#include "string/OpenDMessageTable.h"
#include "string/StringTables.h"
#include "styles/StyleColors.h"
#include "styles/StyleVers.h"
#include "texture/EOpenDTextureId.h"
#include "texture/EOpenDTexturePath.h"
#include "texture/OpenDTextureList.h"

class OpenDCategory;
class OpenDModule;
class OpenDToggleModule;

class OpenD : public GHClientBase
{
public: 
    enum UiMode {
        GamePad,
        Controller,
    };

private:
    MCBlockPacketAPI blockPacketAPI;
    GHFW *ghfw{nullptr};
    GHUIContext *context{nullptr};
    GHUIIO *io{nullptr};

    OpenDTextureList *textureList{nullptr};

    bool IsBackgroundFocused{false};

    class OpenDMainUI *mainUI{nullptr};

    OpenDMessageTable openDMsgs;
    StyleColors styleColors;
    StyleVers styleVers;

    float globalAlpha{0.0f};

    OpenDNoticeUI *noticeUI{nullptr};

    OpenDShutdownUI *shutdownUI{nullptr};

    UiMode uiMode{UiMode::GamePad};

    std::unordered_map<std::string, OpenDModule *> modules;
    std::unordered_map<std::string, OpenDToggleModule *> toggleModules;

    std::function<void(std::vector<char>, GHTextureData *)> screenShotCallback;
    uint64_t screenShotTime{0};
    uint64_t screenShotCountFrame{0};
    float screenShotAnimTimer{1.0f};

public:
    OpenD(GHFW *ghfw_);
    ~OpenD();
    void uiInit() override;
    void update() override;
    void draw() override;

    void screenShot(bool showUI, std::function<void(std::vector<char>, GHTextureData *)> callback);

    GHFW &getGHFW() const;
    MCBlockPacketAPI &getBlockPacketAPI() { return blockPacketAPI; }
    GHFileSystemDevice &getFS() const;
    OpenDMessageTable &getOpenDMsgTable();
    StyleColors &getOpenDStyleColors();
    OpenDMainUI *getMainUI();
    OpenDNoticeUI *getNoticeUI();
    OpenDTextureList &getTextureList();
    float getGlobalAlpha() { return globalAlpha; };
    void setGlobalAlpha(float alpha) { globalAlpha = alpha; };
    bool isClientFocused() const;
    std::vector<OpenDCategory *> getCategories();
    inline void registerModule(std::string id, OpenDModule *module) { modules[id] = module; }
    inline void registerToggleModule(std::string id, OpenDToggleModule *toggleModule) { toggleModules[id] = toggleModule; }
    inline const std::unordered_map<std::string, OpenDModule *> &getModule() { return modules; }
    inline const std::unordered_map<std::string, OpenDToggleModule *> &getToggleModule() { return toggleModules; }
    inline UiMode getUiMode() { return uiMode; }
    inline void setUiMode(UiMode uiMode) { this->uiMode = uiMode; }
public:
    MCPlayerTeam mcPlayerTeam;
};
