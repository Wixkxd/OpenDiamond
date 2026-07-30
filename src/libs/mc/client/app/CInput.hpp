#pragma once

namespace mc
{

class CInput
{
public:
    unsigned int field_0x0;
    unsigned int field_0x4;
    unsigned int field_0x8;
    unsigned int field_0xC;
    bool isShowKeyboard;
    bool field_0x11;
    bool field_0x12;
    bool field_0x13;
    unsigned int field_0x14;
    unsigned int field_0x18;
    unsigned int pressedButton;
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
    float stickXAxis;
    float stickYAxis;
    unsigned int field_0x64;
    unsigned int field_0x68;
    unsigned int field_0x6C;
    unsigned int field_0x70;
    unsigned int field_0x74;
    unsigned int field_0x78;
    unsigned int field_0x7C;

    static CInput *&instance;

    void GetText(wchar_t *buffer, int length)
    {
        return ((void(*)(CInput*,wchar_t*,int))0x0340A480)(this, buffer, length);
    }
    bool RequestKeyboard(const wchar_t *nothing, const wchar_t *default_text, unsigned int unk_Ui0, unsigned int max_size, int(*call_back)(void *, bool), void *unk_Vp0, int eKeyboardMode) {
        return ((bool(*)(CInput*,const wchar_t*,const wchar_t*,unsigned int,unsigned int,int(*)(void*,bool),void*,int))0x0340A33C)
               (this, nothing, default_text, unk_Ui0, max_size, call_back, unk_Vp0, eKeyboardMode);
    }
};

} // namespace mc
