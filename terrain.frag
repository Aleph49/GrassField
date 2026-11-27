#version 330 core

out vec4 FragColor;
in vec3 color;

vec3 brown = vec3(0.545, 0.271, 0.071);
vec3 green = vec3(0.0, 1.0, 0.0);

in float height;

uniform float highHeight;
uniform float lowHeight;

void main(){



float t = smoothstep(lowHeight, highHeight, height);
vec3 col = mix(brown, green, t);

FragColor = vec4(col, 1.0);
}
