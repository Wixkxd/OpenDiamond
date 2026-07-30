#include "OpenD.h"

#include <algorithm>
#include <cstdint>
#include <filesystem>
#include <string>
#include <vector>

#include <coreinit/thread.h>
#include <coreinit/title.h>

// Graphics includes
#include <gx2/clear.h>
#include <gx2/mem.h>
#include <gx2/registers.h>
#include <gx2/sampler.h>
#include <gx2/state.h>
#include <gx2/swap.h>
#include <gx2/texture.h>

#include <nn/fp.h>

// Input includes
#include <vpad/input.h>

#include <OpenDiamondConfig.h>
#include <libs/mc/client/Minecraft.hpp>
#include <libs/mc/rendering/Renderer.hpp>
#include <libs/toml.hpp>

#include <utils/DeltaTime.h>
#include <utils/exceptions.h>

#include "styles/OpenDTheme.h"

#include "minecraft/MCHookEvent.h"

#if OPEND_EDITION == OPEND_EDITION_DEV
#include "minecraft/test/MCTestFunc.h"
#include "minecraft/test/MCTestHook.h"

#include "test/OpenDDebugUtils.h"
#endif

#include "shader/MotionBlur.h"

#include "OpenDMainUI.h"

#ifdef __COMPILE_ELF__
#include "FileTable.h"
#endif

extern bool DemoUIEnable;
extern bool OpenDDebugUtilsEnable;

OpenD::OpenD(GHFW *ghfw_)
{
    ghfw = ghfw_;
    openDMsgs.loadlngFilesFolder(("OpenDiamond/res/Languages"), ghfw);
    textureList = new OpenDTextureList(this);
}

OpenD::~OpenD()
{
    
}

#include <coreinit/dynload.h>
#include <coreinit/mcp.h>

