#pragma once

#include <mc/entity/Entity.hpp>

namespace mc_link
{
    static const uint32_t GetType__14DragonFireballFv = 0x02307208;
} // namespace mc_link


namespace mc {
    class DragonFireBall : public Entity {
    public:
        static uint64_t GetType() {
            return ((uint64_t(*)())mc_link::GetType__14DragonFireballFv)
            ();
        }
    };
}