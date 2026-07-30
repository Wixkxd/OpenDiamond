#pragma once

namespace we::rendering
{

struct Color
{
    float r, g, b, a;

    Color(float r, float g, float b, float a = 1.0f)
        : r(r), g(g), b(b), a(a)
    {
    }

    static Color Red() { return {1.0f, 0.0f, 0.0f}; }
    static Color Green() { return {0.0f, 1.0f, 0.0f}; }
    static Color Blue() { return {0.0f, 0.0f, 1.0f}; }
    static Color White() { return {1.0f, 1.0f, 1.0f}; }
    static Color Black() { return {0.0f, 0.0f, 0.0f}; }
};

} // namespace we::rendering
