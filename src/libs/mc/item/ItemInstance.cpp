#include "ItemInstance.hpp"

#include "Item.hpp"

#include <utils/InstanceAddress.h>

namespace mc
{

not_null_ptr<ItemInstance> &ItemInstance::EMPTY = *(not_null_ptr<ItemInstance> *) IA(0x109DF7D0);

void ItemInstance::getName(const mstd::wstring &name)
{
    if (!isEmpty())
        base->getName(name, this);
}

int ItemInstance::getItemId()
{
    return Item::getId(base);
}

} // namespace mc
