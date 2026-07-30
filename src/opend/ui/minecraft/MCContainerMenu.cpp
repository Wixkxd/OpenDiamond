#include "MCContainerMenu.h"
#include "MCContainerMenuBuilder.h"

#include <utility> // std::move のために追加

#include <libs/mc/internal/boost/shared_ptr.hpp>
#include <libs/mc/internal/std/string.hpp>
#include <libs/mc/item/ItemInstance.hpp>
#include <libs/mc/container/SimpleContainer.hpp>
#include <libs/mc/entity/player/ServerPlayer.hpp>

// ========================================
// MCContainerMenu の実装
// ========================================

MCContainerMenu::MCContainerMenu(mstd::wstring title, int size, MCContainerMenuBuilder* builder)
    : title(std::move(title)), builder(builder) { // titleをムーブする
    // SimpleContainerの第二引数はサイズです。
    container = mc::SimpleContainer::__ct(nullptr, 0, 0, this->title, size);
}

MCContainerMenu::~MCContainerMenu() {
    if (builder) {
        // ビルダーに通知して、参照をクリーンアップさせます。
        builder->removeMenu(this);
    }
}

void MCContainerMenu::setItem(int slot, bool isClose, mc_boost::shared_ptr<mc::ItemInstance> item, std::function<void(mc::ServerPlayer*)> callback) {
    if (slot >= 0 && slot < container->getContainerSize()) {
        container->setItem(slot, item);
        if (callback) {
            menuItems[slot] = {item, isClose, callback};
        } else {
            menuItems.erase(slot);
        }
    }
}

mc_boost::shared_ptr<mc::SimpleContainer> MCContainerMenu::getContainer() {
    return container;
}

const MCContainerMenu::MenuItem* MCContainerMenu::getMenuItem(int slot) const {
    auto it = menuItems.find(slot);
    if (it != menuItems.end()) {
        return &it->second;
    }
    return nullptr;
}

const mstd::wstring& MCContainerMenu::getTitle() const {
    return title;
}

int MCContainerMenu::getSize() {
    return container->getContainerSize();
}
