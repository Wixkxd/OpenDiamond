#include "../WETool.h"

#include "../utils/allocator.h"

#include <opend/ui/minecraft/MCHookEvent.h>

class OpenD;

namespace we
{

class WEBuildersWandTool : public WETool, public MCHookEvent
{
public:
    WEBuildersWandTool(OpenD *opend, WorldEdit *worldEdit, WEState *state);

    void searchVein(const Vec3i &centerPos, const Vec3i &pos, mc::Level *level, vector<Vec3i> &vein, const Vec3i &dirVec, unsigned int radius, unsigned int maxVeinSize = 9999);
    void onUse();

    void onRender(mc::Entity *entity, float partialTicks) override;

    void LocalPlayer_handleMouseClick_Hook_BeginCall() override;
    bool LocalPlayer_handleMouseClick_Hook_SkipReal() override;
};

} // namespace we
