// Random.h — small helpers for random numbers.
//
// Modern C++ random numbers come in two parts (from the <random> header):
//   * an ENGINE that produces raw random bits (std::mt19937, the "Mersenne Twister"),
//   * a DISTRIBUTION that shapes those bits into the range you want.
// We keep ONE engine for the whole program and hand out numbers through
// these functions, so the rest of the code never has to think about it.
#pragma once

#include <random>

namespace rng {

// "inline" lets this function live in a header that many .cpp files include
// without the linker complaining about duplicate definitions.
// The engine is a function-local "static": created the first time this runs,
// then reused forever after. std::random_device gives it a different seed
// every launch, so each game plays out differently.
inline std::mt19937& engine()
{
    static std::mt19937 instance{std::random_device{}()};
    return instance;
}

// A random float in [min, max).
inline float range(float min, float max)
{
    std::uniform_real_distribution<float> dist{min, max};
    return dist(engine());
}

// A random int in [min, max] (both ends included).
inline int range(int min, int max)
{
    std::uniform_int_distribution<int> dist{min, max};
    return dist(engine());
}

// True with the given probability (0.25f = a 25% chance).
inline bool chance(float probability)
{
    return range(0.0f, 1.0f) < probability;
}

}  // namespace rng
