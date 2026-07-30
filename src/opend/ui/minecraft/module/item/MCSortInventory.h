#pragma once

#include <libs/mc/mc.h>
#include <libs/mc/util/not_null_ptr.hpp>
#include <utils/kernel.hpp>

#include "../../../interfaces/module/OpenDModule.h"

#include <algorithm>
#include <vector>
#include <map>

class OpenD;

class MCSortInventory : public OpenDModule
{
private:
    struct ItemInfo
    {
        mc::not_null_ptr<mc::ItemInstance> item;
        int itemId;
        int itemDamage;
        bool hasItem;
        int originalSlot;
        
        ItemInfo()
            : itemId(-1), hasItem(false), originalSlot(-1)
        {
        }
    };

    bool execute = false;
    int sortAttempts = 0;
    int sortCooldown = 0;
    std::vector<std::pair<int, int>> moveQueue;
    
    std::map<std::pair<int,int>, int> priorityMap;

public:
    MCSortInventory(OpenD *opend)
        : OpenDModule(opend, ("SortInventory"), OPEN_D_MESSAGE_ITEM_SORT_INVENTORY, OPEN_D_TEXTURE_NULL),
          priorityMap{
            {{261, -1}, 0},   // 弓
            {{276, -1}, 1},   // ダイヤ剣
            {{277, -1}, 2},   // ダイヤシャベル
            {{278, -1}, 3},   // ダイヤピッケル
            {{279, -1}, 4},   // ダイヤ斧
            {{293, -1}, 5},   // ダイヤクワ
            {{283, -1}, 6},   // 金剣
            {{284, -1}, 7},   // 金シャベル
            {{285, -1}, 8},   // 金ピッケル
            {{286, -1}, 9},   // 金斧
            {{294, -1}, 10},  // 金クワ
            {{267, -1}, 11},  // 鉄剣
            {{256, -1}, 12},  // 鉄シャベル
            {{257, -1}, 13},  // 鉄ピッケル
            {{258, -1}, 14},  // 鉄斧
            {{292, -1}, 15},  // 鉄クワ
            {{272, -1}, 16},  // 石剣
            {{273, -1}, 17},  // 石シャベル
            {{274, -1}, 18},  // 石ピッケル
            {{275, -1}, 19},  // 石斧
            {{291, -1}, 20},  // 石クワ
            {{268, -1}, 21},  // 木剣
            {{269, -1}, 22},  // 木シャベル
            {{270, -1}, 23},  // 木ピッケル
            {{271, -1}, 24},  // 木斧
            {{290, -1}, 25},  // 木クワ
            {{322, 1}, 26},   // 金リンゴ(エンチャ)
            {{322, 0}, 27},   // 金リンゴ(通常)
          }
    {
        moveQueue.reserve(36);
    }

    void ModuleConfigMenu() override
    {
        OpenDModule::ModuleConfigMenu();
    }

    void SyncConfig(toml::table &config) override
    {
        OpenDModule::SyncConfig(config);
    }

private:
    void SendClickPacket(mc::ClientPacketListener *listener, int slot, 
                         const mc_boost::shared_ptr<mc::ItemInstance> &item) const
    {
        // convert to packet slot
        if (slot <= 8)
            slot += 36;
        
        mc_boost::shared_ptr<mc::Packet> packet(mc::ServerboundContainerClickPacket::__ct(
            nullptr, 0, slot, 0, mc::ServerboundContainerClickPacket::ClickType::TAKE, item, 0));
        listener->send(packet);
        packet->deletePacket();
    }

