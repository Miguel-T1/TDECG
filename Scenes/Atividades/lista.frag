#version 330 core
in vec2 texCoord;
out vec4 fragment;
uniform sampler2D image;
uniform int textured;
uniform vec3 color;
void main() { fragment = textured != 0 ? texture(image,texCoord)*vec4(color,1.0) : vec4(color,1.0); }
