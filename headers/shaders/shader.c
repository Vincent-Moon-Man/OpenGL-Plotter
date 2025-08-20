#include "shader.h"

void ShaderRead(char *vertexPath, char *fragmentPath, Shader_t *shader) {
    // Make a pointer pointing to 1024 characters
    const GLchar *fragmentCode = malloc(sizeof(char) * 1024);
    const GLchar *vertexCode = malloc(sizeof(char) * 1024);
    
    // Make the File variables to read from
    FILE *vertexFile = fopen(vertexPath, "r");
    FILE *fragmentFile = fopen(fragmentPath, "r");

    // Make the line variables as line bufferes while going through the file
    const GLchar vertexLine[512];
    const GLchar fragmentLine[512];

    // Get the size for debugging
    size_t vertexSize = 0;
    size_t fragmentSize = 0;

    // Go through everyline and put them in the code variables
    
    /* 
    The first line has a weird bug where gets a random character as the first character
    to fix copy the first line then append the others
    */

    while (fgets(vertexLine, 512, vertexFile)) {
        if (vertexSize == 0) {
            strcpy(vertexCode, vertexLine);
        } else {
            strcat(vertexCode, vertexLine);
        }
        vertexSize++;
    }

    while (fgets(fragmentLine, 512, fragmentFile)) {
        if (fragmentSize == 0) {
            strcpy(fragmentCode, fragmentLine);
        } else {
            strcat(fragmentCode, fragmentLine);
        }
        fragmentSize++;
    }

    // Close the variables since we copyed them into fragment line
    fclose(vertexFile);
    fclose(fragmentFile);

    // Make the variables and also debugging
    unsigned int vertex, fragment;
    int success;
    char infolog[512];

    // Compile the shaders
    vertex = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertex, 1, &vertexCode, NULL);
    glCompileShader(vertex);
    
    fragment = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragment, 1, &fragmentCode, NULL);
    glCompileShader(fragment);

    // Get errors if there is any
    glGetShaderiv(vertex, GL_COMPILE_STATUS, &success);
    if (!success) {
        glGetShaderInfoLog(vertex, 512, NULL, infolog);
        printf("%s\n", infolog);
    }

    glGetShaderiv(fragment, GL_COMPILE_STATUS, &success);
    if (!success) {
        glGetShaderInfoLog(fragment, 512, NULL, infolog);
        printf("%s\n", infolog);
    }

    // Make the program and attach the shaders
    shader->program = glCreateProgram();
    glAttachShader(shader->program, vertex);
    glAttachShader(shader->program, fragment);
    glLinkProgram(shader->program);

    // Delete the shaders after attaching them to free memory
    free(fragmentCode);
    free(vertexCode);
    glDeleteShader(vertex);
    glDeleteShader(fragment);
}

// use/activate the shader
void Shaderuse(Shader_t shader) {
    glUseProgram(shader.program);
}

// Delete the shader
void ShaderDelete(Shader_t shader) {
    glDeleteProgram(shader.program);
}

// utility uniform functions
void ShadersetBool(Shader_t shader, const char *name, bool value) {
    glUniform1i(glGetUniformLocation(shader.program, name), (int)value);
}
void ShadersetInt(Shader_t shader, const char *name, int value) {
    glUniform1i(glGetUniformLocation(shader.program, name), value);
}
void ShadersetFloat(Shader_t shader, const char *name, float value) {
    glUniform1f(glGetUniformLocation(shader.program, name), value);
}
void ShadersetVec3(Shader_t shader, const char *name, float value1, float value2, float value3) {
    glUniform3fv(glGetUniformLocation(shader.program, name), sizeof(vec3), (vec3){1.0f, 1.0f, 1.0f});
}