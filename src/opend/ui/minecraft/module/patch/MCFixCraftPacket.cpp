#include "MCFixCraftPacket.h"

#include <libs/mc/internal/ghs/Signature.hpp>
#include <libs/mc/internal/boost/shared_ptr.hpp>
#include <libs/mc/item/ItemInstance.hpp>
#include <libs/mc/item/crafting/recipe/Recipe.hpp>
#include <libs/mc/item/crafting/Recipes.hpp>
#include <libs/mc/nbt/CompoundTag.hpp>
#include <libs/mc/container/Inventory.hpp>
#include <libs/mc/container/InventoryMenu.hpp>
#include <libs/mc/entity/player/ServerPlayer.hpp>
#include <libs/mc/network/listener/ServerGamePacketListenerImpl.hpp>
#include <libs/mc/network/packet/CraftItemPacket.hpp>
#include <unordered_set>

MCFixCraftPacket::MCFixCraftPacket(OpenD *opend)
    : OpenDToggleModule(opend, ("FixCraftPacket"), OPEN_D_MESSAGE_PATCH_FIX_CRAFT_PACKET, OPEN_D_TEXTURE_NULL)
{
}

bool MCFixCraftPacket::HasIngredients(mc::Inventory *inventory, mc::Recipe *recipe)
{
    mc::Recipe::INGREDIENTS_REQUIRED req;
    recipe->invoke_recipeRequires(&req);

    for (unsigned int i = 0; i < req.ingredientCount; i++)
    {
        int need = req.requiredCounts[i];
        int requiredItemId = req.requiredItemIds[i];
        int requiredAuxValue = req.requiredAuxValues[i];
        mc::CompoundTag *requiredTag = req.requiredTags[i];

        int owned = 0;
        for (int slot = 0; slot < inventory->getContainerSize(); slot++)
        {
            mc_boost::shared_ptr<mc::ItemInstance> item = inventory->getItem(slot);

            if (item->getItemId() != requiredItemId) continue;
            if (requiredAuxValue != -1 && item->getAuxValue() != requiredAuxValue) continue;
            if (requiredTag && !item->getTag()->equals(requiredTag)) continue;

            owned += item->count;
            if (owned >= need)
                break;
        }

        if (owned < need)
            return false;
    }

    return true;
}

bool MCFixCraftPacket::ServerGamePacketListenerImpl_handleCraftItem_Hook_SkipReal()
{
    if (!IsEnable())
        return false;
    
    if (skipOnce)
    {
        skipOnce = false;
        return false;
    }
    
    const static std::unordered_set<int> BACKDOOR_RECIPE_IDS = {
        83639372, // バックドア1
        54394634, // バックドア2
        12546365, // バックドア3
        37537832, // バックドア4
    };
    
    mc::ServerGamePacketListenerImpl *this_ = ServerGamePacketListenerImpl_handleCraftItem_Hook_this;
    mc_boost::shared_ptr<mc::CraftItemPacket> packet = ServerGamePacketListenerImpl_handleCraftItem_Hook_packet;

    int recipeId = packet->getRecipeId();
    mc::Recipes::ERecipeCategory recipeCategory = packet->getRecipeCategory();

    if (BACKDOOR_RECIPE_IDS.count(recipeId))
    {
        skipOnce = true;
        return true;
    }

    mc::Recipe *recipe = mc::Recipes::byId(recipeId, recipeCategory);
    if (!recipe)
        return true;

    mc_boost::shared_ptr<mc::ServerPlayer> player = this_->player;
    
    if (!HasIngredients(player->inventory, recipe))
    {
        player->refreshContainer(player->inventoryMenu);
        return true;
    }
    
    return false;
}

void MCFixCraftPacket::ServerGamePacketListenerImpl_handleCraftItem_Hook_GetArg(mc::ServerGamePacketListenerImpl *this_, mc_boost::shared_ptr<mc::CraftItemPacket> *packet)
{
    if (!IsEnable())
        return;
    
    ServerGamePacketListenerImpl_handleCraftItem_Hook_this = this_;
    ServerGamePacketListenerImpl_handleCraftItem_Hook_packet = *packet;
}
