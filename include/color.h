#ifndef COLOR_H
#define COLOR_H

#include <cmath>

class Color {
private:
    float r;
    float g;
    float b;

public:
    constexpr Color(float r = 0, float g = 0, float b = 0) : r(r), g(g), b(b) { };

    constexpr float red() const { return r; }
    constexpr float green() const { return g; }
    constexpr float blue() const { return b; }

    constexpr int redInt() const { return (int)std::round(r * 255); }
    constexpr int greenInt() const { return (int)std::round(g * 255); }
    constexpr int blueInt() const { return (int)std::round(b * 255); }

    Color operator+(const Color &other) {
        return {r + other.r, g + other.g, b + other.b};
    }

    void operator+=(const Color &other) {
        r += other.r;
        g += other.g;
        b += other.b;
    }

    Color operator*(const Color &other) {
        return {r * other.r, g * other.g, b * other.b};
    }

    Color operator*(const float other) {
        return {r * other, g * other, b * other};
    }

    void clamp() {
        if (r < 0.0) r = 0.0;
        if (r > 1.0) r = 1.0;
        if (g < 0.0) g = 0.0;
        if (g > 1.0) g = 1.0;
        if (b < 0.0) b = 0.0;
        if (b > 1.0) b = 1.0;
    }

    void print() {
        printf("R: %.2f G: %.2f B: %.2f\n", r, g, b);
    }

};

#endif