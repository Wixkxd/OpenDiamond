#pragma once

#include <libs/mc/internal/std/string.hpp>

namespace mc
{

class FJStringBuilder;

class UIString
{
public:
    class UIStringCore
    {
    public:
        unsigned int field_0x0;
        unsigned int field_0x4;
        int field_0x8;
        int field_0xC;
        int field_0x10;
        int field_0x14;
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
        unsigned int field_0x5C; // FJStringBuilder
        unsigned int field_0x60;

        bool hasNewString()
        {
            return ((bool(*)(UIStringCore*))0x02F452BC)(this);
        }
        void update(bool arg1)
        {
            ((void(*)(UIStringCore*,bool))0x02F45308)(this, arg1);
        }
        static UIStringCore *__ct(UIStringCore *ptr, FJStringBuilder &arg2)
        {
            return ((UIStringCore*(*)(UIStringCore*,FJStringBuilder&))0x02F453EC)(ptr, arg2);
        }
        static UIStringCore *__ct(UIStringCore *ptr, mstd::wstring const &arg2)
        {
            return ((UIStringCore*(*)(UIStringCore*,mstd::wstring const&))0x02F46434)(ptr, arg2);
        }
        static UIStringCore *__ct(UIStringCore *ptr, mstd::string const &arg2)
        {
            return ((UIStringCore*(*)(UIStringCore*,mstd::string const&))0x02F46B88)(ptr, arg2);
        }
        void needsUpdating()
        {
            ((void(*)(UIStringCore*))0x02F481E4)(this);
        }
        void setUpdated()
        {
            ((void(*)(UIStringCore*))0x02F4826C)(this);
        }
        void getString()
        {
            ((void(*)(UIStringCore*))0x02F4829C)(this);
        }
        void getCharString()
        {
            ((void(*)(UIStringCore*))0x02F483E8)(this);
        }
        bool isCharString()
        {
            return ((bool(*)(UIStringCore*))0x02F48528)(this);
        }
    };
    MC_CHECK_SIZE(UIStringCore, 0x64);

    unsigned int field_0x0;
    unsigned int field_0x4;

    static bool setCurrentLanguage()
    {
        return ((bool(*)())0x02F45084)();
    }
    static void getCurrentLanguage()
    {
        ((void(*)())0x02F45110)();
    }
    static UIString *__ct(UIString *ptr)
    {
        return ((UIString*(*)(UIString*))0x02F4511C)(ptr);
    }
    static UIString *__ct(UIString *ptr, int arg2)
    {
        return ((UIString*(*)(UIString*,int))0x02F455F4)(ptr, arg2);
    }
    static UIString *__ct(UIString *ptr, FJStringBuilder arg2)
    {
        return ((UIString*(*)(UIString*,FJStringBuilder))0x02F45D6C)(ptr, arg2);
    }
    static UIString *__ct(UIString *ptr, mstd::string const &arg2)
    {
        return ((UIString*(*)(UIString*,mstd::string const&))0x02F46538)(ptr, arg2);
    }
    static UIString *__ct(UIString *ptr, char const *arg2)
    {
        return ((UIString*(*)(UIString*,char const*))0x02F46C98)(ptr, arg2);
    }
    static UIString *__ct(UIString *ptr, mstd::wstring const &arg2)
    {
        return ((UIString*(*)(UIString*,mstd::wstring const&))0x02F47320)(ptr, arg2);
    }
    static UIString *__ct(UIString *ptr, wchar_t const *arg2)
    {
        return ((UIString*(*)(UIString*,wchar_t const*))0x02F47938)(ptr, arg2);
    }
    void __dt(bool disposing = true)
    {
        ((void(*)(UIString*,bool))0x02F47FB4)(this, disposing);
    }
    void empty()
    {
        ((void(*)(UIString*))0x02F481BC)(this);
    }
    void compare(UIString const &arg1)
    {
        ((void(*)(UIString*,UIString const&))0x02F481CC)(this, arg1);
    }
    bool needsUpdating()
    {
        return ((bool(*)(UIString*))0x02F48248)(this);
    }
    void setUpdated()
    {
        ((void(*)(UIString*))0x02F48280)(this);
    }
    void getString()
    {
        ((void(*)(UIString*))0x02F482F8)(this);
    }
    void getCharString()
    {
        ((void(*)(UIString*))0x02F48444)(this);
    }
    bool isCharString()
    {
        return ((bool(*)(UIString*))0x02F48530)(this);
    }
    void *c_str()
    {
        return ((void*(*)(UIString*))0x02F48554)(this);
    }
};
MC_CHECK_SIZE(UIString, 0x8);

} // namespace mc
