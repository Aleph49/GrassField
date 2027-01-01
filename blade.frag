#version 330 core

out vec4 FragColor;
in vec3 color;

vec3 red = vec3(1.0, 0.0, 0.0);

void main(){

FragColor = vec4(red, 1.0);
}