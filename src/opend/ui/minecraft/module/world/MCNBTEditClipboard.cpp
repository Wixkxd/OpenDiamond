#include "MCNBTEdit.h"

#include <cstdint>
#include <cstdio>
#include <cstring>

#include <libs/mc/nbt/ByteTag.hpp>
#include <libs/mc/nbt/CompoundTag.hpp>
#include <libs/mc/nbt/DoubleTag.hpp>
#include <libs/mc/nbt/FloatTag.hpp>
#include <libs/mc/nbt/IntTag.hpp>
#include <libs/mc/nbt/ListTag.hpp>
#include <libs/mc/nbt/ShortTag.hpp>
#include <libs/mc/nbt/StringTag.hpp>
#include <utils/strUtils.h>

#include <opend/ui/OpenD.h>

namespace
{
bool IsValueType(int type)
{
    return type == mc::ByteTag::getId()
        || type == mc::ShortTag::getId()
        || type == mc::IntTag::getId()
        || type == mc::FloatTag::getId()
        || type == mc::DoubleTag::getId()
        || type == mc::StringTag::getId();
}

const char *TypeName(int type)
{
    if (type == mc::ByteTag::getId()) return "Byte";
    if (type == mc::ShortTag::getId()) return "Short";
    if (type == mc::IntTag::getId()) return "Int";
    if (type == mc::FloatTag::getId()) return "Float";
    if (type == mc::DoubleTag::getId()) return "Double";
    if (type == mc::StringTag::getId()) return "String";
    if (type == mc::ListTag::getId()) return "List";
    if (type == mc::CompoundTag::getId()) return "Compound";
    return "Tag";
}

void CopyNameToBuffer(char *buffer, size_t bufferSize, const std::string &name)
{
    strncpy(buffer, name.c_str(), bufferSize - 1);
    buffer[bufferSize - 1] = '\0';
}

std::string ConfigKey(const std::string &prefix, const char *suffix)
{
    return prefix + suffix;
}

constexpr int ClipboardConfigMaxDepth = 16;
constexpr size_t MaxHistoryStates = 32;
}

void MCNBTEdit::SelectCompoundTag(mc::CompoundTag *tag, mc::CompoundTag *parent, const mstd::wstring &key, bool insideList)
{
    selectedParent = parent ? parent : tag;
    if (parent)
        selectedKey = key;
    else
        selectedKey.clear();
    selectedList = nullptr;
    selectedListIndex = -1;
    selectedTag = tag;
    selectedTagType = mc::CompoundTag::getId();
    selectionIsInsideList = insideList;
}

void MCNBTEdit::SelectListItem(mc::ListTag *parentList, int index, mc::Tag *tag, int type)
{
    selectedParent = nullptr;
    selectedKey.clear();
    selectedList = parentList;
    selectedListIndex = index;
    selectedTag = tag;
    selectedTagType = type;
    selectionIsInsideList = true;
}

void MCNBTEdit::ClearSelection()
{
    selectedParent = nullptr;
    selectedKey.clear();
    selectedList = nullptr;
    selectedListIndex = -1;
    selectedTag = nullptr;
    selectedTagType = -1;
    selectionIsInsideList = false;
}

bool MCNBTEdit::HasSelectedTag()
{
    return GetSelectedTagType() != -1 && (selectedParent || selectedList || selectedTag);
}

bool MCNBTEdit::IsSelectedValueEditable()
{
    return IsValueType(GetSelectedTagType());
}

int MCNBTEdit::GetSelectedTagType()
{
    if (selectedList && selectedListIndex != -1)
        return selectedList->getType();
    if (selectedParent && !selectedKey.empty())
        return selectedParent->getTagType(selectedKey);
    if (selectedTag)
        return selectedTagType;
    if (selectedParent && selectedKey.empty())
        return mc::CompoundTag::getId();
    return -1;
}

mc::Tag *MCNBTEdit::GetSelectedTag()
{
    if (selectedList && selectedListIndex != -1)
        return selectedList->get(selectedListIndex);
    if (selectedTag)
        return selectedTag;
    if (selectedParent && selectedKey.empty())
        return selectedParent;
    if (!selectedParent || selectedKey.empty())
        return nullptr;

    int type = selectedParent->getTagType(selectedKey);
    if (type == mc::CompoundTag::getId())
        return selectedParent->getCompound(selectedKey);
    if (type == mc::ListTag::getId())
        return FindListTag(selectedParent, selectedKey);
    return nullptr;
}

