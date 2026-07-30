#pragma once

#include <libs/mc/util/MinecraftColour.hpp>
#include <libs/mc/internal/common.h>

#include <unordered_map>
#include <cmath>
#include <algorithm>

namespace mc
{

class DyeColor;

class MaterialColor
{
public:
    static MaterialColor **&MATERIAL_COLORS;
    static MaterialColor *&NONE;
    static MaterialColor *&GRASS;
    static MaterialColor *&SAND;
    static MaterialColor *&WOOL;
    static MaterialColor *&FIRE;
    static MaterialColor *&ICE;
    static MaterialColor *&METAL;
    static MaterialColor *&PLANT;
    static MaterialColor *&SNOW;
    static MaterialColor *&CLAY;
    static MaterialColor *&DIRT;
    static MaterialColor *&STONE;
    static MaterialColor *&WATER;
    static MaterialColor *&WOOD;
    static MaterialColor *&QUARTZ;
    static MaterialColor *&COLOR_ORANGE;
    static MaterialColor *&COLOR_MAGENTA;
    static MaterialColor *&COLOR_LIGHT_BLUE;
    static MaterialColor *&COLOR_YELLOW;
    static MaterialColor *&COLOR_LIGHT_GREEN;
    static MaterialColor *&COLOR_PINK;
    static MaterialColor *&COLOR_GRAY;
    static MaterialColor *&COLOR_LIGHT_GRAY;
    static MaterialColor *&COLOR_CYAN;
    static MaterialColor *&COLOR_PURPLE;
    static MaterialColor *&COLOR_BLUE;
    static MaterialColor *&COLOR_BROWN;
    static MaterialColor *&COLOR_GREEN;
    static MaterialColor *&COLOR_RED;
    static MaterialColor *&COLOR_BLACK;
    static MaterialColor *&GOLD;
    static MaterialColor *&DIAMOND;
    static MaterialColor *&LAPIS;
    static MaterialColor *&EMERALD;
    static MaterialColor *&PODZOL;
    static MaterialColor *&NETHER;
    static MaterialColor *&TERRACOTTA_WHITE;
    static MaterialColor *&TERRACOTTA_ORANGE;
    static MaterialColor *&TERRACOTTA_MAGENTA;
    static MaterialColor *&TERRACOTTA_LIGHT_BLUE;
    static MaterialColor *&TERRACOTTA_YELLOW;
    static MaterialColor *&TERRACOTTA_LIGHT_GREEN;
    static MaterialColor *&TERRACOTTA_PINK;
    static MaterialColor *&TERRACOTTA_GRAY;
    static MaterialColor *&TERRACOTTA_LIGHT_GRAY;
    static MaterialColor *&TERRACOTTA_CYAN;
    static MaterialColor *&TERRACOTTA_PURPLE;
    static MaterialColor *&TERRACOTTA_BLUE;
    static MaterialColor *&TERRACOTTA_BROWN;
    static MaterialColor *&TERRACOTTA_GREEN;
    static MaterialColor *&TERRACOTTA_RED;
    static MaterialColor *&TERRACOTTA_BLACK;

    static MaterialColor **DYE_COLORS; // DYE_COLORS[16]

    eMinecraftColour mColor;
    int mId;

    static MaterialColor *__ct(MaterialColor *ptr, int id, eMinecraftColour color)
    {
        return ((MaterialColor*(*)(MaterialColor*,int,eMinecraftColour))0x0253A984)(ptr, id, color);
    }
    static void staticCtor()
    {
        ((void(*)())0x0253A9F4)();
    }
    static void staticCtorAfterDyeColor()
    {
        ((void(*)())0x0253B17C)();
    }
    // 使い物になりません 代わりにgetColorRGBAを使ってください
    unsigned int calculateRGBColor(int colorIntensity)
    {
        return ((int(*)(MaterialColor*,int))0x0253B484)(this, colorIntensity);
    }
    static const MaterialColor *getDyeMaterial(const DyeColor *dyeColor)
    {
        return ((const MaterialColor*(*)(const DyeColor*))0x0253B68C)(dyeColor);
    }

