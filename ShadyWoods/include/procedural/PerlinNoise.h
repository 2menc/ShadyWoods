#pragma once

#include <array>
#include <cstdint>

// 2D Perlin gradient noise, shared by the terrain and the forest generator.
// Values lie in [-1, 1] and change smoothly: nearby points get similar values.
class PerlinNoise {
public:
    explicit PerlinNoise(std::uint32_t seed = 0);

    // Rebuilds the permutation table from a new seed.
    void reseed(std::uint32_t seed);
    std::uint32_t seed() const { return seed_; }

    // Single-octave noise at (x, y). Range [-1, 1].
    float noise(float x, float y) const;

    // Fractal Brownian motion: sum of 'octaves' noise layers. Each layer has
    // the frequency multiplied by 'lacunarity' and the amplitude by 'gain'.
    float fbm(float x, float y, int octaves,
              float lacunarity = 2.0f, float gain = 0.5f) const;

private:
    std::uint32_t seed_ = 0;
    // 256 shuffled values repeated twice, to avoid index wrapping.
    std::array<int, 512> permutation_{};

    // Smoothstep curve 6t^5 - 15t^4 + 10t^3.
    static float fade(float t);
    static float lerp(float a, float b, float t);
    // Dot product between a pseudo-random gradient (from 'hash') and (x, y).
    static float gradient(int hash, float x, float y);
};
