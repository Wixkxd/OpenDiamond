#include "MCContainerMenuBuilder.h"

#include <algorithm>
#include <utility> // std::move のために追加

#include <opend/opend_main.h>

#include <libs/mc/container/SimpleContainer.hpp>
#include <libs/mc/entity/player/ServerPlayer.hpp>
#include <libs/mc/container/AbstractContainerMenu.hpp>
#include <libs/mc/network/packet/serverbound/ServerboundContainerClickPacket.hpp>

// ========================================
// MCContainerMenuBuilder の実装
// ========================================

MCContainerMenuBuilder::MCContainerMenuBuilder()
    : currentPacket(nullptr) {}

std::shared_ptr<MCContainerMenu> MCContainerMenuBuilder::createMenu(mstd::wstring title, int rows) {
    int size = rows * 9;
    if (rows < 1 || rows > 6) {
        // 有効なサイズにクランプ（丸め込み）します。
        size = 27;
        DEBUG_FUNCTION_LINE("rows is out of range (1-6), clamping size to 27");
    }
    // MCContainerMenuのコンストラクタにtitleをムーブする
    auto menu = std::make_shared<MCContainerMenu>(std::move(title), size, this);
    DEBUG_FUNCTION_LINE("MCContainerMenu created");
    allMenus.push_back(menu);
    DEBUG_FUNCTION_LINE("Menu pushed to allMenus");
    return menu;
}

std::shared_ptr<MCContainerMenu> MCContainerMenuBuilder::getMenu(mstd::wstring title) {
    for (const auto& menu : allMenus) {
        if (menu->getTitle() == title) {
            return menu;
        }
    }
    return nullptr;
}

void MCContainerMenuBuilder::showMenu(mc::ServerPlayer* player, std::shared_ptr<MCContainerMenu> menu) {
    if (!player || !menu) {
        DEBUG_FUNCTION_LINE("player or menu is null");
        return;
    }

    // openContainerは、コンテナ画面を開くために必要なパケットをクライアントに送信します。
    player->openContainer(&menu->getContainer()->container);
    DEBUG_FUNCTION_LINE("player->openContainer() called");
    mtx.lock();
    openMenus[player] = menu;
    mtx.unlock();
    DEBUG_FUNCTION_LINE("Menu added to openMenus");
}

void MCContainerMenuBuilder::removeMenu(MCContainerMenu* menu) {
    // すべてのメニューのリストから削除します。
    allMenus.erase(std::remove_if(allMenus.begin(), allMenus.end(),
        [menu](const std::shared_ptr<MCContainerMenu>& ptr) {
            return ptr.get() == menu;
        }), allMenus.end());
    DEBUG_FUNCTION_LINE("Menu removed from allMenus");

    // プレイヤーからのこのメニューへの開いている参照をすべて削除します。
    mtx.lock();
    for (auto it = openMenus.begin(); it != openMenus.end(); ) {
        if (it->second.get() == menu) {
            DEBUG_FUNCTION_LINE("Found open menu reference to remove");
            // 注：これはプレイヤーのメニューを閉じるのではなく、追跡を削除するだけです。
            // メニューオブジェクトが破棄されるため、これは単なるクリーンアップです。
            it = openMenus.erase(it);
            DEBUG_FUNCTION_LINE("Reference removed from openMenus");
        } else {
            ++it;
        }
    }
    mtx.unlock();
}

void MCContainerMenuBuilder::tick() {
    // 開いているメニューを追跡し、プレイヤーがメニューを閉じた場合にクリーンアップします。
    // MCBackPackのisPlayerContainerOpenと全く同じ方法で判定します。
    mtx.lock();
    for (auto it = openMenus.begin(); it != openMenus.end(); ) {
        mc::ServerPlayer* player = it->first;

        bool should_erase = false;

        if (!player || !player->isAlive()) {
            // プレイヤーが無効です。
            should_erase = true;
            DEBUG_FUNCTION_LINE("Player is invalid or not alive");
        } else {
            mc::AbstractContainerMenu* currentContainer = player->currentContainer;
            if (!currentContainer) {
                // コンテナが閉じられています。
                should_erase = true;
                DEBUG_FUNCTION_LINE("Container is closed");
            } else {
                std::shared_ptr<MCContainerMenu> menu = it->second;

                // 1. アイテムリストのサイズを確認
                auto* items = currentContainer->getItems();
                constexpr size_t INVENTORY_SIZE = 0x24; // プレイヤーのインベントリサイズ
                size_t menu_size = menu->getSize();
                size_t expected_size = INVENTORY_SIZE + menu_size;

                if (!items || items->size() != expected_size) {
                    // またはアイテムリストのサイズが期待値と異なる場合、
                    // プレイヤーはコンテナを閉じたと判断します。
                    should_erase = true;
                    DEBUG_FUNCTION_LINE("Item list size does not match expected size");
                }
            }
        }

        if (should_erase) {
            DEBUG_FUNCTION_LINE("Erasing menu from openMenus");
            it = openMenus.erase(it);
            DEBUG_FUNCTION_LINE("Menu erased from openMenus");
        } else {
            ++it;
        }
    }
    mtx.unlock();
}

