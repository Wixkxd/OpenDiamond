#pragma once

#include "C4JRender.hpp"
#include <libs/mc/internal/std/vector.hpp>

#include <utils/InstanceAddress.h>

#include <cstdint>

namespace mc
{

class UIGroup;
class UIScene;

class UILayer
{
public:
    enum EUIScene
    {
    };

    enum EUIMessage
    {
    };

    mstd::vector<UIScene*> field_0x0;
    mstd::vector<UIScene*> field_0x10;
    mstd::vector<UIScene*> field_0x20;
    mstd::vector<UIScene*> field_0x30;
    unsigned int field_0x40; // unordered_map<EUIScene, std::pair<int, bool>>
    unsigned int field_0x44;
    unsigned int field_0x48;
    unsigned int field_0x4C;
    unsigned int field_0x50;
    unsigned int field_0x54;
    bool field_0x58;
    bool field_0x59;
    bool field_0x5A;
    bool field_0x5B;
    bool field_0x5C;
    bool field_0x5D;
    // unsigned char field_0x5E;
    // unsigned char field_0x5F;
    unsigned int field_0x60;
    UIGroup *group;

    static UILayer *GetLayer()
    {
        UILayer *ptr = *(UILayer **) 0x10A09490_IA;
        UILayer *layer = ptr->field_0x10.start;
        return layer;
    }

    void getRenderDimensions(int &arg1, int &arg2)
    {
        ((void(*)(UILayer*,int&,int&))0x02E2F434)(this, arg1, arg2);
    }
    void addComponent(int arg1, EUIScene arg2, void *arg3)
    {
        ((void(*)(UILayer*,int,EUIScene,void*))0x02E3C2F4)(this, arg1, arg2, arg3);
    }
    void showComponent(int arg1, EUIScene arg2, bool arg3)
    {
        ((void(*)(UILayer*,int,EUIScene,bool))0x02E3C778)(this, arg1, arg2, arg3);
    }
    static UILayer *__ct(UILayer *ptr, UIGroup *arg2)
    {
        return ((UILayer*(*)(UILayer*,UIGroup*))0x02E573D8)(ptr, arg2);
    }
    void tick()
    {
        ((void(*)(UILayer*))0x02E575F0)(this);
    }
    void render(int arg1, int arg2, C4JRender::eViewportType arg3)
    {
        ((void(*)(UILayer*,int,int,C4JRender::eViewportType))0x02E57884)(this, arg1, arg2, arg3);
    }
    void DestroyAll()
    {
        ((void(*)(UILayer*))0x02E57CC0)(this);
    }
    void ReloadAll(bool arg1)
    {
        ((void(*)(UILayer*,bool))0x02E57D58)(this, arg1);
    }
    bool IsSceneInStack(EUIScene arg1)
    {
        return ((bool(*)(UILayer*,EUIScene))0x02E74EF4)(this, arg1);
    }
    void updateFocusState(bool arg1)
    {
        ((void(*)(UILayer*,bool))0x02E7F95C)(this, arg1);
    }
    void closeAllScenes()
    {
        ((void(*)(UILayer*))0x02E7FC1C)(this);
    }
    void NavigateToScene(int arg1, EUIScene arg2, void *arg3)
    {
        ((void(*)(UILayer*,int,EUIScene,void*))0x02E8461C)(this, arg1, arg2, arg3);
    }
    void removeScene(UIScene *arg1)
    {
        ((void(*)(UILayer*,UIScene*))0x02E855F4)(this, arg1);
    }
    void NavigateBack(int arg1, EUIScene arg2)
    {
        ((void(*)(UILayer*,int,EUIScene))0x02E857C4)(this, arg1, arg2);
    }
    UIScene *GetTopScene()
    {
        return ((UIScene*(*)(UILayer*))0x02E858F0)(this);
    }
    bool HasFocus(int arg1)
    {
        return ((bool(*)(UILayer*,int))0x02E85930)(this, arg1);
    }
    void hidesLowerScenes()
    {
        ((void(*)(UILayer*))0x02E85B44)(this);
    }
    bool isComponentVisible(EUIScene arg1)
    {
        return ((bool(*)(UILayer*,EUIScene))0x02E85C38)(this, arg1);
    }
    void removeComponent(EUIScene arg1)
    {
        ((void(*)(UILayer*,EUIScene))0x02E85E98)(this, arg1);
    }
    void handleInput(int arg1, int arg2, bool arg3, bool arg4, bool arg5, bool &arg6)
    {
        ((void(*)(UILayer*,int,int,bool,bool,bool,bool&))0x02E85FD8)(this, arg1, arg2, arg3, arg4, arg5, arg6);
    }
    void getCurrentScene(int arg1)
    {
        ((void(*)(UILayer*,int))0x02E86110)(this, arg1);
    }
    bool IsFullscreenGroup()
    {
        return ((bool(*)(UILayer*))0x02E861BC)(this);
    }
    void getViewport()
    {
        ((void(*)(UILayer*))0x02E861D8)(this);
    }
    void HandleDLCMountingComplete()
    {
        ((void(*)(UILayer*))0x02E861EC)(this);
    }
    void HandleDLCInstalled()
    {
        ((void(*)(UILayer*))0x02E8624C)(this);
    }
    void HandleDLCLicenseChange()
    {
        ((void(*)(UILayer*))0x02E862AC)(this);
    }
    void HandleTMSBanFileRetrieved()
    {
        ((void(*)(UILayer*))0x02E8630C)(this);
    }
    void HandleMessage(EUIMessage arg1, void *arg2)
    {
        ((void(*)(UILayer*,EUIMessage,void*))0x02E8636C)(this, arg1, arg2);
    }
    void HandleSaveDeviceRemoved(int arg1)
    {
        ((void(*)(UILayer*,int))0x02E863EC)(this, arg1);
    }
    void handleUnlockFullVersion()
    {
        ((void(*)(UILayer*))0x02E8645C)(this);
    }
    void FindScene(EUIScene arg1)
    {
        ((void(*)(UILayer*,EUIScene))0x02E864C0)(this, arg1);
    }
};
MC_CHECK_SIZE(UILayer, 0x68);

} // namespace mc
