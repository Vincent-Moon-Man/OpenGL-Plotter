#include <stdio.h>
#include <stdlib.h>

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <cglm/cglm.h>

#include <shaders/shader.h>

void framebuffer_size_callback(GLFWwindow *window, int width, int height);

float origin[] = {
	// Verticies   // Colors
	-1.0f,  0.0f,  1.0f, 0.0f, 0.0f,
	 1.0f,  0.0f,  1.0f, 0.0f, 0.0f,

	 0.0f, -1.0f,  0.0f, 0.0f, 1.0f,
	 0.0f,  1.0f,  0.0f, 0.0f, 1.0f,
};

float point[] = {
 0.0f, 0.0f, 0.0f, 1.0f, 0.0f,
-0.1f, 1.0f, 0.0f, 1.0f, 0.0f,
 0.1f, 1.0f, 0.0f, 1.0f, 0.0f
};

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

	unsigned int originVAO, originVBO;
	glGenVertexArrays(1, &originVAO);
	glBindVertexArray(originVAO);

	glGenBuffers(1, &originVBO);
	glBindBuffer(GL_ARRAY_BUFFER, originVBO);

	glBufferData(GL_ARRAY_BUFFER, sizeof(origin), origin, GL_STATIC_DRAW);

	glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void *)0);
	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void *)(2 * sizeof(float)));

	glEnableVertexAttribArray(0);
	glEnableVertexAttribArray(1);

	glBindBuffer(GL_ARRAY_BUFFER, 0);
	glBindVertexArray(0);

	unsigned int pointVAO, pointVBO;
	glGenVertexArrays(1, &pointVAO);
	glBindVertexArray(pointVAO);

	glGenBuffers(1, &pointVBO);
	glBindBuffer(GL_ARRAY_BUFFER, originVBO);

	glBufferData(GL_ARRAY_BUFFER, sizeof(point), point, GL_STATIC_DRAW);

	glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void *)0);
	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void *)(2 * sizeof(float)));

	glEnableVertexAttribArray(0);
	glEnableVertexAttribArray(1);

	glBindBuffer(GL_ARRAY_BUFFER, 0);
	glBindVertexArray(0);

	glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
	
	mat4 model = {
		1.0f, 0.0f, 0.0f, 0.0f,
		0.0f, 1.0f, 0.0f, 0.0f,
		0.0f, 0.0f, 1.0f, 0.0f,
		0.0f, 0.0f, 0.0f, 1.0f
	};

	unsigned int modelLocation = glGetUniformLocation(plotShader->program, "model");
	glUniformMatrix4fv(modelLocation, 1, GL_FALSE, (float *)model);

	while (!glfwWindowShouldClose(window)) {
		glClear(GL_COLOR_BUFFER_BIT);

		Shaderuse(*plotShader);

		glBindVertexArray(originVAO);

		glDrawArrays(GL_LINES, 0, 4);

		glBindVertexArray(pointVAO);

		for (int i = 0; i < 40; i++) {
			mat4 model = {
				1.0f, 0.0f, 0.0f, 0.0f,
				0.0f, 1.0f, 0.0f, 0.0f,
				0.0f, 0.0f, 1.0f, 0.0f,
				0.0f, 0.0f, 0.0f, 1.0f
			};
			
			glm_rotate(model, glm_rad((365 / 40) * i), (vec3){0.0f, 0.0f, 1.0f});
			glm_scale(model, (vec3){0.03, 0.03, 1.0});
			
			glUniformMatrix4fv(modelLocation, 1, GL_FALSE, (float *)model);

			glDrawArrays(GL_TRIANGLES, 0, 6);
		}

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