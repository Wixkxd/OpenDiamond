#include "LivingEntity.hpp"

#include <libs/mc/item/ItemInstance.hpp>

namespace mc
{

not_null_ptr<ItemInstance> LivingEntity::invoke_getMainHandItem()
{
    not_null_ptr<ItemInstance> result;
    invoke_getMainHandItem(result);
    return result;
}

} // namespace mc
