#include "GrassBlade.h"

#include <algorithm>
#include <cmath>

GrassBlade::GrassBlade(const BladeSettings& settings) : settings(settings) {
	Generate();

	vao.Bind();
	VBO vbo(vertices);
	EBO ebo(indices);

	vboID = vbo.ID;
	eboID = ebo.ID;

	vao.LinkAttrib(vbo, 0, 3, GL_FLOAT, sizeof(Vertex), (void*)0);                   // position
	vao.LinkAttrib(vbo, 1, 3, GL_FLOAT, sizeof(Vertex), (void*)(3 * sizeof(float))); // normal
	vao.LinkAttrib(vbo, 2, 3, GL_FLOAT, sizeof(Vertex), (void*)(6 * sizeof(float))); // color
	vao.LinkAttrib(vbo, 3, 2, GL_FLOAT, sizeof(Vertex), (void*)(8 * sizeof(float))); // color

	vao.Unbind();
	vbo.Unbind();
	ebo.Unbind();
}

void GrassBlade::Draw(Shader& shader, Camera& camera) {
	shader.Activate();
	vao.Bind();

	camera.Matrix(shader, "camMatrix");
	glDrawElements(GL_TRIANGLES, indices.size(), GL_UNSIGNED_INT, 0);
}

void GrassBlade::Update(const BladeSettings& settings) {
	GrassBlade::settings = settings;
	Generate();

	vao.Bind();

	glBindBuffer(GL_ARRAY_BUFFER, vboID);
	glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(Vertex), vertices.data(), GL_STATIC_DRAW);

	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, eboID);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(GLuint), indices.data(), GL_STATIC_DRAW);

	vao.Unbind();
	glBindBuffer(GL_ARRAY_BUFFER, 0);
}

void GrassBlade::Generate() {
	const int n = std::max(1, settings.segments);
	const float sharpness = std::max(0.05f, settings.sharpness);

	vertices.clear();
	indices.clear();
	vertices.reserve(2 * n + 1);
	indices.reserve(6 * (n - 1) + 3);

	const glm::vec3 baseColor(0.05f, 0.25f, 0.05f);
	const glm::vec3 tipColor(0.45f, 0.75f, 0.20f);
	const glm::vec3 normal(0.0f, 0.0f, 1.0f);

	// 
	for (int k = 0; k < n; k++)
	{

		float t = 1.0f - pow(1.0f - ((float)k/n), 2.0f);
		float y = t * settings.height;

		
		float halfWidth = 0.5f * settings.width * std::pow(1.0f - t, sharpness);
		glm::vec3 color = glm::mix(baseColor, tipColor, t);

		Vertex left;
		left.position = glm::vec3(-halfWidth, y, 0.0f);
		left.normal = normal;
		left.color = color;
		left.texUV = glm::vec2(0.0f, t);

		Vertex right;
		right.position = glm::vec3(halfWidth, y, 0.0f);
		right.normal = normal;
		right.color = color;
		right.texUV = glm::vec2(1.0f, t);

		vertices.push_back(left); 
		vertices.push_back(right);  
	}

	Vertex tip;
	tip.position = glm::vec3(0.0f, settings.height, 0.0f);
	tip.normal = normal;
	tip.color = tipColor;
	tip.texUV = glm::vec2(0.5f, 1.0f);
	vertices.push_back(tip);

	for (int k = 0; k < n - 1; k++)
	{
		GLuint l0 = 2 * k;
		GLuint r0 = 2 * k + 1;
		GLuint l1 = 2 * k + 2;
		GLuint r1 = 2 * k + 3;

		indices.push_back(l0);
		indices.push_back(r0);
		indices.push_back(r1);

		indices.push_back(l0);
		indices.push_back(r1);
		indices.push_back(l1);
	}

	// Tip triangle
	indices.push_back(2 * (n - 1));
	indices.push_back(2 * (n - 1) + 1);
	indices.push_back(2 * n);


}


void GrassBlade::Delete() {
	vao.Delete();
	glDeleteBuffers(1, &vboID);
	glDeleteBuffers(1, &eboID);
}
	
