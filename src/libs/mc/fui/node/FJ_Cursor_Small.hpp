#pragma once

#include "FJ_Cursor.hpp"

namespace mc
{

class FJ_Cursor_Small : public FJ_Cursor
{
public:
    static FJ_Cursor_Small *__ct(FJ_Cursor_Small *ptr, fuiRenderNode *arg2)
    {
        return ((FJ_Cursor_Small*(*)(FJ_Cursor_Small*,fuiRenderNode*))0x02B2E83C)(ptr, arg2);
    }
    static FJ_Cursor_Small *Create(fuiRenderNode *arg1)
    {
        return ((FJ_Cursor_Small*(*)(fuiRenderNode*))0x02B2E8B8)(arg1);
    }
    int getType()
    {
        return ((int(*)(FJ_Cursor_Small*))0x02B2E8D0)(this);
    }
    void __dt(bool disposing = true)
    {
        ((void(*)(FJ_Cursor_Small*,bool))0x02B60270)(this, disposing);
    }
};
MC_CHECK_SIZE(FJ_Cursor_Small, 0x38);

} // namespace mc
