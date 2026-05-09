#include "../header/Mesh.h"

using namespace std;

Mesh::Mesh(vector<Vertex> vertices, vector<GLuint> indices, vector<Texture> textures) {
    Mesh::vertices = vertices;
    Mesh::indices = indices;
    Mesh::textures = textures;


    VAO1.Bind();

    VBO VBO1(vertices);
    EBO EBO1(indices);

    // VAO1.LinkAttrib(VBO1, 0);
	VAO1.LinkAttrib(VBO1, 0, 3, GL_FLOAT, sizeof(Vertex), (void*)0);
	VAO1.LinkAttrib(VBO1, 1, 3, GL_FLOAT, sizeof(Vertex), (void*)(6 * sizeof(float)));
	VAO1.LinkAttrib(VBO1, 2, 3, GL_FLOAT, sizeof(Vertex), (void*)(3 * sizeof(float)));
	VAO1.LinkAttrib(VBO1, 3, 2, GL_FLOAT, sizeof(Vertex), (void*)(9 * sizeof(float)));

    VAO1.Unbind();
    VBO1.Unbind();
    EBO1.Unbind();

}


void Mesh::Draw(
    Shader &shader,
    Player &player,
    glm::mat4 matrix,
    glm::vec3 translation,
    glm::quat rotation,
    glm::vec3 scale

) {
    shader.Activate();
    VAO1.Bind();

    unsigned int numDiffuse = 0;
    unsigned int numSpecular = 0;    
    for (int i = 0; i < textures.size(); i++) {
        string num;

        if (textures[i].type == "diffuse") { 
            num = to_string(numDiffuse++);

        } else if (textures[i].type == "specular") {
            num = to_string(numSpecular++);

        }

        textures[i].TexUnit(shader, (textures[i].type + num).c_str(), i);
        textures[i].Bind((GLuint)i);

    }

    glUniform3f(glGetUniformLocation(shader.ID, "camPos"), player.position.x, player.position.y, player.position.z);
    player.Matrix(&shader, "camMatrix");

    glm::mat4 trans = glm::mat4(1.0f);
    glm::mat4 rot = glm::mat4(1.0f);
    glm::mat4 sca = glm::mat4(1.0f);

    trans = glm::translate(trans, translation);
    rot = glm::mat4_cast(rotation);
    sca = glm::scale(sca, scale);

    glUniformMatrix4fv(glGetUniformLocation(shader.ID, "translation"), 1, GL_FALSE, glm::value_ptr(trans));
    glUniformMatrix4fv(glGetUniformLocation(shader.ID, "rotation"), 1, GL_FALSE, glm::value_ptr(rot));
    glUniformMatrix4fv(glGetUniformLocation(shader.ID, "scale"), 1, GL_FALSE, glm::value_ptr(sca));
    glUniformMatrix4fv(glGetUniformLocation(shader.ID, "model"), 1, GL_FALSE, glm::value_ptr(matrix));



    glDrawElements(GL_TRIANGLES, indices.size(), GL_UNSIGNED_INT, 0);

}