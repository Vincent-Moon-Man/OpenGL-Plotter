#include <stdio.h>
#include <stdlib.h>

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <cglm/cglm.h>

#include <shaders/shader.h>

// Matrix Macro
#define MATRIX(x) {x, 0.0, 0.0, 0.0, 0.0, x, 0.0, 0.0, 0.0, 0.0, x, 0.0, 0.0, 0.0, 0.0, x}

// callbacks
void framebuffer_size_callback(GLFWwindow *window, int width, int height);
void mouse_button_callback(GLFWwindow *window, int button, int action, int mods); 

void plotPoint(float width, float height, float x, float y);
void simpleEquation(GLFWwindow *window);

// Make the lines for the origin
float origin[] = {
	// Verticies   // Colors
	-1.0f,  0.0f,  1.0f, 0.0f, 0.0f,
	 1.0f,  0.0f,  1.0f, 0.0f, 0.0f,

	 0.0f, -1.0f,  0.0f, 0.0f, 1.0f,
	 0.0f,  1.0f,  0.0f, 0.0f, 1.0f,
};

// Making the triangle to repeat around in a circle
float point[] = {
	// Verticies   // Colors
	 0.0f, 0.0f,   0.0f, 1.0f, 0.0f,

	-0.1f, 1.0f,   0.0f, 1.0f, 0.0f,

	 0.1f, 1.0f,   0.0f, 1.0f, 0.0f
};

vec3 pointPositions[1024];
int amountOfPoints = 0;
mat4 view = MATRIX(1);



int main() {
	// Initialize glfw
	if( !glfwInit() )
	{
		printf("Failed to initialize GLFW\n");
		return -1;
	}

	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

	// Make the main window
	GLFWwindow* window = glfwCreateWindow(800, 800, "OpenGL Plotter", NULL, NULL);
	if ( !window ) {
		glfwTerminate();
		return -1;
	}

	glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
	glfwSetMouseButtonCallback(window, mouse_button_callback);
	glfwMakeContextCurrent(window);

	// Initialize glad
	if ( !gladLoadGLLoader((GLADloadproc)glfwGetProcAddress) )	 {
		printf("Failed to initialize glad\n");
		return -1;
	}

	Shader_t *plotShader = malloc(sizeof(Shader_t));
	ShaderRead("../resources/shaders/plot.vert", "../resources/shaders/plot.frag", plotShader);

	// --------------------------- VAO's ---------------------------------------------------
	
	// Origin VAO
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

	// Point VAO
	unsigned int pointVAO, pointVBO;
	glGenVertexArrays(1, &pointVAO);
	glBindVertexArray(pointVAO);

	glGenBuffers(1, &pointVBO);
	glBindBuffer(GL_ARRAY_BUFFER, pointVBO);

	glBufferData(GL_ARRAY_BUFFER, sizeof(point), point, GL_STATIC_DRAW);

	glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void *)0);
	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void *)(2 * sizeof(float)));

	glEnableVertexAttribArray(0);
	glEnableVertexAttribArray(1);

	glBindBuffer(GL_ARRAY_BUFFER, 0);
	glBindVertexArray(0);

	// ---------------------------- MAIN ------------------------------------

	glClearColor(0.0f, 0.0f, 0.0f, 1.0f);

	mat4 model = MATRIX(1.0);
	unsigned int modelLocation = glGetUniformLocation(plotShader->program, "model");

	while (!glfwWindowShouldClose(window)) {
		glClear(GL_COLOR_BUFFER_BIT);

		Shaderuse(*plotShader);

		unsigned int viewLocation = glGetUniformLocation(plotShader->program, "view");
		glUniformMatrix4fv(viewLocation, 1, GL_FALSE, (float *)view);

		// Making of the origin
		glBindVertexArray(originVAO);

		mat4 model = MATRIX(1.0);
		glUniformMatrix4fv(modelLocation, 1, GL_FALSE, (float *)model);
		glDrawArrays(GL_LINES, 0, 4);

		// Making of the points

		glBindVertexArray(pointVAO);
		
		simpleEquation(window);

		for (int a = 0; a < amountOfPoints; a++) {
			for (int i = 0; i < 40; i++) {
				mat4 model = MATRIX(1.0);			
				glm_translate(model, pointPositions[a]);
				glm_rotate(model, glm_rad((365 / 40) * i), (vec3){0.0f, 0.0f, 1.0f});
				glm_scale(model, (vec3){0.01, 0.01, 1.0});
				
				glUniformMatrix4fv(modelLocation, 1, GL_FALSE, (float *)model);

				glDrawArrays(GL_TRIANGLES, 0, 6);
			}
		}

		// Swaping and taking in poll events
		glfwSwapBuffers(window);
		glfwPollEvents();

	}

	// Deletion
	ShaderDelete(*plotShader);
	free(plotShader);

	glfwDestroyWindow(window);
	glfwTerminate();

	return 0;
}

void framebuffer_size_callback(GLFWwindow *window, int width, int height) {
	// glViewport(0, 0, width, height);
}

void plotPoint(float width, float height, float x, float y) {
	// Convert to normalized OpenGL coordinates
	float xpos = (x / width);
	float ypos = (y / height);

	if (amountOfPoints < 1024) {
		pointPositions[amountOfPoints][0] = xpos;
		pointPositions[amountOfPoints][1] = ypos;
		pointPositions[amountOfPoints][2] = 0.0f;
		amountOfPoints++;
	}
}

void mouse_button_callback(GLFWwindow *window, int button, int action, int mods) {
	double xpos, ypos;
	glfwGetCursorPos(window, &xpos, &ypos);

	int height, width;
	glfwGetWindowSize(window, &width, &height);

	if (button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_PRESS) {
		plotPoint(width, height, xpos, ypos);
	}
	/* TODO: ADD PANNING */
}

void simpleEquation(GLFWwindow *window) {
	int width, height;

	glfwGetWindowSize(window, &width, &height);

	for (int i = 0; i < 1024.0f; i++) {
		float y = i;
		plotPoint(width, height, i, y);
	}
}