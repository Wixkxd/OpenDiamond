#include "MCNBTEdit.h"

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
int GetListContentTypeId(int listContentType)
{
    switch (listContentType)
    {
        case 0: return mc::ByteTag::getId();
        case 1: return mc::ShortTag::getId();
        case 2: return mc::IntTag::getId();
        case 3: return mc::FloatTag::getId();
        case 4: return mc::DoubleTag::getId();
        case 5: return mc::StringTag::getId();
        case 6: return mc::ListTag::getId();
        case 7: return mc::CompoundTag::getId();
        default: return 0;
    }
}
}

void MCNBTEdit::EditTagPopup()
{
    if (showEditPopup)
    {
        GHUI::OpenPopup(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_WORLD_NBT_EDIT_EDIT_TAG]);
        showEditPopup = false;
    }

    GHUI::PushStyleColor(GHUICol_PopupBg, {0.176f, 0.208f, 0.239f, 1.0f});
    GHUI::PushStyleColor(GHUICol_TitleBg, {0.176f, 0.208f, 0.239f, 1.0f});
    GHUI::PushStyleColor(GHUICol_TitleBgActive, {0.176f, 0.208f, 0.239f, 1.0f});
    GHUI::PushStyleColor(GHUICol_FrameBg, {0.216f, 0.243f, 0.286f, 1.0f});
    GHUI::PushStyleColor(GHUICol_Button, {0.298f, 0.78f, 0.635f, 0.5f});
    GHUI::PushStyleColor(GHUICol_ButtonHovered, {0.298f, 0.78f, 0.635f, 1.0f});
    GHUI::PushStyleColor(GHUICol_ButtonActive, {0.298f, 0.78f, 0.635f, 0.5f});
    if (GHUI::BeginPopupModal(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_WORLD_NBT_EDIT_EDIT_TAG], nullptr, GHUIFormFlags_AlwaysAutoResize))
    {
        int type = -1;
        if (selectedList && selectedListIndex != -1)
            type = selectedList->getType();
        else if (selectedParent && !selectedKey.empty())
            type = selectedParent->getTagType(selectedKey);

        if (type != -1)
        {
#if OPEND_EDITION >= OPEND_EDITION_PREMIUM
            bool isListEditingRestricted = false;
            if (isListEditingRestricted)
            {
                GHUI::TextDisabled("List editing is unavailable.");
            }
            else
            {
                if (type == mc::ByteTag::getId() || type == mc::ShortTag::getId() || type == mc::IntTag::getId())
                    GHUI::InputInt(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_WORLD_NBT_EDIT_VALUE], &editIntBuffer);
                else if (type == mc::FloatTag::getId())
                    GHUI::InputFloat(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_WORLD_NBT_EDIT_VALUE], &editFloatBuffer, 0.01f, 1.0f, "%.4f");
                else if (type == mc::DoubleTag::getId())
                    GHUI::InputDouble(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_WORLD_NBT_EDIT_VALUE], &editDoubleBuffer, 0.01, 1.0, "%.6f");
                else if (type == mc::StringTag::getId())
                    GHUI::InputText(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_WORLD_NBT_EDIT_VALUE], editStringBuffer, sizeof(editStringBuffer));

                if (GHUI::Button(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_WORLD_NBT_EDIT_SAVE], {120, 0}))
                {
                    mc::CompoundTag *snapshot = CaptureCurrentItemSnapshot();
                    bool changed = false;
                    if (selectedList && selectedListIndex != -1)
                    {
                        mc::Tag *newTag = nullptr;
                        if (type == mc::ByteTag::getId()) newTag = new mc::ByteTag(static_cast<uint8_t>(editIntBuffer));
                        else if (type == mc::ShortTag::getId()) newTag = new mc::ShortTag(static_cast<int16_t>(editIntBuffer));
                        else if (type == mc::IntTag::getId()) newTag = new mc::IntTag(editIntBuffer);
                        else if (type == mc::FloatTag::getId()) newTag = new mc::FloatTag(editFloatBuffer);
                        else if (type == mc::DoubleTag::getId()) newTag = new mc::DoubleTag(editDoubleBuffer);
                        else if (type == mc::StringTag::getId())
                        {
                            mstd::wstring newStr(UTF8ToUCS2(editStringBuffer).c_str());
                            newTag = new mc::StringTag(newStr);
                        }
                        if (newTag)
                        {
                            selectedList->set(selectedListIndex, newTag);
                            changed = true;
                        }
                    }
                    else if (selectedParent && !selectedKey.empty())
                    {
                        if (type == 1) selectedParent->putByte(selectedKey, static_cast<uint8_t>(editIntBuffer));
                        else if (type == 2) selectedParent->putShort(selectedKey, static_cast<int16_t>(editIntBuffer));
                        else if (type == 3) selectedParent->putInt(selectedKey, editIntBuffer);
                        else if (type == 4) selectedParent->putFloat(selectedKey, editFloatBuffer);
                        else if (type == 5) selectedParent->putDouble(selectedKey, editDoubleBuffer);
                        else if (type == 8)
                        {
                            mstd::wstring newStr(UTF8ToUCS2(editStringBuffer).c_str());
                            selectedParent->putString(selectedKey, newStr);
                        }
                        changed = true;
                    }
                    if (changed)
                        CommitUndoSnapshot(snapshot);
                    GHUI::CloseCurrentPopup();
                }
            }
#endif
            GHUI::SameLine();
        }

        if (GHUI::Button(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_WORLD_NBT_EDIT_CANCEL], {120, 0}))
            GHUI::CloseCurrentPopup();
        GHUI::EndPopup();
    }
    GHUI::PopStyleColor(7);
}

