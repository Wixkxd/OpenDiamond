#include "MCNBTEdit.h"

#include <cstring>
#include <cstdint>

#include <libs/mc/client/Minecraft.hpp>
#include <libs/mc/container/Inventory.hpp>
#include <libs/mc/entity/player/LocalPlayer.hpp>
#include <libs/mc/entity/player/MultiplayerLocalPlayer.hpp>
#include <libs/mc/fui/fuiRenderNode.hpp>
#include <libs/mc/item/ItemInstance.hpp>
#include <libs/mc/nbt/ByteTag.hpp>
#include <libs/mc/nbt/CompoundTag.hpp>
#include <libs/mc/nbt/DoubleTag.hpp>
#include <libs/mc/nbt/FloatTag.hpp>
#include <libs/mc/nbt/IntTag.hpp>
#include <libs/mc/nbt/ListTag.hpp>
#include <libs/mc/nbt/ShortTag.hpp>
#include <libs/mc/nbt/StringTag.hpp>
#include <libs/mc/network/packet/Packet.hpp>
#include <libs/mc/network/packet/serverbound/ServerboundSetCreativeModeSlotPacket.hpp>
#include <libs/mc/network/listener/ClientPacketListener.hpp>
#include <utils/strUtils.h>

#include <opend/ui/OpenD.h>

MCNBTEdit::MCNBTEdit(OpenD *opend)
    : OpenDToggleModule(opend, ("NBTEdit"), OPEN_D_MESSAGE_WORLD_NBT_EDIT, OPEN_D_TEXTURE_NULL)
{
}

MCNBTEdit::~MCNBTEdit()
{
    ClearEditingItems(false);
    ClearClipboardItems();
    ClearHistory(undoHistory);
    ClearHistory(redoHistory);
    ClearSelection();
}

void MCNBTEdit::ModuleConfigMenu()
{
    OpenDModule::ModuleConfigMenu();
}

void MCNBTEdit::SyncConfig(toml::table &config)
{
    OpenDToggleModule::SyncConfig(config);
    LoadClipboardConfig();
}

int MCNBTEdit::GetSlot()
{
    if (!inventoryMenu)
        return -1;

    int slot{-1};

    int type = *(int *) ((int) inventoryMenu + 0x5E4);
    int rows = *(int *) ((int) inventoryMenu + 0x5E8);
    int columns = *(int *) ((int) inventoryMenu + 0x5EC);

    if (type == 10 || type == 11)
    {
        slot = type == 10 ? rows : rows + columns * 9 + 9;
    }
    else if (type == 12)
    {
        slot = 36 + 3 - columns;
    }
    else if (type == 13)
    {
        slot = 40;
    }
    return slot;
}

int MCNBTEdit::GetPacketSlot()
{
    if (!inventoryMenu)
        return -1;

    int slot{-1};

    int type = *(int *) ((int) inventoryMenu + 0x5E4);
    int rows = *(int *) ((int) inventoryMenu + 0x5E8);
    int columns = *(int *) ((int) inventoryMenu + 0x5EC);

    if (type == 10 || type == 11)
    {
        slot = type == 10 ? rows + 36 : rows + columns * 9 + 9;
    }
    else if (type == 12)
    {
        slot = columns + 5;
    }
    else if (type == 13)
    {
        slot = 45;
    }
    return slot;
}

void MCNBTEdit::ToolTip()
{
    auto minecraft = mc::Minecraft::GetInstance();

    if (!minecraft)
        return;

    auto me = minecraft->thePlayer;

    if (!me)
        return;

    auto slot = GetSlot();

    if (slot == -1)
        return;

    mc::not_null_ptr<mc::ItemInstance> item = me->inventory->getItem(slot);

    GHUI::PushStyleColor(GHUICol_FormBg, {0.0f, 0.0f, 0.0f, 0.0f});
    GHUI::PushStyleColor(GHUICol_HeaderActive, {0.298f, 0.78f, 0.635f, 1.0f});
    GHUI::PushStyleColor(GHUICol_HeaderHovered, {0.216f, 0.243f, 0.286f, 1.0f});
    GHUI::PushStyleVar(GHUIStyleVar_FormRounding, 0);
    GHUI::PushStyleVar(GHUIStyleVar_FrameRounding, 0);
    GHUI::PushStyleVar(GHUIStyleVar_ChildRounding, 0);
    GHUI::SetSelectableBackColor({0.216f, 0.243f, 0.286f, 1.0f});
    GHUI::SetNextFormPos(toolTipPos);
    GHUI::Begin("NBTEditToolTip", nullptr, GHUIFormFlags_NoTitleBar | GHUIFormFlags_AlwaysAutoResize | GHUIFormFlags_NoNav | GHUIFormFlags_NoResize);
    GHUI::BringFormToDisplayBack(GHUI::GetCurrentForm());

    if (item->noItem)
    {
        const char *createText = opend->getOpenDMsgTable()[OPEN_D_MESSAGE_WORLD_NBT_EDIT_CREATE];
        if (GHUI::Selectable(createText, false, 0, GHUI::CalcTextSize(createText)))
        {
            editingItems.emplace_back(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_WORLD_NBT_EDIT_NO_NAME], mc::CompoundTag::__ct(nullptr), GetSlot(), GetPacketSlot(), 0);
        }
    }
    else
    {
        const char *editText = opend->getOpenDMsgTable()[OPEN_D_MESSAGE_WORLD_NBT_EDIT_EDIT];
        if (GHUI::Selectable(editText, false, 0, GHUI::CalcTextSize(editText)))
        {
            mstd::wstring name;

            item->getHoverName(name);
            editingItems.emplace_back(UCS2ToUTF8(name.c_str()), item->save(mc::CompoundTag::__ct(nullptr)), GetSlot(), GetPacketSlot(), item->getItemId());
        }
    }
    GHUI::SameLine();

    GHUI::End();
    GHUI::SetSelectableBackColor({0.0f, 0.0f, 0.0f, 0.0f});
    GHUI::PopStyleColor(3);
    GHUI::PopStyleVar(3);

    toolTipPos = FLT_MAX;
}

