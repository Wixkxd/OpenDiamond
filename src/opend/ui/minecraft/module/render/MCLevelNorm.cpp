#include "MCLevelNorm.h"

#include <libs/mc/internal/std/string.hpp>
#include <libs/mc/enchantment/Enchantment.hpp>
#include <string>

MCLevelNorm::MCLevelNorm(OpenD *opend)
    : OpenDToggleModule(opend, ("LevelNorm"), OPEN_D_MESSAGE_RENDER_LEVEL_NORM, OPEN_D_TEXTURE_NULL)
{
}

void MCLevelNorm::Enchantment_getLevelString_Hook_GetArg(mc::Enchantment *this_, mstd::wstring &result, int level)
{
    if (IsEnable())
        mstd::wstring::__ct(&result, std::to_wstring(level).c_str());
}

bool MCLevelNorm::Enchantment_getLevelString_Hook_SkipReal()
{
    return IsEnable();
}