std::string MCNBTEdit::GetSelectedTagName()
{
    if (!selectedKey.empty())
        return UCS2ToUTF8(selectedKey.c_str());
    if (selectedListIndex != -1)
        return "Index " + std::to_string(selectedListIndex);
    if (selectedTagType != -1)
        return TypeName(selectedTagType);
    return "Tag";
}

mc::ListTag *MCNBTEdit::FindListTag(mc::CompoundTag *parentTag, const mstd::wstring &key)
{
    if (!parentTag)
        return nullptr;

    for (int typeId = 1; typeId <= 10; ++typeId)
    {
        mc::ListTag *tempList = parentTag->getList(key, typeId);
        if (tempList && tempList->size() > 0)
            return tempList;
        if (tempList)
            ((void (*)(mc::ListTag *)) 0x0258e9f4)(tempList);
    }
    return parentTag->getList(key, 0);
}

void MCNBTEdit::SaveCompoundChildConfig(const std::string &prefix, mc::CompoundTag *parent, const mstd::wstring &key, int type, int depth)
{
    InsertConfig(ConfigKey(prefix, "_type").c_str(), type);

    if (!parent)
        return;

    if (type == mc::ByteTag::getId())
        InsertConfig(ConfigKey(prefix, "_value").c_str(), static_cast<int>(parent->getByte(key)));
    else if (type == mc::ShortTag::getId())
        InsertConfig(ConfigKey(prefix, "_value").c_str(), static_cast<int>(parent->getShort(key)));
    else if (type == mc::IntTag::getId())
        InsertConfig(ConfigKey(prefix, "_value").c_str(), parent->getInt(key));
    else if (type == mc::FloatTag::getId())
        InsertConfig(ConfigKey(prefix, "_value").c_str(), parent->getFloat(key));
    else if (type == mc::DoubleTag::getId())
        InsertConfig(ConfigKey(prefix, "_value").c_str(), parent->getDouble(key));
    else if (type == mc::StringTag::getId())
    {
        mstd::wstring value;
        parent->getString(value, key);
        InsertConfig(ConfigKey(prefix, "_value").c_str(), UCS2ToUTF8(value.c_str()));
    }
    else if (type == mc::CompoundTag::getId())
        SaveTagConfig(prefix, parent->getCompound(key), type, depth);
    else if (type == mc::ListTag::getId())
        SaveTagConfig(prefix, FindListTag(parent, key), type, depth);
}

void MCNBTEdit::SaveTagConfig(const std::string &prefix, mc::Tag *tag, int type, int depth)
{
    InsertConfig(ConfigKey(prefix, "_type").c_str(), type);

    if (!tag || depth > ClipboardConfigMaxDepth)
    {
        InsertConfig(ConfigKey(prefix, "_count").c_str(), 0);
        return;
    }

    if (type == mc::ByteTag::getId())
        InsertConfig(ConfigKey(prefix, "_value").c_str(), ((mc::ByteTag *) tag)->getAsInt());
    else if (type == mc::ShortTag::getId())
        InsertConfig(ConfigKey(prefix, "_value").c_str(), ((mc::ShortTag *) tag)->getAsInt());
    else if (type == mc::IntTag::getId())
        InsertConfig(ConfigKey(prefix, "_value").c_str(), ((mc::IntTag *) tag)->getAsInt());
    else if (type == mc::FloatTag::getId())
        InsertConfig(ConfigKey(prefix, "_value").c_str(), ((mc::FloatTag *) tag)->getAsDouble());
    else if (type == mc::DoubleTag::getId())
        InsertConfig(ConfigKey(prefix, "_value").c_str(), ((mc::DoubleTag *) tag)->getAsDouble());
    else if (type == mc::StringTag::getId())
    {
        mstd::wstring value;
        ((mc::StringTag *) tag)->getAsString(value);
        InsertConfig(ConfigKey(prefix, "_value").c_str(), UCS2ToUTF8(value.c_str()));
    }
    else if (type == mc::CompoundTag::getId())
    {
        auto compound = (mc::CompoundTag *) tag;
        auto &keys = *compound->getAllKeys();
        InsertConfig(ConfigKey(prefix, "_count").c_str(), static_cast<int>(keys.size()));
        for (size_t i = 0; i < keys.size(); ++i)
        {
            std::string childPrefix = prefix + "_child_" + std::to_string(i);
            int childType = compound->getTagType(keys[i]);
            InsertConfig(ConfigKey(childPrefix, "_key").c_str(), UCS2ToUTF8(keys[i].c_str()));
            SaveCompoundChildConfig(childPrefix, compound, keys[i], childType, depth + 1);
        }
        mstd::vector<mstd::wstring>::__dt(&keys, true);
    }
    else if (type == mc::ListTag::getId())
    {
        auto list = (mc::ListTag *) tag;
        int listType = list->getType();
        InsertConfig(ConfigKey(prefix, "_list_type").c_str(), listType);
        InsertConfig(ConfigKey(prefix, "_count").c_str(), list->size());
        for (int i = 0; i < list->size(); ++i)
            SaveTagConfig(prefix + "_item_" + std::to_string(i), list->get(i), listType, depth + 1);
    }
}

