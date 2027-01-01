#include "Grass.h"

Grass::Grass(const Height height, const BladeSettings& bladeSettings, const GrassSettings& settings) 
: settings(settings), blade(bladeSettings){

	Generate(height);
	blade.vao.Bind();

	glGenBuffers(1, &instanceVBO);
	Upload();

	glEnableVertexAttribArray(4);
	glVertexAttribPointer(4, 3, GL_FLOAT, GL_FALSE, sizeof(GrassInstance), (void*)0);
	glVertexAttribDivisor(4, 1);

	glEnableVertexAttribArray(5);
	glVertexAttribPointer(5, 3, GL_FLOAT, GL_FALSE, sizeof(GrassInstance), (void*)(3 * sizeof(float)));
	glVertexAttribDivisor(5, 1);

	blade.vao.Unbind();
	glBindBuffer(GL_ARRAY_BUFFER, 0);
}


void Grass::Draw(Shader& shader, Camera& camera) {
	shader.Activate();
	blade.vao.Bind();

	camera.Matrix(shader, "camMatrix");
	glDrawElementsInstanced(GL_TRIANGLES, (GLsizei)blade.indices.size(),
		GL_UNSIGNED_INT, 0, (GLsizei)instances.size());
}


void Grass::Regenerate(const Height& heigth) {
	Generate(heigth);
	Upload();
	blade.Update(blade.settings);
	glBindBuffer(GL_ARRAY_BUFFER, 0);
}


void Grass::Delete() {
	blade.Delete();
	glDeleteBuffers(1, &instanceVBO);
}


void Grass::Generate(const Height& height) {

	const float twoPi = 6.28318530718f;

	// keeps cells within the area
	const float cellSize = std::max(0.005f, settings.cellSize);
	const int cells = std::max(1, (int)(settings.area / cellSize));
	const float cell = settings.area / cells;

	instances.clear();
	instances.reserve((size_t)cells * cells);

	std::mt19937 rng(settings.seed);
	std::uniform_real_distribution<float> random01(0.0f, 1.0f);

	// spawns one blade per cell in a random position inside the cell
	for (int j = 0; j < cells; j++)
	{
		for (int i = 0; i < cells; i++)
		{
			float x = -0.5f * settings.area + (i + random01(rng)) * cell;
			float z = -0.5f * settings.area + (j + random01(rng)) * cell;

			GrassInstance inst;
			inst.position = glm::vec3(x, height.GetHeight(x, z), z);   // the same function the terrain uses
			inst.yaw = random01(rng) * twoPi;
			inst.lean = random01(rng) * settings.maxLean;
			inst.scale = 1.0f + (2.0f * random01(rng) - 1.0f) * settings.heightVariation;

			instances.push_back(inst);
		}
	}
}
void Grass::Upload() {
	glBindBuffer(GL_ARRAY_BUFFER, instanceVBO);
	glBufferData(GL_ARRAY_BUFFER, instances.size() * sizeof(GrassInstance), instances.data(), GL_STATIC_DRAW);
}