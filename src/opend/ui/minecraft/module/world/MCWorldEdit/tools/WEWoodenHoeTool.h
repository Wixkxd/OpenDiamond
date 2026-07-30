#include "../WETool.h"

#include "../utils/allocator.h"

#include <libs/mc/internal/boost/shared_ptr.hpp>

class OpenD;

namespace we
{

class WEWoodenHoeTool : public WETool
{
    unordered_map<Vec3i, vector<std::pair<Vec3i, int>>> blockCache;
    int64_t lastCacheClearTime = 0;

    int lastRadius = 0,
        lastThreshold = 0;

public:
    WEWoodenHoeTool(OpenD *opend, WorldEdit *worldEdit, WEState *state);

    vector<std::pair<Vec3i, int>> getBlocks(mc::Level *level, const Vec3i &centerPos);

    void onUse(mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> me, const Vec3i &pos) override;
    void onUpdate() override;
    void onRender(mc::Entity *entity, float partialTicks) override;
};

} // namespace we
