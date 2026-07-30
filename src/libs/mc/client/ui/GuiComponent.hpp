#pragma once

#include <libs/mc/internal/std/string.hpp>

namespace mc
{

class Font;

class GuiComponent
{
public:
    unsigned int field_0x0;

    void fill(int arg1, int arg2, int arg3, int arg4, int arg5)
    {
        ((void(*)(GuiComponent*,int,int,int,int,int))0x03111FD0)(this, arg1, arg2, arg3, arg4, arg5);
    }
    void fillGradient(int arg1, int arg2, int arg3, int arg4, int arg5, int arg6)
    {
        ((void(*)(GuiComponent*,int,int,int,int,int,int))0x03133DB0)(this, arg1, arg2, arg3, arg4, arg5, arg6);
    }
    static GuiComponent *__ct(GuiComponent *ptr)
    {
        return ((GuiComponent*(*)(GuiComponent*))0x031341A4)(ptr);
    }
    void drawCenteredString(Font *arg1, const mstd::wstring &arg2, int arg3, int arg4, int arg5)
    {
        ((void(*)(GuiComponent*,Font*,const mstd::wstring&,int,int,int))0x031341F0)(this, arg1, arg2, arg3, arg4, arg5);
    }
    void drawString(Font *arg1, const mstd::wstring &arg2, int arg3, int arg4, int arg5)
    {
        ((void(*)(GuiComponent*,Font*,const mstd::wstring&,int,int,int))0x0313426C)(this, arg1, arg2, arg3, arg4, arg5);
    }
    void blit(int arg1, int arg2, int arg3, int arg4, int arg5, int arg6)
    {
        ((void(*)(GuiComponent*,int,int,int,int,int,int))0x03134290)(this, arg1, arg2, arg3, arg4, arg5, arg6);
    }
};
MC_CHECK_SIZE(GuiComponent, 0x4);

} // namespace mc
