#pragma once

#include <libs/mc/internal/ghs/VTable.hpp>

namespace mc
{

class AbstractContainerMenu;
class UIControl_Cursor;

class IUIScene_AbstractContainerMenu
{
public:
    enum ESceneSection
    {
        ESceneSection_NONE = -1
    };
    
    enum ETapState
    {
    };

    unsigned int field_0x0;
    unsigned int field_0x4;
    unsigned int field_0x8;
    unsigned int field_0xC;
    unsigned int field_0x10;
    unsigned int field_0x14;
    unsigned int field_0x18;
    unsigned int field_0x1C;
    unsigned int field_0x20;
    unsigned int field_0x24;
    unsigned int field_0x28;
    unsigned int field_0x2C;
    unsigned int field_0x30;
    unsigned int field_0x34;
    unsigned int field_0x38;
    unsigned int field_0x3C;
    unsigned int field_0x40;
    unsigned int field_0x44;
    unsigned int field_0x48;
    unsigned int field_0x4C;
    unsigned int field_0x50;
    unsigned int field_0x54;
    unsigned int field_0x58;
    unsigned int field_0x5C;
    unsigned int field_0x60;
    unsigned int field_0x64;
    unsigned int field_0x68;
    unsigned int field_0x6C;
    unsigned int field_0x70;
    unsigned int field_0x74;
    UIControl_Cursor *field_0x78;
    unsigned int field_0x7C;
    unsigned int field_0x80;
    unsigned int field_0x84;
    unsigned int field_0x88;
    unsigned int field_0x8C;
    unsigned int field_0x90;
    unsigned int field_0x94;
    unsigned int field_0x98;
    unsigned int field_0x9C;
    unsigned int field_0xA0;
    mc_ghs::VTable *vtable;

