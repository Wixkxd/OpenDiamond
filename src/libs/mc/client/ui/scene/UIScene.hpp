#pragma once

#include <libs/mc/rendering/C4JRender.hpp>
#include <libs/mc/internal/std/string.hpp>

namespace mc
{

template <typename T> class not_null_ptr;
class fuiRect;
class ItemInstance;
class UIControl_Base;
class UILayer;

class UIScene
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
    unsigned int field_0x78;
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
    unsigned int field_0xA4;
    unsigned int field_0xA8;
    unsigned int field_0xAC;
    unsigned int field_0xB0;
    unsigned int field_0xB4;
    unsigned int field_0xB8;
    unsigned int field_0xBC;
    unsigned int field_0xC0;
    mc_ghs::VTable *vtable;

    void handleTimerComplete(int arg1)
    {
        ((void(*)(UIScene*,int))0x02E251C8)(this, arg1);
    }
    void stealsFocus()
    {
        ((void(*)(UIScene*))0x02E251CC)(this);
    }
    bool hasFocus(int arg1)
    {
        return ((bool(*)(UIScene*,int))0x02E251D4)(this, arg1);
    }
    void updateComponents()
    {
        ((void(*)(UIScene*))0x02E251FC)(this);
    }
    void handleLoseFocus()
    {
        ((void(*)(UIScene*))0x02E25200)(this);
    }
    void hidesLowerScenes()
    {
        ((void(*)(UIScene*))0x02E25204)(this);
    }
    void blocksInput()
    {
        ((void(*)(UIScene*))0x02E2520C)(this);
    }
    void handleInput(int arg1, int arg2, bool arg3, bool arg4, bool arg5, bool &arg6)
    {
        ((void(*)(UIScene*,int,int,bool,bool,bool,bool&))0x02E25214)(this, arg1, arg2, arg3, arg4, arg5, arg6);
    }
    void handleDestroy()
    {
        ((void(*)(UIScene*))0x02E25218)(this);
    }
    void handlePreUnloadForReload()
    {
        ((void(*)(UIScene*))0x02E2521C)(this);
    }
    void handlePreReload()
    {
        ((void(*)(UIScene*))0x02E25220)(this);
    }
    void handleReload()
    {
        ((void(*)(UIScene*))0x02E25224)(this);
    }
    void handlePress(int arg1, int arg2)
    {
        ((void(*)(UIScene*,int,int))0x02E25228)(this, arg1, arg2);
    }
    void handleFocusChange(int arg1, int arg2)
    {
        ((void(*)(UIScene*,int,int))0x02E2522C)(this, arg1, arg2);
    }
    void handleInitFocus(int arg1, int arg2)
    {
        ((void(*)(UIScene*,int,int))0x02E25230)(this, arg1, arg2);
    }
    void handleCheckboxElementToggled(int arg1, int arg2, bool arg3)
    {
        ((void(*)(UIScene*,int,int,bool))0x02E25234)(this, arg1, arg2, arg3);
    }
    void handleSliderMove(int arg1, int arg2)
    {
        ((void(*)(UIScene*,int,int))0x02E25238)(this, arg1, arg2);
    }
    void handleSliderElementMove(int arg1, int arg2, int arg3)
    {
        ((void(*)(UIScene*,int,int,int))0x02E2523C)(this, arg1, arg2, arg3);
    }
    void handleAnimationEnd()
    {
        ((void(*)(UIScene*))0x02E25240)(this);
    }
    void handleSelectionChanged(int arg1)
    {
        ((void(*)(UIScene*,int))0x02E25244)(this, arg1);
    }
    void handleRequestMoreData(int arg1, bool arg2)
    {
        ((void(*)(UIScene*,int,bool))0x02E25248)(this, arg1, arg2);
    }
    void handleTouchBoxRebuild()
    {
        ((void(*)(UIScene*))0x02E2524C)(this);
    }
    void HandleDLCMountingComplete()
    {
        ((void(*)(UIScene*))0x02E25250)(this);
    }
    void HandleDLCInstalled()
    {
        ((void(*)(UIScene*))0x02E25254)(this);
    }
    void HandleDLCLicenseChange()
    {
        ((void(*)(UIScene*))0x02E25258)(this);
    }
    void HandleTMSBanFileRetrieved()
    {
        ((void(*)(UIScene*))0x02E2525C)(this);
    }
    void HandleSaveDeviceRemoved(int arg1)
    {
        ((void(*)(UIScene*,int))0x02E25260)(this, arg1);
    }
    void handleUnlockFullVersion()
    {
        ((void(*)(UIScene*))0x02E25264)(this);
    }
    void handleTouchInput(unsigned int arg1, int arg2, int arg3, int arg4, bool arg5, bool arg6, bool arg7)
    {
        ((void(*)(UIScene*,unsigned int,int,int,int,bool,bool,bool))0x02E25268)(this, arg1, arg2, arg3, arg4, arg5, arg6, arg7);
    }
    void __dt(bool disposing = true)
    {
        ((void(*)(UIScene*,bool))0x02E30050)(this, disposing);
    }
    void mapElementsAndNames()
    {
        ((void(*)(UIScene*))0x02E348FC)(this);
    }
    void tickTimers()
    {
        ((void(*)(UIScene*))0x02E363C0)(this);
    }
    void tick()
    {
        ((void(*)(UIScene*))0x02E36514)(this);
    }
    void navigateBack()
    {
        ((void(*)(UIScene*))0x02E365B4)(this);
    }
    bool hasRegisteredSubstitutionTexture(const mstd::wstring &arg1)
    {
        return ((bool(*)(UIScene*,const mstd::wstring&))0x02E37280)(this, arg1);
    }
    void unregisterSubstitutionTexture(const mstd::wstring &arg1, bool arg2)
    {
        ((void(*)(UIScene*,const mstd::wstring&,bool))0x02E37678)(this, arg1, arg2);
    }
    void registerSubstitutionTexture(const mstd::wstring &arg1, unsigned char *arg2, unsigned int arg3, bool arg4)
    {
        ((void(*)(UIScene*,const mstd::wstring&,unsigned char*,unsigned int,bool))0x02E38144)(this, arg1, arg2, arg3, arg4);
    }
    static UIScene *__ct(UIScene *ptr, int arg2, UILayer *arg3)
    {
        return ((UIScene*(*)(UIScene*,int,UILayer*))0x02E39FD8)(ptr, arg2, arg3);
    }
    static void customDrawFui(void *arg1, char const *arg2, fuiRect *arg3)
    {
        ((void(*)(void*,char const*,fuiRect*))0x02E3A498)(arg1, arg2, arg3);
    }
    void loadMovie()
    {
        ((void(*)(UIScene*))0x02E3A4A8)(this);
    }
    void initialiseMovie()
    {
        ((void(*)(UIScene*))0x02E3A79C)(this);
    }
    void addTimer(int arg1, int arg2)
    {
        ((void(*)(UIScene*,int,int))0x02E3B530)(this, arg1, arg2);
    }
    void handleGainFocus(bool arg1)
    {
        ((void(*)(UIScene*,bool))0x02E3C8A0)(this, arg1);
    }
    void killTimer(int arg1)
    {
        ((void(*)(UIScene*,int))0x02E3CA9C)(this, arg1);
    }
    void convertGameActionToFuiKeycode(int arg1)
    {
        ((void(*)(UIScene*,int))0x02E3CB50)(this, arg1);
    }
    void sendInputToMovie(int arg1, bool arg2, bool arg3, bool arg4)
    {
        ((void(*)(UIScene*,int,bool,bool,bool))0x02E3CBD0)(this, arg1, arg2, arg3, arg4);
    }
    void GetCallbackUniqueId()
    {
        ((void(*)(UIScene*))0x02E48DB8)(this);
    }
    void controlHasFocus(int arg1)
    {
        ((void(*)(UIScene*,int))0x02E52BAC)(this, arg1);
    }
    void getControlChildFocus()
    {
        ((void(*)(UIScene*))0x02E52BC0)(this);
    }
    void customDrawSlotControlFui(fuiRect *arg1, int arg2, not_null_ptr<ItemInstance> arg3, float arg4, bool arg5, bool arg6, bool arg7)
    {
        ((void(*)(UIScene*,fuiRect*,int,not_null_ptr<ItemInstance>,float,bool,bool,bool))0x02E54F18)(this, arg1, arg2, arg3, arg4, arg5, arg6, arg7);
    }
    void destroyMovie()
    {
        ((void(*)(UIScene*))0x02E57540)(this);
    }
    void UpdateSceneControls()
    {
        ((void(*)(UIScene*))0x02E6364C)(this);
    }
    void removeControl(UIControl_Base *arg1, bool arg2)
    {
        ((void(*)(UIScene*,UIControl_Base*,bool))0x02E636A8)(this, arg1, arg2);
    }
    void doHorizontalResizeCheck()
    {
        ((void(*)(UIScene*))0x02E637C0)(this);
    }
    void getBackScene()
    {
        ((void(*)(UIScene*))0x02E73144)(this);
    }
    void gainFocus()
    {
        ((void(*)(UIScene*))0x02E7F7A0)(this);
    }
    void loseFocus()
    {
        ((void(*)(UIScene*))0x02E7F938)(this);
    }
    void setBackScene(UIScene *arg1)
    {
        ((void(*)(UIScene*,UIScene*))0x02E84614)(this, arg1);
    }
    void reloadMovie(bool arg1)
    {
        ((void(*)(UIScene*,bool))0x02E88D80)(this, arg1);
    }
    void needsReloaded()
    {
        ((void(*)(UIScene*))0x02E88F5C)(this);
    }
    bool hasMovie()
    {
        return ((bool(*)(UIScene*))0x02E88FCC)(this);
    }
    void setSafeZone(double arg1, double arg2, double arg3, double arg4)
    {
        ((void(*)(UIScene*,double,double,double,double))0x02E88FDC)(this, arg1, arg2, arg3, arg4);
    }
    void updateSafeZone()
    {
        ((void(*)(UIScene*))0x02E8933C)(this);
    }
    void updateViewportTouchOffset()
    {
        ((void(*)(UIScene*))0x02E896E0)(this);
    }
    void getSafeZoneHalfHeight()
    {
        ((void(*)(UIScene*))0x02E8972C)(this);
    }
    void getSafeZoneHalfWidth()
    {
        ((void(*)(UIScene*))0x02E89744)(this);
    }
    void resetHorizontalResizeCheck()
    {
        ((void(*)(UIScene*))0x02E8975C)(this);
    }
    void getSubSceneType()
    {
        ((void(*)(UIScene*))0x02E897A0)(this);
    }
    void _handleFocusChange(int arg1, int arg2)
    {
        ((void(*)(UIScene*,int,int))0x02E897A8)(this, arg1, arg2);
    }
    void SetFocusToElement(int arg1)
    {
        ((void(*)(UIScene*,int))0x02E897FC)(this, arg1);
    }
    bool hasTimer(int arg1)
    {
        return ((bool(*)(UIScene*,int))0x02E898B8)(this, arg1);
    }
    void updateTooltips()
    {
        ((void(*)(UIScene*))0x02E89910)(this);
    }
    void GetMainPanel()
    {
        ((void(*)(UIScene*))0x02E899C4)(this);
    }
    void slideLeft()
    {
        ((void(*)(UIScene*))0x02E899CC)(this);
    }
    void slideRight()
    {
        ((void(*)(UIScene*))0x02E89A10)(this);
    }
    void render(int arg1, int arg2, C4JRender::eViewportType arg3)
    {
        ((void(*)(UIScene*,int,int,C4JRender::eViewportType))0x02E89A54)(this, arg1, arg2, arg3);
    }
    void customDraw(char const *arg1, fuiRect *arg2)
    {
        ((void(*)(UIScene*,char const*,fuiRect*))0x02E89B34)(this, arg1, arg2);
    }
    void setOpacity(float opacity)
    {
        ((void(*)(UIScene*,float))0x02E89B38)(this, opacity);
    }
    void setVisible(bool visible)
    {
        ((void(*)(UIScene*,bool))0x02E89C68)(this, visible);
    }
    void allowRepeat(int arg1)
    {
        ((void(*)(UIScene*,int))0x02E89C70)(this, arg1);
    }
    void handleCheckboxToggled(int arg1, bool arg2)
    {
        ((void(*)(UIScene*,int,bool))0x02E89C98)(this, arg1, arg2);
    }
    void _handleInitFocus(int arg1, int arg2)
    {
        ((void(*)(UIScene*,int,int))0x02E89CEC)(this, arg1, arg2);
    }
    void controlHasFocus(UIControl_Base *arg1)
    {
        ((void(*)(UIScene*,UIControl_Base*))0x02E89D04)(this, arg1);
    }
    void getControlFocus()
    {
        ((void(*)(UIScene*))0x02E89D18)(this);
    }
    void HandleMessage(MC_UNDEFINED_TYPE(EUIMessage) arg1, void *arg2)
    {
        ((void(*)(UIScene*,MC_UNDEFINED_TYPE(EUIMessage),void*))0x02E89D20)(this, arg1, arg2);
    }
    bool isReadyToDelete()
    {
        return ((bool(*)(UIScene*))0x02E89D24)(this);
    }
};
MC_CHECK_SIZE(UIScene, 0xC8);

} // namespace mc
