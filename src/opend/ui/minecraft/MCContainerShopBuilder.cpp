#include "MCContainerShopBuilder.hpp"

#include <libs/mc/container/Inventory.hpp>
#include <libs/mc/entity/player/ServerPlayer.hpp>
#include <libs/mc/item/Item.hpp>
#include <libs/mc/item/ItemInstance.hpp>
#include <libs/mc/client/sound/SoundEvent.hpp>
#include <libs/mc/network/listener/ServerGamePacketListenerImpl.hpp>
#include <opend/opend_main.h>
#include <libs/mc/nbt/CompoundTag.hpp>
#include <libs/mc/nbt/ListTag.hpp>
#include <libs/mc/item/Items.hpp>

// =================================================
// MCContainerShop
// =================================================

MCContainerShop::MCContainerShop(std::shared_ptr<MCContainerMenu> menu, MCContainerShopBuilder* builder)
    : menu(menu), builder(builder) {}

void MCContainerShop::setItem(int slot, mc::not_null_ptr<mc::ItemInstance> displayItem, mc::not_null_ptr<mc::ItemInstance> giveItem, mc::not_null_ptr<mc::ItemInstance> cost,
                              std::function<void(mc::ServerPlayer*)> onPurchase,
                              std::function<void(mc::ServerPlayer*)> onFail) {
    if (!menu || !builder || !displayItem || !giveItem || !cost || displayItem->isEmpty() || cost->isEmpty()) {
        DEBUG_FUNCTION_LINE("Invalid arguments for setItem");
        return;
    }

    // Pass the purchase logic as a callback.
    auto purchaseCallback = [this, giveItem, cost, onPurchase, onFail](mc::ServerPlayer* player) mutable {
        if (builder->hasPlayerEnoughItems(player, cost)) {
            DEBUG_FUNCTION_LINE("Player has enough items for purchase");
            if (builder->consumePlayerItems(player, cost)) {
                DEBUG_FUNCTION_LINE("Successfully consumed player items");
                // Use standard inventory add method for automatic stacking
                mc::not_null_ptr<mc::ItemInstance> productCopy = giveItem->copy();
                player->inventory->add(productCopy);
                player->inventory->setChanged();
                DEBUG_FUNCTION_LINE("Added product to player inventory with automatic stacking");
                
                // Play success sound
                mc_boost::shared_ptr<mc::Packet> soundPacket(
                mc::ClientboundSoundPacket::__ct(nullptr, *(mc::SoundEvent**)0x109C6220, 
                                               mc::SoundSource::MASTER,
                                               player->position.x, 
                                               player->position.y, 
                                               player->position.z,
                                               1.0f, 1.0f));
                if (soundPacket) {
                    player->packetListener->send(soundPacket);
                    soundPacket->deletePacket();
                    DEBUG_FUNCTION_LINE("Sent success sound packet");
                }
                if (onPurchase) {
                    onPurchase(player);
                    DEBUG_FUNCTION_LINE("Executed onPurchase callback");
                }
            } else {
                DEBUG_FUNCTION_LINE("Failed to consume player items (fallback)");
                // This is unlikely to happen if hasPlayerEnoughItems is correct, but as a fallback.
                mc_boost::shared_ptr<mc::Packet> soundPacket(
                mc::ClientboundSoundPacket::__ct(nullptr, *(mc::SoundEvent**)0x109C6220, 
                                               mc::SoundSource::MASTER,
                                               player->position.x, 
                                               player->position.y, 
                                               player->position.z,
                                               1.0f, 1.0f));
                if (soundPacket) {
                    player->packetListener->send(soundPacket);
                    soundPacket->deletePacket();
                    DEBUG_FUNCTION_LINE("Sent fail sound packet (fallback)");
                }
                if (onFail) {
                    onFail(player);
                    DEBUG_FUNCTION_LINE("Executed onFail callback (fallback)");
                }
            }
        } else {
            DEBUG_FUNCTION_LINE("Player does not have enough items");
            // Not enough items
            mc_boost::shared_ptr<mc::Packet> soundPacket(
                mc::ClientboundSoundPacket::__ct(nullptr, *(mc::SoundEvent**)0x109C6220, 
                                               mc::SoundSource::MASTER,
                                               player->position.x, 
                                               player->position.y, 
                                               player->position.z,
                                               1.0f, 1.0f));
            if (soundPacket) {
                player->packetListener->send(soundPacket);
                soundPacket->deletePacket();
                DEBUG_FUNCTION_LINE("Sent fail sound packet");
            }
            if (onFail) {
                onFail(player);
                DEBUG_FUNCTION_LINE("Executed onFail callback");
            }
        }
    };

    menu->setItem(slot, false, displayItem, purchaseCallback);
    DEBUG_FUNCTION_LINE("Set item in menu with purchase callback");
}

