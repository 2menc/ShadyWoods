#include "procedural/PerlinNoise.h"

PerlinNoise::PerlinNoise(std::uint32_t seed) {
    reseed(seed);
}

void PerlinNoise::reseed(std::uint32_t seed) {
    seed_ = seed;
    // TODO: fill permutation_ with 0..255, shuffle it with a generator seeded
    //       by 'seed' and duplicate it in the second half.
}

float PerlinNoise::noise(float x, float y) const {
    // TODO: find the grid cell, compute the four corner gradients,
    //       blend them with fade() and lerp().
    (void)x; (void)y;
    return 0.0f;
}

float PerlinNoise::fbm(float x, float y, int octaves,
                       float lacunarity, float gain) const {
    // TODO: accumulate 'octaves' calls to noise() and normalize the result.
    (void)x; (void)y; (void)octaves; (void)lacunarity; (void)gain;
    return 0.0f;
}

float PerlinNoise::fade(float t) {
    // TODO: return t * t * t * (t * (t * 6 - 15) + 10).
    (void)t;
    return 0.0f;
}

float PerlinNoise::lerp(float a, float b, float t) {
    // TODO: return a + t * (b - a).
    (void)b; (void)t;
    return a;
}

float PerlinNoise::gradient(int hash, float x, float y) {
    // TODO: pick one of the gradient directions from the low bits of 'hash'.
    (void)hash; (void)x; (void)y;
    return 0.0f;
}
