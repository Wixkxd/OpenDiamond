#pragma once

#include <mc/entity/Entity.hpp>

namespace mc_link
{
    static const uint32_t GetType__12EnderCrystalFv = 0x023E5A8C;
} // namespace mc_link


namespace mc {
    class EnderCrystal : public Entity {
    public:
        static uint64_t GetType() {
            return ((uint64_t(*)())mc_link::GetType__12EnderCrystalFv)
            ();
        }
    };
}