    static int getColorRGBA(int colorId, float alpha = 1.0f, int colorIntensity = 0)
    {
        static const std::unordered_map<int, int> colorIdToRGB = {
            {0,  0x000000}, // Transparent
            {1,  0x91BD59}, // Grass Block
            {2,  0xDBD3A0}, // Sand
            {3,  0xE9ECEC}, // Wool
            {4,  0xFF0000}, // Redstone
            {5,  0x7DADFF}, // Ice
            {6,  0x808080}, // Grey
            {7,  0x76A14A}, // Grass
            {8,  0xEFFBFB}, // White concrete
            {9,  0x9EA4B0}, // Clay
            {10, 0x866043}, // Dirt/Jungle Wood
            {11, 0xB0B0B0}, // Stone Grey
            {12, 0x036FFC}, // Water
            {13, 0xC29976}, // Oak planks
            {14, 0xD9D9D9}, // Light Grey
            {15, 0xE06100}, // Orange concrete
            {16, 0xA9309F}, // Magenta Sand
            {17, 0x2389C6}, // Light blue concrete
            {18, 0xF0AF15}, // Yellow concrete
            {19, 0x5EA818}, // Lime concrete
            {20, 0xD5658E}, // Pink concrete
            {21, 0x36393D}, // Gray concrete
            {22, 0x7D7D73}, // Light gray concrete
            {23, 0x157788}, // Cyan concrete
            {24, 0x641F9C}, // Purple concrete
            {25, 0x2C2E8F}, // Blue concrete
            {26, 0x603B1F}, // Brown concrete
            {27, 0x495B24}, // Green concrete
            {28, 0x8E2020}, // Red concrete
            {29, 0x404040}, // Coal
            {30, 0xFFD700}, // Gold
            {31, 0x00FFFF}, // Diamond
            {32, 0x264389}, // Lapis
            {33, 0x00FF00}, // Emerald
            {34, 0x6A4C3C}, // Spruce
            {35, 0x9C1C1C}, // Nether Rack
            {36, 0xD1B2A1}, // White stained hardened clay
            {37, 0x9A935B}, // Orange grazed terracotta
            {38, 0xD064BF}, // Magenta grazed terracotta
            {39, 0x716C89}, // Light blue stained hardened clay
            {40, 0xEAC058}, // Yellow grazed terracotta
            {41, 0xEAC058}, // Light green grazed terracotta
            {42, 0xA14E4E}, // Pink stained hardened clay
            {43, 0x392A23}, // Gray stained hardened clay
            {44, 0x716C89}, // Light gray hardened terracotta
            {45, 0x565B5B}, // Cyan stained hardened clay
            {46, 0x764656}, // Purple stained hardened clay
            {47, 0x4A3B5B}, // Blue stained hardened clay
            {48, 0x4D3323}, // Brown hardened terracotta
            {49, 0x4C532A}, // Green hardened terracotta
            {50, 0x8F3D2E}, // Red hardened terracotta
            {51, 0x251610}, // Black hardened terracotta
        };

        int baseColor = 0x000000;
        auto it = colorIdToRGB.find(colorId);
        if (it != colorIdToRGB.end())
            baseColor = it->second;

        static const int intensityTable[6] = {255, 220, 180, 135, 100, 70};
        colorIntensity = std::clamp(colorIntensity, 0, 5);
        int intensity = intensityTable[colorIntensity];

        int r = ((baseColor >> 16) & 0xFF) * intensity / 255;
        int g = ((baseColor >> 8)  & 0xFF) * intensity / 255;
        int b = ( baseColor        & 0xFF) * intensity / 255;

        int a = (baseColor == 0x000000) ? 0 : int(std::round(std::clamp(alpha, 0.0f, 1.0f) * 255.0f));

        return (r << 24) | (g << 16) | (b << 8) | a;
    }

    int getColorRGBA(float alpha = 1.0f, int colorIntensity = 0) const
    {
        return getColorRGBA(mId, alpha, colorIntensity);
    }
};
MC_CHECK_SIZE(MaterialColor, 0x8);

} // namespace mc
