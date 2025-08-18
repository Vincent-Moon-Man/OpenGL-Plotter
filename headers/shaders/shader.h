#ifndef SHADER_H
#define SHADER_H

#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <stdlib.h>

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <cglm/cglm.h>

// Create a shader struct to put code and ID
typedef struct Shader {
    unsigned int program;
} Shader_t;

// Read Shader to struct
void ShaderRead(char *vertexPath, char *fragmentPath, Shader_t *shader);

// use/activate the shader
void Shaderuse(Shader_t shader);
void ShaderDelete(Shader_t shader);

// utility uniform functions
void ShadersetBool(Shader_t shader, const char *name, bool value);
void ShadersetInt(Shader_t shader, const char *name, int value);
void ShadersetFloat(Shader_t shader, const char *name, float value);
void ShadersetVec3(Shader_t shader, const char *name, float value1, float value2, float value3);

#endif