#include "../WETool.h"

#include <libs/mc/internal/boost/shared_ptr.hpp>

class OpenD;

namespace we
{

class WEWoodenPickaxeTool : public WETool
{
public:
    WEWoodenPickaxeTool(OpenD *opend, WorldEdit *worldEdit, WEState *state);

    void onUse(mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> me, const Vec3i &pos) override;
    void onRender(mc::Entity *entity, float partialTicks) override;
};

} // namespace we
