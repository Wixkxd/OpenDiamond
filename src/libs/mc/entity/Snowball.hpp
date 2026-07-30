#pragma once

#include "Entity.hpp"

namespace mc_link
{
    static const uint32_t GetType__8SnowballFv = 0x0297E328;
} // namespace mc_link


namespace mc {
    class Snowball : public Entity {
    public:
        static uint64_t GetType() {
            return ((uint64_t(*)())mc_link::GetType__8SnowballFv)
            ();
        }
    };
}