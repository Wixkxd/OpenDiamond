#pragma once

#include <mc/entity/Entity.hpp>

namespace mc_link
{
    static const uint32_t GetType__13SpectralArrowFv = 0x0297DBD0;
} // namespace mc_link


namespace mc {
    class SpectralArrow : public Entity {
    public:
        static uint64_t GetType() {
            return ((uint64_t(*)())mc_link::GetType__13SpectralArrowFv)
            ();
        }
    };
}