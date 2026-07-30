#pragma once

#include <libs/mc/internal/std/string.hpp>
#include <libs/mc/internal/ghs/VTable.hpp>
#include "FJ_Event.hpp"

namespace mstd { template <typename T> class vector; }

namespace mc
{

class FJ_EventListener;
class fuiRect;
class fuiRenderNode;
class UIScene;

class FJ_FuiNode
{
public:
    fuiRenderNode *renderNode;
    int tabIndex;
    mstd::vector<FJ_EventListener> *eventListeners;
    unsigned int field_0xC;
    unsigned int field_0x10;
    unsigned int field_0x14;
    unsigned int field_0x18;
    mc_ghs::VTable *vtable;

    static FJ_FuiNode *__ct(FJ_FuiNode *ptr, fuiRenderNode *arg2)
    {
        return ((FJ_FuiNode*(*)(FJ_FuiNode*,fuiRenderNode*))0x02AFB13C)(ptr, arg2);
    }
    static void Create(fuiRenderNode *arg1)
    {
        ((void(*)(fuiRenderNode*))0x02AFB1CC)(arg1);
    }
    void getStage()
    {
        ((void(*)(FJ_FuiNode*))0x02AFB1FC)(this);
    }
    void __dt(bool disposing = true)
    {
        ((void(*)(FJ_FuiNode*,bool))0x02AFB230)(this, disposing);
    }
    void ASConstructor()
    {
        ((void(*)(FJ_FuiNode*))0x02AFB300)(this);
    }
    float getX()
    {
        return ((float(*)(FJ_FuiNode*))0x02AFB304)(this);
    }
    float getY()
    {
        return ((float(*)(FJ_FuiNode*))0x02AFB318)(this);
    }
    float getWidth()
    {
        return ((float(*)(FJ_FuiNode*))0x02AFB32C)(this);
    }
    float getHeight()
    {
        return ((float(*)(FJ_FuiNode*))0x02AFB340)(this);
    }
    void setScaleX(float arg1)
    {
        ((void(*)(FJ_FuiNode*,float))0x02AFB354)(this, arg1);
    }
    void setScaleY(float arg1)
    {
        ((void(*)(FJ_FuiNode*,float))0x02AFB368)(this, arg1);
    }
    float getScaleX()
    {
        return ((float(*)(FJ_FuiNode*))0x02AFB37C)(this);
    }
    float getScaleY()
    {
        return ((float(*)(FJ_FuiNode*))0x02AFB390)(this);
    }
    const wchar_t *getName()
    {
        return ((const wchar_t*(*)(FJ_FuiNode*))0x02AFB3A4)(this);
    }
    void getRect(FJ_FuiNode *arg1)
    {
        ((void(*)(FJ_FuiNode*,FJ_FuiNode*))0x02AFB3B0)(this, arg1);
    }
    void getTabIndex()
    {
        ((void(*)(FJ_FuiNode*))0x02AFB3D8)(this);
    }
    void setScrollRect(fuiRect &arg1)
    {
        ((void(*)(FJ_FuiNode*,fuiRect&))0x02AFB3E0)(this, arg1);
    }
    void getNumChildren()
    {
        ((void(*)(FJ_FuiNode*))0x02AFB408)(this);
    }
    void getChildByName(mstd::string const &arg1)
    {
        ((void(*)(FJ_FuiNode*,mstd::string const&))0x02AFB444)(this, arg1);
    }
    void getRenderNodeChildByName(mstd::string const &arg1)
    {
        ((void(*)(FJ_FuiNode*,mstd::string const&))0x02AFB4C8)(this, arg1);
    }
    void getRenderNodeChildAt(int arg1)
    {
        ((void(*)(FJ_FuiNode*,int))0x02AFB53C)(this, arg1);
    }
    void getRenderNodeParent()
    {
        ((void(*)(FJ_FuiNode*))0x02AFB564)(this);
    }
    void getChildAt(int arg1)
    {
        ((void(*)(FJ_FuiNode*,int))0x02AFB570)(this, arg1);
    }
    void getParent()
    {
        ((void(*)(FJ_FuiNode*))0x02AFB59C)(this);
    }
    void removeChild(FJ_FuiNode *arg1, bool arg2)
    {
        ((void(*)(FJ_FuiNode*,FJ_FuiNode*,bool))0x02AFB5B4)(this, arg1, arg2);
    }
    void removeChild(fuiRenderNode *arg1, bool arg2)
    {
        ((void(*)(FJ_FuiNode*,fuiRenderNode*,bool))0x02AFB614)(this, arg1, arg2);
    }
    void removeChildAt(int arg1, bool arg2)
    {
        ((void(*)(FJ_FuiNode*,int,bool))0x02AFB674)(this, arg1, arg2);
    }
    void addMask(FJ_FuiNode *arg1)
    {
        ((void(*)(FJ_FuiNode*,FJ_FuiNode*))0x02AFB6D4)(this, arg1);
    }
    void addChild(FJ_FuiNode *arg1)
    {
        ((void(*)(FJ_FuiNode*,FJ_FuiNode*))0x02AFB724)(this, arg1);
    }
    void addChildAt(FJ_FuiNode *arg1, int arg2)
    {
        ((void(*)(FJ_FuiNode*,FJ_FuiNode*,int))0x02AFB774)(this, arg1, arg2);
    }
    void addChild(fuiRenderNode *arg1)
    {
        ((void(*)(FJ_FuiNode*,fuiRenderNode*))0x02AFB7D4)(this, arg1);
    }
    void addChildAt(fuiRenderNode *arg1, int arg2)
    {
        ((void(*)(FJ_FuiNode*,fuiRenderNode*,int))0x02AFB824)(this, arg1, arg2);
    }
    void getChildIndex(FJ_FuiNode *arg1)
    {
        ((void(*)(FJ_FuiNode*,FJ_FuiNode*))0x02AFB884)(this, arg1);
    }
    void asMovieClip()
    {
        ((void(*)(FJ_FuiNode*))0x02AFB8D4)(this);
    }
    static void asMovieClip(FJ_FuiNode *arg1)
    {
        ((void(*)(FJ_FuiNode*))0x02AFB8EC)(arg1);
    }
    void asFJ_Label()
    {
        ((void(*)(FJ_FuiNode*))0x02AFB920)(this);
    }
    void asFJ_Base()
    {
        ((void(*)(FJ_FuiNode*))0x02AFB96C)(this);
    }
    bool isFJ_Base()
    {
        return ((bool(*)(FJ_FuiNode*))0x02AFB9B8)(this);
    }
    void asFJ_Button()
    {
        ((void(*)(FJ_FuiNode*))0x02AFB9EC)(this);
    }
    bool isFJ_Button()
    {
        return ((bool(*)(FJ_FuiNode*))0x02AFBA38)(this);
    }
    void asFJ_MenuButton()
    {
        ((void(*)(FJ_FuiNode*))0x02AFBA6C)(this);
    }
    bool isFJ_Label()
    {
        return ((bool(*)(FJ_FuiNode*))0x02AFBAB8)(this);
    }
    void asFJ_LabelOutline()
    {
        ((void(*)(FJ_FuiNode*))0x02AFBAEC)(this);
    }
    bool isFJ_LabelOutline()
    {
        return ((bool(*)(FJ_FuiNode*))0x02AFBB38)(this);
    }
    void asFJ_Label_HUD_Splash()
    {
        ((void(*)(FJ_FuiNode*))0x02AFBB6C)(this);
    }
    bool isFJ_Label_HUD_Splash()
    {
        return ((bool(*)(FJ_FuiNode*))0x02AFBBB8)(this);
    }
    void asFJ_Label_HUD_SplashBig()
    {
        ((void(*)(FJ_FuiNode*))0x02AFBBEC)(this);
    }
    bool isFJ_Label_HUD_SplashBig()
    {
        return ((bool(*)(FJ_FuiNode*))0x02AFBC38)(this);
    }
    void asFJ_Label_HUD_SplashVita()
    {
        ((void(*)(FJ_FuiNode*))0x02AFBC6C)(this);
    }
    void asFJ_Label_Blink()
    {
        ((void(*)(FJ_FuiNode*))0x02AFBCB8)(this);
    }
    bool isFJ_Label_Blink()
    {
        return ((bool(*)(FJ_FuiNode*))0x02AFBD04)(this);
    }
    void asFJ_List()
    {
        ((void(*)(FJ_FuiNode*))0x02AFBD38)(this);
    }
    bool isFJ_List()
    {
        return ((bool(*)(FJ_FuiNode*))0x02AFBD84)(this);
    }
    void asFJ_List2D()
    {
        ((void(*)(FJ_FuiNode*))0x02AFBDB8)(this);
    }
    bool isFJ_List2D()
    {
        return ((bool(*)(FJ_FuiNode*))0x02AFBE04)(this);
    }
    void asFJ_List_MenuButton()
    {
        ((void(*)(FJ_FuiNode*))0x02AFBE38)(this);
    }
    void asFJ_ListButton()
    {
        ((void(*)(FJ_FuiNode*))0x02AFBE84)(this);
    }
    bool isFJ_ListButton()
    {
        return ((bool(*)(FJ_FuiNode*))0x02AFBED0)(this);
    }
    void asFJ_ListButtonController()
    {
        ((void(*)(FJ_FuiNode*))0x02AFBF04)(this);
    }
    bool isFJ_ListButtonController()
    {
        return ((bool(*)(FJ_FuiNode*))0x02AFBF50)(this);
    }
    void asFJ_List_ListButton()
    {
        ((void(*)(FJ_FuiNode*))0x02AFBF84)(this);
    }
    bool isFJ_List_ListButton()
    {
        return ((bool(*)(FJ_FuiNode*))0x02AFBFD0)(this);
    }
    void asFJ_List_ListButtonPlayerList()
    {
        ((void(*)(FJ_FuiNode*))0x02AFC004)(this);
    }
    void asFJ_List_ListButtonScoreBoard()
    {
        ((void(*)(FJ_FuiNode*))0x02AFC050)(this);
    }
    void asFJ_HtmlText()
    {
        ((void(*)(FJ_FuiNode*))0x02AFC09C)(this);
    }
    bool isFJ_HtmlText()
    {
        return ((bool(*)(FJ_FuiNode*))0x02AFC0E8)(this);
    }
    void asFJ_DynamicHtmlText()
    {
        ((void(*)(FJ_FuiNode*))0x02AFC11C)(this);
    }
    bool isFJ_DynamicHtmlText()
    {
        return ((bool(*)(FJ_FuiNode*))0x02AFC168)(this);
    }
    void asFJ_HtmlText_WithPanel()
    {
        ((void(*)(FJ_FuiNode*))0x02AFC19C)(this);
    }
    bool isFJ_HtmlText_WithPanel()
    {
        return ((bool(*)(FJ_FuiNode*))0x02AFC1E8)(this);
    }
    void asFJ_Slider()
    {
        ((void(*)(FJ_FuiNode*))0x02AFC21C)(this);
    }
    bool isFJ_Slider()
    {
        return ((bool(*)(FJ_FuiNode*))0x02AFC268)(this);
    }
    void asFJ_CheckBox()
    {
        ((void(*)(FJ_FuiNode*))0x02AFC29C)(this);
    }
    bool isFJ_CheckBox()
    {
        return ((bool(*)(FJ_FuiNode*))0x02AFC2E8)(this);
    }
    void asFJ_TextInput()
    {
        ((void(*)(FJ_FuiNode*))0x02AFC31C)(this);
    }
    bool isFJ_TextInput()
    {
        return ((bool(*)(FJ_FuiNode*))0x02AFC368)(this);
    }
    void asFJ_HorseJumpBar()
    {
        ((void(*)(FJ_FuiNode*))0x02AFC39C)(this);
    }
    void asFJ_ExperienceBar()
    {
        ((void(*)(FJ_FuiNode*))0x02AFC3E8)(this);
    }
    void asFJ_Cursor()
    {
        ((void(*)(FJ_FuiNode*))0x02AFC434)(this);
    }
    bool isFJ_Cursor()
    {
        return ((bool(*)(FJ_FuiNode*))0x02AFC480)(this);
    }
    void asFJ_SlotList()
    {
        ((void(*)(FJ_FuiNode*))0x02AFC4B4)(this);
    }
    void asFJ_ScrollArrow()
    {
        ((void(*)(FJ_FuiNode*))0x02AFC500)(this);
    }
    void asFJ_MobEffect()
    {
        ((void(*)(FJ_FuiNode*))0x02AFC54C)(this);
    }
    void asFJ_ProgressBar()
    {
        ((void(*)(FJ_FuiNode*))0x02AFC598)(this);
    }
    void asFJ_BitmapIcon()
    {
        ((void(*)(FJ_FuiNode*))0x02AFC5E4)(this);
    }
    void asFJ_IconSlot()
    {
        ((void(*)(FJ_FuiNode*))0x02AFC630)(this);
    }
    void asFJ_Label_Book()
    {
        ((void(*)(FJ_FuiNode*))0x02AFC67C)(this);
    }
    bool isFJ_Label_Book()
    {
        return ((bool(*)(FJ_FuiNode*))0x02AFC6C8)(this);
    }
    void asFJ_List_MultiList()
    {
        ((void(*)(FJ_FuiNode*))0x02AFC6FC)(this);
    }
    void asFJ_Document()
    {
        ((void(*)(FJ_FuiNode*))0x02AFC748)(this);
    }
    bool isFJ_Document()
    {
        return ((bool(*)(FJ_FuiNode*))0x02AFC794)(this);
    }
    void asFJ_HtmlTextPanel()
    {
        ((void(*)(FJ_FuiNode*))0x02AFC7C8)(this);
    }
    bool isFJ_HtmlTextPanel()
    {
        return ((bool(*)(FJ_FuiNode*))0x02AFC814)(this);
    }
    void asFJ_HtmlTextPanelLarge()
    {
        ((void(*)(FJ_FuiNode*))0x02AFC848)(this);
    }
    bool isFJ_HtmlTextPanelLarge()
    {
        return ((bool(*)(FJ_FuiNode*))0x02AFC894)(this);
    }
    void asFJ_ListButtonAchievement()
    {
        ((void(*)(FJ_FuiNode*))0x02AFC8C8)(this);
    }
    bool isFJ_ListButtonAchievement()
    {
        return ((bool(*)(FJ_FuiNode*))0x02AFC914)(this);
    }
    void asFJ_SignInput()
    {
        ((void(*)(FJ_FuiNode*))0x02AFC948)(this);
    }
    bool isFJ_SignInput()
    {
        return ((bool(*)(FJ_FuiNode*))0x02AFC994)(this);
    }
    void asFJ_LeaderboardList()
    {
        ((void(*)(FJ_FuiNode*))0x02AFC9C8)(this);
    }
    bool isFJ_LeaderboardList()
    {
        return ((bool(*)(FJ_FuiNode*))0x02AFCA14)(this);
    }
    void asFJ_Hud()
    {
        ((void(*)(FJ_FuiNode*))0x02AFCA48)(this);
    }
    bool isFJ_Hud()
    {
        return ((bool(*)(FJ_FuiNode*))0x02AFCA94)(this);
    }
    void gotoAndPlay(int arg1)
    {
        ((void(*)(FJ_FuiNode*,int))0x02AFCAC8)(this, arg1);
    }
    void gotoAndPlay(mstd::string const &arg1)
    {
        ((void(*)(FJ_FuiNode*,mstd::string const&))0x02AFCB28)(this, arg1);
    }
    void gotoAndStop(int arg1)
    {
        ((void(*)(FJ_FuiNode*,int))0x02AFCBCC)(this, arg1);
    }
    void gotoAndStop(mstd::string const &arg1)
    {
        ((void(*)(FJ_FuiNode*,mstd::string const&))0x02AFCC2C)(this, arg1);
    }
    void currentLabel()
    {
        ((void(*)(FJ_FuiNode*))0x02AFCCD0)(this);
    }
    void currentFrame()
    {
        ((void(*)(FJ_FuiNode*))0x02AFCD84)(this);
    }
    void setX(float arg1)
    {
        ((void(*)(FJ_FuiNode*,float))0x02AFCDAC)(this, arg1);
    }
    void decX(float arg1)
    {
        ((void(*)(FJ_FuiNode*,float))0x02AFCDC0)(this, arg1);
    }
    void incX(float arg1)
    {
        ((void(*)(FJ_FuiNode*,float))0x02AFCE34)(this, arg1);
    }
    void setY(float arg1)
    {
        ((void(*)(FJ_FuiNode*,float))0x02AFCEA8)(this, arg1);
    }
    void decY(float arg1)
    {
        ((void(*)(FJ_FuiNode*,float))0x02AFCEBC)(this, arg1);
    }
    void incY(float arg1)
    {
        ((void(*)(FJ_FuiNode*,float))0x02AFCF30)(this, arg1);
    }
    void setHeight(float arg1)
    {
        ((void(*)(FJ_FuiNode*,float))0x02AFCFA4)(this, arg1);
    }
    void decHeight(float arg1)
    {
        ((void(*)(FJ_FuiNode*,float))0x02AFCFB8)(this, arg1);
    }
    void incHeight(float arg1)
    {
        ((void(*)(FJ_FuiNode*,float))0x02AFD02C)(this, arg1);
    }
    void setWidth(float arg1)
    {
        ((void(*)(FJ_FuiNode*,float))0x02AFD0A0)(this, arg1);
    }
    void incWidth(float arg1)
    {
        ((void(*)(FJ_FuiNode*,float))0x02AFD0B4)(this, arg1);
    }
    void setTabIndex(int arg1)
    {
        ((void(*)(FJ_FuiNode*,int))0x02AFD120)(this, arg1);
    }
    void setVisible(bool arg1)
    {
        ((void(*)(FJ_FuiNode*,bool))0x02AFD128)(this, arg1);
    }
    bool isVisible()
    {
        return ((bool(*)(FJ_FuiNode*))0x02AFD13C)(this);
    }
    void getAlpha()
    {
        ((void(*)(FJ_FuiNode*))0x02AFD150)(this);
    }
    void setAlpha(float arg1)
    {
        ((void(*)(FJ_FuiNode*,float))0x02AFD164)(this, arg1);
    }
    void incAlpha(float arg1)
    {
        ((void(*)(FJ_FuiNode*,float))0x02AFD178)(this, arg1);
    }
    void addEventListener(eFJEventType arg1, FJ_FuiNode *arg2, void *(*arg3)(FJ_FuiNode *, FJ_Event *), bool arg4)
    {
        ((void(*)(FJ_FuiNode*, eFJEventType, FJ_FuiNode*, void *(*)(FJ_FuiNode*, FJ_Event*), bool))0x02AFD1E4)(this, arg1, arg2, arg3, arg4);
    }
    void removeEventListener(eFJEventType arg1, FJ_FuiNode *arg2, void *(*arg3)(FJ_FuiNode *, FJ_Event *))
    {
        ((void(*)(FJ_FuiNode*, eFJEventType, FJ_FuiNode*, void *(*)(FJ_FuiNode*, FJ_Event*)))0x02AFD304)(this, arg1, arg2, arg3);
    }
    void eventListen(FJ_Event *arg1, bool arg2)
    {
        ((void(*)(FJ_FuiNode*,FJ_Event*,bool))0x02AFDB44)(this, arg1, arg2);
    }
    void dispatchEvent(FJ_Event *arg1)
    {
        ((void(*)(FJ_FuiNode*,FJ_Event*))0x02AFDC34)(this, arg1);
    }
    void getRoot()
    {
        ((void(*)(FJ_FuiNode*))0x02AFDDCC)(this);
    }
    void getType()
    {
        ((void(*)(FJ_FuiNode*))0x02AFDE00)(this);
    }
    void setCallbackScene(UIScene *arg1)
    {
        ((void(*)(FJ_FuiNode*,UIScene*))0x02AFDE08)(this, arg1);
    }
};
MC_CHECK_SIZE(FJ_FuiNode, 0x20);

} // namespace mc
