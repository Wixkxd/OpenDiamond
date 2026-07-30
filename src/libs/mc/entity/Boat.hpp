#pragma once

#include "Entity.hpp"

namespace mc_link
{
    static const uint32_t GetType__4BoatFv = 0x021A4714;
} // namespace mc_link


namespace mc {
    class Boat : public Entity {
    public:
        static Boat *__ct(Boat *ptr, Level *arg2, double arg3, double arg4, double arg5) {
            return ((Boat*(*)(Boat*,Level*,double,double,double))0x02137A7C)(ptr, arg2, arg3, arg4, arg5);
        }
        static uint64_t GetType() {
            return ((uint64_t(*)())mc_link::GetType__4BoatFv)
            ();
        }
    };
}