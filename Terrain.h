#ifndef TERRAIN_CLASS_H
#define TERRAIN_CLASS_H

#include <vector>
#include <algorithm>
#include <glad/glad.h>
#include "VAO.h"
#include "VBO.h"
#include "EBO.h"
#include "Shader.h"
#include "Camera.h"
#include "Height.h"


class Terrain
{
public:
	int resolution;
	float size;

	float minHeight;
	float maxHeight;

	int vboId;
	
	std::vector<Vertex> vertices;
	std::vector<GLuint> indices;
	VAO VAO;
	

	Terrain(const Height& height, int resolution, float size);

	void Draw(Shader& shader, Camera& camera);
	void RegenerateVertices(const Height& height);
	
	void Delete();

private:
	void GenerateVertices(const Height& height);
	void GenerateIndices();
};

#endif
