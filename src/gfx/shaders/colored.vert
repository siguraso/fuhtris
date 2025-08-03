#version 330 core

layout (location = 0) in vec2 Pos;
layout (location = 1) in vec2 aTexCoord;
layout (location = 2) in vec3 aColor;

out vec2 TexCoord;
out vec3 ourColor;

void main() {
    gl_Position = vec4(Pos, 0.0, 1.0);
    TexCoord = aTexCoord;
    ourColor = aColor;
}