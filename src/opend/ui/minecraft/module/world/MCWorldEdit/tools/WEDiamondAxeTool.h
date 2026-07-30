#include "../WETool.h"

#include <memory>

class OpenD;

namespace mc_boost { template <typename T> class shared_ptr; }

namespace we
{

namespace bd { class BuildingData; }

class WEDiamondAxeTool : public WETool
{
private:
    std::unique_ptr<bd::BuildingData> clipboard;
    
public:
    WEDiamondAxeTool(OpenD *opend, WorldEdit *worldEdit, WEState *state);

    void onUse(mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> me) override;
    void onUpdate() override;
    void onRender(mc::Entity *entity, float partialTicks) override;
};

} // namespace we
