#pragma once

#include <OpenDiamondConfig.h>
#include <libs/mc/mc.h>
#include <utils/kernel.hpp>

#include <libs/mc/rendering/Font.hpp>
#include <utils/VPadInput.h>

#include "../../../interfaces/module/OpenDToggleModule.h"
#include "../../define/MCIsHostInMiniGame.h"

class OpenD;

class MCItemCopy : public OpenDToggleModule
{
    mc::ItemInstance *item{nullptr};
    bool pressedCopy{false};
    bool pressedPaste{false};

    OpenDControlsUI itemCopyControlsUI;
    OpenDControlsUI itemPasteControlsUI;
public:
    inline MCItemCopy(OpenD *opend)
        : OpenDToggleModule(opend, ("ItemCopy"), OPEN_D_MESSAGE_ITEM_ITEM_COPY, OPEN_D_TEXTURE_NULL)
        , itemCopyControlsUI(opend, "ItemCopyUIControls", BUTTON_UP | BUTTON_X | BUTTON_ZL)
        , itemPasteControlsUI(opend, "ItemPasteUIControls", BUTTON_UP | BUTTON_X | BUTTON_ZR)
    {
    }

    inline void ModuleConfigMenuControlsUI() override
    {
        OpenDToggleModule::ModuleConfigMenuControlsUI();
        
        GHUI::TextUnformatted("Copy");
        itemCopyControlsUI.Update();
        InsertConfig("item_copy_button_code", (int)itemCopyControlsUI.GetButtonCode());
        GHUI::TextUnformatted("Paste");
        itemPasteControlsUI.Update();
        InsertConfig("item_paste_button_code", (int)itemPasteControlsUI.GetButtonCode());
    }

    inline void Main() override
    {
        mc::Minecraft *minecraft = mc::Minecraft::GetInstance();
        if (!minecraft)
            return;
        
        mc_boost::shared_ptr<mc::MultiplayerLocalPlayer> me = minecraft->thePlayer;
        if (!me)
            return;

        if (IsEnable())
        {
            if(itemCopyControlsUI.Hold())
            {
                if(!pressedCopy)
                {
                    if(item) item->__dt();
                    item = me->handHoldItem->copy_not_shared();
                    opend->getNoticeUI()->notify(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_ITEM_ITEM_COPY], opend->getOpenDMsgTable()[OPEN_D_MESSAGE_ITEM_ITEM_COPY_NOTICE], 5.0f);
                    pressedCopy = true;
                }
            }
            else pressedCopy = false;
            if(itemPasteControlsUI.Hold())
            {
                if(!pressedPaste && item)
                {
                    mc_boost::shared_ptr<mc::Packet> cslot(mc::ServerboundSetCreativeModeSlotPacket::__ct(nullptr, me->inventory->currentItem + 0x24, item));
                    me->packetListener->send(cslot);
                    opend->getNoticeUI()->notify(opend->getOpenDMsgTable()[OPEN_D_MESSAGE_ITEM_ITEM_COPY], opend->getOpenDMsgTable()[OPEN_D_MESSAGE_ITEM_ITEM_COPY_PASTE_NOTICE], 5.0f);
                    pressedPaste = true;
                }
            }
            else pressedPaste = false;
        }
    }
};