#include "Height.h"

Height::Height(unsigned int seed, int octaves, float lacunarity, float gain) {
	Height::seed = seed;
	Height::octaves = octaves;
	Height::lacunarity = lacunarity;
	Height::gain = gain;
}

float Height::GetHeight(float x, float z) const {
	return sin(x)*cos(z);
}

glm::vec3 Height::GetNormal(float x, float z) const {
	const float e = 0.01f;  
	float dhdx = (GetHeight(x + e, z) - GetHeight(x - e, z)) / (2.0f * e);
	float dhdz = (GetHeight(x, z + e) - GetHeight(x, z - e)) / (2.0f * e);
	return glm::normalize(glm::vec3(-dhdx, 1.0f, -dhdz));

}

float Height::Noise(float x, float z) const {
	return 0.0f;
}