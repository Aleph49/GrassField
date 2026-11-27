#ifndef HEIGHT_CLASS_H
#define HEIGHT_CLASS_H

#include <glm/glm/glm.hpp>

class Height
{
public:
	unsigned int seed;
	int octaves;
	float lacunarity;
	float gain;

	Height(unsigned int seed, int octaves, float lacunarity, float gain);

	float GetHeight(float x, float z) const;
	glm::vec3 GetNormal(float x, float z) const;

private:
	float Noise(float x, float z) const;
};

#endif