// 不安定な可能性があるので無効化

//void MCContainerMenuBuilder::ServerGamePacketListenerImpl_handleContainerClick_Hook_GetArg(mc::ServerGamePacketListenerImpl* this_, mc_boost::shared_ptr<mc::ServerboundContainerClickPacket>* packet) {
//    // SkipRealおよびEndCallで使用するためにパケットを保存します。
//    currentPacket = packet;
//    DEBUG_FUNCTION_LINE("Saved currentPacket");
//    currentListener = this_;
//    DEBUG_FUNCTION_LINE("Saved currentListener");
//
//}
//
//bool MCContainerMenuBuilder::ServerGamePacketListenerImpl_handleContainerClick_Hook_SkipReal() {
//    if (!currentPacket || !(*currentPacket)) {
//        DEBUG_FUNCTION_LINE("currentPacket is null");
//        return false;
//    }
//
//    // パケットからプレイヤーオブジェクトを見つけるには、プライマリサーバーインスタンスが必要です。
//    mc::MinecraftServer* server = currentListener->server;
//    if (!server) {
//        DEBUG_FUNCTION_LINE("server is null");
//        return false;
//    }
//
//    mc::ServerPlayer* player = currentListener->player.get();
//    if (!player) {
//        DEBUG_FUNCTION_LINE("player is null");
//        return false;
//    }
//
//    // このプレイヤーがこのビルダーのメニューを開いているか確認します。
//    mtx.lock();
//    auto it = openMenus.find(player);
//    if (it == openMenus.end()) {
//        DEBUG_FUNCTION_LINE("Player does not have a menu open from this builder");
//        mtx.unlock();
//        return false; // 我々のメニューではありません。
//    }
//
//    std::shared_ptr<MCContainerMenu> menu = it->second;
//
//    int slot = (*currentPacket)->slotNum;        
//    
//    // コンテナ領域外でのクリックは、スロット番号が負になります。
//    if (slot < 0) {
//        DEBUG_FUNCTION_LINE("Clicked outside container (slot < 0)");
//        mtx.unlock();
//        return true; // 外側をクリックしてアイテムをドロップさせたくないので、引き続きrealをスキップします。
//    }
//
//    const MCContainerMenu::MenuItem* menuItem = menu->getMenuItem(slot);
//    DEBUG_FUNCTION_LINE("Got menu item from slot");
//
//    if (menuItem && menuItem->callback) {
//        DEBUG_FUNCTION_LINE("Clickable item found, executing action");
//        // クリック可能なアイテムがあるので、そのアクションを実行します。
//        if(menuItem->isClose) {
//            player->closeContainer();
//            DEBUG_FUNCTION_LINE("Closed container");
//        }
//        else {
//            DEBUG_FUNCTION_LINE("Refreshed container");
//        }
//        menuItem->callback(player);
//        DEBUG_FUNCTION_LINE("Executed menu item callback");
//        
//    }
//    player->refreshContainer(player->currentContainer);
//
//    mtx.unlock();
//
//    // プレイヤーがメニューからアイテムを取り出すのを防ぐため、常にreal関数をスキップします。
//    return true;
//}

std::shared_ptr<MCContainerMenu> MCContainerMenuBuilder::getCurrentOpenMenu(mc::ServerPlayer* player) {
    mtx.lock();
    auto it = openMenus.find(player);
    if (it != openMenus.end()) {
        mtx.unlock();
        return it->second;
    }
    mtx.unlock();
    return nullptr;
}

void MCContainerMenuBuilder::updatePlayerMenu(mc::ServerPlayer* player, std::shared_ptr<MCContainerMenu> newMenu) {
    if (!player || !newMenu) {
        DEBUG_FUNCTION_LINE("player or newMenu is null");
        return;
    }
    
    // Update the tracking to point to the new menu
    mtx.lock();
    openMenus[player] = newMenu;
    mtx.unlock();
    DEBUG_FUNCTION_LINE("Updated player menu tracking for real-time container replacement");
}
