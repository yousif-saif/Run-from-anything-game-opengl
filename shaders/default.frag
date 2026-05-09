#version 330 core
out vec4 FragColor;

in vec3 currentPos;
in vec3 Normal;
in vec3 color;
in vec2 texCords;

uniform sampler2D diffuse0;
uniform sampler2D specular0;
uniform mat4 scale;

uniform vec4 lightColor;
uniform vec3 lightPos;
uniform vec3 camPos;

uniform vec3 camOrientation;

vec4 lightPoint() {
    vec3 lightVec = lightPos - currentPos;
    float dist = length(lightVec);
    float a = 3.0;
    float b = 0.7;

    float inten = 1.0 / (a*dist*dist + b*dist+1.0);

    float ambient = 0.2;

    vec3 normal = normalize(Normal);
    vec3 lightDirection = normalize(lightVec);
    float diffuse = max(dot(normal, lightDirection), 0.0);

    float specularLight = 0.5;
    vec3 viewDirection = normalize(camPos - currentPos);
    vec3 reflectionDirection = reflect(-lightDirection, normal);
    float specAmount = pow(max(dot(viewDirection, reflectionDirection), 0.0), 16);

    float specular = specAmount * specularLight;

    return (texture(diffuse0, texCords) * lightColor * (diffuse * inten + ambient) + texture(specular0, texCords).r * specular * inten) * lightColor;

}



vec4 directionalLight() {
    float ambient = 0.2;

    vec3 normal = normalize(Normal);
    vec3 lightDirection = normalize(vec3(1.0, 1.0, 0.0));
    float diffuse = max(dot(normal, lightDirection), 0.0);

    float specularLight = 0.5;
    vec3 viewDirection = normalize(camPos - currentPos);
    vec3 reflectionDirection = reflect(-lightDirection, normal);
    float specAmount = pow(max(dot(viewDirection, reflectionDirection), 0.0), 16);
    float specular = specAmount * specularLight;

    return (texture(diffuse0, texCords) * lightColor * (diffuse + ambient) + texture(specular0, texCords).r * specular) * lightColor;


}



vec4 spotLight() {

    float outerCone = 0.9;
    float innerCone = 0.95;
    float ambient = 0.2;

    vec3 normal = normalize(Normal);
    vec3 lightDirection = normalize(lightPos - currentPos);
    float diffuse = max(dot(normal, lightDirection), 0.0);

    float specularLight = 0.5;
    vec3 viewDirection = normalize(camPos - currentPos);
    vec3 reflectionDirection = reflect(-lightDirection, normal);
    float specAmount = pow(max(dot(viewDirection, reflectionDirection), 0.0), 16);
    float specular = specAmount * specularLight;

    float angle = dot(vec3(0.0, -1.0, 0.0), -lightDirection);
    float inten = clamp((angle - outerCone) / (innerCone - outerCone), 0.0, 1.0);


    return (texture(diffuse0, texCords) * lightColor * (diffuse * inten + ambient) + texture(specular0, texCords).r * specular * inten) * lightColor;


}


void main() { 
    
    // FragColor = lightPoint();
    FragColor = texture(diffuse0, texCords);

};