#include "../WETool.h"

#include <libs/mc/internal/boost/shared_ptr.hpp>

class OpenD;

namespace we
{

class WEClockTool : public WETool
{
public:
    WEClockTool(OpenD *opend, WorldEdit *worldEdit, WEState *state);

    std::string formatWithCommas(size_t num);

    void onUse(mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> me) override;
    void onUpdate() override;
    void onRender(mc::Entity *entity, float partialTicks) override;
};

} // namespace we
