#include "Material.hpp"

#include <utils/InstanceAddress.h>

namespace mc
{

Material *&Material::AIR               = *(Material **) IA(0x109C5700);
Material *&Material::GRASS             = *(Material **) IA(0x109C5704);
Material *&Material::DIRT              = *(Material **) IA(0x109C5708);
Material *&Material::WOOD              = *(Material **) IA(0x109C570C);
Material *&Material::STONE             = *(Material **) IA(0x109C5710);
Material *&Material::METAL             = *(Material **) IA(0x109C5714);
Material *&Material::HEAVY_METAL       = *(Material **) IA(0x109C5718);
Material *&Material::WATER             = *(Material **) IA(0x109C571C);
Material *&Material::MATERIAL_104c3520 = *(Material **) IA(0x109C5720);
Material *&Material::LAVA              = *(Material **) IA(0x109C5724);
Material *&Material::LEAVES            = *(Material **) IA(0x109C5728);
Material *&Material::PLANTS            = *(Material **) IA(0x109C572C);
Material *&Material::MOSS              = *(Material **) IA(0x109C5730);
Material *&Material::MATERIAL_104c3534 = *(Material **) IA(0x109C5734);
Material *&Material::SPONGE            = *(Material **) IA(0x109C5738);
Material *&Material::WOOL              = *(Material **) IA(0x109C573C);
Material *&Material::FIRE              = *(Material **) IA(0x109C5740);
Material *&Material::SAND              = *(Material **) IA(0x109C5744);
Material *&Material::CIRCUITS          = *(Material **) IA(0x109C5748);
Material *&Material::CLOTH_DECORATION  = *(Material **) IA(0x109C574C);
Material *&Material::MATERIAL_104c3550 = *(Material **) IA(0x109C5750);
Material *&Material::GLASS             = *(Material **) IA(0x109C5754);
Material *&Material::REDSTONE_LIGHT    = *(Material **) IA(0x109C5758);
Material *&Material::EXPLOSIVE         = *(Material **) IA(0x109C575C);
Material *&Material::CORAL             = *(Material **) IA(0x109C5760);
Material *&Material::ICE               = *(Material **) IA(0x109C5764);
Material *&Material::ICE_SOLID         = *(Material **) IA(0x109C5768);
Material *&Material::TOP_SNOW          = *(Material **) IA(0x109C576C);
Material *&Material::SNOW              = *(Material **) IA(0x109C5770);
Material *&Material::CACTUS            = *(Material **) IA(0x109C5774);
Material *&Material::CLAY              = *(Material **) IA(0x109C5778);
Material *&Material::VEGETABLE         = *(Material **) IA(0x109C577C);
Material *&Material::EGG               = *(Material **) IA(0x109C5780);
Material *&Material::PORTAL            = *(Material **) IA(0x109C5784);
Material *&Material::CAKE              = *(Material **) IA(0x109C5788);
Material *&Material::CLOTH             = *(Material **) IA(0x109C578C);
Material *&Material::PISTON            = *(Material **) IA(0x109C5790);
Material *&Material::BARRIER           = *(Material **) IA(0x109C5794);
Material *&Material::STRUCTURAL_AIR    = *(Material **) IA(0x109C5798);

} // namespace mc
