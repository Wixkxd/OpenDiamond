#pragma once

#include <libs/mc/internal/common.h>

namespace mc
{

template <typename T> class not_null_ptr;
class ItemInstance;

class Container
{
public:
    int field_0x0;
    int field_0x4;
    not_null_ptr<ItemInstance> *items;

    static Container *__ct(Container *ptr)
    {
        return ((Container*(*)(Container*))0x02003230)(ptr);
    }
    void __dt(bool disposing = true)
    {
        ((void(*)(Container*,bool))0x020B1708)(this, disposing);
    }
    bool isFull()
    {
        return ((bool(*)(Container*))0x0221E8C8)(this);
    }
};
MC_CHECK_SIZE(Container, 0xC);

} // namespace mc
