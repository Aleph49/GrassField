#version 330 core

out vec4 FragColor;

in vec3 color;
in vec3 Normal;
in vec3 curPos;

vec3 red = vec3(1.0, 0.0, 0.0);

void main(){

vec3 n = normalize(Normal);

if (!gl_FrontFacing)
		n = -n;

vec3 lightDir = normalize(vec3(0.5, 1.0, 0.3));
	float diffuse = max(dot(n, lightDir), 0.0);
	float light = 0.4 + 0.6 * diffuse; 

FragColor = vec4(red*light, 1.0);
}