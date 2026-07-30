#include "MCFixTradePacket.h"

#include <libs/mc/item/Item.hpp>
#include <libs/mc/item/ItemInstance.hpp>
#include <libs/mc/item/trading/Merchant.hpp>
#include <libs/mc/item/trading/MerchantRecipe.hpp>
#include <libs/mc/item/trading/MerchantRecipeList.hpp>
#include <libs/mc/container/Inventory.hpp>
#include <libs/mc/container/MerchantMenu.hpp>
#include <libs/mc/entity/player/ServerPlayer.hpp>
#include <libs/mc/world/stats/CommonStats.hpp>
#include <libs/mc/world/stats/GenericStats.hpp>
#include <libs/mc/network/packet/TradeItemPacket.hpp>
#include <libs/mc/network/listener/ServerGamePacketListenerImpl.hpp>
MCFixTradePacket::MCFixTradePacket(OpenD *opend)
    : OpenDToggleModule(opend, ("FixTradePacket"), OPEN_D_MESSAGE_PATCH_FIX_TRADE_PACKET, OPEN_D_TEXTURE_NULL)
{
}

void MCFixTradePacket::CustomHandleTradeItem(mc::ServerGamePacketListenerImpl *listener, mc_boost::shared_ptr<mc::TradeItemPacket> packet)
{
    mc_boost::shared_ptr<mc::ServerPlayer> player = listener->player;
    mc::MerchantMenu *merchantMenu = static_cast<mc::MerchantMenu*>(player->currentContainer);

    if (merchantMenu->field_0x20 != packet->field_0x18)
        return;

    mc_boost::shared_ptr<mc::Merchant> merchant = merchantMenu->getMerchant();
    mc::MerchantRecipeList *offers = merchant->invoke_getOffers(player.get());
    if (!offers)
        return;

    if (packet->slot >= offers->size())
        return;

    mc::MerchantRecipe *recipe = offers->at(packet->slot);
    if (recipe->isDeprecated())
        return;

    mc::not_null_ptr<mc::ItemInstance> buyA = recipe->getBuyAItem();
    mc::not_null_ptr<mc::ItemInstance> buyB = recipe->getBuyBItem();
    mc::Inventory *inventory = player->inventory;

    int countA = inventory->countMatchesWithTags(buyA);
    int countB = inventory->countMatchesWithTags(buyB);

    if ((!buyA->isEmpty() && countA < buyA->getCount()) ||
        (!buyB->isEmpty() && countB < buyB->getCount()))
    {
        player->refreshContainer(merchantMenu);
        return;
    }

    merchant->invoke_notifyTrade(recipe);

    inventory->removeResourcesWithTags(buyA);
    inventory->removeResourcesWithTags(buyB);

    mc::not_null_ptr<mc::ItemInstance> sell = recipe->getSellItem()->copy();

    mc::Stat *stat = mc::CommonStats::instance->invoke_get_itemsBought(sell->getItem()->VALIDgetId());
    mc::arrayWithLength<unsigned char> param = mc::GenericStats::param_itemsBought(sell);
    player->invoke_awardStat(stat, param);
    
    if (!inventory->add(sell))
        player->drop(sell, false);
}
