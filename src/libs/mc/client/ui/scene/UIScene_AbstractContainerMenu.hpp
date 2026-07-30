#pragma once

#include <libs/mc/internal/std/vector.hpp>

#include "UIScene.hpp"
#include "IUIScene_AbstractContainerMenu.hpp"

namespace mc
{

class UIControl_Label;

class UIScene_AbstractContainerMenu : public IUIScene_AbstractContainerMenu, public UIScene
{
public:
    enum ESceneSection
    {
    };

    unsigned int field_0x170;
    unsigned int field_0x174;
    unsigned int field_0x178;
    unsigned int field_0x17C;
    unsigned int field_0x180;
    unsigned int field_0x184;
    unsigned int field_0x188;
    unsigned int field_0x18C;
    unsigned int field_0x190;
    unsigned int field_0x194;
    unsigned int field_0x198;
    unsigned int field_0x19C;
    unsigned int field_0x1A0;
    unsigned int field_0x1A4;
    unsigned int field_0x1A8;
    unsigned int field_0x1AC;
    unsigned int field_0x1B0;
    unsigned int field_0x1B4;
    unsigned int field_0x1B8;
    unsigned int field_0x1BC;
    unsigned int field_0x1C0;
    unsigned int field_0x1C4;
    unsigned int field_0x1C8;
    unsigned int field_0x1CC;
    unsigned int field_0x1D0;
    unsigned int field_0x1D4;
    unsigned int field_0x1D8;
    unsigned int field_0x1DC;
    unsigned int field_0x1E0;
    unsigned int field_0x1E4;
    unsigned int field_0x1E8;
    unsigned int field_0x1EC;
    unsigned int field_0x1F0;
    unsigned int field_0x1F4;
    unsigned int field_0x1F8;
    unsigned int field_0x1FC;
    unsigned int field_0x200;
    unsigned int field_0x204;
    unsigned int field_0x208;
    unsigned int field_0x20C;
    unsigned int field_0x210;
    unsigned int field_0x214;
    unsigned int field_0x218;
    unsigned int field_0x21C;
    unsigned int field_0x220;
    unsigned int field_0x224;
    unsigned int field_0x228;
    unsigned int field_0x22C;
    unsigned int field_0x230;
    unsigned int field_0x234;
    unsigned int field_0x238;
    unsigned int field_0x23C;
    unsigned int field_0x240;
    UIControl_Label *field_0x244;
    unsigned int field_0x248;
    unsigned int field_0x24C;
    unsigned int field_0x250;
    unsigned int field_0x254;
    unsigned int field_0x258;
    unsigned int field_0x25C;
    unsigned int field_0x260;
    unsigned int field_0x264;
    unsigned int field_0x268;
    unsigned int field_0x26C;
    unsigned int field_0x270;
    unsigned int field_0x274;
    unsigned int field_0x278;
    unsigned int field_0x27C;
    unsigned int field_0x280;
    unsigned int field_0x284;
    unsigned int field_0x288;
    unsigned int field_0x28C;
    unsigned int field_0x290;
    unsigned int field_0x294;
    unsigned int field_0x298;
    unsigned int field_0x29C;
    unsigned int field_0x2A0;
    UIControl_Label *field_0x2A4;
    unsigned int field_0x2A8;
    unsigned int field_0x2AC;
    unsigned int field_0x2B0;
    unsigned int field_0x2B4;
    unsigned int field_0x2B8;
    unsigned int field_0x2BC;
    unsigned int field_0x2C0;
    unsigned int field_0x2C4;
    unsigned int field_0x2C8;
    unsigned int field_0x2CC;
    unsigned int field_0x2D0;
    unsigned int field_0x2D4;
    unsigned int field_0x2D8;
    unsigned int field_0x2DC;
    unsigned int field_0x2E0;
    unsigned int field_0x2E4;
    unsigned int field_0x2E8;
    unsigned int field_0x2EC;
    unsigned int field_0x2F0;
    unsigned int field_0x2F4;
    unsigned int field_0x2F8;
    unsigned int field_0x2FC;
    unsigned int field_0x300;
    unsigned int field_0x304;
    unsigned int field_0x308;
    unsigned int field_0x30C;
    unsigned int field_0x310;
    unsigned int field_0x314;
    unsigned int field_0x318;
    unsigned int field_0x31C;
    unsigned int field_0x320;
    unsigned int field_0x324;
    unsigned int field_0x328;
    unsigned int field_0x32C;
    unsigned int field_0x330;
    unsigned int field_0x334;
    unsigned int field_0x338;
    unsigned int field_0x33C;
    unsigned int field_0x340;
    unsigned int field_0x344;
    unsigned int field_0x348;
    unsigned int field_0x34C;
    unsigned int field_0x350;
    unsigned int field_0x354;
    unsigned int field_0x358;
    unsigned int field_0x35C;
    unsigned int field_0x360;
    unsigned int field_0x364;
    unsigned int field_0x368;
    unsigned int field_0x36C;
    unsigned int field_0x370;
    unsigned int field_0x374;
    unsigned int field_0x378;
    unsigned int field_0x37C;
    unsigned int field_0x380;
    unsigned int field_0x384;
    unsigned int field_0x388;
    unsigned int field_0x38C;
    unsigned int field_0x390;
    unsigned int field_0x394;
    unsigned int field_0x398;
    unsigned int field_0x39C;
    unsigned int field_0x3A0;
    unsigned int field_0x3A4;
    unsigned int field_0x3A8;
    unsigned int field_0x3AC;
    unsigned int field_0x3B0;
    unsigned int field_0x3B4;
    unsigned int field_0x3B8;
    unsigned int field_0x3BC;
    unsigned int field_0x3C0;
    unsigned int field_0x3C4;
    unsigned int field_0x3C8;
    unsigned int field_0x3CC;
    unsigned int field_0x3D0;
    unsigned int field_0x3D4;
    unsigned int field_0x3D8;
    unsigned int field_0x3DC;
    unsigned int field_0x3E0;
    unsigned int field_0x3E4;
    unsigned int field_0x3E8;
    unsigned int field_0x3EC;
    unsigned int field_0x3F0;
    unsigned int field_0x3F4;
    unsigned int field_0x3F8;
    unsigned int field_0x3FC;

