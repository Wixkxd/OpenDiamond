#include "OpenDCategory.h"

#include <algorithm>
#include <exception>
#include <filesystem>
#include <fstream>
#include <string>

#include <utils/DeltaTime.h>

#include "../../OpenD.h"
#include "../tab/OpenDTab.h"

#ifdef __COMPILE_ELF__
extern bool gOpenDSdAvailable;
#endif

OpenDCategory::OpenDCategory(OpenD *opend, const char *configName, EOpenDMessageTable categoryMsgId, EOpenDTextureId categoryIconTexId, std::vector<OpenDModule *> modules, std::vector<OpenDTab *> tabs)
    : configName(configName)
    , categoryMsgId(categoryMsgId), categoryIconTexId(categoryIconTexId), tabs(tabs), opend(opend)
{
    try
    {
#ifdef __COMPILE_ELF__
        config = toml::parse_file(std::string("sd:/OpenDiamond/save/module/") + std::string(configName) + ".toml");
#else
        config = toml::parse_file(std::string("OpenDiamond/save/module/") + std::string(configName) + ".toml");
#endif
    }
    catch (...)
    {
        config = toml::table{};
    }
    
    for (auto &module : modules)
    {
        module->SetCategory(this);
    }
    for (auto &tab : tabs)
        for (auto &module : tab->GetModules())
        {
            module->SetCategory(this);
            modules.emplace_back(module);
        }
    this->modules = modules;
    oldLngName = opend->getOpenDMsgTable().getCurrentlngCode();
    SortModule();
}

OpenDCategory::~OpenDCategory()
{
    std::vector<OpenDModule *> deletedModules;
    for (auto &module : modules)
    {
        if (!module || std::find(deletedModules.begin(), deletedModules.end(), module) != deletedModules.end())
            continue;
        module->SetCategory(nullptr);
        delete module;
        deletedModules.emplace_back(module);
    }
    modules.clear();

    for (auto &tab : tabs)
        delete tab;
    tabs.clear();
}

void OpenDCategory::AddModule(OpenDModule *module)
{
    module->SetCategory(this);
    modules.emplace_back(module);
    SortModule();
}

void OpenDCategory::RemoveModule(OpenDModule *module)
{
    for (auto &tab : tabs) tab->RemoveModule(module);
    for (auto itr = modules.begin(); itr != modules.end(); ){ if(*itr == module){ itr = modules.erase(itr); } else itr++; }
}

void OpenDCategory::AddTab(OpenDTab *tab)
{
    tabs.emplace_back(tab); for (auto &module : tab->GetModules()) module->SetCategory(this);
}

void OpenDCategory::ImmediateSaveConfig()
{
#ifdef __COMPILE_ELF__
    if (!gOpenDSdAvailable)
        return;
#endif
    try
    {
#ifdef __COMPILE_ELF__
        const std::string path = "sd:/OpenDiamond/save/module/";
#else
        const std::string path = "OpenDiamond/save/module/";
#endif
        std::filesystem::create_directories(path);

        const std::string filename = path + std::string(configName) + ".toml";
        const std::string tempFilename = path + std::string(configName) + ".tmp";

        std::ofstream ofs(tempFilename);
        if (!ofs.is_open())
            return;

        ofs << config << std::endl;
        ofs.close();

        std::filesystem::remove(filename);
        std::filesystem::rename(tempFilename, filename);
    }
    catch (const std::filesystem::filesystem_error &e)
    {
        DEBUG_FUNCTION_LINE("filesystem_error: %s", e.what());
    }
    catch (const std::exception &e)
    {
        DEBUG_FUNCTION_LINE("OpenDCategory: config save failed: %s", e.what());
    }
}

void OpenDCategory::SortModule()
{
    std::sort(modules.begin(), modules.end(), [](OpenDModule* a, OpenDModule* b)
    {
        return std::string(a->GetNameMsg()) < std::string(b->GetNameMsg());
    });
    for (auto &tab : tabs)
    {
        delete tab;
    }
    tabs.clear();
    for ( ; tabs.size() < (modules.size() < 4 ? modules.size() : 4); )
    {
        tabs.emplace_back(new OpenDTab(opend, OPEN_D_MESSAGE_NULL, OPEN_D_TEXTURE_NULL, {}));
    }

    int columns = modules.size() / 4;
    int remainder = modules.size() % 4;

    int index = 0;

    for (int i = 0; i < 4; i++)
    {
        int currentColumns = columns + (remainder > i ? 1 : 0);

        for (int j = 0; j < currentColumns; j++)
        {
            tabs[i]->AddModule(modules[index]);
            index++;
        }
    }
}

void OpenDCategory::CategoryBackground()
{
    // モジュール実行はOpenDMainUIで行うため、ここではMain()のみ実行
    Main();

    if(oldLngName != opend->getOpenDMsgTable().getCurrentlngCode())
    {
        SortModule();
        oldLngName = opend->getOpenDMsgTable().getCurrentlngCode();
    }

    if(saveInterval > 60.0f)
    {
        ImmediateSaveConfig();
        saveInterval = 0.0f;
        saveExecute = false;
    }
    else if(saveExecute) saveInterval += 1_DeltaTime;
}

