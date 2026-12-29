#ifndef GRASS_H
#define GRASS_H

#include <vector>
#include <algorithm>
#include <glad/glad.h>
#include "VAO.h"
#include "VBO.h"
#include "EBO.h"
#include "Shader.h"
#include "Camera.h"
#include "Height.h"

class Grass {
	public:
		
		glm::vec3 position;

		
		VAO VAO;

		Grass(glm::vec3 position);

		void Draw();
		void Delete();

	private:
		void Instantiate();
		void GenerateIndices();
		


};

#endif
