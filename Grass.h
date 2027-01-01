#ifndef GRASS_CLASS_H
#define GRASS_CLASS_H

#include <vector>
#include <algorithm>
#include <glad/glad.h>
#include "VAO.h"
#include "VBO.h"
#include "EBO.h"
#include "Shader.h"
#include "Camera.h"
#include "Height.h"
#include "GrassBlade.h"

#include <random>


struct GrassSettings {
	float area = 10.0f;
	float cellSize = 0.3f;
	float heightVariation = 0.3f;
	float maxLean = 0.35f;
	int seed = 1;

};

struct GrassInstance {
	glm::vec3 position;
	float yaw;
	float lean;
	float scale;

};

class Grass {
	public:
		
		GrassSettings settings;
		GrassBlade blade;

		std::vector<GrassInstance> instances;

		Grass(const Height height, 
			const BladeSettings& bladeSettings = BladeSettings(),
			const GrassSettings& settings = GrassSettings());

		void Draw(Shader& shader, Camera& camera);
		void Regenerate(const Height& heigth);
		void Delete();

	private:
		GLuint instanceVBO = 0;

		void Generate(const Height& height);
		void Upload();
		
};

#endif
