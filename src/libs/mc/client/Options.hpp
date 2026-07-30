#pragma once

#include "file/File.hpp"

namespace mc
{

class File;
class KeyMapping;
class Minecraft;

class Options
{
public:
    class Option
    {
    public:
        bool isProgress_;
        bool isBoolean_;
        mstd::wstring captionId;
        
        void getCaptionId(mstd::wstring &result)
        {
            ((void(*)(Option*,mstd::wstring&))0x03259BE4)(this, result);
        }
        mstd::wstring getCaptionId()
        {
            mstd::wstring result;
            getCaptionId(result);
            return result;
        }
        bool isProgress()
        {
            return ((bool(*)(Option*))0x03259C5C)(this);
        }
        bool isBoolean()
        {
            return ((bool(*)(Option*))0x03259C64)(this);
        }
        static void getItem(int arg1)
        {
            ((void(*)(int))0x0325C968)(arg1);
        }
        static Option *__ct(Option *ptr, mstd::wstring const &arg2, bool arg3, bool arg4)
        {
            return ((Option*(*)(Option*,mstd::wstring const&,bool,bool))0x0325C97C)(ptr, arg2, arg3, arg4);
        }
        int getId()
        {
            return ((int(*)(Option*))0x0325CA24)(this);
        }
        void __dt(bool disposing = true)
        {
            ((void(*)(Option*,bool))0x0332D5C8)(this, disposing);
        }
    };
    MC_CHECK_SIZE(Option, 0x24);

    float musicVolume;
    float soundVolume;
    float mouseSensitivity;
    bool invertYMouse;
    int viewDistance;
    bool isBobView;
    bool isAnaglyph3d;
    bool isAdvancedOpengl;
    int fpsLimit;
    bool isFancyGraphics;
    bool isEnableAo;
    bool isEnableClouds;
    bool field_0x1F;
    mstd::wstring skin;
    KeyMapping *keyForward;
    KeyMapping *keyLeft;
    KeyMapping *keyBack;
    KeyMapping *keyRight;
    KeyMapping *keyJump;
    KeyMapping *keyInventory;
    KeyMapping *keyDrop;
    KeyMapping *keyChat;
    KeyMapping *keySneak;
    KeyMapping *keyAttack;
    KeyMapping *keyUse;
    KeyMapping *keyPlayerList;
    KeyMapping *keyPickItem;
    KeyMapping *keyFog;
    KeyMapping *keyMappings[14];
    Minecraft *minecraft;
    File optionsFile;
    int difficulty;
    bool field_0xD8;
    unsigned int field_0xDC;
    unsigned int field_0xE0;
    bool field_0xE4;
    unsigned int field_0xE8;
    mstd::wstring lastServer;
    bool field_0x10C;
    float field_0x110;
    float field_0x114;
    int guiScale;
    int particles;
    float fov;
    float gamma;
    bool field_0x128;

    void init()
    {
        ((void(*)(Options*))0x03257240)(this);
    }
    static Options *__ct(Options *ptr, Minecraft *arg2, File arg3)
    {
        return ((Options*(*)(Options*,Minecraft*,File))0x03257B90)(ptr, arg2, arg3);
    }
    void getKeyDescription(mstd::wstring &result, int arg1)
    {
        ((void(*)(Options*,mstd::wstring&,int))0x03257D20)(this, result, arg1);
    }
    mstd::wstring getKeyDescription(int arg1)
    {
        mstd::wstring result;
        getKeyDescription(result, arg1);
        return result;
    }
    void getKeyMessage(mstd::wstring &result, int arg1)
    {
        ((void(*)(Options*,mstd::wstring&,int))0x03257D94)(this, result, arg1);
    }
    mstd::wstring getKeyMessage(int arg1)
    {
        mstd::wstring result;
        getKeyMessage(result, arg1);
        return result;
    }
    void save()
    {
        ((void(*)(Options*))0x032581C8)(this);
    }
    void setKey(int arg1, int arg2)
    {
        ((void(*)(Options*,int,int))0x03259750)(this, arg1, arg2);
    }
    void set(Option const *arg1, float arg2)
    {
        ((void(*)(Options*,Option const*,float))0x03259770)(this, arg1, arg2);
    }
    void toggle(Option const *arg1, int arg2)
    {
        ((void(*)(Options*,Option const*,int))0x0325985C)(this, arg1, arg2);
    }
    float getProgressValue(Option const *arg1)
    {
        return ((float(*)(Options*,Option const*))0x03259AB0)(this, arg1);
    }
    bool getBooleanValue(Option const *arg1)
    {
        return ((bool(*)(Options*,Option const*))0x03259B34)(this, arg1);
    }
    void getMessage(Option const *arg1)
    {
        ((void(*)(Options*,Option const*))0x03259C6C)(this, arg1);
    }
    float readFloat(mstd::wstring &arg1)
    {
        return ((float(*)(Options*,mstd::wstring&))0x0325B7A8)(this, arg1);
    }
    void load()
    {
        ((void(*)(Options*))0x0325B8B4)(this);
    }
};
MC_CHECK_SIZE(Options, 0x12C);

} // namespace mc
