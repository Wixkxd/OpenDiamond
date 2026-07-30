#include "../WETool.h"

#include "../utils/allocator.h"

#include <libs/mc/internal/boost/shared_ptr.hpp>

class OpenD;

namespace we
{

class WEWoodenShovelTool : public WETool
{
private:
    unordered_map<Vec3i, vector<Vec3i>> blockCache;
    unordered_set<Vec3i> modifiedBlockCache;
    int64_t lastCacheClearTime;
    int lastRadius, lastThreshold;

public:
    WEWoodenShovelTool(OpenD *opend, WorldEdit *worldEdit, WEState *state);

    vector<Vec3i> getBlocks(mc::Level *level, const Vec3i &centerPos);

    void onUse(mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> me, const Vec3i &pos) override;
    void onUpdate() override;
    void onRender(mc::Entity *entity, float partialTicks) override;
};

} // namespace we