std::shared_ptr<MCContainerMenu> MCContainerShop::getMenu() {
    return menu;
}


// =================================================
// MCContainerShopBuilder
// =================================================

std::shared_ptr<MCContainerShop> MCContainerShopBuilder::createShop(mstd::wstring title, int rows) {
    auto menu = menuBuilder->createMenu(std::move(title), rows);
    DEBUG_FUNCTION_LINE("Created menu for shop");
    auto shop = std::make_shared<MCContainerShop>(menu, this);
    DEBUG_FUNCTION_LINE("Created shop instance");
    return shop;
}

std::shared_ptr<MCContainerShop> MCContainerShopBuilder::getShop(mstd::wstring title) {
    auto menu = menuBuilder->getMenu(std::move(title));
    DEBUG_FUNCTION_LINE("Got menu for shop");
    auto shop = std::make_shared<MCContainerShop>(menu, this);
    DEBUG_FUNCTION_LINE("Created shop instance");
    return shop;
}

void MCContainerShopBuilder::showShop(mc::ServerPlayer* player, std::shared_ptr<MCContainerShop> shop) {
    if (!player || !shop) {
        DEBUG_FUNCTION_LINE("Player or shop is null");
        return;
    }
    menuBuilder->showMenu(player, shop->getMenu());
    DEBUG_FUNCTION_LINE("Showing shop menu to player");
}

bool MCContainerShopBuilder::hasPlayerEnoughItems(mc::ServerPlayer* player, mc::not_null_ptr<mc::ItemInstance> costItem) {
    // Add an explicit check for a null or invalid costItem pointer
    if (!costItem || costItem->isEmpty()) {
        DEBUG_FUNCTION_LINE("costItem is null or no item");
        return false;
    }

    int needed = costItem->getCount();
    int found = 0;
    auto* inventory = player->inventory;
    for (int i = 0; i < inventory->getContainerSize(); ++i) {
        auto item = inventory->getItem(i);
        if (item && !item->isEmpty() && inventory->isSameItem(item, costItem, true)) {
            found += item->getCount();
            DEBUG_FUNCTION_LINE("Found matching item in inventory");
        }
    }
    DEBUG_FUNCTION_LINE("Finished checking inventory");
    return found >= needed;
}

bool MCContainerShopBuilder::consumePlayerItems(mc::ServerPlayer* player, mc::not_null_ptr<mc::ItemInstance> costItem) {
    if (!hasPlayerEnoughItems(player, costItem)) {
        DEBUG_FUNCTION_LINE("Player does not have enough items to consume");
        return false;
    }

    int toRemove = costItem->getCount();
    auto* inventory = player->inventory;
    for (int i = 0; i < inventory->getContainerSize(); ++i) {
        if (toRemove == 0) {
            DEBUG_FUNCTION_LINE("All items consumed, breaking loop");
            break;
        }
        auto item = inventory->getItem(i);
        if (item && !item->isEmpty() && inventory->isSameItem(item, costItem, true)) {
            DEBUG_FUNCTION_LINE("Found matching item to consume");
            int count = item->getCount();
            if (count > toRemove) {
                item->shrink(toRemove);
                DEBUG_FUNCTION_LINE("Shrunk item stack");
                toRemove = 0;
            } else {
                // Consume the entire stack by setting nullptr to the slot.
                inventory->setItem(i, mc::ItemInstance::EMPTY);
                DEBUG_FUNCTION_LINE("Consumed entire item stack");
                toRemove -= count;
            }
        }
    }
    inventory->setChanged();
    DEBUG_FUNCTION_LINE("Inventory set to changed after consumption");
    return toRemove == 0;
}

