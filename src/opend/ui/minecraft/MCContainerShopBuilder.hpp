#pragma once

#include <string>
#include <vector>
#include <map>
#include <functional>
#include <memory>

#include <libs/mc/mc.h>
#include "MCContainerMenuBuilder.h" // Utilize MCContainerMenuBuilder

// Forward declaration
class MCContainerShopBuilder;

/**
 * @class MCContainerShop
 * @brief A wrapper for MCContainerMenu that provides shop functionality.
 */
class MCContainerShop {
public:
    MCContainerShop(std::shared_ptr<MCContainerMenu> menu, MCContainerShopBuilder* builder);

    /**
     * @brief Sets a product in a specific slot of the shop.
     * @param slot The slot index.
     * @param displayItem The item to display in the container.
     * @param giveItem The item to give to the player on purchase.
     * @param cost The cost item.
     * @param onPurchase Callback on successful purchase.
     * @param onFail Callback on failed purchase.
     */
    void setItem(int slot, mc::not_null_ptr<mc::ItemInstance> displayItem, mc::not_null_ptr<mc::ItemInstance> giveItem, mc::not_null_ptr<mc::ItemInstance> cost,
                 std::function<void(mc::ServerPlayer*)> onPurchase = nullptr,
                 std::function<void(mc::ServerPlayer*)> onFail = nullptr);
    
    std::shared_ptr<MCContainerMenu> getMenu();

private:
    std::shared_ptr<MCContainerMenu> menu;
    MCContainerShopBuilder* builder; // To call helper methods of the builder
};

/**
 * @class MCContainerShopBuilder
 * @brief A class that builds and manages shop GUIs using MCContainerMenuBuilder.
 */
class MCContainerShopBuilder {
public:
    /**
     * @brief Constructor.
     */
    explicit MCContainerShopBuilder() {
        menuBuilder = std::make_unique<MCContainerMenuBuilder>();
    }

    /**
     * @brief Creates a new shop.
     * @param title The title of the shop.
     * @param rows The number of rows in the shop.
     * @return A shared pointer to the newly created shop.
     */
    std::shared_ptr<MCContainerShop> createShop(mstd::wstring title, int rows);

    std::shared_ptr<MCContainerShop> getShop(mstd::wstring title);

    /**
     * @brief Displays a shop to a player.
     * @param player The player.
     * @param shop The shop to display.
     */
    void showShop(mc::ServerPlayer* player, std::shared_ptr<MCContainerShop> shop);

    /**
     * @brief Updates the shop states. Should be called periodically.
     */
    void tick() {
        if (menuBuilder) {
            menuBuilder->tick();
        }
    }

    /**
     * @brief Gets the underlying menu builder.
     * @return A pointer to the MCContainerMenuBuilder instance.
     */
    MCContainerMenuBuilder* getMenuBuilder() {
        return menuBuilder.get();
    }

friend class MCContainerShop;
private:
    /**
     * @brief Checks if the player's inventory has enough items for the cost.
     */
    bool hasPlayerEnoughItems(mc::ServerPlayer* player, mc::not_null_ptr<mc::ItemInstance> costItem);

    /**
     * @brief Consumes the specified items from the player's inventory.
     */
    bool consumePlayerItems(mc::ServerPlayer* player, mc::not_null_ptr<mc::ItemInstance> costItem);

    /**
     * @brief Gives an item to player using NBT tag method.
     */
    void giveItemViaNBT(mc::ServerPlayer* player, mc::not_null_ptr<mc::ItemInstance> item);

    std::unique_ptr<MCContainerMenuBuilder> menuBuilder;
};