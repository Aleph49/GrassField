#include "Terrain.h"

Terrain::Terrain(const Height& height, int resolution, float size) {
	Terrain::resolution = resolution;
	Terrain::size = size;

	GenerateVertices(height);
	GenerateIndices();

	VAO.Bind();

	VBO VBO1(vertices);
	vboId = VBO1.ID;
	EBO EBO1(indices);

	VAO.LinkAttrib(VBO1, 0, 3, GL_FLOAT, sizeof(Vertex), (void*)0); // position
	VAO.LinkAttrib(VBO1, 1, 3, GL_FLOAT, sizeof(Vertex), (void*)(3 * sizeof(float))); // normal
	VAO.LinkAttrib(VBO1, 2, 3, GL_FLOAT, sizeof(Vertex), (void*)(6 * sizeof(float))); // color
	VAO.LinkAttrib(VBO1, 3, 2, GL_FLOAT, sizeof(Vertex), (void*)(9 * sizeof(float))); // tex
	VAO.Unbind();
}


void Terrain::Draw(Shader& shader, Camera& camera) {
	shader.Activate();

	glUniform1f(glGetUniformLocation(shader.ID, "lowHeight"), minHeight);
	glUniform1f(glGetUniformLocation(shader.ID, "highHeight"), maxHeight);

	VAO.Bind();

	camera.Matrix(shader, "camMatrix");
	glDrawElements(GL_TRIANGLES, indices.size(), GL_UNSIGNED_INT, 0);
}

void Terrain::Delete() {
	VAO.Delete();
}

void Terrain::GenerateVertices(const Height& height) {
	vertices.clear();
	vertices.reserve(resolution * resolution);

	minHeight = {0};
	maxHeight = {0};

	for (int j = 0; j < resolution; j++)
	{
		for (int i = 0; i < resolution; i++)
		{
			float x = i;
			float z = j;
			float y = height.GetHeight(x, z);

			Vertex vertex;
			vertex.position = glm::vec3(x, y, z);
			vertex.normal = height.GetNormal(x, z);
			vertex.color = glm::vec3(0, 0, 0);
			vertex.texUV = glm::vec2(1.0, 1.0);
			vertices.push_back(vertex);

			minHeight = std::min(minHeight, y);
			maxHeight = std::max(maxHeight, y);
		}
	}
}

void Terrain::RegenerateVertices(const Height& height) {
	Terrain::GenerateVertices(height);
	// bind vbo 
	glBindBuffer(GL_ARRAY_BUFFER, vboId);
	// upload vertices there
	glBufferSubData(GL_ARRAY_BUFFER, 0, vertices.size() * sizeof(Vertex), vertices.data());

}

void Terrain::GenerateIndices() {
	indices.clear();
	indices.reserve(6 * (resolution - 1) * (resolution - 1));

	for (int j = 0; j < resolution - 1; j++)
	{
		for (int i = 0; i < resolution - 1; i++)
		{
			GLuint a = j * resolution + i; 
			GLuint b = a + 1;
			GLuint c = a + resolution;
			GLuint d = c + 1;

			indices.push_back(a);
			indices.push_back(c);
			indices.push_back(d);

			indices.push_back(a);
			indices.push_back(d);
			indices.push_back(b);
		}
	}
}
