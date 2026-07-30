#pragma once

namespace mc
{

class L10N
{
public:
    static const wchar_t *GetString(int id)
    {
        return ((const wchar_t*(*)(int))0x02F24864)(id);
    }
    static void loadStringTable()
    {
        ((void(*)())0x02F27BD4)();
    }
};

} // namespace mc
