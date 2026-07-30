#pragma once

#include <mc/entity/Entity.hpp>

namespace mc_link
{
    static const uint32_t GetType__11EnderDragonFv = 0x023E5C04;
} // namespace mc_link


namespace mc {
    class EnderDragon : public Entity {
    public:
        static uint64_t GetType() {
            return ((uint64_t(*)())mc_link::GetType__11EnderDragonFv)
            ();
        }
    };
}