void MCNBTEdit::AddTagPopup()
{
    if (showAddTagPopup)
    {
        GHUI::OpenPopup(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_WORLD_NBT_EDIT_ADD_NEW_TAG]);
        showAddTagPopup = false;
    }

    GHUI::PushStyleColor(GHUICol_PopupBg, {0.176f, 0.208f, 0.239f, 1.0f});
    GHUI::PushStyleColor(GHUICol_TitleBg, {0.176f, 0.208f, 0.239f, 1.0f});
    GHUI::PushStyleColor(GHUICol_TitleBgActive, {0.176f, 0.208f, 0.239f, 1.0f});
    GHUI::PushStyleColor(GHUICol_FrameBg, {0.216f, 0.243f, 0.286f, 1.0f});
    GHUI::PushStyleColor(GHUICol_Button, {0.298f, 0.78f, 0.635f, 0.5f});
    GHUI::PushStyleColor(GHUICol_ButtonHovered, {0.298f, 0.78f, 0.635f, 1.0f});
    GHUI::PushStyleColor(GHUICol_ButtonActive, {0.298f, 0.78f, 0.635f, 0.5f});
    if (GHUI::BeginPopupModal(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_WORLD_NBT_EDIT_ADD_NEW_TAG], nullptr, GHUIFormFlags_AlwaysAutoResize))
    {
#if OPEND_EDITION >= OPEND_EDITION_PREMIUM
        bool isListEditingRestricted = false;

        if (isListEditingRestricted)
        {
            GHUI::TextDisabled("List editing is unavailable.");
        }
        else
        {
            if (addTagType == 0)
                GHUI::InputText(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_WORLD_NBT_EDIT_TAG_NAME], newTagName, sizeof(newTagName));

            const char *tagTypes[] = {"Byte", "Short", "Int", "Float", "Double", "String", "Compound Tag", "List Tag"};
            const int tagTypesCount = GH_ARRAYSIZE(tagTypes);
            GHUI::Combo(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_WORLD_NBT_EDIT_TAG_TYPE], &newTagType, tagTypes, tagTypesCount);

            if (newTagType == (OPEND_EDITION >= OPEND_EDITION_PRO ? 7 : 5))
            {
                const char *listContentTypes[] = {"Byte", "Short", "Int", "Float", "Double", "String", "List", "Compound"};
                const int listContentTypesCount = GH_ARRAYSIZE(listContentTypes);
                GHUI::Combo(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_WORLD_NBT_EDIT_LIST_CONTENT_TYPE], &newListContentType, listContentTypes, listContentTypesCount);
            }

            if (GHUI::Button(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_WORLD_NBT_EDIT_ADD], {120, 0}))
            {
                mc::CompoundTag *snapshot = CaptureCurrentItemSnapshot();
                bool changed = false;
                if (addTagTarget)
                {
                    if (addTagType == 0)
                    {
                        if (strlen(newTagName) > 0)
                        {
                            mc::CompoundTag *target = static_cast<mc::CompoundTag *>(addTagTarget);
                            mstd::wstring newKey(UTF8ToUCS2(newTagName).c_str());
                            switch (newTagType)
                            {
                                case 0: target->putByte(newKey, 0); changed = true; break;
                                case 1: target->putShort(newKey, 0); changed = true; break;
                                case 2: target->putInt(newKey, 0); changed = true; break;
                                case 3: target->putFloat(newKey, 0.0f); changed = true; break;
                                case 4: target->putDouble(newKey, 0.0); changed = true; break;
                                case 5:
                                {
                                    mstd::wstring emptyStr(L"");
                                    target->putString(newKey, emptyStr);
                                    changed = true;
                                    break;
                                }
                                case 6: target->put(newKey, new mc::CompoundTag()); changed = true; break;
                                case 7: target->put(newKey, new mc::ListTag(GetListContentTypeId(newListContentType))); changed = true; break;
                            }
                        }
                    }
                    else if (addTagType == 1)
                    {
                        mc::ListTag *target = static_cast<mc::ListTag *>(addTagTarget);
                        mc::Tag *newTag = nullptr;
                        int newTagId = 0;

                        switch (newTagType)
                        {
                            case 0: newTag = new mc::ByteTag(0); newTagId = mc::ByteTag::getId(); break;
                            case 1: newTag = new mc::ShortTag(0); newTagId = mc::ShortTag::getId(); break;
                            case 2: newTag = new mc::IntTag(0); newTagId = mc::IntTag::getId(); break;
                            case 3: newTag = new mc::FloatTag(0.0f); newTagId = mc::FloatTag::getId(); break;
                            case 4: newTag = new mc::DoubleTag(0.0); newTagId = mc::DoubleTag::getId(); break;
                            case 5:
                            {
                                mstd::wstring emptyStr(L"");
                                newTag = new mc::StringTag(emptyStr);
                                newTagId = mc::StringTag::getId();
                                break;
                            }
                            case 6: newTag = new mc::CompoundTag(); newTagId = mc::CompoundTag::getId(); break;
                            case 7:
                            {
                                newTag = new mc::ListTag(GetListContentTypeId(newListContentType));
                                newTagId = mc::ListTag::getId();
                                break;
                            }
                        }

                        if (newTag && (target->size() == 0 || target->getType() == newTagId))
                        {
                            target->add(newTag);
                            changed = true;
                        }
                    }
                }
                if (changed)
                    CommitUndoSnapshot(snapshot);
                GHUI::CloseCurrentPopup();
            }
        }
#endif
        GHUI::SameLine();
        if (GHUI::Button(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_WORLD_NBT_EDIT_CANCEL], {120, 0}))
            GHUI::CloseCurrentPopup();
        GHUI::EndPopup();
    }
    GHUI::PopStyleColor(7);
}
