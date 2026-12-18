#include "MathUtils.hpp"
#include <random>
static std::mt19937& rng() {
    static std::mt19937 gen(std::random_device{}());
    return gen;
}
float MathUtils::random(float min, float max) {
    std::uniform_real_distribution<float> dist(min, max);
    return dist(rng());
}
int MathUtils::random(int min, int max) {
    if (min >= max) return min;
    std::uniform_int_distribution<int> dist(min, max);
    return dist(rng());
}