void OpenD::uiInit()
{
    DEBUG_FUNCTION_LINE("OpenD::uiInit()");
    DeltaTimeInit();

    srand(time(nullptr));

    // Setup GHUI context
    GHUI_CHECKVERSION();
    context = GHUI::CreateContext();

    io = &GHUI::GetIO();
    (void) io;

    io->ConfigFlags |= GHUIConfigFlags_NavEnableGamepad; // Enable Gamepad Controls
    io->IniFilename = nullptr;

    // GHUIスタイルを設定
    // 初期テーマを適用（設定読み込み前はDarkGray）
    styleColors.ApplyBaseTheme();
    
    // テーマシステムを初期化
    OpenDTheme::Initialize();
    
    // StyleColorsのグローバルインスタンスを設定
    StyleColors::SetInstance(&styleColors);
    
    // テーマとカラーを適用
    styleColors.apply();

    // Scale everything by 2 for the Wii U
    GHUI::GetStyle().ScaleAllSizes(2.0f);
    io->FontGlobalScale = 1.0f;

    // Setup platform and renderer backends
    GHUI_ImplWiiU_Init();
    GHUI_ImplGX2_Init();

    // Setup display sizes and scales
    io->DisplaySize.x = 1280.f; // set the current display width
    io->DisplaySize.y = 720.f;  // set the current display height here

    DEBUG_FUNCTION_LINE("io->DisplaySize.x = %f", io->DisplaySize.x);
    DEBUG_FUNCTION_LINE("io->DisplaySize.y = %f", io->DisplaySize.y);

#ifndef __COMPILE_ELF__
    io->Fonts->AddFontFromFileTTF(("OpenDiamond/res/Fonts/font.ttf"), 32.0f, nullptr, io->Fonts->GetGlyphRangesJapanese());

    DEBUG_FUNCTION_LINE("AddFontFromFileTTF");

    int i = 0;
    for (auto path : EOpenDTexturePath)
    {
        textureList->add(path, i);
        i++;
    }
#else
    io->Fonts->AddFontFromMemoryTTF((void *) Fonts_font_ttf, (unsigned int) _sizeof_Fonts_font_ttf, 32.0f, nullptr, io->Fonts->GetGlyphRangesJapanese());

    DEBUG_FUNCTION_LINE("AddFontFromFileTTF");

    int i = 0;
    for (auto &file : EOpenDTexturePath)
    {
        textureList->add(ghfw->createTextureData((void *) file.first, file.second), i);
        i++;
    }
#endif

    GHUI::SetRenderArrowTexture(textureList->get(OPEN_D_TEXTURE_UI_ARROW));
    DEBUG_FUNCTION_LINE("SetRenderArrowTexture");
    GHUI::SetRenderArrowSize(GHVec2(24.0f, 24.0f));

    mainUI = new OpenDMainUI(this);
    DEBUG_FUNCTION_LINE("new OpenDMainUI");
    noticeUI = new OpenDNoticeUI(this);
    DEBUG_FUNCTION_LINE("new OpenDNoticeUI");
    shutdownUI = new OpenDShutdownUI(this);

#if OPEND_EDITION == OPEND_EDITION_DEV
    //TestHookPatch();
#endif

    //ネットワーク切断対策
    //kernel_write_value(0x03491AE8, 0x4E800020);

    MotionBlurInit();
    DEBUG_FUNCTION_LINE("MotionBlurInit()");

    blockPacketAPI.StartWorker();
    DEBUG_FUNCTION_LINE("MCBlockPacketAPI::StartWorker()");

    DEBUG_FUNCTION_LINE("OpenD::uiInit() end");
}
void OpenD::update()
{
    blockPacketAPI.Update();
    GHUI::SetCurrentContext(context);

#if OPEND_EDITION == OPEND_EDITION_FREE
    unsigned long long int title_id = OSGetTitleID();

    if (title_id == 0x00050000101dbe00)
    {
        wchar_t *tmp = (L"Open Diamond " OPEND_VER_SHORT_WSTRING L" オープンソース版 をプレイ中");
        nn::fp::UpdateGameModeDescription((const char16_t *) tmp);
    }
    else
    {
        wchar_t *tmp = (L"Playing Open Diamond " OPEND_VER_SHORT_WSTRING L" Open Source Edition");
        nn::fp::UpdateGameModeDescription((const char16_t *) tmp);
    }
#endif

    GHUI_ImplWiiU_ProcessInput();

    // Start the GHUI frame
    GHUI_ImplGX2_NewFrame();

    GHUI::NewFrame();

    {
        std::string crashThreadName;
        std::string crashReport;
        if (ConsumePendingCrashReport(crashThreadName, crashReport) && noticeUI)
        {
            noticeUI->notify(
                    "Crash Report",
                    "A background thread crashed: " + crashThreadName + "\n\n" + crashReport,
                    20.0f);
        }
    }

    if (screenShotCallback)
    {
        if (screenShotAnimTimer)
        {
            screenShotAnimTimer = std::max(0.0f, 1.0f - (mc::Minecraft::currentTimeMillis() - screenShotTime) / 250.0f);
        }
        else
        {
            if (screenShotCountFrame > 2)
            {
                std::vector<char> image;
                GHTextureData *texData{nullptr};

                (texData = getGHFW().createTextureData(&mc::Renderer::instance->GetColorBufferDRC()->surface))->convertJpg(image);

                screenShotCallback(image, texData);
                screenShotTime = mc::Minecraft::currentTimeMillis();
                screenShotCallback = nullptr;
                screenShotCountFrame = 0;
            }
            else
                screenShotCountFrame++;
        }
    }
    else if (screenShotTime)
    {
        auto time = mc::Minecraft::currentTimeMillis() - screenShotTime;

        if (time < 250)
        {
            screenShotAnimTimer = std::max(0.0f, 1.0f - time / 250.0f);

            GHDrawList *drawList = GHUI::GetForegroundDrawList();

            drawList->AddRectFilled(0.0f, {io->DisplaySize.x, io->DisplaySize.y}, GHColor(1.0f, 1.0f, 1.0f, screenShotAnimTimer), 0.0f);

            screenShotAnimTimer = 0.0f;
        }
        else
        {
            screenShotAnimTimer = std::max(1.0f, mc::Minecraft::currentTimeMillis() - screenShotTime / 500.0f);

            if (screenShotAnimTimer == 1.0f)
            {
                screenShotTime = 0;
                screenShotCountFrame = 0;
                screenShotAnimTimer = 1.0f;
            }
        }
    }

    bool isHideUI(screenShotCountFrame);

    GGHUI->NavFormingTimer = 0.0f;

    styleColors.update();
    styleVers.StyleVersDefault();

    if (!isHideUI)
    {
        noticeUI->update();
        mainUI->Update();
    }
#if OPEND_EDITION == OPEND_EDITION_DEV
    MCTestFunc();
    //if(DemoUIEnable) GHUI::ShowDemoForm();
    if(OpenDDebugUtilsEnable) ShowOpenDDebugUtils();
#endif
    shutdownUI->Update();
    
    static bool pressShutdownButton{false};
    
    if(*(int*)0x102EFA68_IA & 0x200)//シャットダウンボタンを押したか
    {
        pressShutdownButton = true;
    }
    else if(pressShutdownButton)
    {
        shutdownUI->ShowUI();
        pressShutdownButton = false;
    }

    GHUI::Render();

    IsBackgroundFocused = GHUI::IsBackgroundFocused();

    DeltaTimeUpdate();
}

void OpenD::draw()
{
    MotionBlurDraw();

    GX2SetViewport(0, 0, io->DisplaySize.x, io->DisplaySize.y, 0.0f, 1.0f);

    // Render draw data
    GHUI_ImplGX2_RenderDrawData(GHUI::GetDrawData());
    GX2SetViewport(0, 0, io->DisplaySize.x, io->DisplaySize.y, 0.0f, 1.0f);
    GX2SetScissor(0, 0, io->DisplaySize.x, io->DisplaySize.y);
    GX2Flush();
}

void OpenD::screenShot(bool showUI, std::function<void(std::vector<char>, GHTextureData *)> callback)
{
    screenShotCallback = callback;
    screenShotTime = mc::Minecraft::currentTimeMillis();
}

GHFW &OpenD::getGHFW() const
{
    return *ghfw;
}

GHFileSystemDevice &OpenD::getFS() const
{
    return *ghfw->getFileSystemDevice();
}

OpenDMessageTable &OpenD::getOpenDMsgTable()
{
    return openDMsgs;
}

StyleColors &OpenD::getOpenDStyleColors()
{
    return styleColors;
}

OpenDMainUI *OpenD::getMainUI()
{
    return mainUI;
}

OpenDNoticeUI *OpenD::getNoticeUI()
{
    return noticeUI;
}

OpenDTextureList &OpenD::getTextureList()
{
    return *textureList;
}

bool OpenD::isClientFocused() const
{
    return IsBackgroundFocused;
}

std::vector<OpenDCategory *> OpenD::getCategories()
{
    return mainUI->GetCategories();
}

