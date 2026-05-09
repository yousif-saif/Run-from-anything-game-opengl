#version 330 core
layout (location = 0) in vec3 aPos;
layout (location = 3) in vec2 aTex;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;
uniform mat4 camMatrix;

out vec2 texCords;

void main() {
    texCords = aTex;
    gl_Position = camMatrix * model * vec4(aPos, 1.0);
    
};

