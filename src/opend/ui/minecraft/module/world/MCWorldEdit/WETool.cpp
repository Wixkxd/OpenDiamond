#include "WETool.h"

#include "WEState.h"

#include <libs/mc/internal/boost/shared_ptr.hpp>
#include <libs/mc/item/Item.hpp>
#include <libs/mc/item/ItemInstance.hpp>


namespace we
{

WETool::WETool(OpenD *opend, WorldEdit *worldEdit, WEState *state, std::string name, int itemId, int itemDamage)
    : opend(opend), worldEdit(worldEdit), state(state), name(name), itemId(itemId), itemDamage(itemDamage)
{
}

WETool::~WETool()
{
}

void WETool::onUse(mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> me, const Vec3i &pos) {}
void WETool::onUse(mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> me) {}
void WETool::onRender(mc::Entity *entity, float partialTicks) {}
void WETool::onUpdate() {}

bool WETool::hasTool() const
{
    WETool *other = state->getCurrentTool();
    if (!other)
        return false;
    
    return this->getToolItemId() == other->getToolItemId() &&
           this->getToolItemDamage() == other->getToolItemDamage();
}

bool WETool::operator==(const WETool &other) const
{
    return this->getToolItemId() == other.getToolItemId() &&
           this->getToolItemDamage() == other.getToolItemDamage();
}

bool WETool::operator==(mc_boost::shared_ptr<mc::ItemInstance> &itemInstance) const
{
    bool isSameId = getToolItemId() == itemInstance->getItemId();
    bool isSameData = getToolItemDamage() == -1 ? true : getToolItemDamage() == itemInstance->getAuxValue();
    return isSameId && isSameData;
}

bool WETool::operator==(mc::Item *item) const
{
    return getToolItemId() == (int) mc::Item::getId(item);
}

} // namespace we
