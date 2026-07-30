#include "HumanoidArm.hpp"

#include <utils/InstanceAddress.h>

namespace mc
{

const HumanoidArm *&HumanoidArm::LEFT  = *(const HumanoidArm **) IA(0x109E0084);
const HumanoidArm *&HumanoidArm::RIGHT = *(const HumanoidArm **) IA(0x109E0088);

} // namespace mc
