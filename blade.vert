#version 330 core

layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNormal;
layout (location = 2) in vec3 aColor;

out vec3 color;

out vec3 Normal;
out vec3 curPos;

out float height;

uniform mat4 camMatrix;
uniform mat4 model;

uniform mat4 translation;
uniform mat4 rotation;
uniform mat4 scale;

void main(){
Normal = aNormal;

height = aPos.y;

gl_Position = camMatrix * vec4(aPos, 1.0);
color = aColor;
}