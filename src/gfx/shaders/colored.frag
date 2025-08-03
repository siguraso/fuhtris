#version 330 core
out vec4 AssColor;

in vec2 TexCoord;
in vec3 ourColor;

uniform sampler2D ourTexture;

void main() {
    AssColor = texture(ourTexture, TexCoord) * vec4(ourColor, 1.0);
}