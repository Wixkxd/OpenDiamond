#pragma once

#include <mc/entity/Entity.hpp>

namespace mc_link
{
    static const uint32_t GetType__9ItemFrameFv = 0x0252CC3C;
} // namespace mc_link


namespace mc {
    class ItemFrame : public Entity {
    public:
        static uint64_t GetType() {
            return ((uint64_t(*)())mc_link::GetType__9ItemFrameFv)
            ();
        }
    };
}