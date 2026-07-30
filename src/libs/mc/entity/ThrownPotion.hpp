#pragma once

#include <mc/entity/Entity.hpp>

namespace mc_link
{
    static const uint32_t GetType__12ThrownPotionFv = 0x02A130F8;
} // namespace mc_link


namespace mc {
    class ThrownPotion : public Entity {
    public:
        static uint64_t GetType() {
            return ((uint64_t(*)())mc_link::GetType__12ThrownPotionFv)
            ();
        }
    };
}