#pragma once

#include <opend/ui/interfaces/OpenDControlsUI.h>

#include <memory>


class OpenD;
class OpenDControlsUI;

namespace we
{

class WEConfig
{
private:
    bool rendering = true;

    std::shared_ptr<OpenDControlsUI> executeControlsUI;
    std::shared_ptr<OpenDControlsUI> rangeSetCurrentPosControlsUI;
    std::shared_ptr<OpenDControlsUI> decreaseRadiusControlsUI;
    std::shared_ptr<OpenDControlsUI> increaseRadiusControlsUI;
    std::shared_ptr<OpenDControlsUI> decreaseThresholdControlsUI;
    std::shared_ptr<OpenDControlsUI> increaseThresholdControlsUI;

public:
    WEConfig(OpenD *opend)
      : executeControlsUI(std::make_shared<OpenDControlsUI>(opend, "ExecuteControls", BUTTON_DOWN | BUTTON_ZL)),
        rangeSetCurrentPosControlsUI(std::make_shared<OpenDControlsUI>(opend, "RangeSetCurrentPosControls", BUTTON_DOWN | BUTTON_ZR)),
        decreaseRadiusControlsUI(std::make_shared<OpenDControlsUI>(opend, "DecreaseRadiusControls", BUTTON_DOWN | BUTTON_L)),
        increaseRadiusControlsUI(std::make_shared<OpenDControlsUI>(opend, "IncreaseRadiusControls", BUTTON_DOWN | BUTTON_R)),
        decreaseThresholdControlsUI(std::make_shared<OpenDControlsUI>(opend, "DecreaseThresholdControls", BUTTON_LEFT | BUTTON_L)),
        increaseThresholdControlsUI(std::make_shared<OpenDControlsUI>(opend, "IncreaseThresholdControls", BUTTON_LEFT | BUTTON_R))
    {
    }

    bool isRenderingEnabled() const { return rendering; }
    void setRenderingEnabled(bool enable) { rendering = enable; }
    
    std::shared_ptr<OpenDControlsUI> getExecuteControlsUI() const { return executeControlsUI; }
    std::shared_ptr<OpenDControlsUI> getRangeSetCurrentPosControlsUI() const { return rangeSetCurrentPosControlsUI; }
    std::shared_ptr<OpenDControlsUI> getDecreaseRadiusControlsUI() const { return decreaseRadiusControlsUI; }
    std::shared_ptr<OpenDControlsUI> getIncreaseRadiusControlsUI() const { return increaseRadiusControlsUI; }
    std::shared_ptr<OpenDControlsUI> getDecreaseThresholdControlsUI() const { return decreaseThresholdControlsUI; }
    std::shared_ptr<OpenDControlsUI> getIncreaseThresholdControlsUI() const { return increaseThresholdControlsUI; }
};

} // namespace we