mc::Tag *MCNBTEdit::LoadTagConfig(const std::string &prefix, int type, int depth)
{
    if (depth > ClipboardConfigMaxDepth)
        return nullptr;

    type = GetConfig(ConfigKey(prefix, "_type").c_str(), type);

    if (type == mc::ByteTag::getId())
        return new mc::ByteTag(static_cast<uint8_t>(GetConfig(ConfigKey(prefix, "_value").c_str(), 0)));
    if (type == mc::ShortTag::getId())
        return new mc::ShortTag(GetConfig(ConfigKey(prefix, "_value").c_str(), 0));
    if (type == mc::IntTag::getId())
        return new mc::IntTag(GetConfig(ConfigKey(prefix, "_value").c_str(), 0));
    if (type == mc::FloatTag::getId())
        return new mc::FloatTag(GetConfig(ConfigKey(prefix, "_value").c_str(), 0.0f));
    if (type == mc::DoubleTag::getId())
        return new mc::DoubleTag(GetConfig(ConfigKey(prefix, "_value").c_str(), 0.0));
    if (type == mc::StringTag::getId())
    {
        std::string value = GetConfig(ConfigKey(prefix, "_value").c_str(), std::string());
        return new mc::StringTag(mstd::wstring(UTF8ToUCS2(value.c_str()).c_str()));
    }
    if (type == mc::CompoundTag::getId())
    {
        auto compound = new mc::CompoundTag();
        int count = GetConfig(ConfigKey(prefix, "_count").c_str(), 0);
        for (int i = 0; i < count; ++i)
        {
            std::string childPrefix = prefix + "_child_" + std::to_string(i);
            std::string key = GetConfig(ConfigKey(childPrefix, "_key").c_str(), std::string());
            int childType = GetConfig(ConfigKey(childPrefix, "_type").c_str(), -1);
            mc::Tag *childTag = LoadTagConfig(childPrefix, childType, depth + 1);
            if (childTag && childType != -1)
                compound->put(mstd::wstring(UTF8ToUCS2(key.c_str()).c_str()), childTag);
        }
        return compound;
    }
    if (type == mc::ListTag::getId())
    {
        int listType = GetConfig(ConfigKey(prefix, "_list_type").c_str(), 0);
        auto list = new mc::ListTag(listType);
        int count = GetConfig(ConfigKey(prefix, "_count").c_str(), 0);
        for (int i = 0; i < count; ++i)
        {
            std::string itemPrefix = prefix + "_item_" + std::to_string(i);
            int itemType = GetConfig(ConfigKey(itemPrefix, "_type").c_str(), listType);
            mc::Tag *itemTag = LoadTagConfig(itemPrefix, itemType, depth + 1);
            if (itemTag && itemType == listType)
                list->add(itemTag);
        }
        return list;
    }

    return nullptr;
}

void MCNBTEdit::SaveClipboardConfig()
{
    InsertConfig("clipboard_count", static_cast<int>(clipboardItems.size()));
    InsertConfig("clipboard_selected_index", selectedClipboardIndex);

    for (int i = 0; i < static_cast<int>(clipboardItems.size()); ++i)
    {
        std::string prefix = "clipboard_" + std::to_string(i);
        InsertConfig(ConfigKey(prefix, "_name").c_str(), clipboardItems[i].name);
        InsertConfig(ConfigKey(prefix, "_type").c_str(), clipboardItems[i].type);
        InsertConfig(ConfigKey(prefix, "_bookmarked").c_str(), clipboardItems[i].bookmarked);
        SaveTagConfig(ConfigKey(prefix, "_tag"), clipboardItems[i].tag, clipboardItems[i].type, 0);
    }
}

