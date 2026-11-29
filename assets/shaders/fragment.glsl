#version 330 core

in vec3 colorVS;
in vec3 normalVS;
in vec3 lightDir;
in vec3 viewDir;

out vec4 color;

uniform vec3 lightColor;

void main(){
    // Normalize vectors
    vec3 N = normalize(normalVS);
    vec3 L = normalize(lightDir);

    // Diffuse component
    float cosa = max(0.0, dot(N, L));
    vec3 diffuseTerm = colorVS * lightColor * cosa;

    // Specular component
    vec3 V = normalize(viewDir);
    vec3 R = normalize(reflect(-L, N));

    float cosBeta = max(0.0, dot(R, V));
    float matShininess = 20.0;
    float cosBetak = pow(cosBeta, matShininess);

    vec3 matSpecular = vec3(1.0);
    vec3 specularTerm = matSpecular * lightColor * cosBetak;

    // Ambient component
    float ambientStrength = 0.2;
    vec3 ambientColor = colorVS;
    vec3 ambientTerm = ambientColor * lightColor * ambientStrength;

    color = vec4((diffuseTerm + specularTerm + ambientTerm), 1.0);
}

