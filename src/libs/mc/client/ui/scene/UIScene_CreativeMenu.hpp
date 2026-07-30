#pragma once

#include <libs/mc/container/AbstractContainerMenu.hpp>
#include "UIScene_AbstractContainerMenu.hpp"
#include <libs/mc/util/not_null_ptr.hpp>

namespace mc
{

typedef unsigned int _UIVec2D;
class EToolTipItem;
class Inventory;
class Player;
class SimpleContainer;

class UIScene_CreativeMenu : public UIScene_AbstractContainerMenu
{
public:
    enum ECreative_Inventory_Groups
    {
        STRUCTURES,
        DECORATION,
        TRANSPORT,
        REDSTONE,
        MATERIALS,
        FOOD,
        TOOLS,
        POTION_MATERIALS,
        POTIONS_NORMAL,
        POTIONS_LONGER,
        POTIONS_STRONGER,
        MISC
    };

    enum ECreativeInventoryTabs
    {
        STRUCTURES_TAB,
        DECORATION_TAB,
        REDSTONE_AND_TRANSPORT_TAB,
        MATERIALS_TAB,
        FOODS_TAB,
        TOOLS_TAB,
        POTIONS_TAB,
        MISC_TAB
    };

    class ItemBuilder
    {
    };

    class TabSpec
    {
    public:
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

        int getPageCount()
        {
            return ((int(*)(TabSpec*))0x02E45BE8)(this);
        }
        void populateMenu(AbstractContainerMenu *arg1, int arg2, unsigned int arg3)
        {
            ((void(*)(TabSpec*,AbstractContainerMenu*,int,unsigned int))0x02E45BF0)(this, arg1, arg2, arg3);
        }
        static TabSpec *__ct(TabSpec *ptr, wchar_t const *arg2, int l10nkey, int arg4, ECreative_Inventory_Groups *arg5, int arg6, ECreative_Inventory_Groups *arg7, int arg8, ECreative_Inventory_Groups *arg9)
        {
            return ((TabSpec*(*)(TabSpec*,wchar_t const*,int,int,ECreative_Inventory_Groups*,int,ECreative_Inventory_Groups*,int,ECreative_Inventory_Groups*))0x02ECE2BC)(ptr, arg2, l10nkey, arg4, arg5, arg6, arg7, arg8, arg9);
        }
    };
    MC_CHECK_SIZE(TabSpec, 0x30);

    class ItemPickerMenu : public AbstractContainerMenu
    {
    public:
        unsigned int field_0x98;
        unsigned int field_0x9C;
        unsigned int field_0xA0;
        unsigned int field_0xA4;
        
        static ItemPickerMenu *__ct(ItemPickerMenu *ptr, mc_boost::shared_ptr<SimpleContainer> arg2, mc_boost::shared_ptr<Inventory> arg3)
        {
            return ((ItemPickerMenu*(*)(ItemPickerMenu*,mc_boost::shared_ptr<SimpleContainer>,mc_boost::shared_ptr<Inventory>))0x02E59470)(ptr, arg2, arg3);
        }
        bool stillValid(mc_boost::shared_ptr<Player> arg1)
        {
            return ((bool(*)(ItemPickerMenu*,mc_boost::shared_ptr<Player>))0x02EF16C8)(this, arg1);
        }
        bool isOverrideResultClick(int arg1, int arg2)
        {
            return ((bool(*)(ItemPickerMenu*,int,int))0x02EF16D0)(this, arg1, arg2);
        }
        bool doQuickMoveLoop()
        {
            return ((bool(*)(ItemPickerMenu*))0x02F1078C)(this);
        }
        void __dt(bool disposing = true)
        {
            ((void(*)(ItemPickerMenu*,bool))0x02F10794)(this, disposing);
        }
    };
    MC_CHECK_SIZE(ItemPickerMenu, 0xA8);