    int GetItemPriority(int itemId, int itemDamage) const
    {
        auto exactKey = std::make_pair(itemId, itemDamage);
        auto exactIt = priorityMap.find(exactKey);
        if (exactIt != priorityMap.end())
            return exactIt->second;
        
        auto wildcardKey = std::make_pair(itemId, -1);
        auto wildcardIt = priorityMap.find(wildcardKey);
        if (wildcardIt != priorityMap.end())
            return wildcardIt->second;
        
        return 1000000 + itemId;
    }

public:
    void Main() override
    {
        if (sortCooldown > 0)
            sortCooldown--;

        if (IsActive())
        {
            execute = true;
            sortAttempts = 0;
        }
        DisableActive();

        if (!execute)
            return;

        if (sortCooldown > 0)
            return;

        mc::Minecraft *minecraft = mc::Minecraft::GetInstance();
        if (!minecraft)
            return;
        
        mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> me = minecraft->thePlayer;
        if (!me)
            return;
        
        mc::Inventory *inventory = me->inventory;
        if (!inventory)
            return;
        
        mc::ClientPacketListener *listener = me->packetListener;
        if (!listener)
            return;
        
        ItemInfo slots[36];
        std::vector<ItemInfo *> itemsToSort;
        itemsToSort.reserve(36);
        
        if (sortAttempts > 100)
        {
            execute = false;
            sortAttempts = 0;
            return;
        }
        
        for (int i = 0; i < 36; i++)
        {
            inventory->getItem(slots[i].item, i);
            slots[i].originalSlot = i;
            
            if (slots[i].item && slots[i].item->base != nullptr)
            {
                slots[i].hasItem = true;
                slots[i].itemId = slots[i].item->getItemId();
                slots[i].itemDamage = slots[i].item->damage;
                
                if (slots[i].itemId >= 0 && slots[i].itemId < 32768)
                    itemsToSort.push_back(&slots[i]);
            }
            else
            {
                slots[i].hasItem = false;
                slots[i].itemId = -1;
                slots[i].itemDamage = 0;
            }
        }
        
        if (itemsToSort.empty())
        {
            execute = false;
            sortAttempts = 0;
            return;
        }
        
        try
        {
            std::stable_sort(itemsToSort.begin(), itemsToSort.end(), 
                [this](const ItemInfo *a, const ItemInfo *b) -> bool {
                    if (!a || !b)
                        return false;
                    
                    int priorityA = GetItemPriority(a->itemId, a->itemDamage);
                    int priorityB = GetItemPriority(b->itemId, b->itemDamage);
                    
                    if (priorityA != priorityB)
                        return priorityA < priorityB;
                    
                    if (a->itemId != b->itemId)
                        return a->itemId < b->itemId;
                    
                    if (a->itemDamage != b->itemDamage)
                        return a->itemDamage < b->itemDamage;
                    
                    return a->originalSlot < b->originalSlot;
                });
        }
        catch (...)
        {
            execute = false;
            sortAttempts = 0;
            return;
        }
        
        for (size_t i = 0; i < itemsToSort.size(); ++i)
        {
            ItemInfo *targetItemInfo = itemsToSort[i];
            if (!targetItemInfo || !targetItemInfo->hasItem)
                continue;

            mc_boost::shared_ptr<mc::ItemInstance> targetItem = targetItemInfo->item;
            if (!targetItem)
                continue;

            int targetStackSize = targetItem->count;
            int maxStackSize = targetItem->getMaxStackSize();

            if (targetStackSize >= maxStackSize)
                continue;

            for (size_t j = i + 1; j < itemsToSort.size(); ++j)
            {
                ItemInfo *sourceItemInfo = itemsToSort[j];
                if (!sourceItemInfo || !sourceItemInfo->hasItem)
                    continue;

                mc_boost::shared_ptr<mc::ItemInstance> sourceItem = sourceItemInfo->item;
                if (!sourceItem)
                    continue;

                if (sourceItemInfo->itemId == targetItemInfo->itemId &&
                    sourceItemInfo->itemDamage == targetItemInfo->itemDamage)
                {
                    sortAttempts++;
                    SendClickPacket(listener, sourceItemInfo->originalSlot, sourceItem);
                    SendClickPacket(listener, targetItemInfo->originalSlot, targetItem);
                    sortCooldown = 3;
                    return;
                }
            }
        }
        
        moveQueue.clear();
        
        for (size_t i = 0; i < itemsToSort.size(); i++)
        {
            int targetSlot = (int) i;
            int currentSlot = itemsToSort[i]->originalSlot;
            
            if (currentSlot < 0 || currentSlot >= 36 || targetSlot < 0 || targetSlot >= 36)
                continue;
            
            if (currentSlot != targetSlot)
            {
                sortAttempts++;
                if (slots[targetSlot].hasItem)
                {
                    SendClickPacket(listener, currentSlot, slots[currentSlot].item);
                    SendClickPacket(listener, targetSlot, slots[targetSlot].item);
                    SendClickPacket(listener, currentSlot, slots[targetSlot].item);
                }
                else
                {
                    SendClickPacket(listener, currentSlot, slots[currentSlot].item);
                    SendClickPacket(listener, targetSlot, slots[currentSlot].item);
                }
                
                sortCooldown = 3;
                return;
            }
        }
        
        execute = false;
        sortAttempts = 0;
    }
};
