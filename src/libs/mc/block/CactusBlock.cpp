#include "CactusBlock.hpp"

#include <utils/InstanceAddress.h>

#include <libs/mc/util/mth/AABB.hpp>

namespace mc
{

AABB *&CactusBlock::DEFAULT_CLIP_AABB = *(AABB **) IA(0x109D9948);

} // namespace mc
