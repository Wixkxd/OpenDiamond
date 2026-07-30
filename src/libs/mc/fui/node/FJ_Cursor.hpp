#pragma once

#include "FJ_FuiNode.hpp"

namespace mc
{

class FJ_Cursor : public FJ_FuiNode
{
public:
    unsigned int field_0x20;
    unsigned int field_0x24;
    unsigned int field_0x28;
    unsigned int field_0x2C;
    unsigned int field_0x30;
    unsigned int field_0x34;

    void TopAlignPanel()
    {
        ((void(*)(FJ_Cursor*))0x02B01A68)(this);
    }
    void AlignPanel(bool arg1)
    {
        ((void(*)(FJ_Cursor*,bool))0x02B01B5C)(this, arg1);
    }
    void UpdatePanelAlignment()
    {
        ((void(*)(FJ_Cursor*))0x02B01FAC)(this);
    }
    static FJ_Cursor *__ct(FJ_Cursor *ptr, fuiRenderNode *arg2)
    {
        return ((FJ_Cursor*(*)(FJ_Cursor*,fuiRenderNode*))0x02B02BAC)(ptr, arg2);
    }
    void SetLabel(mstd::wstring const &arg1)
    {
        ((void(*)(FJ_Cursor*,mstd::wstring const&))0x02B02C28)(this, arg1);
    }
    void ASConstructor()
    {
        ((void(*)(FJ_Cursor*))0x02B02E68)(this);
    }
    void __dt(bool disposing = true)
    {
        ((void(*)(FJ_Cursor*,bool))0x02B233E4)(this, disposing);
    }
};
MC_CHECK_SIZE(FJ_Cursor, 0x38);

} // namespace mc