void MCContainerShopBuilder::giveItemViaNBT(mc::ServerPlayer* player, mc::not_null_ptr<mc::ItemInstance> item) {
    if (!player || !item || item->isEmpty()) {
        DEBUG_FUNCTION_LINE("Invalid player or item for NBT addition");
        return;
    }
    
    // Use proper ItemInstance save method to create NBT
    mc::CompoundTag *itemTag = mc::CompoundTag::__ct(nullptr);
    item->save(itemTag);
    DEBUG_FUNCTION_LINE("Saved ItemInstance to NBT tag");
    
    // Get player NBT data
    mc::CompoundTag *playerTag = mc::CompoundTag::__ct(nullptr);
    player->saveWithoutId(playerTag);
    
    mc::ListTag *inventory = playerTag->getList(L"Inventory", 10);
    
    // First, try to stack with existing items
    bool itemStacked = false;
    mstd::wstring itemId;
    itemTag->getString(itemId, L"id");
    int itemCount = itemTag->getByte(L"Count");
    int maxStackSize = 64; // Default max stack size
    
    // Check if item can stack (no enchantments or special properties)
    bool canStack = !itemTag->contains(L"ench") && !itemTag->contains(L"tag");
    
    if (canStack) {
        for (int i = 0; i < inventory->size(); ++i) {
            mc::CompoundTag *existingItem = inventory->getCompound(i);
            if (existingItem) {
                mstd::wstring existingId;
                existingItem->getString(existingId, L"id");
                int existingCount = existingItem->getByte(L"Count");
                
                // Check if items are the same type and can stack
                if (existingId == itemId && existingCount < maxStackSize) {
                    int spaceAvailable = maxStackSize - existingCount;
                    int toAdd = std::min(itemCount, spaceAvailable);
                    
                    existingItem->putByte(L"Count", existingCount + toAdd);
                    itemCount -= toAdd;
                    
                    DEBUG_FUNCTION_LINE("Stacked items with existing stack");
                    
                    if (itemCount <= 0) {
                        itemStacked = true;
                        break;
                    }
                }
            }
        }
    }
    
    // If not fully stacked, place remaining items in empty slot
    if (!itemStacked && itemCount > 0) {
        // Update item count if partially stacked
        if (itemCount != itemTag->getByte(L"Count")) {
            itemTag->putByte(L"Count", itemCount);
        }
        
        // Find empty slot (0-35 for main inventory)
        bool slotFound = false;
        for (int slot = 0; slot < 36; ++slot) {
            bool slotEmpty = true;
            
            // Check if slot is already occupied
            for (int i = 0; i < inventory->size(); ++i) {
                mc::CompoundTag *existingItem = inventory->getCompound(i);
                if (existingItem && existingItem->getByte(L"Slot") == slot) {
                    slotEmpty = false;
                    break;
                }
            }
            
            if (slotEmpty) {
                itemTag->putByte(L"Slot", slot);
                slotFound = true;
                DEBUG_FUNCTION_LINE("Found empty slot for remaining items");
                break;
            }
        }
        
        if (!slotFound) {
            // If no empty slot found, use slot 0
            itemTag->putByte(L"Slot", 0);
            DEBUG_FUNCTION_LINE("No empty slot found, using slot 0");
        }
        
        // Add item to inventory
        inventory->add(itemTag);
    }
    
    // Load the modified inventory back to player
    player->load(playerTag);
    DEBUG_FUNCTION_LINE("Successfully added item using proper NBT method with stacking");
}