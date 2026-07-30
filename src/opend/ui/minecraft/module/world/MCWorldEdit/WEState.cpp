#include "WEState.h"

#include "WEConfig.h"
#include "WERange.h"
#include "WEHistory.h"


namespace we
{

WEState::WEState(OpenD *opend)
    : range(new WERange()),
      config(new WEConfig(opend)),
      history(new WEHistory())
{
}

WEState::~WEState()
{
    delete range;
    delete config;
    delete history;
}

int WEState::getRadius() const { return radius; }
int WEState::getThreshold() const { return threshold; }
bool WEState::isHookEnabled() const { return hookEnabled; }
WEConfig *WEState::getConfig() const { return config; }
WERange *WEState::getRange() const { return range; }
WETool *WEState::getCurrentTool() const { return currentTool; }
WEHistory *WEState::getHistory() const { return history; }

void WEState::setRadius(int value) { radius = value; }
void WEState::setThreshold(int value) { threshold = value; }
void WEState::setHookEnabled(bool enabled) { hookEnabled = enabled; }
void WEState::setConfig(WEConfig *config) { this->config = config; }
void WEState::setRange(WERange *range) { this->range = range; }
void WEState::setCurrentTool(WETool *tool) { currentTool = tool; }
void WEState::setHistory(WEHistory *history) { this->history = history; }

} // namespace we
