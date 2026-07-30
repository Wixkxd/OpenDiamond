#pragma once

#include <mc/entity/Entity.hpp>

namespace mc_link
{
    static const uint32_t GetType__9ThrownEggFv = 0x02A130D8;
} // namespace mc_link


namespace mc {
    class ThrownEgg : public Entity {
    public:
        static uint64_t GetType() {
            return ((uint64_t(*)())mc_link::GetType__9ThrownEggFv)
            ();
        }
    };
}