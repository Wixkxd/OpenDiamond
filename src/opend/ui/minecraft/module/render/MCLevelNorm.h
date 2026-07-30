#pragma once

#include <libs/mc/internal/std/string.hpp>

#include "../../../interfaces/module/OpenDToggleModule.h"
#include "../../MCHookEvent.h"

class OpenD;
namespace mc { class Enchantment; }

class MCLevelNorm : public OpenDToggleModule, public MCHookEvent
{
public:
    MCLevelNorm(OpenD *opend);
    void Enchantment_getLevelString_Hook_GetArg(mc::Enchantment *this_, mstd::wstring &result, int level) override;
    bool Enchantment_getLevelString_Hook_SkipReal() override;
};
