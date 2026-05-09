#version 330 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNormal;
layout (location = 2) in vec3 aColor;
layout (location = 3) in vec2 aTex;

uniform mat4 camMatrix;
uniform mat4 model;
uniform mat4 rotation;
uniform mat4 translation;
uniform mat4 scale;


out vec3 currentPos;
out vec3 Normal;
out vec3 color;
out vec2 texCords;

void main() {
    currentPos = vec3(model * translation * -rotation * scale * vec4(aPos, 1.0));
    Normal = aNormal;
    color = aColor;
    texCords = mat2(0.0, -1.0, 1.0, 0.0) * aTex;
    gl_Position = camMatrix * vec4(currentPos, 1.0);


};