void MCNBTEdit::LoadClipboardConfig()
{
    ClearClipboardItems();
    selectedClipboardIndex = -1;

    int count = GetConfig("clipboard_count", 0);
    for (int i = 0; i < count; ++i)
    {
        std::string prefix = "clipboard_" + std::to_string(i);
        std::string name = GetConfig(ConfigKey(prefix, "_name").c_str(), std::string());
        int type = GetConfig(ConfigKey(prefix, "_type").c_str(), -1);
        mc::Tag *tag = LoadTagConfig(ConfigKey(prefix, "_tag"), type, 0);
        if (!tag || type == -1)
        {
            ReleaseTag(tag, type);
            continue;
        }

        bool bookmarked = GetConfig(ConfigKey(prefix, "_bookmarked").c_str(), false);
        clipboardItems.push_back({name.empty() ? TypeName(type) : name, type, tag, bookmarked});
    }

    if (!clipboardItems.empty())
    {
        selectedClipboardIndex = GetConfig("clipboard_selected_index", 0);
        if (selectedClipboardIndex < 0 || static_cast<size_t>(selectedClipboardIndex) >= clipboardItems.size())
            selectedClipboardIndex = 0;
        CopyNameToBuffer(clipboardNameBuffer, sizeof(clipboardNameBuffer), clipboardItems[selectedClipboardIndex].name);
    }
}

mc::Tag *MCNBTEdit::CloneTag(mc::Tag *tag, int type)
{
    if (!tag)
        return nullptr;

    if (type == mc::ByteTag::getId()) return ((mc::ByteTag *) tag)->copy();
    if (type == mc::ShortTag::getId()) return ((mc::ShortTag *) tag)->copy();
    if (type == mc::IntTag::getId()) return ((mc::IntTag *) tag)->copy();
    if (type == mc::FloatTag::getId()) return ((mc::FloatTag *) tag)->copy();
    if (type == mc::DoubleTag::getId()) return ((mc::DoubleTag *) tag)->copy();
    if (type == mc::StringTag::getId()) return ((mc::StringTag *) tag)->copy();
    if (type == mc::CompoundTag::getId()) return ((mc::CompoundTag *) tag)->copy();
    if (type == mc::ListTag::getId()) return ((mc::ListTag *) tag)->copy();
    return nullptr;
}

void MCNBTEdit::ReleaseTag(mc::Tag *tag, int type)
{
    if (!tag)
        return;

    if (type == mc::ByteTag::getId()) ((mc::ByteTag *) tag)->__dt(true);
    else if (type == mc::ShortTag::getId()) ((mc::ShortTag *) tag)->__dt(true);
    else if (type == mc::IntTag::getId()) ((mc::IntTag *) tag)->__dt(true);
    else if (type == mc::FloatTag::getId()) ((mc::FloatTag *) tag)->__dt(true);
    else if (type == mc::DoubleTag::getId()) ((mc::DoubleTag *) tag)->__dt(true);
    else if (type == mc::StringTag::getId()) ((mc::StringTag *) tag)->__dt(true);
    else if (type == mc::CompoundTag::getId()) ((mc::CompoundTag *) tag)->__dt(true);
    else if (type == mc::ListTag::getId()) ((mc::ListTag *) tag)->__dt(true);
    else tag->__dt(true);
}

void MCNBTEdit::ReleaseCompoundTag(mc::CompoundTag *tag)
{
    ReleaseTag(tag, mc::CompoundTag::getId());
}

void MCNBTEdit::ClearEditingItems(bool releaseTags)
{
    if (releaseTags)
    {
        for (auto &item : editingItems)
            ReleaseCompoundTag(item.tag);
    }
    editingItems.clear();
}

void MCNBTEdit::ClearClipboardItems()
{
    for (auto &item : clipboardItems)
        ReleaseTag(item.tag, item.type);
    clipboardItems.clear();
    retiredClipboardItems.clear();
    selectedClipboardIndex = -1;
}

void MCNBTEdit::RetireClipboardEntry(ClipboardEntry &entry)
{
    if (!entry.tag)
        return;

    retiredClipboardItems.push_back(entry);
    entry.tag = nullptr;
    entry.type = -1;
    entry.bookmarked = false;
}

void MCNBTEdit::RemoveClipboardEntry(int clipboardIndex)
{
    if (clipboardIndex < 0 || static_cast<size_t>(clipboardIndex) >= clipboardItems.size())
        return;

    RetireClipboardEntry(clipboardItems[clipboardIndex]);
    clipboardItems.erase(clipboardItems.begin() + clipboardIndex);

    if (clipboardItems.empty())
    {
        selectedClipboardIndex = -1;
        clipboardNameBuffer[0] = '\0';
    }
    else
    {
        if (clipboardIndex >= static_cast<int>(clipboardItems.size()))
            clipboardIndex = static_cast<int>(clipboardItems.size()) - 1;
        selectedClipboardIndex = clipboardIndex;
        CopyNameToBuffer(clipboardNameBuffer, sizeof(clipboardNameBuffer), clipboardItems[selectedClipboardIndex].name);
    }

    SaveClipboardConfig();
}