    bool canTakeAll()
    {
        return ((bool(*)(IUIScene_AbstractContainerMenu*))0x02DEC004)(this);
    }
    bool canQuickCraft()
    {
        return ((bool(*)(IUIScene_AbstractContainerMenu*))0x02DEC0D0)(this);
    }
    void GetSectionDimensions(IUIScene_AbstractContainerMenu::ESceneSection arg1, int *arg2, int *arg3)
    {
        ((void(*)(IUIScene_AbstractContainerMenu*,IUIScene_AbstractContainerMenu::ESceneSection,int*,int*))0x02DEC12C)(this, arg1, arg2, arg3);
    }
    void updateSlotPosition(IUIScene_AbstractContainerMenu::ESceneSection arg1, IUIScene_AbstractContainerMenu::ESceneSection arg2, IUIScene_AbstractContainerMenu::ETapState arg3, int *arg4, int *arg5, int arg6, int arg7)
    {
        ((void(*)(IUIScene_AbstractContainerMenu*,IUIScene_AbstractContainerMenu::ESceneSection,IUIScene_AbstractContainerMenu::ESceneSection,IUIScene_AbstractContainerMenu::ETapState,int*,int*,int,int))0x02DEC1E0)(this, arg1, arg2, arg3, arg4, arg5, arg6, arg7);
    }
    void GetTapInputType(float arg1, float arg2)
    {
        ((void(*)(IUIScene_AbstractContainerMenu*,float,float))0x02DEC314)(this, arg1, arg2);
    }
    void UpdateTooltips()
    {
        ((void(*)(IUIScene_AbstractContainerMenu*))0x02DEC3B4)(this);
    }
    void SetToolTip(MC_UNDEFINED_TYPE(EToolTipButton) arg1, MC_UNDEFINED_TYPE(EToolTipItem) arg2)
    {
        ((void(*)(IUIScene_AbstractContainerMenu*,MC_UNDEFINED_TYPE(EToolTipButton),MC_UNDEFINED_TYPE(EToolTipItem)))0x02DEC638)(this, arg1, arg2);
    }
    void Initialize(bool arg1, int arg2, AbstractContainerMenu *arg3, bool arg4, int arg5, IUIScene_AbstractContainerMenu::ESceneSection arg6, IUIScene_AbstractContainerMenu::ESceneSection arg7, bool arg8)
    {
        ((void(*)(IUIScene_AbstractContainerMenu*,bool,int,AbstractContainerMenu*,bool,int,IUIScene_AbstractContainerMenu::ESceneSection,IUIScene_AbstractContainerMenu::ESceneSection,bool))0x02DEC660)(this, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8);
    }
    void GetItemDescription(Slot *arg1)
    {
        ((void(*)(IUIScene_AbstractContainerMenu*,Slot*))0x02DEC880)(this, arg1);
    }
    bool IsSameItemAs(mc_boost::shared_ptr<ItemInstance> arg1, mc_boost::shared_ptr<ItemInstance> arg2)
    {
        return ((bool(*)(IUIScene_AbstractContainerMenu*,mc_boost::shared_ptr<ItemInstance>,mc_boost::shared_ptr<ItemInstance>))0x02DECDA0)(this, arg1, arg2);
    }
    void GetEmptyStackSpace(Slot *arg1)
    {
        ((void(*)(IUIScene_AbstractContainerMenu*,Slot*))0x02DED030)(this, arg1);
    }
    void recalculateQuickCraftRemaining()
    {
        ((void(*)(IUIScene_AbstractContainerMenu*))0x02DEE148)(this);
    }
    void onMouseTick()
    {
        ((void(*)(IUIScene_AbstractContainerMenu*))0x02DEF1B4)(this);
    }
    void getCurrentIndex(IUIScene_AbstractContainerMenu::ESceneSection arg1)
    {
        ((void(*)(IUIScene_AbstractContainerMenu*,IUIScene_AbstractContainerMenu::ESceneSection))0x02DF34B8)(this, arg1);
    }
    void slotClicked(int arg1, int arg2, MC_UNDEFINED_TYPE(ClickType::eClickType) arg3)
    {
        ((void(*)(IUIScene_AbstractContainerMenu*,int,int,MC_UNDEFINED_TYPE(ClickType::eClickType)))0x02DF3534)(this, arg1, arg2, arg3);
    }
    void handleQuickCraft()
    {
        ((void(*)(IUIScene_AbstractContainerMenu*))0x02DF371C)(this);
    }
    void handleKeyDown(int arg1, int arg2, bool arg3)
    {
        ((void(*)(IUIScene_AbstractContainerMenu*,int,int,bool))0x02DF3CE4)(this, arg1, arg2, arg3);
    }
    void handleValidKeyPress(int arg1, int arg2, int arg3)
    {
        ((void(*)(IUIScene_AbstractContainerMenu*,int,int,int))0x02DF4888)(this, arg1, arg2, arg3);
    }
    void handleOutsideClicked(int arg1, int arg2, int arg3)
    {
        ((void(*)(IUIScene_AbstractContainerMenu*,int,int,int))0x02DF4890)(this, arg1, arg2, arg3);
    }
    void handleOtherClicked(int arg1, IUIScene_AbstractContainerMenu::ESceneSection arg2, int arg3, bool arg4)
    {
        ((void(*)(IUIScene_AbstractContainerMenu*,int,IUIScene_AbstractContainerMenu::ESceneSection,int,bool))0x02DF48AC)(this, arg1, arg2, arg3, arg4);
    }
    void handleAdditionalKeyPress(int arg1)
    {
        ((void(*)(IUIScene_AbstractContainerMenu*,int))0x02DF48B0)(this, arg1);
    }
    void handleSlotListClicked(IUIScene_AbstractContainerMenu::ESceneSection arg1, int arg2, int arg3)
    {
        ((void(*)(IUIScene_AbstractContainerMenu*,IUIScene_AbstractContainerMenu::ESceneSection,int,int))0x02DF48B4)(this, arg1, arg2, arg3);
    }
    void handleTakeAll(int arg1)
    {
        ((void(*)(IUIScene_AbstractContainerMenu*,int))0x02DF494C)(this, arg1);
    }
    void GetSectionHoverText(IUIScene_AbstractContainerMenu::ESceneSection arg1)
    {
        ((void(*)(IUIScene_AbstractContainerMenu*,IUIScene_AbstractContainerMenu::ESceneSection))0x02DF4B00)(this, arg1);
    }
    void GetInventoryRows()
    {
        ((void(*)(IUIScene_AbstractContainerMenu*))0x02DF4B08)(this);
    }
    static IUIScene_AbstractContainerMenu *__ct(IUIScene_AbstractContainerMenu *ptr)
    {
        return ((IUIScene_AbstractContainerMenu*(*)(IUIScene_AbstractContainerMenu*))0x02DF4B20)(ptr);
    }
    void __dt(bool disposing = true)
    {
        ((void(*)(IUIScene_AbstractContainerMenu*,bool))0x02DF4B9C)(this, disposing);
    }
    bool IsSectionSlotList(IUIScene_AbstractContainerMenu::ESceneSection arg1)
    {
        return ((bool(*)(IUIScene_AbstractContainerMenu*,IUIScene_AbstractContainerMenu::ESceneSection))0x02E25FC4)(this, arg1);
    }
    bool CanHaveFocus(IUIScene_AbstractContainerMenu::ESceneSection arg1)
    {
        return ((bool(*)(IUIScene_AbstractContainerMenu*,IUIScene_AbstractContainerMenu::ESceneSection))0x02E25FD4)(this, arg1);
    }
    bool IsVisible(IUIScene_AbstractContainerMenu::ESceneSection arg1)
    {
        return ((bool(*)(IUIScene_AbstractContainerMenu*,IUIScene_AbstractContainerMenu::ESceneSection))0x02E25FDC)(this, arg1);
    }
    void overrideTooltips(IUIScene_AbstractContainerMenu::ESceneSection arg1, mc_boost::shared_ptr<ItemInstance> arg2, bool arg3, bool arg4, bool arg5, int arg6, MC_UNDEFINED_TYPE(EToolTipItem) &arg7, MC_UNDEFINED_TYPE(EToolTipItem) &arg8, MC_UNDEFINED_TYPE(EToolTipItem) &arg9, MC_UNDEFINED_TYPE(EToolTipItem) &arg10, MC_UNDEFINED_TYPE(EToolTipItem) &arg11, MC_UNDEFINED_TYPE(EToolTipItem) &arg12, MC_UNDEFINED_TYPE(EToolTipItem) &arg13)
    {
        ((void(*)(IUIScene_AbstractContainerMenu*,IUIScene_AbstractContainerMenu::ESceneSection,mc_boost::shared_ptr<ItemInstance>,bool,bool,bool,int,MC_UNDEFINED_TYPE(EToolTipItem)&,MC_UNDEFINED_TYPE(EToolTipItem)&,MC_UNDEFINED_TYPE(EToolTipItem)&,MC_UNDEFINED_TYPE(EToolTipItem)&,MC_UNDEFINED_TYPE(EToolTipItem)&,MC_UNDEFINED_TYPE(EToolTipItem)&,MC_UNDEFINED_TYPE(EToolTipItem)&))0x02E25FE4)(this, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9, arg10, arg11, arg12, arg13);
    }
};
MC_CHECK_SIZE(IUIScene_AbstractContainerMenu, 0xA8);

} // namespace mc
