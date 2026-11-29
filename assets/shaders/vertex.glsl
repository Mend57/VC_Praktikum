#version 330 core

layout (location = 0) in vec3 pos;
layout (location = 1) in vec3 normal;
layout (location = 2) in vec3 colorRGB;

out vec3 positionVS;
out vec3 normalVS;
out vec3 colorVS;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

void main(){
    vec4 worldPosition = model * vec4(pos.x, pos.y, pos.z, 1.0);

    positionVS = worldPosition.xyz;
    normalVS = mat3(transpose(inverse(model))) * normal;
    colorVS = colorRGB;

    gl_Position = projection * view * worldPosition;
}
