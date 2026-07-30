#pragma once

#include <libs/mc/internal/ghs/VTable.hpp>
#include <libs/mc/internal/common.h>

namespace mc
{

class IconRegister;
class TextureAtlasSprite;

} // namespace mc

namespace mc_vtbl
{

struct VTable_IconRegister_Functions
{
    MC_VFUNC(mc::TextureAtlasSprite*, mc::IconRegister, registerIcon__FRCQ2_3std78basic_string__tm__58_wQ2_3std20char_traits__tm__2_wQ2_3std18allocator__tm__2_w, mstd::wstring const&); // __pure_virtual_called
    MC_VFUNC(int, mc::IconRegister, getIconType__Fv); // __pure_virtual_called_1
};

struct VTable_IconRegister : public mc_ghs::VTable, public VTable_IconRegister_Functions
{
};

} // namespace mc_vtbl

namespace mc
{

class IconRegister
{
public:
    mc_ghs::VTable *vtable;

    mc_vtbl::VTable_IconRegister *getVTable()
    {
        return reinterpret_cast<mc_vtbl::VTable_IconRegister*>(vtable);
    }

    void __dt(bool disposing = true)
    {
        ((void(*)(IconRegister*,bool))0x03382238)(this, disposing);
    }
};
MC_CHECK_SIZE(IconRegister, 0x4);

} // namespace mc
