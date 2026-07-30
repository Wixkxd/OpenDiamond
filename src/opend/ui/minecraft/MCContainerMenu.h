#pragma once

#include <string>
#include <vector>
#include <map>
#include <functional>
#include <memory>

#include <utils/logger.h>

#include <libs/mc/internal/std/string.hpp>
#include <libs/mc/internal/boost/shared_ptr.hpp>

namespace mc_boost { template <typename T> class shared_ptr; }

namespace mc
{

class ItemInstance;
class ServerPlayer;
class SimpleContainer;

} // namespace mc

// 前方宣言
class MCContainerMenuBuilder;

/**
 * @class MCContainerMenu
 * @brief カスタムのチェスト風メニューを表します。
 *
 * MCContainerMenuBuilderによって管理されます。ユーザーはこれを直接作成するべきではありません。
 */
class MCContainerMenu {
public:
    /**
     * @class MenuItem
     * @brief コンテナメニュー内のクリック可能なアイテムを表します。
     */
    struct MenuItem {
        mc_boost::shared_ptr<mc::ItemInstance> item;
        bool isClose = false;
        std::function<void(mc::ServerPlayer*)> callback;
    };

    MCContainerMenu(mstd::wstring title, int size, MCContainerMenuBuilder* builder);
    ~MCContainerMenu();

    /**
     * @brief メニューの特定のスロットにアイテムを設定します。
     * @param slot スロットのインデックス（0から始まる）。
     * @param item 表示するアイテム。
     * @param callback アイテムがクリックされたときに実行される関数。
     */
    void setItem(int slot, bool isClose, mc_boost::shared_ptr<mc::ItemInstance> item, std::function<void(mc::ServerPlayer*)> callback);

    /**
     * @brief メニューの特定のスロットのアイテムを取得します。
     * @param slot スロットのインデックス（0から始まる）。
     * @return mc_boost::shared_ptr<mc::ItemInstance> 見つかった場合はアイテム、そうでなければnullptr。
     */
    mc_boost::shared_ptr<mc::ItemInstance> getItem(int slot) const {
        auto it = menuItems.find(slot);
        if (it != menuItems.end()) {
            return it->second.item;
        }
        return nullptr;
    }

    mc_boost::shared_ptr<mc::SimpleContainer> getContainer();
    const MenuItem* getMenuItem(int slot) const;
    const mstd::wstring& getTitle() const;
    int getSize();

private:
    friend class MCContainerMenuBuilder;

    mstd::wstring title;
    mc_boost::shared_ptr<mc::SimpleContainer> container;
    std::map<int, MenuItem> menuItems;
    MCContainerMenuBuilder* builder;
};
