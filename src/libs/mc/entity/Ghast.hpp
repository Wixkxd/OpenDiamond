#pragma once

#include <mc/entity/Entity.hpp>

namespace mc_link
{
    static const uint32_t GetType__5GhastFv = 0x0246FC90;
} // namespace mc_link


namespace mc {
    class Ghast : public Entity {
    public:
        static uint64_t GetType() {
            return ((uint64_t(*)())mc_link::GetType__5GhastFv)
            ();
        }
    };
}