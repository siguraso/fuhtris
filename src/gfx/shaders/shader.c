#include <glad/glad.h>
#include <stdlib.h>
#include <stdio.h>

int createShaderProgram(const char* vertexShaderFilePath, const char* fragmentShaderFilePath) {
    // Load vertex shader source code
    FILE* vertexFile = fopen(vertexShaderFilePath, "r");

    if (!vertexFile) {
        fprintf(stderr, "Failed to open vertex shader file: %s\n", vertexShaderFilePath);
        return -1;
    }

    // Get file size and read the content
    fseek(vertexFile, 0, SEEK_END);
    long vertexFileSize = ftell(vertexFile);
    fseek(vertexFile, 0, SEEK_SET);
    char* vertexShaderSource = malloc(vertexFileSize + 1);
    fread(vertexShaderSource, 1, vertexFileSize, vertexFile);
    vertexShaderSource[vertexFileSize] = '\0';
    fclose(vertexFile);

    // Load fragment shader source code
    FILE* fragmentFile = fopen(fragmentShaderFilePath, "r");
    if (!fragmentFile) {
        fprintf(stderr, "Failed to open fragment shader file: %s\n", fragmentShaderFilePath);
        free(vertexShaderSource);
        return -1;
    }

    // Get file size and read the content
    fseek(fragmentFile, 0, SEEK_END);
    long fragmentFileSize = ftell(fragmentFile);
    fseek(fragmentFile, 0, SEEK_SET);
    char* fragmentShaderSource = malloc(fragmentFileSize + 1);
    fread(fragmentShaderSource, 1, fragmentFileSize, fragmentFile);
    fragmentShaderSource[fragmentFileSize] = '\0';
    fclose(fragmentFile);

    // Create and compile shaders
    unsigned int vertexShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertexShader, 1, (const char**)&vertexShaderSource, NULL);
    glCompileShader(vertexShader);

    unsigned int fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentShader, 1, (const char**)&fragmentShaderSource, NULL);
    glCompileShader(fragmentShader);

    // Create shader program and link shaders
    unsigned int shaderProgram = glCreateProgram();
    glAttachShader(shaderProgram, vertexShader);
    glAttachShader(shaderProgram, fragmentShader);
    glLinkProgram(shaderProgram);

    // Clean up shaders after linking
    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    free(vertexShaderSource);
    free(fragmentShaderSource);

    return shaderProgram;
}
