#include "../WETool.h"

#include "../utils/allocator.h"

#include <libs/mc/internal/boost/shared_ptr.hpp>

class OpenD;

namespace we
{

class WETallGrassTool : public WETool
{
private:
    struct Block
    {
        int id, data;

        Block(int id, int data = 0)
            : id(id), data(data)
        {
        }

        bool operator==(const Block &other) const
        {
            bool isSameId = this->id == other.id;
            if (this->data == -1 || other.data == -1)
                return isSameId;
            bool isSameData = this->id == other.data;
            return isSameId && isSameData;
        }

        bool operator!=(const Block &other) const
        {
            return !operator==(other);
        }
    };

    vector<Block> uniqueBlocks;
    
public:
    WETallGrassTool(OpenD *opend, WorldEdit *worldEdit, WEState *state);

    void onUse(mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> me, const Vec3i &pos) override;
    void onRender(mc::Entity *entity, float partialTicks) override;
};

} // namespace we