void MCNBTEdit::ClearHistory(std::vector<HistoryState> &history)
{
    for (auto &state : history)
        ReleaseCompoundTag(state.tag);
    history.clear();
}

mc::CompoundTag *MCNBTEdit::CaptureCurrentItemSnapshot()
{
    if (selectEditingItem < 0 || static_cast<size_t>(selectEditingItem) >= editingItems.size())
        return nullptr;
    if (!editingItems[selectEditingItem].tag)
        return nullptr;
    return editingItems[selectEditingItem].tag->copy();
}

void MCNBTEdit::CommitUndoSnapshot(mc::CompoundTag *snapshot)
{
    if (!snapshot)
        return;
    undoHistory.push_back({selectEditingItem, snapshot});
    if (undoHistory.size() > MaxHistoryStates)
    {
        ReleaseCompoundTag(undoHistory.front().tag);
        undoHistory.erase(undoHistory.begin());
    }
    ClearHistory(redoHistory);
}

bool MCNBTEdit::RestoreHistoryState(std::vector<HistoryState> &source, std::vector<HistoryState> &destination)
{
    while (!source.empty())
    {
        HistoryState state = source.back();
        source.pop_back();

        if (state.itemIndex < 0 || static_cast<size_t>(state.itemIndex) >= editingItems.size())
        {
            ReleaseCompoundTag(state.tag);
            continue;
        }
        if (!editingItems[state.itemIndex].tag || !state.tag)
        {
            ReleaseCompoundTag(state.tag);
            continue;
        }

        mc::CompoundTag *oldCurrent = editingItems[state.itemIndex].tag;
        destination.push_back({state.itemIndex, oldCurrent->copy()});
        if (destination.size() > MaxHistoryStates)
        {
            ReleaseCompoundTag(destination.front().tag);
            destination.erase(destination.begin());
        }
        editingItems[state.itemIndex].tag = state.tag;
        ReleaseCompoundTag(oldCurrent);
        selectEditingItem = state.itemIndex;
        ClearSelection();
        return true;
    }
    return false;
}

bool MCNBTEdit::CanUndo()
{
    return !undoHistory.empty();
}

bool MCNBTEdit::CanRedo()
{
    return !redoHistory.empty();
}

void MCNBTEdit::UndoEdit()
{
    RestoreHistoryState(undoHistory, redoHistory);
}

void MCNBTEdit::RedoEdit()
{
    RestoreHistoryState(redoHistory, undoHistory);
}

bool MCNBTEdit::DeleteSelectedTag()
{
    mc::CompoundTag *snapshot = CaptureCurrentItemSnapshot();

    if (selectedList && selectedListIndex != -1)
    {
        selectedList->remove(selectedListIndex);
        CommitUndoSnapshot(snapshot);
        ClearSelection();
        return true;
    }

    if (selectedParent && !selectedKey.empty())
    {
        selectedParent->remove(selectedKey);
        CommitUndoSnapshot(snapshot);
        ClearSelection();
        return true;
    }

    ReleaseCompoundTag(snapshot);
    return false;
}

void MCNBTEdit::CopySelectedTag(bool cut)
{
    mc::Tag *selected = GetSelectedTag();
    int type = GetSelectedTagType();
    mc::Tag *copy = CloneTag(selected, type);
    if (!copy && selectedParent && !selectedKey.empty())
    {
        if (type == mc::ByteTag::getId()) copy = new mc::ByteTag(static_cast<uint8_t>(selectedParent->getByte(selectedKey)));
        else if (type == mc::ShortTag::getId()) copy = new mc::ShortTag(selectedParent->getShort(selectedKey));
        else if (type == mc::IntTag::getId()) copy = new mc::IntTag(selectedParent->getInt(selectedKey));
        else if (type == mc::FloatTag::getId()) copy = new mc::FloatTag(selectedParent->getFloat(selectedKey));
        else if (type == mc::DoubleTag::getId()) copy = new mc::DoubleTag(selectedParent->getDouble(selectedKey));
        else if (type == mc::StringTag::getId())
        {
            mstd::wstring value;
            selectedParent->getString(value, selectedKey);
            copy = new mc::StringTag(value);
        }
    }
    if (!copy)
        return;

    std::string name = GetSelectedTagName();
    clipboardItems.push_back({name, type, copy, false});
    selectedClipboardIndex = static_cast<int>(clipboardItems.size()) - 1;
    CopyNameToBuffer(clipboardNameBuffer, sizeof(clipboardNameBuffer), name);

    if (cut)
        DeleteSelectedTag();

    SaveClipboardConfig();
}

