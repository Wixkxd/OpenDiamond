#pragma once

#include <mc/entity/Entity.hpp>

namespace mc_link
{
    static const uint32_t GetType__15ThrownExpBottleFv = 0x02A130E8;
} // namespace mc_link


namespace mc {
    class ThrownExpBottle : public Entity {
    public:
        static uint64_t GetType() {
            return ((uint64_t(*)())mc_link::GetType__15ThrownExpBottleFv)
            ();
        }
    };
}