    void PlatformInitialize(bool arg1, int arg2, int arg3)
    {
        ((void(*)(UIScene_AbstractContainerMenu*,bool,int,int))0x02E2F448)(this, arg1, arg2, arg3);
    }
    void InitDataAssociations(int arg1, AbstractContainerMenu *arg2, int arg3)
    {
        ((void(*)(UIScene_AbstractContainerMenu*,int,AbstractContainerMenu*,int))0x02E2F8B4)(this, arg1, arg2, arg3);
    }
    void setSectionFocus(ESceneSection arg1, int arg2)
    {
        ((void(*)(UIScene_AbstractContainerMenu*,ESceneSection,int))0x02E2F8E0)(this, arg1, arg2);
    }
    void setFocusToPointer(int arg1)
    {
        ((void(*)(UIScene_AbstractContainerMenu*,int))0x02E2F9A8)(this, arg1);
    }
    void SetPointerText(mstd::vector<HtmlString> *arg1, bool arg2)
    {
        ((void(*)(UIScene_AbstractContainerMenu*,mstd::vector<HtmlString>*,bool))0x02E2FA28)(this, arg1, arg2);
    }
    void getSlotItem(ESceneSection arg1, int arg2)
    {
        ((void(*)(UIScene_AbstractContainerMenu*,ESceneSection,int))0x02E2FAF4)(this, arg1, arg2);
    }
    void getSlot(ESceneSection arg1, int arg2)
    {
        ((void(*)(UIScene_AbstractContainerMenu*,ESceneSection,int))0x02E2FC58)(this, arg1, arg2);
    }
    bool isSlotEmpty(ESceneSection arg1, int arg2)
    {
        return ((bool(*)(UIScene_AbstractContainerMenu*,ESceneSection,int))0x02E2FCD4)(this, arg1, arg2);
    }
    void adjustPointerForSafeZone()
    {
        ((void(*)(UIScene_AbstractContainerMenu*))0x02E2FD90)(this);
    }
    void __dt(bool disposing = true)
    {
        ((void(*)(UIScene_AbstractContainerMenu*,bool))0x02E302A8)(this, disposing);
    }
    static UIScene_AbstractContainerMenu *__ct(UIScene_AbstractContainerMenu *ptr, int arg2, UILayer *arg3)
    {
        return ((UIScene_AbstractContainerMenu*(*)(UIScene_AbstractContainerMenu*,int,UILayer*))0x02E57EB0)(ptr, arg2, arg3);
    }
    void mapElementsAndNames()
    {
        ((void(*)(UIScene_AbstractContainerMenu*))0x02E8F45C)(this);
    }
    void handleDestroy()
    {
        ((void(*)(UIScene_AbstractContainerMenu*))0x02E8F8F4)(this);
    }
    void tick()
    {
        ((void(*)(UIScene_AbstractContainerMenu*))0x02E8FBA8)(this);
    }
    void render(int arg1, int arg2, MC_UNDEFINED_TYPE(ESceneSection) arg3)
    {
        ((void(*)(UIScene_AbstractContainerMenu*,int,int,MC_UNDEFINED_TYPE(ESceneSection)))0x02E8FD20)(this, arg1, arg2, arg3);
    }
    void customDraw(char const *arg1, fuiRect *arg2)
    {
        ((void(*)(UIScene_AbstractContainerMenu*,char const*,fuiRect*))0x02E90090)(this, arg1, arg2);
    }
    void handleInput(int arg1, int arg2, bool arg3, bool arg4, bool arg5, bool &arg6)
    {
        ((void(*)(UIScene_AbstractContainerMenu*,int,int,bool,bool,bool,bool&))0x02E90EEC)(this, arg1, arg2, arg3, arg4, arg5, arg6);
    }
    void doesSectionTreeHaveFocus(ESceneSection arg1)
    {
        ((void(*)(UIScene_AbstractContainerMenu*,ESceneSection))0x02F0C698)(this, arg1);
    }
    void getPad()
    {
        ((void(*)(UIScene_AbstractContainerMenu*))0x02F0C804)(this);
    }
    void getSection(ESceneSection arg1)
    {
        ((void(*)(UIScene_AbstractContainerMenu*,ESceneSection))0x02F0E83C)(this, arg1);
    }
    int GetBaseSlotCount()
    {
        return ((int(*)(UIScene_AbstractContainerMenu*))0x02F0E844)(this);
    }
    void updateTooltips()
    {
        ((void(*)(UIScene_AbstractContainerMenu*))0x02F0E84C)(this);
    }
};
MC_CHECK_SIZE(UIScene_AbstractContainerMenu, 0x400);

} // namespace mc
