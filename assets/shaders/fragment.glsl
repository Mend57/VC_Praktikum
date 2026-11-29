#version 330 core

in vec3 colorVS;
in vec3 positionVS;
in vec3 normalVS;

out vec4 color;

uniform float time;
uniform vec3 lightPosition;
uniform vec3 lightColor;
uniform vec3 viewPosition;

void main(){
    vec3 norm = normalize(normalVS);
    vec3 lightDir = normalize(lightPosition - positionVS);
    vec3 viewDir = normalize(viewPosition - positionVS);

    // Ambient
    vec3 ambient = 0.2 * lightColor;

    // Diffuse
    vec3 diffuse = max(dot(norm, lightDir), 0.0) * lightColor;

    //Specular
    vec3 reflectDir = reflect(-lightDir, norm);
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), 5.0);
    vec3 specular = spec * lightColor;

    color = vec4((ambient + diffuse + specular) * colorVS, 1.0);
}