void MCNBTEdit::EditMenu()
{
    if (editingItems.empty())
        return;

    GHUI::PushStyleColor(GHUICol_TitleBg, {0.176f, 0.208f, 0.239f, 1.0f});
    GHUI::PushStyleColor(GHUICol_TitleBgActive, {0.176f, 0.208f, 0.239f, 1.0f});
    GHUI::PushStyleColor(GHUICol_FormBg, {0.176f, 0.208f, 0.239f, 1.0f});
    GHUI::PushStyleVar(GHUIStyleVar_FormPadding, {-1.0f, 0.0f});
    GHUI::PushStyleVar(GHUIStyleVar_FormRounding, 0);
    GHUI::PushStyleVar(GHUIStyleVar_FrameRounding, 0);
    GHUI::PushStyleVar(GHUIStyleVar_ChildRounding, 0);
    GHUI::PushStyleVar(GHUIStyleVar_FormTitleAlign, {0.0f, 0.5f});
    GHUI::PushStyleVar(GHUIStyleVar_SelectableTextAlign, {0.0f, 0.5f});

    bool showWindow = true;
    if (!windowSetup)
    {
        GHUI::SetNextFormSize({500.0f, 350.0f});
        windowSetup = true;
    }

    GHUI::Begin(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_WORLD_NBT_EDIT], &showWindow, GHUIFormFlags_NoNav);
    GHUI::BringFormToDisplayBack(GHUI::GetCurrentForm());
    GHUI::SetFormFontScale(0.8f);

    GHUI::PushStyleColor(GHUICol_HeaderActive, {0.298f, 0.78f, 0.635f, 0.5f});
    GHUI::PushStyleColor(GHUICol_HeaderHovered, {0.298f, 0.78f, 0.635f, 1.0f});
    GHUI::SetSelectableBackColor({0.216f, 0.243f, 0.286f, 1.0f});
    GHUI::SetCursorPosX(GHUI::GetCursorPosX() + 8.0f);

    for (int i{0}; i < int(editingItems.size()); i++)
    {
        EditItemInfo &editingItem = editingItems[i];
        mstd::wstring itemId;

        GHUI::PushID(i);

        editingItem.tag->getString(L"id", itemId);
        if (GHUI::Selectable(editingItem.name.c_str(), selectEditingItem == i, 0, GHUI::CalcTextSize(editingItem.name.c_str()) + GHVec2(60.0f, 10.0f)))
            selectEditingItem = i;
        GHUI::SameLine();
        GHUI::SetCursorPosX(GHUI::GetCursorPosX());
        if (GHUI::Selectable("X", false, 0, GHUI::CalcTextSize("X") + GHVec2(0.0f, 10.0f)))
        {
            editingItems.erase(editingItems.begin() + i);
            ClearHistory(undoHistory);
            ClearHistory(redoHistory);
            if (selectEditingItem >= i)
                selectEditingItem--;
            ClearSelection();
        }
        if (i + 1 < int(editingItems.size()))
            GHUI::SameLine();
        GHUI::PopID();
    }

    GHUI::SetSelectableBackColor({0.0f, 0.0f, 0.0f, 0.0f});
    GHUI::PopStyleColor(2);
    GHUI::NewLine();
    GHUI::SetCursorPosX(GHUI::GetCursorPosX() + 8.0f);

