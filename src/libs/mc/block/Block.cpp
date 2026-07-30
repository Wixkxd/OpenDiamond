#include "Block.hpp"

#include <libs/mc/item/ItemInstance.hpp>

namespace mc
{

mc_boost::shared_ptr<ItemInstance> Block::invoke_getSilkTouchItemInstance(BlockState const *blockState)
{
    mc_boost::shared_ptr<ItemInstance> result;
    invoke_getSilkTouchItemInstance(result, blockState);
    return result;
}

} // namespace mc
