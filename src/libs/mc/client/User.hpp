#pragma once

#include "../internal/std/string.hpp"

namespace mc
{

class User
{
public:
    static inline User *__ct(User *__this, mstd::wstring *name, mstd::wstring *name2)
    {
        return ((User*(*)(User*, mstd::wstring*, mstd::wstring*))0x033BF898)(__this, name, name2);
    }
};

}