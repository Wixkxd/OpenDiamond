#pragma once
#ifndef MC_FONT_H_
#define MC_FONT_H_

#include <string>

#include "../internal/common.h"
#include "../internal/std/string.hpp"

// forward declaration
namespace mc {
    class BufferBuilder;
    class Font;
    class Options;
    class ResourceLocation;
    class Textures;
}

// linking for minecraft internal functions
namespace mc_link {
    static const unsigned int draw__4FontFRCQ2_3std78basic_string__tm__58_wQ2_3std20char_traits__tm__2_wQ2_3std18allocator__tm__2_wbT2         = 0x030E9534;
    static const unsigned int draw__4FontFRCQ2_3std78basic_string__tm__58_wQ2_3std20char_traits__tm__2_wQ2_3std18allocator__tm__2_wiN22bT5     = 0x030E9A10;
    static const unsigned int drawShadow__4FontFRCQ2_3std78basic_string__tm__58_wQ2_3std20char_traits__tm__2_wQ2_3std18allocator__tm__2_wiN22  = 0x03126B88;
    static const unsigned int width__4FontFRCQ2_3std78basic_string__tm__58_wQ2_3std20char_traits__tm__2_wQ2_3std18allocator__tm__2_w           = 0x030E919C;
    static const unsigned int wordWrapHeight__4FontFRCQ2_3std78basic_string__tm__58_wQ2_3std20char_traits__tm__2_wQ2_3std18allocator__tm__2_wi = 0x03127048;
}

namespace mc {

class Font {
public:

    void draw(const mstd::wstring &wcstr, bool unk_b0, bool unk_b1) {
        ((void(*)(Font*, const mstd::wstring &, bool, bool))mc_link::draw__4FontFRCQ2_3std78basic_string__tm__58_wQ2_3std20char_traits__tm__2_wQ2_3std18allocator__tm__2_wbT2)
        (this, wcstr, unk_b0, unk_b1);
    }

    void draw(const mstd::wstring & wcstr, int x, int y, int argb, bool unk_b0, bool unk_b1) {
        ((void(*)(Font*, const mstd::wstring &, int, int, int, bool, bool))mc_link::draw__4FontFRCQ2_3std78basic_string__tm__58_wQ2_3std20char_traits__tm__2_wQ2_3std18allocator__tm__2_wiN22bT5)
        (this, wcstr, x, y, argb, unk_b0, unk_b1);
    }

    void drawShadow(const mstd::wstring & wcstr, int x, int y, int argb) {
        ((void(*)(Font*, const mstd::wstring &, int, int, int))mc_link::drawShadow__4FontFRCQ2_3std78basic_string__tm__58_wQ2_3std20char_traits__tm__2_wQ2_3std18allocator__tm__2_wiN22)
        (this, wcstr, x, y, argb);
    }

    float width(const mstd::wstring & wcstr) {
        int ret = ((int(*)(Font*, const mstd::wstring &))mc_link::width__4FontFRCQ2_3std78basic_string__tm__58_wQ2_3std20char_traits__tm__2_wQ2_3std18allocator__tm__2_w)
        (this, wcstr);
        return ret;
    }

    float wordWrapHeight(const mstd::wstring & wcstr, int unk) {
        int ret = ((int(*)(Font*, const mstd::wstring &, int))mc_link::wordWrapHeight__4FontFRCQ2_3std78basic_string__tm__58_wQ2_3std20char_traits__tm__2_wQ2_3std18allocator__tm__2_wi)
        (this, wcstr, unk);
        return ret;
    }
};

}

#endif