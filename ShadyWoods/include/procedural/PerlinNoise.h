#pragma once

#include <cstdint>
#include <PerlinNoise.hpp>   // siv::PerlinNoise (MIT, header-only)

// Adapter over siv::PerlinNoise: the rest of the project only uses this
// interface, so the library can be replaced by changing this class only.
class PerlinNoise {
public:
    explicit PerlinNoise(std::uint32_t seed = 0);

    void reseed(std::uint32_t seed);
    std::uint32_t seed() const { return seed_; }

    // Single-octave noise at (x, y). Range [-1, 1].
    float noise(float x, float y) const;

    // Fractal Brownian motion normalized to [-1, 1]. Each octave doubles the
    // frequency and multiplies the amplitude by 'persistence'.
    float fbm(float x, float y, int octaves, float persistence = 0.5f) const;

private:
    std::uint32_t seed_ = 0;
    siv::PerlinNoise perlin_;
};