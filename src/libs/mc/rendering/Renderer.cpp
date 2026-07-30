#include "Renderer.hpp"

#include <utils/InstanceAddress.h>

namespace mc
{

Renderer *&Renderer::instance = *(Renderer **) IA(0x109D0CD8);

} // namespace mc