bool MCNBTEdit::AppendTagToList(mc::ListTag *target, mc::Tag *tag, int type)
{
    if (!target || !tag)
        return false;
    if (target->size() != 0 && target->getType() != type)
        return false;
    target->add(tag);
    return true;
}

bool MCNBTEdit::PasteTagToSelection(const ClipboardEntry &entry)
{
    mc::Tag *copy = CloneTag(entry.tag, entry.type);
    if (!copy)
        return false;

    mc::Tag *targetTag = GetSelectedTag();
    int targetType = GetSelectedTagType();
    if (targetTag && targetType == mc::CompoundTag::getId())
    {
        mstd::wstring key(UTF8ToUCS2(entry.name.c_str()).c_str());
        ((mc::CompoundTag *) targetTag)->put(key, copy);
        return true;
    }

    if (targetTag && targetType == mc::ListTag::getId())
    {
        if (AppendTagToList((mc::ListTag *) targetTag, copy, entry.type))
            return true;
        ReleaseTag(copy, entry.type);
        return false;
    }

    if (selectedList)
    {
        if (AppendTagToList(selectedList, copy, entry.type))
            return true;
        ReleaseTag(copy, entry.type);
        return false;
    }

    if (selectedParent)
    {
        mstd::wstring key(UTF8ToUCS2(entry.name.c_str()).c_str());
        selectedParent->put(key, copy);
        return true;
    }

    ReleaseTag(copy, entry.type);
    return false;
}

bool MCNBTEdit::PasteClipboardEntry(int clipboardIndex)
{
    if (clipboardIndex < 0 || static_cast<size_t>(clipboardIndex) >= clipboardItems.size())
        return false;

    mc::CompoundTag *snapshot = CaptureCurrentItemSnapshot();
    if (PasteTagToSelection(clipboardItems[clipboardIndex]))
    {
        CommitUndoSnapshot(snapshot);
        return true;
    }
    ReleaseCompoundTag(snapshot);
    return false;
}

void MCNBTEdit::OpenAddPopupForSelection()
{
    showAddTagPopup = true;
    mc::Tag *targetTag = GetSelectedTag();
    int type = GetSelectedTagType();

    if (targetTag && type == mc::CompoundTag::getId())
    {
        addTagTarget = targetTag;
        addTagType = 0;
    }
    else if (targetTag && type == mc::ListTag::getId())
    {
        addTagTarget = targetTag;
        addTagType = 1;
    }
    else if (selectedList)
    {
        addTagTarget = selectedList;
        addTagType = 1;
    }
    else
    {
        addTagTarget = selectedParent;
        addTagType = 0;
    }
}

void MCNBTEdit::PrepareEditPopupForSelection()
{
    showEditPopup = true;
    mc::Tag *tag = GetSelectedTag();
    int type = GetSelectedTagType();

    if (!tag)
        return;

    if (selectedList && selectedListIndex != -1)
    {
        if (type == mc::ByteTag::getId()) editIntBuffer = ((mc::ByteTag *) tag)->getAsInt();
        else if (type == mc::ShortTag::getId()) editIntBuffer = ((mc::ShortTag *) tag)->getAsInt();
        else if (type == mc::IntTag::getId()) editIntBuffer = ((mc::IntTag *) tag)->getAsInt();
        else if (type == mc::FloatTag::getId()) editFloatBuffer = ((mc::FloatTag *) tag)->getAsDouble();
        else if (type == mc::DoubleTag::getId()) editDoubleBuffer = ((mc::DoubleTag *) tag)->getAsDouble();
        else if (type == mc::StringTag::getId())
        {
            mstd::wstring str;
            ((mc::StringTag *) tag)->getAsString(str);
            CopyNameToBuffer(editStringBuffer, sizeof(editStringBuffer), UCS2ToUTF8(str.c_str()));
        }
        return;
    }

    if (!selectedParent || selectedKey.empty())
        return;

    if (type == 1 || type == 2 || type == 3)
        editIntBuffer = type == 1 ? selectedParent->getByte(selectedKey) : type == 2 ? selectedParent->getShort(selectedKey) : selectedParent->getInt(selectedKey);
    else if (type == 4)
        editFloatBuffer = selectedParent->getFloat(selectedKey);
    else if (type == 5)
        editDoubleBuffer = selectedParent->getDouble(selectedKey);
    else if (type == 8)
    {
        mstd::wstring str;
        selectedParent->getString(str, selectedKey);
        CopyNameToBuffer(editStringBuffer, sizeof(editStringBuffer), UCS2ToUTF8(str.c_str()));
    }
}

