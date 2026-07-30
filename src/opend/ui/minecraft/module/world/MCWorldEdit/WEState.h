#pragma once

#include <opend/ui/OpenD.h>

#include "WETool.h"
#include "WERange.h"
#include "WEConfig.h"
#include "WEHistory.h"


namespace we
{

class WEState
{
private:
    int radius{5};
    int threshold{0};
    bool hookEnabled{false};
    WERange *range;
    WEConfig *config;
    WETool *currentTool;
    WEHistory *history;

public:
    WEState(OpenD *opend);
    ~WEState();

    int getRadius() const;
    int getThreshold() const;
    bool isHookEnabled() const;
    WEConfig *getConfig() const;
    WERange *getRange() const;
    WETool *getCurrentTool() const;
    WEHistory *getHistory() const;
    
    void setRadius(int value);
    void setThreshold(int value);
    void setHookEnabled(bool enabled);
    void setConfig(WEConfig* config);
    void setRange(WERange* range);
    void setCurrentTool(WETool* tool);
    void setHistory(WEHistory* history);
};

} // namespace we
