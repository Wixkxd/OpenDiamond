#pragma once

#include "Entity.hpp"

namespace mc_link
{
    static const uint32_t GetType__9PrimedTntFv = 0x02864E98;
} // namespace mc_link


namespace mc {
    class PrimedTnt : public Entity {
    public:
        static uint64_t GetType() {
            return ((uint64_t(*)())mc_link::GetType__9PrimedTntFv)
            ();
        }
        void explode() {
            ((void(*)(PrimedTnt*))0x027E8794)(this);
        }
    };
}