    unsigned int field_0x400;
    unsigned int field_0x404;
    unsigned int field_0x408;
    unsigned int field_0x40C;
    unsigned int field_0x410;
    unsigned int field_0x414;
    unsigned int field_0x418;
    unsigned int field_0x41C;
    unsigned int field_0x420;
    unsigned int field_0x424;
    unsigned int field_0x428;
    unsigned int field_0x42C;
    unsigned int field_0x430;
    unsigned int field_0x434;
    unsigned int field_0x438;
    unsigned int field_0x43C;
    unsigned int field_0x440;
    unsigned int field_0x444;
    unsigned int field_0x448;
    unsigned int field_0x44C;
    unsigned int field_0x450;
    unsigned int field_0x454;
    unsigned int field_0x458;
    unsigned int field_0x45C;
    unsigned int field_0x460;
    unsigned int field_0x464;
    unsigned int field_0x468;
    unsigned int field_0x46C;
    unsigned int field_0x470;
    unsigned int field_0x474;
    unsigned int field_0x478;
    unsigned int field_0x47C;
    unsigned int field_0x480;
    unsigned int field_0x484;
    unsigned int field_0x488;
    unsigned int field_0x48C;
    unsigned int field_0x490;
    unsigned int field_0x494;
    unsigned int field_0x498;
    unsigned int field_0x49C;
    unsigned int field_0x4A0;
    unsigned int field_0x4A4;
    unsigned int field_0x4A8;
    unsigned int field_0x4AC;
    unsigned int field_0x4B0;
    unsigned int field_0x4B4;
    unsigned int field_0x4B8;
    unsigned int field_0x4BC;
    unsigned int field_0x4C0;
    unsigned int field_0x4C4;
    unsigned int field_0x4C8;
    unsigned int field_0x4CC;
    unsigned int field_0x4D0;
    unsigned int field_0x4D4;
    unsigned int field_0x4D8;
    unsigned int field_0x4DC;
    unsigned int field_0x4E0;
    unsigned int field_0x4E4;
    unsigned int field_0x4E8;
    unsigned int field_0x4EC;
    unsigned int field_0x4F0;
    unsigned int field_0x4F4;
    unsigned int field_0x4F8;
    unsigned int field_0x4FC;
    unsigned int field_0x500;
    unsigned int field_0x504;
    unsigned int field_0x508;
    unsigned int field_0x50C;
    unsigned int field_0x510;
    unsigned int field_0x514;
    unsigned int field_0x518;
    unsigned int field_0x51C;
    unsigned int field_0x520;
    unsigned int field_0x524;
    unsigned int field_0x528;
    unsigned int field_0x52C;
    unsigned int field_0x530;
    unsigned int field_0x534;
    unsigned int field_0x538;
    unsigned int field_0x53C;
    unsigned int field_0x540;
    unsigned int field_0x544;
    unsigned int field_0x548;
    unsigned int field_0x54C;
    unsigned int field_0x550;
    unsigned int field_0x554;
    unsigned int field_0x558;
    unsigned int field_0x55C;
    unsigned int field_0x560;
    unsigned int field_0x564;
    unsigned int field_0x568;
    unsigned int field_0x56C;
    unsigned int field_0x570;
    unsigned int field_0x574;
    unsigned int field_0x578;
    unsigned int field_0x57C;
    unsigned int field_0x580;
    unsigned int field_0x584;
    unsigned int field_0x588;
    unsigned int field_0x58C;
    unsigned int field_0x590;
    unsigned int field_0x594;
    unsigned int field_0x598;
    unsigned int field_0x59C;
    unsigned int field_0x5A0;
    unsigned int field_0x5A4;
    unsigned int field_0x5A8;
    unsigned int field_0x5AC;
    unsigned int field_0x5B0;
    unsigned int field_0x5B4;
    unsigned int field_0x5B8;
    unsigned int field_0x5BC;
    unsigned int field_0x5C0;
    unsigned int field_0x5C4;
    unsigned int field_0x5C8;
    unsigned int field_0x5CC;
    unsigned int field_0x5D0;
    unsigned int field_0x5D4;
    unsigned int field_0x5D8;
    unsigned int field_0x5DC;
    unsigned int field_0x5E0;
    unsigned int field_0x5E4;
    unsigned int field_0x5E8;
    unsigned int field_0x5EC;
    unsigned int field_0x5F0;
    unsigned int field_0x5F4;
    unsigned int field_0x5F8;
    unsigned int field_0x5FC;
    unsigned int field_0x600;
    unsigned int field_0x604;
    unsigned int field_0x608;
    unsigned int field_0x60C;
    unsigned int field_0x610;
    unsigned int field_0x614;
    unsigned int field_0x618;
    unsigned int field_0x61C;
    unsigned int field_0x620;
    unsigned int field_0x624;
    unsigned int field_0x628;
    unsigned int field_0x62C;
    unsigned int field_0x630;
    unsigned int field_0x634;
    unsigned int field_0x638;
    unsigned int field_0x63C;
    unsigned int field_0x640;
    unsigned int field_0x644;
    unsigned int field_0x648;
    unsigned int field_0x64C;
    unsigned int field_0x650;
    unsigned int field_0x654;
    unsigned int field_0x658;
    unsigned int field_0x65C;
    unsigned int field_0x660;
    unsigned int field_0x664;
    unsigned int field_0x668;
    unsigned int field_0x66C;
    unsigned int field_0x670;
    unsigned int field_0x674;
    unsigned int field_0x678;
    unsigned int field_0x67C;
    unsigned int field_0x680;
    unsigned int field_0x684;
    unsigned int field_0x688;
    unsigned int field_0x68C;
    unsigned int field_0x690;
    unsigned int field_0x694;
    unsigned int field_0x698;
    unsigned int field_0x69C;
    unsigned int field_0x6A0;
    unsigned int field_0x6A4;
    unsigned int field_0x6A8;
    unsigned int field_0x6AC;
    unsigned int field_0x6B0;
    unsigned int field_0x6B4;
    unsigned int field_0x6B8;
    unsigned int field_0x6BC;
    unsigned int field_0x6C0;
    unsigned int field_0x6C4;
    unsigned int field_0x6C8;
    unsigned int field_0x6CC;
    unsigned int field_0x6D0;
    unsigned int field_0x6D4;
    unsigned int field_0x6D8;
    unsigned int field_0x6DC;
    unsigned int field_0x6E0;
    unsigned int field_0x6E4;
    unsigned int field_0x6E8;
    unsigned int field_0x6EC;
    unsigned int field_0x6F0;
    unsigned int field_0x6F4;
    unsigned int field_0x6F8;
    unsigned int field_0x6FC;
    unsigned int field_0x700;
    unsigned int field_0x704;
    unsigned int field_0x708;
    unsigned int field_0x70C;
    unsigned int field_0x710;
    unsigned int field_0x714;
    unsigned int field_0x718;
    unsigned int field_0x71C;
    unsigned int field_0x720;
    unsigned int field_0x724;
    unsigned int field_0x728;
    unsigned int field_0x72C;
    unsigned int field_0x730;
    unsigned int field_0x734;
    unsigned int field_0x738;
    unsigned int field_0x73C;
    unsigned int field_0x740;
    unsigned int field_0x744;
    unsigned int field_0x748;
    unsigned int field_0x74C;
    unsigned int field_0x750;
    unsigned int field_0x754;
    unsigned int field_0x758;
    unsigned int field_0x75C;
    unsigned int field_0x760;
    unsigned int field_0x764;
    unsigned int field_0x768;
    unsigned int field_0x76C;
    unsigned int field_0x770;
    unsigned int field_0x774;
    unsigned int field_0x778;
    unsigned int field_0x77C;
    unsigned int field_0x780;
    unsigned int field_0x784;
    unsigned int field_0x788;
    unsigned int field_0x78C;
    unsigned int field_0x790;
    unsigned int field_0x794;
    unsigned int field_0x798;
    unsigned int field_0x79C;
    unsigned int field_0x7A0;
    unsigned int field_0x7A4;
    unsigned int field_0x7A8;
    unsigned int field_0x7AC;
    unsigned int field_0x7B0;
    unsigned int field_0x7B4;
    unsigned int field_0x7B8;
    unsigned int field_0x7BC;
    unsigned int field_0x7C0;
    unsigned int field_0x7C4;
    unsigned int field_0x7C8;
    unsigned int field_0x7CC;
    unsigned int field_0x7D0;
    unsigned int field_0x7D4;
    unsigned int field_0x7D8;
    unsigned int field_0x7DC;
    unsigned int field_0x7E0;
    unsigned int field_0x7E4;
    unsigned int field_0x7E8;
    unsigned int field_0x7EC;
    unsigned int field_0x7F0;
    unsigned int field_0x7F4;
    unsigned int field_0x7F8;

