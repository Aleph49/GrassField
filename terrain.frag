#version 330 core

out vec4 FragColor;
in vec3 color;

uniform vec3 green;
uniform vec3 brown;

in float height;

uniform float highHeight;
uniform float lowHeight;

void main(){



float t = smoothstep(lowHeight, highHeight, height);
vec3 col = mix(brown, green, t);

FragColor = vec4(col, 1.0);
}
