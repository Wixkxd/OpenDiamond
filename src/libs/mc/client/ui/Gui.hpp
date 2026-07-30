#pragma once

#include "GuiComponent.hpp"

namespace mc
{

class ThermalAreaRuleDefinition;

class Gui : public GuiComponent
{
public:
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
    unsigned int field_0xC4;
    unsigned int field_0xC8;
    unsigned int field_0xCC;
    unsigned int field_0xD0;
    unsigned int field_0xD4;
    unsigned int field_0xD8;
    unsigned int field_0xDC;
    unsigned int field_0xE0;
    unsigned int field_0xE4;
    unsigned int field_0xE8;
    unsigned int field_0xEC;
    unsigned int field_0xF0;
    unsigned int field_0xF4;
    unsigned int field_0xF8;
    unsigned int field_0xFC;
    unsigned int field_0x100;
    unsigned int field_0x104;
    unsigned int field_0x108;
    unsigned int field_0x10C;
    unsigned int field_0x110;
    unsigned int field_0x114;
    unsigned int field_0x118;
    unsigned int field_0x11C;
    unsigned int field_0x120;
    unsigned int field_0x124;
    unsigned int field_0x128;
    unsigned int field_0x12C;
    unsigned int field_0x130;
    unsigned int field_0x134;
    unsigned int field_0x138;
    unsigned int field_0x13C;
    unsigned int field_0x140;
    unsigned int field_0x144;
    unsigned int field_0x148;
    unsigned int field_0x14C;
    unsigned int field_0x150;
    unsigned int field_0x154;
    unsigned int field_0x158;
    unsigned int field_0x15C;
    unsigned int field_0x160;
    unsigned int field_0x164;
    unsigned int field_0x168;
    unsigned int field_0x16C;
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

    void getBossOverlay(int arg1)
    {
        ((void(*)(Gui*,int))0x030FD5F0)(this, arg1);
    }
    void renderVignette(float arg1, int arg2, int arg3)
    {
        ((void(*)(Gui*,float,int,int))0x031113E4)(this, arg1, arg2, arg3);
    }
    void renderPumpkin(int arg1, int arg2)
    {
        ((void(*)(Gui*,int,int))0x03111444)(this, arg1, arg2);
    }
    void renderPortalOverlay(float arg1, int arg2, int arg3)
    {
        ((void(*)(Gui*,float,int,int))0x0311172C)(this, arg1, arg2, arg3);
    }
    void renderThermalOverlay(ThermalAreaRuleDefinition *arg1, float arg2, int arg3, int arg4, float arg5)
    {
        ((void(*)(Gui*,ThermalAreaRuleDefinition*,float,int,int,float))0x03111B14)(this, arg1, arg2, arg3, arg4, arg5);
    }
    void render(float arg1, bool arg2, int arg3, int arg4)
    {
        ((void(*)(Gui*,float,bool,int,int))0x031122C4)(this, arg1, arg2, arg3, arg4);
    }
    static Gui *__ct(Gui *ptr, Minecraft *arg2)
    {
        return ((Gui*(*)(Gui*,Minecraft*))0x03136FB8)(ptr, arg2);
    }
    void renderSlot(int arg1, int arg2, int arg3, float arg4)
    {
        ((void(*)(Gui*,int,int,int,float))0x03137380)(this, arg1, arg2, arg3, arg4);
    }
    void tick()
    {
        ((void(*)(Gui*))0x0313797C)(this);
    }
    void clearMessages(int arg1)
    {
        ((void(*)(Gui*,int))0x03137B2C)(this, arg1);
    }
    void addMessage(const mstd::wstring &arg1, int arg2, bool arg3, bool arg4, bool arg5, bool arg6)
    {
        ((void(*)(Gui*,const mstd::wstring&,int,bool,bool,bool,bool))0x0313873C)(this, arg1, arg2, arg3, arg4, arg5, arg6);
    }
    void clearSingleMessages()
    {
        ((void(*)(Gui*))0x03138F50)(this);
    }
    void clearSingleMessages(int arg1)
    {
        ((void(*)(Gui*,int))0x03139064)(this, arg1);
    }
    void setSingleMessage(const mstd::wstring &arg1, int arg2, int arg3)
    {
        ((void(*)(Gui*,const mstd::wstring&,int,int))0x031390F8)(this, arg1, arg2, arg3);
    }
    void setNowPlaying(const mstd::wstring &arg1)
    {
        ((void(*)(Gui*,const mstd::wstring&))0x03139174)(this, arg1);
    }
    void displayClientMessage(int arg1, int arg2)
    {
        ((void(*)(Gui*,int,int))0x03139428)(this, arg1, arg2);
    }
    void onDisconnected()
    {
        ((void(*)(Gui*))0x03139510)(this);
    }
    void getOpacity(int arg1, unsigned int arg2)
    {
        ((void(*)(Gui*,int,unsigned int))0x03139588)(this, arg1, arg2);
    }
    void getJukeboxOpacity(int arg1)
    {
        ((void(*)(Gui*,int))0x0313966C)(this, arg1);
    }
    void ShowCharacterDisplay(int arg1)
    {
        ((void(*)(Gui*,int))0x031396EC)(this, arg1);
    }
};
MC_CHECK_SIZE(Gui, 0x1D8);

} // namespace mc
