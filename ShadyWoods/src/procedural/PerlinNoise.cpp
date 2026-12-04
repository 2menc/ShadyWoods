#include "procedural/PerlinNoise.h"

PerlinNoise::PerlinNoise(std::uint32_t seed) {
    reseed(seed);
}

void PerlinNoise::reseed(std::uint32_t seed) {
    seed_ = seed;
    perlin_.reseed(seed);
}

float PerlinNoise::noise(float x, float y) const {
    return static_cast<float>(perlin_.noise2D(x, y));
}

float PerlinNoise::fbm(float x, float y, int octaves, float persistence) const {
    return static_cast<float>(perlin_.normalizedOctave2D(x, y, octaves, persistence));
}