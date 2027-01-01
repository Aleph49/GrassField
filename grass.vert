#version 330 core

layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNormal;
layout (location = 2) in vec3 aColor;
layout (location = 3) in vec2 aTex;
layout (location = 4) in vec3 aOffset;   
layout (location = 5) in vec3 aParams; 

out vec3 color;
out vec3 Normal;
out vec3 curPos;

uniform mat4 camMatrix;


void main(){

vec3 p = aPos;
vec3 n = aNormal;

p.y *= aParams.z;

float cl = cos(aParams.y);
float sl = sin(aParams.y);
p = vec3(p.x, cl * p.y - sl * p.z, sl * p.y + cl * p.z);
n = vec3(n.x, cl * n.y - sl * n.z, sl * n.y + cl * n.z);

float cy = cos(aParams.x);
float sy = sin(aParams.x);
p = vec3(cy * p.x + sy * p.z, p.y, -sy * p.x + cy * p.z);
n = vec3(cy * n.x + sy * n.z, n.y, -sy * n.x + cy * n.z);

color = aColor;
curPos = p + aOffset;
Normal = n;

gl_Position = camMatrix * vec4(curPos, 1.0);

}