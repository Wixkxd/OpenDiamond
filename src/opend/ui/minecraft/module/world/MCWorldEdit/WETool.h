#pragma once

#include <utils/logger.h>

#include <opend/ui/OpenD.h>

#include "utils/Vec3.h"
#include "utils/Vec3i.h"
#include "utils/utils.h"

namespace mc_boost { template <typename T> class shared_ptr; }

namespace mc
{

class Entity;
class MultiplayerLocalPlayer;
class Item;
class ItemInstance;
class GlStateManager;

} // namespace mc

namespace we
{

class WorldEdit;
struct WEState;

class WETool
{
public:
    OpenD *opend;
    WorldEdit *worldEdit;

private:
    WEState *state;
    std::string name;
    int itemId, itemDamage;
    bool overwriteRendering{false};
    bool autoRepeatEnabled{true};
    
public:
    WETool(OpenD *opend, WorldEdit *worldEdit, WEState *state, std::string name, int itemId, int itemDamage = -1);
    virtual ~WETool();

    virtual void onUse(mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> me, const Vec3i &pos);
    virtual void onUse(mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> me);
    virtual void onRender(mc::Entity *entity, float partialTicks);
    virtual void onUpdate();

    WEState *getState() const { return state; }
    const std::string &getName() const { return name; }
    int getToolItemId() const { return itemId; }
    int getToolItemDamage() const { return itemDamage; }
    bool shouldDisableRendering() const { return overwriteRendering; }
    void setOverwriteRendering(bool flag) { overwriteRendering = flag; }
    void setAutoRepeatEnabled(bool flag) { autoRepeatEnabled = flag; }
    bool getOverwriteRendering() const { return overwriteRendering; }
    bool getAutoRepeatEnabled() const { return autoRepeatEnabled; }
    bool hasTool() const;

    bool operator==(const WETool &other) const;
    bool operator==(mc_boost::shared_ptr<mc::ItemInstance> &itemInstance) const;
    bool operator==(mc::Item *item) const;
};

} // namespace we
