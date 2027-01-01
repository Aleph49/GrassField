#ifndef GRASSBLADE_CLASS_H
#define GRASSBLADE_CLASS_H

#include <vector>

#include <glad/glad.h>
#include "VAO.h"
#include "VBO.h"
#include "EBO.h"
#include "Shader.h"
#include "Camera.h"
#include "Height.h"
#include <algorithm>
#include <cmath>

struct BladeSettings {
	float height = 1.0f;
	float width = 0.4f;
	float sharpness = 0.3f;
	int segments = 7;
};

class GrassBlade {

public:

	BladeSettings settings;

	std::vector<Vertex> vertices;
	std::vector<GLuint> indices;

	VAO vao;

	GrassBlade(const BladeSettings& settings = BladeSettings());

	void Draw(Shader& shader, Camera& camera);
	void Update(const BladeSettings& settings);
	void Delete();

private:
	GLuint vboID = 0;
	GLuint eboID = 0;

	void Generate();

};

#endif 