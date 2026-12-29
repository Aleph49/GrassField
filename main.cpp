#include <iostream>
#include <glad/glad.h>
#include <glm/glm/glm.hpp>
#include <stb/stb_image.h>
#include <GLFW/glfw3.h>

#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"

#include "Camera.h"
#include "Terrain.h"
#include "Height.h"
#include "GrassBlade.h"

void framebuffer_size_callback(GLFWwindow* window, int width, int height) {
	glViewport(0, 0, width, height);
}

const int screen_width = 600;
const int screen_hight = 600;

int main() {
	glfwInit();
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);


	// window qualities
	GLFWwindow* window = glfwCreateWindow(screen_width, screen_hight, "LearnOpenGL", NULL, NULL);

	if (window == NULL) {
		std::cout << "Failed to create GLFW window\n";
		glfwTerminate();
		return -1;
	}
	// create window
	glfwMakeContextCurrent(window);

	//gladLoadGL();

	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
		std::cout << "Failed to initialize GLAD\n";
		return -1;
	}

	IMGUI_CHECKVERSION();
	ImGui::CreateContext();
	ImGuiIO& io = ImGui::GetIO(); (void)io;
	ImGui::StyleColorsDark();
	ImGui_ImplGlfw_InitForOpenGL(window, true);
	ImGui_ImplOpenGL3_Init("#version 330");

	//create gl for window of given size
	glViewport(0, 0, screen_width, screen_hight);
	// resize the window
	glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);


	

	glm::vec3 green = { 0.0f, 1.0f, 0.0f };
	glm::vec3 brown = { 0.545f, 0.271f, 0.071f };




	Shader shaderTerrain("terrain.vert", "terrain.frag");
	Shader shaderBlade("grass.vert", "grass.frag");

	Height height(4, 7, 5, 0.5f, 0.5f);
	Terrain ground(height, 10, 2.0f);

	GrassBlade blade;

	glEnable(GL_DEPTH_TEST);

	//glEnable(GL_CULL_FACE);
	glCullFace(GL_BACK);
	glFrontFace(GL_CCW);

	Camera camera(screen_width, screen_hight, glm::vec3(0.0f, 0.0f, 2.0f));

	bool drawTerrain{true};
	bool verticesRegenerate{ false };
	shaderTerrain.Activate();
	glUniform3f(glGetUniformLocation(shaderTerrain.ID, "green"), green.x, green.y, green.z);
	glUniform3f(glGetUniformLocation(shaderTerrain.ID, "brown"), brown.x, brown.y, brown.z);

	while (!glfwWindowShouldClose(window)) {


		ImGui_ImplOpenGL3_NewFrame();
		ImGui_ImplGlfw_NewFrame();
		ImGui::NewFrame();

		ImGui::Begin("Terrain");
		ImGui::Checkbox("Draw terrain", &drawTerrain);
		
		ImGui::SliderInt("Octaves", &height.octaves, 1, 8);
		ImGui::SliderFloat("Gain", &height.gain, 0.1f, 0.9f);
		ImGui::SliderFloat("Lacunarity", &height.lacunarity, 1.0f, 10.0f);
		ImGui::SliderFloat("Frequency", &height.frequency, 0.1f, 1.0f);
		ImGui::SliderInt("Seed", &height.seed, 1, 20);

		if (ImGui::Button("Apply")) {
			verticesRegenerate = true;
		}
		
		ImGui::ColorEdit3("Green", glm::value_ptr(green));
		ImGui::ColorEdit3("Brown", glm::value_ptr(brown));
		
		ImGui::End();

		glClearColor(0.85f, 0.85f, 0.90f, 1.0f);


		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
		glDepthFunc(GL_LESS);

		if (!ImGui::GetIO().WantCaptureMouse){
			camera.Inputs(window);
		}
			
		camera.updateMatrix(45.0f, 0.1f, 100.0f);

		if (verticesRegenerate) {
			ground.RegenerateVertices(height);
			verticesRegenerate = false;
		}

		if(drawTerrain){
			ground.Draw(shaderTerrain, camera);
			blade.Draw(shaderBlade, camera);
		}

		shaderTerrain.Activate();
		glUniform3f(glGetUniformLocation(shaderTerrain.ID, "green"), green.x, green.y, green.z);
		glUniform3f(glGetUniformLocation(shaderTerrain.ID, "brown"), brown.x, brown.y, brown.z);

		
		ImGui::Render();
		ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

		glfwSwapBuffers(window);
		glfwPollEvents();
	}
	ground.Delete();
	blade.Delete();

	ImGui_ImplOpenGL3_Shutdown();
	ImGui_ImplGlfw_Shutdown();
	ImGui::DestroyContext();

	glfwTerminate();
	return 0;
}
