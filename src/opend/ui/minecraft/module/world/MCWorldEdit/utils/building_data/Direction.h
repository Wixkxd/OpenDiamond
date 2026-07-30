#pragma once

#include <cstdint>


namespace we::bd
{

enum class Direction : uint8_t {
    NONE    = 0b00000000,
    UP      = 0b00000001,
    DOWN    = 0b00000010,
    NORTH   = 0b00000100, // 北
    SOUTH   = 0b00001000, // 南
    WEST    = 0b00010000, // 西
    EAST    = 0b00100000, // 東
    APPLY_FACING = 0b01000000
};

constexpr Direction operator|(Direction a, Direction b)
{
    return static_cast<Direction>(static_cast<uint8_t>(a) | static_cast<uint8_t>(b));
}

constexpr Direction& operator|=(Direction& a, Direction b)
{
    a = a | b;
    return a;
}

constexpr bool operator&(Direction a, Direction b)
{
    return (static_cast<uint8_t>(a) & static_cast<uint8_t>(b)) != 0;
}

inline Direction rotateDirectionXZ(Direction dir, float angle) // TODO: ゴミ作り直し
{
    const uint8_t y_flags = (uint8_t) (Direction::UP | Direction::DOWN);
    bool preservedY = ((uint8_t) dir & y_flags) != 0;
    bool applyFacing = (dir & Direction::APPLY_FACING) != 0;

    uint8_t xz = (uint8_t) dir & 0x0F;

    if      (xz & (uint8_t) Direction::EAST ) { xz &= ~(uint8_t) Direction::EAST ; xz |= (uint8_t) Direction::SOUTH; }
    else if (xz & (uint8_t) Direction::SOUTH) { xz &= ~(uint8_t) Direction::SOUTH; xz |= (uint8_t) Direction::WEST ; }
    else if (xz & (uint8_t) Direction::WEST ) { xz &= ~(uint8_t) Direction::WEST ; xz |= (uint8_t) Direction::NORTH; }
    else if (xz & (uint8_t) Direction::NORTH) { xz &= ~(uint8_t) Direction::NORTH; xz |= (uint8_t) Direction::EAST ; }

    Direction result = (Direction) xz;
    if (preservedY)  result = (Direction) ((uint8_t) result | y_flags);
    if (applyFacing) result = (Direction) ((uint8_t) result | (uint8_t) Direction::APPLY_FACING);

    return result;
}

} // namespace we::bd
