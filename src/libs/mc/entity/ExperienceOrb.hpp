#ifndef __EXPERIENCE_ORB_H__
#define __EXPERIENCE_ORB_H__

#include <mc/entity/Entity.hpp>

namespace mc_link
{
    static const uint32_t GetType__13ExperienceOrbFv = 0x023E68B8;
} // namespace mc_link


namespace mc {
    class ExperienceOrb : public Entity {
    public:
        static uint64_t GetType() {
            return ((uint64_t(*)())mc_link::GetType__13ExperienceOrbFv)
            ();
        }
    };
}

#endif