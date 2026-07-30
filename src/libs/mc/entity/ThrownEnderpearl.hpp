#pragma once

#include <mc/entity/Entity.hpp>

namespace mc_link
{
    static const uint32_t GetType__16ThrownEnderpearlFv = 0x02A12E88;
} // namespace mc_link


namespace mc {
    class ThrownEnderpearl : public Entity {
    public:
        static uint64_t GetType() {
            return ((uint64_t(*)())mc_link::GetType__16ThrownEnderpearlFv)
            ();
        }
    };
}