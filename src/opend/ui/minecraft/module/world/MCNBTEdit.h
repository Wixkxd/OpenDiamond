#pragma once

#include <string>
#include <vector>

#include <OpenDiamondConfig.h>
#include <libs/mc/mc.h>
#include <libs/mc/fui/node/FJ_Cursor.hpp>
#include <libs/mc/nbt/CompoundTag.hpp>
#include <libs/mc/nbt/ListTag.hpp>
#include "../../../interfaces/module/OpenDToggleModule.h"
#include "../../MCHookEvent.h"

class OpenD;

class MCNBTEdit : public OpenDToggleModule, public MCHookEvent
{
private:
    struct EditItemInfo
    {
        std::string name;
        mc::CompoundTag *tag;
        int slot;
        int packetSlot;
        short itemId;
    };

    struct ClipboardEntry
    {
        std::string name;
        int type;
        mc::Tag *tag;
        bool bookmarked;
    };

    struct HistoryState
    {
        int itemIndex;
        mc::CompoundTag *tag;
    };

    mc::CompoundTag *copyItem{nullptr};
    std::vector<EditItemInfo> editingItems{};
    int selectEditingItem{0};
    std::vector<HistoryState> undoHistory{};
    std::vector<HistoryState> redoHistory{};

    mc::CompoundTag *selectedParent{nullptr};
    mstd::wstring selectedKey;
    mc::ListTag *selectedList{nullptr};
    int selectedListIndex{-1};
    mc::Tag *selectedTag{nullptr};
    int selectedTagType{-1};

    bool windowSetup{false};
    bool currentlyRenderingListContent{false};
    bool selectionIsInsideList{false};
    void *addTagTarget{nullptr};
    int addTagType{-1}; // 0: CompoundTag, 1: ListTag
    bool showAddTagPopup{false};
    bool showEditPopup{false};
    char editStringBuffer[256]{};
    int editIntBuffer{0};
    float editFloatBuffer{0.0f};
    double editDoubleBuffer{0.0};
    char newTagName[64]{};
    int newTagType{0};
    int newListContentType{1};
    std::vector<ClipboardEntry> clipboardItems{};
    std::vector<ClipboardEntry> retiredClipboardItems{};
    int selectedClipboardIndex{-1};
    bool showClipboardPopup{false};
    bool showBookmarkPopup{false};
    char clipboardNameBuffer[64]{};

    GHVec2 toolTipPos{FLT_MAX};
    void *inventoryMenu{nullptr};

    int GetSlot();
    int GetPacketSlot();

    void ToolTip();
    void EditMenu();

    void CreateNode(const mstd::wstring &key, mc::CompoundTag *tag, mc::CompoundTag *parentOfThisTag);
    void CreateTagInList(mc::Tag *tag, int index, mc::ListTag *parentList);
    void CreateTag(mc::CompoundTag *parentTag, const mstd::wstring &key);

    void SelectCompoundTag(mc::CompoundTag *tag, mc::CompoundTag *parent, const mstd::wstring &key, bool insideList);
    void SelectListItem(mc::ListTag *parentList, int index, mc::Tag *tag, int type);
    void ClearSelection();

    bool HasSelectedTag();
    bool IsSelectedValueEditable();
    int GetSelectedTagType();
    mc::Tag *GetSelectedTag();
    std::string GetSelectedTagName();
    mc::ListTag *FindListTag(mc::CompoundTag *parentTag, const mstd::wstring &key);

    mc::Tag *CloneTag(mc::Tag *tag, int type);
    void ReleaseTag(mc::Tag *tag, int type);
    void ReleaseCompoundTag(mc::CompoundTag *tag);
    void ClearEditingItems(bool releaseTags);
    void ClearClipboardItems();
    void RetireClipboardEntry(ClipboardEntry &entry);
    void RemoveClipboardEntry(int clipboardIndex);
    void ClearHistory(std::vector<HistoryState> &history);
    mc::CompoundTag *CaptureCurrentItemSnapshot();
    void CommitUndoSnapshot(mc::CompoundTag *snapshot);
    bool RestoreHistoryState(std::vector<HistoryState> &source, std::vector<HistoryState> &destination);
    bool CanUndo();
    bool CanRedo();
    void UndoEdit();
    void RedoEdit();

    bool DeleteSelectedTag();
    void CopySelectedTag(bool cut);
    bool PasteClipboardEntry(int clipboardIndex);
    bool PasteTagToSelection(const ClipboardEntry &entry);
    bool AppendTagToList(mc::ListTag *target, mc::Tag *tag, int type);
    void OpenAddPopupForSelection();
    void PrepareEditPopupForSelection();
    void DrawEditToolbar(float saveButtonWidth);
    void SaveClipboardConfig();
    void LoadClipboardConfig();
    void SaveTagConfig(const std::string &prefix, mc::Tag *tag, int type, int depth);
    void SaveCompoundChildConfig(const std::string &prefix, mc::CompoundTag *parent, const mstd::wstring &key, int type, int depth);
    mc::Tag *LoadTagConfig(const std::string &prefix, int type, int depth);

    void EditTagPopup();
    void AddTagPopup();
    void ClipboardPopup();
    void BookmarkPopup();

public:
    MCNBTEdit(OpenD *opend);
    ~MCNBTEdit() override;

    void ModuleConfigMenu() override;
    void SyncConfig(toml::table &config) override;
    void Main() override;

    void FJ_Cursor_UpdatePanelAlignment_Hook_GetArg(mc::FJ_Cursor *this_) override;
    void UIScene_InventoryMenu__ct_Hook_GetResult(void *&this__) override;
    void UIScene_InventoryMenu__dt_Hook_BeginCall() override;
};
