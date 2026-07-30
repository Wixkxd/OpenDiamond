#pragma once

#include <string>
#include <vector>
#include <map>
#include <functional>
#include <memory>
#include <mutex>

#include <utils/logger.h>
#include "MCHookEvent.h"
#include "MCContainerMenu.h"

#include <libs/mc/internal/std/string.hpp>

namespace mc_boost { template <typename T> class shared_ptr; }
namespace mc { class ServerPlayer; }

/**
 * @class MCContainerMenuBuilder
 * @brief チェストベースのGUIメニューを作成および管理するためのライブラリ。
 *
 * このクラスは、多くのMinecraft: Java Editionサーバーで見られるような、
 * コンテナを使用したインタラクティブなメニューを作成するためのインターフェースを提供します。
 */
class MCContainerMenuBuilder : public MCHookEvent {
public:
    explicit MCContainerMenuBuilder();

    /**
     * @brief 新しいメニューを作成します。
     * @param title コンテナの上部に表示されるメニューのタイトル。
     * @param rows メニューの行数（1-6）。
     * @return 新しく作成されたメニューへの共有ポインタ。
     */
    std::shared_ptr<MCContainerMenu> createMenu(mstd::wstring title, int rows);

    /**
     * @brief メニューを取得します。
     * @param title メニューのタイトル。
     * @return メニューへの共有ポインタ。
     */
    std::shared_ptr<MCContainerMenu> getMenu(mstd::wstring title);

    /**
     * @brief プレイヤーにメニューを表示します。
     * @param player メニューを表示するプレイヤー。
     * @param menu 表示するメニュー。
     */
    void showMenu(mc::ServerPlayer* player, std::shared_ptr<MCContainerMenu> menu);

    /**
     * @brief メニューを削除し、関連するリソースをクリーンアップします。
     * @param menu 削除するメニュー。
     */
    void removeMenu(MCContainerMenu* menu);

    /**
     * @brief メニューの状態を更新します。この関数を定期的に（例：毎ティック）呼び出す必要があります。
     *
     * プレイヤーがメニューを閉じたかどうかを検出し、クリーンアップ処理を行います。
     */
    void tick();

    /**
     * @brief プレイヤーが現在開いているメニューを取得します。
     * @param player 対象のプレイヤー。
     * @return 現在開いているメニュー、開いていない場合はnullptr。
     */
    std::shared_ptr<MCContainerMenu> getCurrentOpenMenu(mc::ServerPlayer* player);

    /**
     * @brief プレイヤーの現在のメニューを更新します（リアルタイム置換用）。
     * @param player 対象のプレイヤー。
     * @param newMenu 新しいメニュー。
     */
    void updatePlayerMenu(mc::ServerPlayer* player, std::shared_ptr<MCContainerMenu> newMenu);

    // ====================
    // フックのオーバーライド
    // ====================
    //void ServerGamePacketListenerImpl_handleContainerClick_Hook_GetArg(mc::ServerGamePacketListenerImpl* this_, mc_boost::shared_ptr<mc::ServerboundContainerClickPacket>* packet) override;
    //bool ServerGamePacketListenerImpl_handleContainerClick_Hook_SkipReal() override;

private:

    // 現在処理中のコンテナクリックパケット。
    mc_boost::shared_ptr<mc::ServerboundContainerClickPacket>* currentPacket;
    mc::ServerGamePacketListenerImpl* currentListener;

    // どのプレイヤーがどのメニューを開いているかを追跡します。
    std::map<mc::ServerPlayer*, std::shared_ptr<MCContainerMenu>> openMenus;

    // このビルダーによって作成されたすべてのメニューを保持します。
    std::vector<std::shared_ptr<MCContainerMenu>> allMenus;

    std::mutex mtx; // スレッドセーフのためのミューテックス
};