    bool IsSectionSlotList(IUIScene_AbstractContainerMenu::ESceneSection arg1)
    {
        return ((bool(*)(UIScene_CreativeMenu*,IUIScene_AbstractContainerMenu::ESceneSection))0x02E4475C)(this, arg1);
    }
    bool CanHaveFocus(IUIScene_AbstractContainerMenu::ESceneSection arg1)
    {
        return ((bool(*)(UIScene_CreativeMenu*,IUIScene_AbstractContainerMenu::ESceneSection))0x02E44790)(this, arg1);
    }
    void getSectionColumns(IUIScene_AbstractContainerMenu::ESceneSection arg1)
    {
        ((void(*)(UIScene_CreativeMenu*,IUIScene_AbstractContainerMenu::ESceneSection))0x02E447C4)(this, arg1);
    }
    void getSectionRows(IUIScene_AbstractContainerMenu::ESceneSection arg1)
    {
        ((void(*)(UIScene_CreativeMenu*,IUIScene_AbstractContainerMenu::ESceneSection))0x02E447FC)(this, arg1);
    }
    void GetSectionAndSlotInDirection(IUIScene_AbstractContainerMenu::ESceneSection arg1, IUIScene_AbstractContainerMenu::ETapState arg2, int *arg3, int *arg4)
    {
        ((void(*)(UIScene_CreativeMenu*,IUIScene_AbstractContainerMenu::ESceneSection,IUIScene_AbstractContainerMenu::ETapState,int*,int*))0x02E44834)(this, arg1, arg2, arg3, arg4);
    }
    void GetPositionOfSection(IUIScene_AbstractContainerMenu::ESceneSection arg1, _UIVec2D *arg2)
    {
        ((void(*)(UIScene_CreativeMenu*,IUIScene_AbstractContainerMenu::ESceneSection,_UIVec2D*))0x02E44910)(this, arg1, arg2);
    }
    void GetItemScreenData(IUIScene_AbstractContainerMenu::ESceneSection arg1, int arg2, _UIVec2D *arg3, _UIVec2D *arg4)
    {
        ((void(*)(UIScene_CreativeMenu*,IUIScene_AbstractContainerMenu::ESceneSection,int,_UIVec2D*,_UIVec2D*))0x02E44BE0)(this, arg1, arg2, arg3, arg4);
    }
    void handleValidKeyPress(int arg1, int arg2, int arg3)
    {
        ((void(*)(UIScene_CreativeMenu*,int,int,int))0x02E4505C)(this, arg1, arg2, arg3);
    }
    void handleOutsideClicked(int arg1, int arg2, int arg3)
    {
        ((void(*)(UIScene_CreativeMenu*,int,int,int))0x02E453E8)(this, arg1, arg2, arg3);
    }
    void updateTabHighlightAndText(ECreativeInventoryTabs arg1)
    {
        ((void(*)(UIScene_CreativeMenu*,ECreativeInventoryTabs))0x02E45AB0)(this, arg1);
    }
    void updateScrollCurrentPage(int arg1, int arg2)
    {
        ((void(*)(UIScene_CreativeMenu*,int,int))0x02E45B84)(this, arg1, arg2);
    }
    void switchTab(ECreativeInventoryTabs arg1)
    {
        ((void(*)(UIScene_CreativeMenu*,ECreativeInventoryTabs))0x02E462B4)(this, arg1);
    }
    void ScrollBar(_UIVec2D arg1)
    {
        ((void(*)(UIScene_CreativeMenu*,_UIVec2D))0x02E4637C)(this, arg1);
    }
    void handleOtherClicked(int arg1, IUIScene_AbstractContainerMenu::ESceneSection arg2, int arg3, bool arg4)
    {
        ((void(*)(UIScene_CreativeMenu*,int,IUIScene_AbstractContainerMenu::ESceneSection,int,bool))0x02E46520)(this, arg1, arg2, arg3, arg4);
    }
    void handleAdditionalKeyPress(int arg1)
    {
        ((void(*)(UIScene_CreativeMenu*,int))0x02E465EC)(this, arg1);
    }
    void getEmptyInventorySlot(not_null_ptr<ItemInstance> arg1, int &arg2)
    {
        ((void(*)(UIScene_CreativeMenu*,not_null_ptr<ItemInstance>,int&))0x02E46860)(this, arg1, arg2);
    }
    void handleSlotListClicked(IUIScene_AbstractContainerMenu::ESceneSection arg1, int arg2, int arg3)
    {
        ((void(*)(UIScene_CreativeMenu*,IUIScene_AbstractContainerMenu::ESceneSection,int,int))0x02E46EF8)(this, arg1, arg2, arg3);
    }
    void getSectionStartOffset(IUIScene_AbstractContainerMenu::ESceneSection arg1)
    {
        ((void(*)(UIScene_CreativeMenu*,IUIScene_AbstractContainerMenu::ESceneSection))0x02E47CD4)(this, arg1);
    }
    void setSectionSelectedSlot(IUIScene_AbstractContainerMenu::ESceneSection arg1, int arg2, int arg3, bool arg4)
    {
        ((void(*)(UIScene_CreativeMenu*,IUIScene_AbstractContainerMenu::ESceneSection,int,int,bool))0x02E47D34)(this, arg1, arg2, arg3, arg4);
    }
    void overrideTooltips(IUIScene_AbstractContainerMenu::ESceneSection arg1, not_null_ptr<ItemInstance> arg2, bool arg3, bool arg4, bool arg5, int arg6, EToolTipItem &arg7, EToolTipItem &arg8, EToolTipItem &arg9, EToolTipItem &arg10, EToolTipItem &arg11, EToolTipItem &arg12, EToolTipItem &arg13)
    {
        ((void(*)(UIScene_CreativeMenu*,IUIScene_AbstractContainerMenu::ESceneSection,not_null_ptr<ItemInstance>,bool,bool,bool,int,EToolTipItem&,EToolTipItem&,EToolTipItem&,EToolTipItem&,EToolTipItem&,EToolTipItem&,EToolTipItem&))0x02E47E50)(this, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9, arg10, arg11, arg12, arg13);
    }
    void __dt(bool disposing = true)
    {
        ((void(*)(UIScene_CreativeMenu*,bool))0x02E47F38)(this, disposing);
    }
    static UIScene_CreativeMenu *__ct(UIScene_CreativeMenu *ptr, int arg2, void *arg3, UILayer *arg4)
    {
        return ((UIScene_CreativeMenu*(*)(UIScene_CreativeMenu*,int,void*,UILayer*))0x02E59C38)(ptr, arg2, arg3, arg4);
    }
    static void staticCtor()
    {
        ((void(*)())0x02ECEA10)();
    }
    void mapElementsAndNames()
    {
        ((void(*)(UIScene_CreativeMenu*))0x02EF063C)(this);
    }
    void getMoviePath()
    {
        ((void(*)(UIScene_CreativeMenu*))0x02EF0DB0)(this);
    }
    void handleReload()
    {
        ((void(*)(UIScene_CreativeMenu*))0x02EF0EE0)(this);
    }
    void getSection(IUIScene_AbstractContainerMenu::ESceneSection arg1)
    {
        ((void(*)(UIScene_CreativeMenu*,IUIScene_AbstractContainerMenu::ESceneSection))0x02EF114C)(this, arg1);
    }
    void handleInput(int arg1, int arg2, bool arg3, bool arg4, bool arg5, bool &arg6)
    {
        ((void(*)(UIScene_CreativeMenu*,int,int,bool,bool,bool,bool&))0x02EF11F8)(this, arg1, arg2, arg3, arg4, arg5, arg6);
    }
    void handleTouchInput(unsigned int arg1, int arg2, int arg3, int arg4, bool arg5, bool arg6, bool arg7)
    {
        ((void(*)(UIScene_CreativeMenu*,unsigned int,int,int,int,bool,bool,bool))0x02EF13B8)(this, arg1, arg2, arg3, arg4, arg5, arg6, arg7);
    }
    void GetMainPanel()
    {
        ((void(*)(UIScene_CreativeMenu*))0x02EF1620)(this);
    }
    void handleTouchBoxRebuild()
    {
        ((void(*)(UIScene_CreativeMenu*))0x02EF1628)(this);
    }
    void handleTimerComplete(int arg1)
    {
        ((void(*)(UIScene_CreativeMenu*,int))0x02EF1640)(this, arg1);
    }
    void handleSectionClick(IUIScene_AbstractContainerMenu::ESceneSection arg1)
    {
        ((void(*)(UIScene_CreativeMenu*,IUIScene_AbstractContainerMenu::ESceneSection))0x02F0CD34)(this, arg1);
    }
    void getSceneType()
    {
        ((void(*)(UIScene_CreativeMenu*))0x02F10784)(this);
    }
};
MC_CHECK_SIZE(UIScene_CreativeMenu, 0x7FC);

} // namespace mc