void MCNBTEdit::DrawEditToolbar(float saveButtonWidth)
{
    (void) saveButtonWidth;
    const GHVec2 iconSize{44.0f, 44.0f};
    const GHVec4 transparent{0.0f, 0.0f, 0.0f, 0.0f};
    const GHVec4 tint = opend->getOpenDStyleColors()[GHUICol_Text];
    const bool hasSelection = HasSelectedTag();
    const bool canPaste = selectedClipboardIndex >= 0 && static_cast<size_t>(selectedClipboardIndex) < clipboardItems.size() && (selectedParent || selectedList || selectedTag);

    GHUI::BeginDisabled(!CanUndo());
    if (GHUI::ImageButton(opend->getTextureList()[OPEN_D_TEXTURE_NBT_EDIT_UNDO], iconSize, {0, 0}, {1, 1}, -1, transparent, tint))
        UndoEdit();
    GHUI::EndDisabled();
    GHUI::SameLine();
    GHUI::BeginDisabled(!CanRedo());
    if (GHUI::ImageButton(opend->getTextureList()[OPEN_D_TEXTURE_NBT_EDIT_REDO], iconSize, {0, 0}, {1, 1}, -1, transparent, tint))
        RedoEdit();
    GHUI::EndDisabled();
    GHUI::SameLine();

    GHUI::BeginDisabled(!hasSelection);
    if (GHUI::ImageButton(opend->getTextureList()[OPEN_D_TEXTURE_NBT_EDIT_ADD], iconSize, {0, 0}, {1, 1}, -1, transparent, tint))
        OpenAddPopupForSelection();
    GHUI::SameLine();
    GHUI::BeginDisabled(!IsSelectedValueEditable());
    if (GHUI::ImageButton(opend->getTextureList()[OPEN_D_TEXTURE_NBT_EDIT_EDIT], iconSize, {0, 0}, {1, 1}, -1, transparent, tint))
        PrepareEditPopupForSelection();
    GHUI::EndDisabled();
    GHUI::SameLine();
    if (GHUI::ImageButton(opend->getTextureList()[OPEN_D_TEXTURE_NBT_EDIT_DELETE], iconSize, {0, 0}, {1, 1}, -1, transparent, tint))
        DeleteSelectedTag();
    GHUI::SameLine();
    if (GHUI::ImageButton(opend->getTextureList()[OPEN_D_TEXTURE_NBT_EDIT_COPY], iconSize, {0, 0}, {1, 1}, -1, transparent, tint))
        CopySelectedTag(false);
    GHUI::SameLine();
    if (GHUI::ImageButton(opend->getTextureList()[OPEN_D_TEXTURE_NBT_EDIT_CUT], iconSize, {0, 0}, {1, 1}, -1, transparent, tint))
        CopySelectedTag(true);
    GHUI::EndDisabled();
    GHUI::SameLine();
    GHUI::BeginDisabled(!canPaste);
    if (GHUI::ImageButton(opend->getTextureList()[OPEN_D_TEXTURE_NBT_EDIT_PASTE], iconSize, {0, 0}, {1, 1}, -1, transparent, tint))
        PasteClipboardEntry(selectedClipboardIndex);
    GHUI::EndDisabled();
    GHUI::SameLine();
    if (GHUI::ImageButton(opend->getTextureList()[OPEN_D_TEXTURE_NBT_EDIT_CLIPBOARD], iconSize, {0, 0}, {1, 1}, -1, transparent, tint))
        showClipboardPopup = true;
    GHUI::SameLine();
    if (GHUI::ImageButton(opend->getTextureList()[OPEN_D_TEXTURE_NBT_EDIT_BOOKMARK], iconSize, {0, 0}, {1, 1}, -1, transparent, tint))
        showBookmarkPopup = true;
}

