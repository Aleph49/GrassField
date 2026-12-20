#include "Height.h"

Height::Height(unsigned int seed, int octaves, float lacunarity, float gain, float frequency) {
	Height::seed = seed;
	Height::octaves = octaves;
	Height::lacunarity = lacunarity;
	Height::gain = gain;
    Height::frequency = frequency;
}

float Height::GetHeight(float x ,float z) const {
    x *= frequency;
    z *= frequency;

    float value = 0.0f;
    float amplitude = 0.5f;
   
    for (int i = 0; i < octaves; i++) {
        value += amplitude * Noise(x, z);

        float sx = (seed % 100) * 1.37f;
        float sz = (seed % 100) * 2.11f;
        x *= lacunarity;
        z *= lacunarity;
        amplitude *= gain;
    }  

    return value;
}

glm::vec3 Height::GetNormal(float x, float z) const {
	const float e = 0.01f;  
	float dhdx = (GetHeight(x + e, z) - GetHeight(x - e, z)) / (2.0f * e);
	float dhdz = (GetHeight(x, z + e) - GetHeight(x, z - e)) / (2.0f * e);
	return glm::normalize(glm::vec3(-dhdx, 1.0f, -dhdz));

}

float Height::Random(glm::vec2 vec) const {
    int x = vec.x;
    unsigned int h = static_cast<unsigned int>(x) * 374761393u
        + static_cast<unsigned int>(vec.y) * 668265263u
        + seed * 2246822519u;
    h = (h ^ (h >> 13)) * 1274126177u;
    h ^= (h >> 16);
    return (h & 0xFFFFFFu) / 16777215.0f;
}

float Height::Mix(float a, float b, float t) const {
    return a * (1.0f - t) + b * t; 
}

float Height::Noise(float x, float z) const {
    glm::vec2 i = glm::vec2{ std::floor(x), std::floor(z) };
    glm::vec2 f = glm::vec2{
        x - std::floor(x),
        z - std::floor(z)
    };

    float a = Random(i);
    float b = Random(i + glm::vec2(1.0f, 0.0f));
    float c = Random(i + glm::vec2(0.0f, 1.0f));
    float d = Random(i + glm::vec2(1.0f, 1.0f));

    glm::vec2 u = f * f * (3.0f - 2.0f * f);

    return Mix(a, b, u.x) +
        (c - a) * u.y * (1.0 - u.x) +
        (d - b) * u.x * u.y;
}