#ifndef SHADER_H
#define SHADER_H

struct Shader {
  unsigned int id;
};

struct Shader *createShaderProgram(const char *vertexShaderFilePath,
                                   const char *fragmentShaderFilePath);

#endif // SHADER_H