#if OPEND_EDITION >= OPEND_EDITION_PREMIUM
    GHUI::PushStyleColor(GHUICol_Button, {0.298f, 0.78f, 0.635f, 0.5f});
    GHUI::PushStyleColor(GHUICol_ButtonHovered, {0.298f, 0.78f, 0.635f, 1.0f});
    GHUI::PushStyleColor(GHUICol_ButtonActive, {0.298f, 0.78f, 0.635f, 0.5f});
    GHUI::PushStyleVar(GHUIStyleVar_ItemSpacing, {8.0f, 2.0f});
    GHUI::PushStyleVar(GHUIStyleVar_FramePadding, {0.0f, 0.0f});

    float saveButtonWidth = 0.0f;
    DrawEditToolbar(saveButtonWidth);

    if (selectEditingItem >= 0 && static_cast<size_t>(selectEditingItem) < editingItems.size())
    {
        auto &currentItemInfo = editingItems[selectEditingItem];
        if (currentItemInfo.itemId != -1)
        {
            GHUI::SameLine();
            const GHVec4 transparent{0.0f, 0.0f, 0.0f, 0.0f};
            const GHVec4 tint = opend->getOpenDStyleColors()[GHUICol_Text];
            if (GHUI::ImageButton(opend->getTextureList()[OPEN_D_TEXTURE_NBT_EDIT_SAVE], {44.0f, 44.0f}, {0, 0}, {1, 1}, -1, transparent, tint))
            {
                auto me = mc::Minecraft::GetInstance()->thePlayer;
                if (me && currentItemInfo.packetSlot != -1)
                {
                    mc::CompoundTag *itemTag = currentItemInfo.tag->copy();
                    if (itemTag)
                    {
                        mc_boost::shared_ptr<mc::ItemInstance> newItem = mc::ItemInstance::__ct(nullptr, itemTag);

                        mc_boost::shared_ptr<mc::Packet> cslot(mc::ServerboundSetCreativeModeSlotPacket::__ct(nullptr, currentItemInfo.packetSlot, newItem));
                        me->packetListener->send(cslot);
                        cslot->deletePacket();
                    }
                }
            }
        }
    }

    GHUI::PopStyleVar(2);
    GHUI::PopStyleColor(3);
#endif
    GHUI::Dummy({0.0f, 2.0f});

    GHUI::PushStyleColor(GHUICol_ChildBg, {1.0f, 1.0f, 1.0f, 1.0f});
    GHUI::PushStyleColor(GHUICol_TableRowBg, {1.0f, 1.0f, 1.0f, 1.0f});
    GHUI::PushStyleColor(GHUICol_TableRowBgAlt, {0.961f, 0.961f, 0.961f, 1.0f});
    GHUI::PushStyleColor(GHUICol_HeaderActive, {0.58f, 0.78f, 0.918f, 1.0f});
    GHUI::PushStyleColor(GHUICol_HeaderHovered, {0.745f, 0.859f, 0.941f, 1.0f});
    GHUI::PushStyleColor(GHUICol_Text, {0.0f, 0.0f, 0.0f, 1.0f});
    GHUI::BeginChild("NBT Form", {0.0f}, 0, GHUIFormFlags_NoNav);
    if (GHUI::BeginTable("NBT Table", 1, GHUITableFlags_BordersV | GHUITableFlags_BordersOuterH | GHUITableFlags_RowBg | GHUITableFlags_ContextMenuInBody, GHUI::GetContentRegionAvail()))
    {
        GHUI::TableNextRow();
        GHUI::TableNextColumn();

        if (selectEditingItem >= 0 && static_cast<size_t>(selectEditingItem) < editingItems.size())
        {
            mstd::wstring rootKey(L"Item");
            CreateNode(rootKey, editingItems[selectEditingItem].tag, nullptr);
        }
        GHUI::EndTable();
    }
    GHUI::EndChild();
    GHUI::PopStyleColor(6);

    GHUI::SetFormFontScale(1.0f);

    GHUI::End();
    GHUI::PopStyleColor(3);
    GHUI::PopStyleVar(6);

    if (!showWindow)
    {
        ClearEditingItems(false);
        ClearHistory(undoHistory);
        ClearHistory(redoHistory);
        selectEditingItem = 0;
        ClearSelection();
    }

    AddTagPopup();
    EditTagPopup();
    ClipboardPopup();
    BookmarkPopup();
}

void MCNBTEdit::Main()
{
    if (!IsEnable())
        return;

    EditMenu();
    ToolTip();
}

void MCNBTEdit::FJ_Cursor_UpdatePanelAlignment_Hook_GetArg(mc::FJ_Cursor *this_)
{
    toolTipPos.x = this_->renderNode->cursorX;
    toolTipPos.y = this_->renderNode->cursorY;
}

void MCNBTEdit::UIScene_InventoryMenu__ct_Hook_GetResult(void *&this__)
{
    inventoryMenu = this__;
}

void MCNBTEdit::UIScene_InventoryMenu__dt_Hook_BeginCall()
{
    inventoryMenu = nullptr;
}
