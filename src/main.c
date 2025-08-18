#include <stdio.h>
#include <stdlib.h>

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <cglm/cglm.h>

#include <shaders/shader.h>

void framebuffer_size_callback(GLFWwindow *window, int width, int height);

int main() {
	if( !glfwInit() )
	{
		printf("Failed to initialize GLFW\n");
		return -1;
	}

	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

	GLFWwindow* window = glfwCreateWindow(800, 600, "OpenGL Plotter", NULL, NULL);
	if ( !window ) {
		glfwTerminate();
		return -1;
	}

	glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
	glfwMakeContextCurrent(window);

	if ( !gladLoadGLLoader((GLADloadproc)glfwGetProcAddress) )	 {
		printf("Failed to initialize glad\n");
		return -1;
	}

	Shader_t *plotShader = malloc(sizeof(Shader_t));
	ShaderRead("../resources/shaders/plot.vert", "../resources/shaders/plot.frag", plotShader);

	glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
	
	while (!glfwWindowShouldClose(window)) {
		glClear(GL_COLOR_BUFFER_BIT);

		Shaderuse(*plotShader);

		glfwSwapBuffers(window);
		glfwPollEvents();
	}
	ShaderDelete(*plotShader);
	free(plotShader);

	glfwDestroyWindow(window);
	glfwTerminate();

	return 0;
}

void framebuffer_size_callback(GLFWwindow *window, int width, int height) {
	glViewport(0, 0, width, height);
}