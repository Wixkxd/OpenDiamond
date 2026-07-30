#pragma once

#include <mc/entity/Entity.hpp>

namespace mc_link
{
    static const uint32_t GetType__18FallingBlockEntityFv = 0x023E78E0;
} // namespace mc_link


namespace mc {
    class FallingBlockEntity : public Entity {
    public:
        static uint64_t GetType() {
            return ((uint64_t(*)())mc_link::GetType__18FallingBlockEntityFv)
            ();
        }
    };
}