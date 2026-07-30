#pragma once

#include <mc/entity/Entity.hpp>

namespace mc_link
{
    static const uint32_t GetType__8PaintingFv = 0x027CE9BC;
} // namespace mc_link


namespace mc {
    class Painting : public Entity {
    public:
        static uint64_t GetType() {
            return ((uint64_t(*)())mc_link::GetType__8PaintingFv)
            ();
        }
    };
}