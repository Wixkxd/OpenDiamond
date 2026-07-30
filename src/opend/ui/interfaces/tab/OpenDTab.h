#pragma once

#include <vector>

#include "../../ghui/ghui.h"
#include "../../string/EOpenDMessageTable.h"
#include "../../texture/EOpenDTextureId.h"

#include "../module/OpenDModule.h"

class OpenD;

class OpenDTab
{
    OpenD *opend;
    EOpenDMessageTable tabMsgId;
    EOpenDTextureId tabIconTexId;
    std::vector<OpenDModule *> modules;

public:
    OpenDTab(OpenD *opend, EOpenDMessageTable tabMsgId, EOpenDTextureId tabIconTexId, std::vector<OpenDModule *> modules);
    virtual ~OpenDTab();

    inline void AddModule(OpenDModule *module) { modules.emplace_back(module); }
    inline void RemoveModule(OpenDModule *module)
    { for (auto itr = modules.begin(); itr != modules.end(); ){ if(*itr == module){ itr = modules.erase(itr); } else itr++; }}
    inline std::vector<OpenDModule *> GetModules() { return modules; }
    virtual void TabBackground();
    virtual void TabForeground();
    virtual void Main();
};