void OpenDCategory::HandleException(const char *stage, const char *reason)
{
    exceptionBlocked = true;
    auto msg = [this](EOpenDMessageTable id, const char *fallback) -> const char *
    {
        if (!opend)
            return fallback;
        const char *text = opend->getOpenDMsgTable()[id];
        return text ? text : fallback;
    };

    exceptionReason = reason ? reason : msg(OPEN_D_MESSAGE_EXCEPTION_UNKNOWN, "Unknown exception");

    std::string categoryName = opend ? opend->getOpenDMsgTable()[GetNameMsgId()] : GetConfigName();
    std::string title = msg(OPEN_D_MESSAGE_EXCEPTION_CATEGORY_TITLE, "OpenDiamond Category Exception");
    std::string text = std::string(msg(OPEN_D_MESSAGE_EXCEPTION_CATEGORY_LABEL, "Category")) + ": " + categoryName + "\n"
        + msg(OPEN_D_MESSAGE_EXCEPTION_STAGE_LABEL, "Stage") + ": " + (stage ? stage : "unknown") + "\n"
        + msg(OPEN_D_MESSAGE_EXCEPTION_REASON_LABEL, "Reason") + ": " + exceptionReason;

    DEBUG_FUNCTION_LINE("%s", text.c_str());
    if (opend && opend->getNoticeUI())
        opend->getNoticeUI()->notify(title, text, 8.0f);
}

void OpenDCategory::ClearExceptionBlock()
{
    if (!exceptionBlocked)
        return;

    exceptionBlocked = false;
    exceptionReason.clear();
}

void OpenDCategory::SafeCategoryBackground()
{
    if (exceptionBlocked)
        return;

    try
    {
        CategoryBackground();
    }
    catch (const std::exception &e)
    {
        HandleException("CategoryBackground", e.what());
    }
    catch (...)
    {
        HandleException("CategoryBackground", opend ? opend->getOpenDMsgTable()[OPEN_D_MESSAGE_EXCEPTION_UNKNOWN] : "Unknown exception");
    }
}

void OpenDCategory::SafeCategoryForeground()
{
    if (exceptionBlocked)
    {
        auto msg = [this](EOpenDMessageTable id, const char *fallback) -> const char *
        {
            if (!opend)
                return fallback;
            const char *text = opend->getOpenDMsgTable()[id];
            return text ? text : fallback;
        };

        std::string categoryName = opend ? opend->getOpenDMsgTable()[GetNameMsgId()] : GetConfigName();
        std::string text = std::string(msg(OPEN_D_MESSAGE_EXCEPTION_CATEGORY_LABEL, "Category")) + ": " + categoryName + "\n"
            + msg(OPEN_D_MESSAGE_EXCEPTION_CATEGORY_RETRY_BODY, "Retrying after the previous exception stop.") + "\n"
            + msg(OPEN_D_MESSAGE_EXCEPTION_REASON_LABEL, "Reason") + ": "
            + (exceptionReason.empty() ? msg(OPEN_D_MESSAGE_EXCEPTION_UNKNOWN, "Unknown exception") : exceptionReason);
        if (opend && opend->getNoticeUI())
            opend->getNoticeUI()->notify(msg(OPEN_D_MESSAGE_EXCEPTION_CATEGORY_RETRY_TITLE, "OpenDiamond Category Retry"), text, 5.0f);
        ClearExceptionBlock();
        return;
    }

    try
    {
        CategoryForeground();
    }
    catch (const std::exception &e)
    {
        HandleException("CategoryForeground", e.what());
    }
    catch (...)
    {
        HandleException("CategoryForeground", opend ? opend->getOpenDMsgTable()[OPEN_D_MESSAGE_EXCEPTION_UNKNOWN] : "Unknown exception");
    }
}

void OpenDCategory::CategoryForeground()
{   
    if(opend->getUiMode() == OpenD::UiMode::GamePad){
        GHUI::BeginChild(configName, GHVec2{1080.0f, 640.0f}, GHUIChildFlags_None, GHUIFormFlags_NoNav | GHUIFormFlags_NoScrollbar);
        
        // タブのUIレンダリング（各タブが自分のモジュールのModuleForegroundを実行）
        int i = 0;
        for (auto &tab : tabs)
        {
            i++;
            GHUI::PushStyleVar(GHUIStyleVar_ItemSpacing, {10.0f, 9.0f});
            
            tab->TabForeground();
            
            GHUI::PopStyleVar();
            GHUI::PushStyleVar(GHUIStyleVar_ItemSpacing, {30.0f, 30.0f});
            if (i % 4)
                GHUI::SameLine();
            GHUI::PopStyleVar();
        }
        
        GHUI::EndChild();
    }
    else if(opend->getUiMode() == OpenD::UiMode::Controller){
        if(GHUI::TreeNode(opend->getOpenDMsgTable()[GetNameMsgId()])){
            // カテゴリレベルで全モジュールを優先度順にソート
            std::vector<OpenDModule *> sortedModules = modules;
            std::sort(sortedModules.begin(), sortedModules.end(), [](OpenDModule* a, OpenDModule* b)
            {
                return a->GetPriority() < b->GetPriority();
            });

            // 優先度順にモジュールのModuleForeground()を実行
            for(auto &module : sortedModules){
                module->SafeModuleForeground();
            }
            GHUI::TreePop();
        }
    }
}

void OpenDCategory::Main()
{
}