void MCNBTEdit::ClipboardPopup()
{
    auto msgs = opend->getOpenDMsgTable();

    if (showClipboardPopup)
    {
        GHUI::OpenPopup(msgs[OPEN_D_MESSAGE_WORLD_NBT_EDIT_CLIPBOARD]);
        showClipboardPopup = false;
    }

    if (GHUI::BeginPopupModal(msgs[OPEN_D_MESSAGE_WORLD_NBT_EDIT_CLIPBOARD], nullptr, GHUIFormFlags_AlwaysAutoResize))
    {
        GHUI::Text(msgs[OPEN_D_MESSAGE_WORLD_NBT_EDIT_CLIPBOARD]);
        GHUI::Text(msgs[OPEN_D_MESSAGE_WORLD_NBT_EDIT_NAME]);
        GHUI::InputText("##NBTClipboardName", clipboardNameBuffer, sizeof(clipboardNameBuffer));

        GHUI::BeginChild("Clipboard Items", {430.0f, 150.0f}, true);
        for (int i = 0; i < static_cast<int>(clipboardItems.size()); ++i)
        {
            GHUI::PushID(i);
            std::string label = std::string(clipboardItems[i].bookmarked ? "* " : "") + clipboardItems[i].name + " [" + TypeName(clipboardItems[i].type) + "]";
            if (GHUI::Selectable(label.c_str(), selectedClipboardIndex == i, 0, {0.0f, 34.0f}))
            {
                selectedClipboardIndex = i;
                CopyNameToBuffer(clipboardNameBuffer, sizeof(clipboardNameBuffer), clipboardItems[i].name);
                SaveClipboardConfig();
            }
            GHUI::PopID();
        }
        GHUI::EndChild();

        GHUI::BeginDisabled(selectedClipboardIndex < 0 || static_cast<size_t>(selectedClipboardIndex) >= clipboardItems.size());
        if (GHUI::Button(msgs[OPEN_D_MESSAGE_WORLD_NBT_EDIT_PASTE], {112.0f, 38.0f}))
            PasteClipboardEntry(selectedClipboardIndex);
        GHUI::SameLine();
        if (GHUI::Button(msgs[OPEN_D_MESSAGE_WORLD_NBT_EDIT_RENAME], {120.0f, 38.0f}))
        {
            clipboardItems[selectedClipboardIndex].name = clipboardNameBuffer;
            SaveClipboardConfig();
        }
        GHUI::SameLine();
        if (GHUI::Button(msgs[OPEN_D_MESSAGE_WORLD_NBT_EDIT_BOOKMARK], {140.0f, 38.0f}))
        {
            clipboardItems[selectedClipboardIndex].name = clipboardNameBuffer;
            clipboardItems[selectedClipboardIndex].bookmarked = !clipboardItems[selectedClipboardIndex].bookmarked;
            SaveClipboardConfig();
        }
        GHUI::NewLine();
        if (GHUI::Button(msgs[OPEN_D_MESSAGE_WORLD_NBT_EDIT_REMOVE], {112.0f, 38.0f}))
        {
            RemoveClipboardEntry(selectedClipboardIndex);
            GHUI::CloseCurrentPopup();
        }
        GHUI::EndDisabled();
        GHUI::SameLine();

        if (GHUI::Button(msgs[OPEN_D_MESSAGE_WORLD_NBT_EDIT_CLOSE], {112.0f, 38.0f}))
            GHUI::CloseCurrentPopup();
        GHUI::EndPopup();
    }
}

void MCNBTEdit::BookmarkPopup()
{
    auto msgs = opend->getOpenDMsgTable();

    if (showBookmarkPopup)
    {
        GHUI::OpenPopup(msgs[OPEN_D_MESSAGE_WORLD_NBT_EDIT_BOOKMARKS]);
        showBookmarkPopup = false;
    }

    if (GHUI::BeginPopupModal(msgs[OPEN_D_MESSAGE_WORLD_NBT_EDIT_BOOKMARKS], nullptr, GHUIFormFlags_AlwaysAutoResize))
    {
        GHUI::Text(msgs[OPEN_D_MESSAGE_WORLD_NBT_EDIT_BOOKMARKS]);
        GHUI::BeginChild("Bookmark Items", {420.0f, 170.0f}, true);
        for (int i = 0; i < static_cast<int>(clipboardItems.size()); ++i)
        {
            if (!clipboardItems[i].bookmarked)
                continue;

            GHUI::PushID(i);
            const bool isActiveClipboard = selectedClipboardIndex == i;
            if (GHUI::Selectable(clipboardItems[i].name.c_str(), isActiveClipboard, 0, {290.0f, 36.0f}))
            {
                selectedClipboardIndex = i;
                CopyNameToBuffer(clipboardNameBuffer, sizeof(clipboardNameBuffer), clipboardItems[i].name);
                SaveClipboardConfig();
            }
            GHUI::SameLine();
            if (GHUI::Button(msgs[OPEN_D_MESSAGE_WORLD_NBT_EDIT_UNMARK], {110.0f, 36.0f}))
            {
                clipboardItems[i].bookmarked = false;
                SaveClipboardConfig();
            }
            GHUI::PopID();
        }
        GHUI::EndChild();

        if (GHUI::Button(msgs[OPEN_D_MESSAGE_WORLD_NBT_EDIT_CLOSE], {112.0f, 38.0f}))
            GHUI::CloseCurrentPopup();
        GHUI::EndPopup();
    }
}
