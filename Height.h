#ifndef HEIGHT_CLASS_H
#define HEIGHT_CLASS_H

#include <glm/glm/glm.hpp>
#include <cmath>

class Height
{
public:
	int seed;
	int octaves;
	float lacunarity;
	float gain;
	float frequency;

	Height(unsigned int seed, int octaves, float lacunarity, float gain, float frequency);

	float GetHeight(float x, float z) const;
	glm::vec3 GetNormal(float x, float z) const;

private:
	float Random(glm::vec2 vec) const;
	float Mix(float a, float b, float t) const;
	float Noise(float x, float z) const;
};

#endif
