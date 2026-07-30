#include "GlStateManager.hpp"

#include <utils/InstanceAddress.h>

namespace mc
{

GlStateManager::TextureState **GlStateManager::TEXTURES = (GlStateManager::TextureState **) IA(0x109CCFA4);
int &GlStateManager::sActiveTexture = *(int *) IA(0x109CCF74);

} // namespace mc
