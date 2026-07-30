#pragma once

#include "FJ_Cursor.hpp"

namespace mc
{

class FJ_Cursor_Normal : public FJ_Cursor
{
public:
    static FJ_Cursor_Normal *__ct(FJ_Cursor_Normal *ptr, fuiRenderNode *arg2)
    {
        return ((FJ_Cursor_Normal*(*)(FJ_Cursor_Normal*,fuiRenderNode*))0x02B2E7A0)(ptr, arg2);
    }
    static FJ_Cursor_Normal *Create(fuiRenderNode *arg1)
    {
        return ((FJ_Cursor_Normal*(*)(fuiRenderNode*))0x02B2E81C)(arg1);
    }
    int getType()
    {
        return ((int(*)(FJ_Cursor_Normal*))0x02B2E834)(this);
    }
    void __dt(bool disposing = true)
    {
        ((void(*)(FJ_Cursor_Normal*,bool))0x02B60204)(this, disposing);
    }
};
MC_CHECK_SIZE(FJ_Cursor_Normal, 0x38);

} // namespace mc
