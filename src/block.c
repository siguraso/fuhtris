#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
#include <glad/glad.h>

int currentX = 0, currentY = 0;

float startPosX = -0.36f, startPosY = 0.75f;

unsigned int textureId;
unsigned int blockShaderProgram;

const char* blockVertexShaderSource = "#version 330 core\n"
  "layout (location = 0) in vec3 Pos;\n"
  "layout (location = 1) in vec2 aTexCoord;\n"
  "out vec2 TexCoord;\n"
  "void main() { \n"
  " gl_Position = vec4(Pos, 1.0); \n"
  " TexCoord = aTexCoord;\n"
  "}\0\n";

const char* blockFragmentShaderSource = "#version 330 core\n"
  "out vec4 AssColor;\n"
  "in vec2 TexCoord;\n"
  "uniform sampler2D ourTexture;\n"
  "void main() {\n"
  " AssColor = texture(ourTexture, TexCoord);\n"
  "}\0\n";

void loadTexture() {
  glGenTextures(1, &textureId);
  glBindTexture(GL_TEXTURE_2D, textureId);

  // Set texture parameters
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
  glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

  // Load image
  int width, height, nrChannels;
  unsigned char* data = stbi_load(
    "/Users/sigurdandris/dev/CLionProjects/fuhtris/src/resources/textures/placeholder.jpg",
    &width, &height, &nrChannels, 0);
  if (data) {
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
    glGenerateMipmap(GL_TEXTURE_2D);
    printf("Texture loaded successfully: %dx%d\n", width, height);
  } else {
    printf("Failed to load texture\n");
  }
  stbi_image_free(data);

  glUseProgram(blockShaderProgram);
  glUniform1i(glGetUniformLocation(blockShaderProgram, "ourTexture"), 0);
}

void initTextureShaderProgram() {
  const unsigned int vertexShader = glCreateShader(GL_VERTEX_SHADER);
  glShaderSource(vertexShader, 1, &blockVertexShaderSource, NULL);
  glCompileShader(vertexShader);

  const unsigned int fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
  glShaderSource(fragmentShader, 1, &blockFragmentShaderSource, NULL);
  glCompileShader(fragmentShader);

  blockShaderProgram = glCreateProgram();
  glAttachShader(blockShaderProgram, vertexShader);
  glAttachShader(blockShaderProgram, fragmentShader);

  glLinkProgram(blockShaderProgram);

  // Clean up shaders after linking
  glDeleteShader(vertexShader);
  glDeleteShader(fragmentShader);

  // Load texture
  loadTexture();
}

void drawTextureAtCurrentPosition() {
  // Calculate the position based on the grid
  float x = startPosX + currentX * 0.06f; // 0.06f is the tile width
  float y = startPosY - currentY * 0.075f; // 0.075f is the tile height

  // Define quad vertices with texture coordinates
  float quadVertices[] = {
    // positions               // texture coords
    x + 0.06, y, 0.0f,         1.0f, 1.0f, // top right
    x + 0.06, y - 0.075, 0.0f, 1.0f, 0.0f, // bottom right
    x, y - 0.075, 0.0f,        0.0f, 0.0f, // bottom left
    x, y, 0.0f,                0.0f,1.0f // top left
  };
  unsigned int quadIndices[] = {
    0, 1, 3, // First triangle
    1, 2, 3 // Second triangle
  };

  // Generate and bind VAO, VBO, and EBO
  unsigned int VAO, VBO, EBO;
  glGenVertexArrays(1, &VAO);
  glGenBuffers(1, &VBO);
  glGenBuffers(1, &EBO);

  glBindVertexArray(VAO);

  glBindBuffer(GL_ARRAY_BUFFER, VBO);
  glBufferData(GL_ARRAY_BUFFER, sizeof(quadVertices), quadVertices, GL_STATIC_DRAW);

  glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
  glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(quadIndices), quadIndices, GL_STATIC_DRAW);

  // Set vertex attribute pointers
  // position attribute
  glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
  glEnableVertexAttribArray(0);
  // texture coord attribute
  glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
  glEnableVertexAttribArray(1);
  // Bind the texture
  glUseProgram(blockShaderProgram);
  glBindTexture(GL_TEXTURE_2D, textureId);
  glBindVertexArray(VAO);

  // Draw the quad
  glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

  // Unbind VAO
  glBindVertexArray(0);

  // Clean up (optional, if not reused)
  glDeleteBuffers(1, &VBO);
  glDeleteBuffers(1, &EBO);
  glDeleteVertexArrays(1, &VAO);
}
