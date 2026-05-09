#version 330 core
out vec4 FragColor;

in vec2 texCords;
uniform sampler2D diffuse0;
// uniform vec3 color;

void main() {
    // FragColor = vec4(1.0f, 1.0f, 1.0f, 1);
    FragColor = texture(diffuse0, texCords);
    
}
