#version 330 core
out vec4 AssColor;

in vec2 TexCoord;

uniform sampler2D ourTexture;

void main() {
    AssColor = texture(ourTexture, TexCoord);
}