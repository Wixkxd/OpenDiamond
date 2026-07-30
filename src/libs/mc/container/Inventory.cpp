#include "Inventory.hpp"

#include <libs/mc/item/ItemInstance.hpp>
namespace mc
{

not_null_ptr<ItemInstance> Inventory::offHand()
{
    int ptr = (unsigned intptr_t)this + 0x28;
    if (!(int*)ptr) return ItemInstance::EMPTY;
    ptr = *(int*)ptr;
    if (!(int*)ptr) return ItemInstance::EMPTY;
    return *(not_null_ptr<ItemInstance>*)ptr;
}

not_null_ptr<ItemInstance> Inventory::offHand_OB()
{
    int ptr = (unsigned intptr_t)this + (0x28);
    if (!(int*)ptr) return ItemInstance::EMPTY;
    ptr = *(int*)ptr;
    if (!(int*)ptr) return ItemInstance::EMPTY;
    return *(not_null_ptr<ItemInstance>*)ptr;
}

void Inventory::getItem_OB(not_null_ptr<ItemInstance> &item, unsigned int slot)
{
    ((void(*)(Inventory*,not_null_ptr<ItemInstance>&,unsigned int))(0x024A0B9C))(this, item, slot);
}

not_null_ptr<ItemInstance> Inventory::getItem_OB(unsigned int slot)
{
    not_null_ptr<ItemInstance> item;
    getItem_OB(item, slot);
    return item;
}

void Inventory::getArmor_OB(not_null_ptr<ItemInstance> &item, int slot)
{
    ((void(*)(Inventory*,not_null_ptr<ItemInstance>&,int))(0x024A1270))(this, item, slot);
}

not_null_ptr<ItemInstance> Inventory::getArmor_OB(int slot)
{
    not_null_ptr<ItemInstance> item;
    getArmor_OB(item, slot);
    return item;
}

int Inventory::countMatchesWithTags(not_null_ptr<ItemInstance> item)
{
    if (item->isEmpty())
        return 0;

    int total = 0;
    for (unsigned int slot = 0; slot < this->field_0xC; ++slot)
    {
        not_null_ptr<ItemInstance> slotItem = this->items[slot];
        if (slotItem->sameItemWithTags(item))
            total += slotItem->getCount();
    }
    return total;
}

} // namespace mc
