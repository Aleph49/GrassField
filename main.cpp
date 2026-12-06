#include <iostream>
#include <glad/glad.h>
#include <glm/glm/glm.hpp>
#include <stb/stb_image.h>
#include <GLFW/glfw3.h>

#include "Camera.h"
#include "Terrain.h"
#include "Height.h"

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
	//create gl for window of given size
	glViewport(0, 0, screen_width, screen_hight);
	// resize the window
	glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);


	Shader shaderTerrain("terrain.vert", "terrain.frag");

	Height height(4, 20, 50, 0.5);
	Terrain ground(height, 100, 2.0);

	glEnable(GL_DEPTH_TEST);

	//glEnable(GL_CULL_FACE);
	glCullFace(GL_BACK);
	glFrontFace(GL_CCW);

	Camera camera(screen_width, screen_hight, glm::vec3(0.0f, 0.0f, 2.0f));

	

	
	while (!glfwWindowShouldClose(window)) {

		glClearColor(0.85f, 0.85f, 0.90f, 1.0f);


		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
		glDepthFunc(GL_LESS);

		camera.Inputs(window);
		camera.updateMatrix(45.0f, 0.1f, 100.0f);

		ground.Draw(shaderTerrain, camera);

		

		glfwSwapBuffers(window);
		glfwPollEvents();
	}
	ground.Delete();

	glfwTerminate();
	return 0;
}