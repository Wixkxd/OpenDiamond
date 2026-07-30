#include "Minecraft.hpp"
namespace mc
{

Minecraft *Minecraft::OB_GetInstance()
{
    return ((Minecraft*(*)())(0x03166818))();
}

} // namespace mc
