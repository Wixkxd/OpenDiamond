#include "MCNBTEdit.h"

#include <libs/mc/nbt/ByteTag.hpp>
#include <libs/mc/nbt/CompoundTag.hpp>
#include <libs/mc/nbt/DoubleTag.hpp>
#include <libs/mc/nbt/FloatTag.hpp>
#include <libs/mc/nbt/IntTag.hpp>
#include <libs/mc/nbt/ListTag.hpp>
#include <libs/mc/nbt/ShortTag.hpp>
#include <libs/mc/nbt/StringTag.hpp>
#include <utils/strUtils.h>

void MCNBTEdit::CreateNode(const mstd::wstring &key, mc::CompoundTag *tag, mc::CompoundTag *parentOfThisTag)
{
    auto keyStr = UCS2ToUTF8(key.c_str());
    GHUI::PushID(keyStr.c_str());
    bool node_open = GHUI::TreeNode(keyStr.c_str());

    if (GHUI::IsItemClicked())
    {
        SelectCompoundTag(tag, parentOfThisTag, key, currentlyRenderingListContent);
    }

    if (node_open)
    {
        auto &keys = *tag->getAllKeys();
        for (size_t row{0}; row < keys.size(); row++)
            CreateTag(tag, keys[row]);
        mstd::vector<mstd::wstring>::__dt(&keys, true);
        GHUI::TreePop();
    }
    GHUI::PopID();
}

void MCNBTEdit::CreateTagInList(mc::Tag *tag, int index, mc::ListTag *parentList)
{
    GHUI::PushID(index);
    int type = parentList->getType();

    std::string displayText = "[" + std::to_string(index) + "]: ";
    bool isSelected = selectedList == parentList && selectedListIndex == index;

    if (type == mc::ListTag::getId())
    {
        mc::ListTag *nestedList = (mc::ListTag *) tag;
        std::string nodeName = "List at index " + std::to_string(index);
        bool node_open = GHUI::TreeNode(nodeName.c_str());

        if (GHUI::IsItemClicked())
        {
            SelectListItem(parentList, index, tag, type);
        }

        if (node_open)
        {
            for (int i = 0; i < nestedList->size(); i++)
            {
                GHUI::TableNextRow();
                GHUI::TableNextColumn();
                CreateTagInList(nestedList->get(i), i, nestedList);
            }
            GHUI::TreePop();
        }
    }
    else if (type == mc::CompoundTag::getId())
    {
        mc::CompoundTag *compound = (mc::CompoundTag *) tag;
        std::string nodeName = "Compound at index " + std::to_string(index);
        bool node_open = GHUI::TreeNode(nodeName.c_str());

        if (GHUI::IsItemClicked())
        {
            SelectListItem(parentList, index, tag, type);
        }

        if (node_open)
        {
            auto &keys = *compound->getAllKeys();
            for (size_t row{0}; row < keys.size(); row++)
                CreateTag(compound, keys[row]);
            mstd::vector<mstd::wstring>::__dt(&keys, true);
            GHUI::TreePop();
        }
    }
    else
    {
        if (type == mc::ByteTag::getId())
            displayText += std::to_string(((mc::ByteTag *) tag)->getAsInt());
        else if (type == mc::ShortTag::getId())
            displayText += std::to_string(((mc::ShortTag *) tag)->getAsInt());
        else if (type == mc::IntTag::getId())
            displayText += std::to_string(((mc::IntTag *) tag)->getAsInt());
        else if (type == mc::FloatTag::getId())
            displayText += std::to_string(((mc::FloatTag *) tag)->getAsDouble());
        else if (type == mc::DoubleTag::getId())
            displayText += std::to_string(((mc::DoubleTag *) tag)->getAsDouble());
        else if (type == mc::StringTag::getId())
        {
            mstd::wstring str;
            ((mc::StringTag *) tag)->getAsString(str);
            displayText += '\"' + UCS2ToUTF8(str.c_str()) + '\"';
        }
        else
        {
            displayText += " unk type " + std::to_string(type);
        }

        if (GHUI::Selectable(displayText.c_str(), isSelected, GHUISelectableFlags_SpanAllColumns))
        {
            SelectListItem(parentList, index, tag, type);
        }
    }
    GHUI::PopID();
}

void MCNBTEdit::CreateTag(mc::CompoundTag *parentTag, const mstd::wstring &key)
{
    auto keyStr = UCS2ToUTF8(key.c_str());
    keyStr = keyStr.empty() ? std::string() : keyStr + ": ";

    GHUI::TableNextRow();
    GHUI::TableNextColumn();

    GHUI::PushID(UCS2ToUTF8(key.c_str()).c_str());

    int type = parentTag->getTagType(key);

    if (!(type == 9 || type == 10))
    {
        GHUI::Dummy({GHUI::GetFontSize(), 0.0f});
        GHUI::SameLine();
    }

    bool isSelected = selectedParent == parentTag && !selectedKey.empty() && selectedKey == key;

    std::string displayText = keyStr;
    if (type == 1 || type == 2 || type == 3)
    {
        displayText += std::to_string(type == 1 ? parentTag->getByte(key) : type == 2 ? parentTag->getShort(key) : parentTag->getInt(key));
    }
    else if (type == 4)
    {
        displayText += std::to_string(parentTag->getFloat(key));
    }
    else if (type == 5)
    {
        displayText += std::to_string(parentTag->getDouble(key));
    }
    else if (type == 8)
    {
        mstd::wstring str;
        parentTag->getString(str, key);
        displayText += '\"' + UCS2ToUTF8(str.c_str()) + '\"';
    }

    if (type != 9 && type != 10)
    {
        if (GHUI::Selectable(displayText.c_str(), isSelected, GHUISelectableFlags_SpanAllColumns))
        {
            selectedParent = parentTag;
            selectedKey = key;
            selectedList = nullptr;
            selectedListIndex = -1;
            selectedTag = nullptr;
            selectedTagType = type;
            selectionIsInsideList = currentlyRenderingListContent;
        }
    }

    if (type == 9)
    {
        bool node_open = GHUI::TreeNode(keyStr.c_str());
        if (GHUI::IsItemClicked())
        {
            selectedParent = parentTag;
            selectedKey = key;
            selectedList = nullptr;
            selectedListIndex = -1;
            selectedTag = FindListTag(parentTag, key);
            selectedTagType = type;
            selectionIsInsideList = currentlyRenderingListContent;
        }
        if (node_open)
        {
            mc::ListTag *list = FindListTag(parentTag, key);
            int listContentType = 0;

            if (list)
            {
                if (listContentType == 0)
                    listContentType = list->getType();
                currentlyRenderingListContent = true;
                for (int i = 0; i < list->size(); i++)
                {
                    GHUI::TableNextRow();
                    GHUI::TableNextColumn();
                    CreateTagInList(list->tags[i], i, list);
                }
                currentlyRenderingListContent = false;
            }
            GHUI::TreePop();
        }
    }
    else if (type == 10)
    {
        CreateNode(key, parentTag->getCompound(key), parentTag);
    }
    else if (type != 1 && type != 2 && type != 3 && type != 4 && type != 5 && type != 8)
    {
        GHUI::Selectable((keyStr + " unk type " + std::to_string(type)).c_str(), false, GHUISelectableFlags_SpanAllColumns);
    }

    GHUI::PopID();
}
