#include "../WETool.h"

#include "../utils/allocator.h"

#include <vector>
#include <libs/mc/internal/boost/shared_ptr.hpp>

class OpenD;

namespace we
{

class WEStoneHoeTool : public WETool
{
    unordered_set<Vec3i> modifiedBlockCache;
    int64_t lastCacheClearTime;
    
public:
    WEStoneHoeTool(OpenD *opend, WorldEdit *worldEdit, WEState *state);

    vector<Vec3i> getBlocks(mc::Level *level, const Vec3i &centerPos);

    void onUse(mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> me) override;
    void onUpdate() override;
    void onRender(mc::Entity *entity, float partialTicks) override;
};

} // namespace we
