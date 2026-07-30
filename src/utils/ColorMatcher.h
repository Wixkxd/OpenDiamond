#pragma once

#include <algorithm> // std::abs
#include <cmath>
#include <cstdint>
#include <limits>
#include <vector>

class ColorMatcher
{
public:
    // Adds a color with an associated ID to the list
    inline void addColor(int id, uint32_t color)
    {
        colors.push_back({id, color});
    }

    // Finds the ID of the color closest to the target color
    inline int findClosestColor(uint32_t targetColor) const
    {
        auto [targetR, targetG, targetB, targetA] = extractRGBA(targetColor);

        if (targetA == 0)
            return 0; // Fully transparent, no match

        int closestId = -1;
        double smallestDiff = std::numeric_limits<double>::max();

        for (const auto &colorPair : colors)
        {
            auto [r, g, b, a] = extractRGBA(colorPair.second);

            if (a == 0)
                continue; // Skip fully transparent colors

            // Calculate the color difference using Euclidean distance
            double colorDiff = std::sqrt(
                    std::pow(static_cast<int>(targetR) - r, 2) +
                    std::pow(static_cast<int>(targetG) - g, 2) +
                    std::pow(static_cast<int>(targetB) - b, 2));

            // Check if this color is closer
            if (colorDiff < smallestDiff)
            {
                smallestDiff = colorDiff;
                closestId = colorPair.first;
            }
        }

        return closestId;
    }

private:
    std::vector<std::pair<int, uint32_t>> colors;

    // Helper function to extract RGBA components from a 32-bit color
    inline std::tuple<uint8_t, uint8_t, uint8_t, uint8_t> extractRGBA(uint32_t color) const
    {
        uint8_t r = (color >> 24) & 0xFF;
        uint8_t g = (color >> 16) & 0xFF;
        uint8_t b = (color >> 8) & 0xFF;
        uint8_t a = (color >> 0) & 0xFF;
        return {r, g, b, a};
    }
};
