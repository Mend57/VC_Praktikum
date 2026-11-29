#version 330 core

layout (location = 0) in vec3 pos;
layout (location = 1) in vec3 normal;
layout (location = 2) in vec3 colorRGB;

out vec3 normalVS;
out vec3 colorVS;
out vec3 viewDir;
out vec3 lightDir;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;
uniform vec3 lightPosition;

void main(){
    colorVS = colorRGB;

    mat4 normalMat = transpose(inverse(view * model));
    normalVS = (normalMat * vec4(normal, 0.0)).xyz;

    vec4 P = view * model * vec4(pos, 1.0);
    vec4 lp = view * vec4(lightPosition, 1.0);
    lightDir = (lp - P).xyz;

    viewDir = -P.xyz;

    gl_Position = projection * P;
}
