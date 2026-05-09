#ifndef BLOCK_CLASS_H
#define BLOCK_CLASS_H

#include <string>
#include "VAO.h"
#include "EBO.h"
#include "Player.h"
#include "Texture.h"
#include "Mesh.h"

using namespace std;

class Block {
    public: 
        float angle;
        glm::vec3 scale;
        glm::vec3 center;
        glm::vec3 axis;
        glm::mat4 blockMatrix;
        float width;
        float length;
        float height;

        Mesh blockMesh;

        Block(
            Texture texture,
            float angle=0.0f,
            float w=1.0f,
            float l=1.0f,
            float h=1.0f,
            glm::vec3 scale=glm::vec3(1.0f),
            glm::vec3 center=glm::vec3(0.0f),
            glm::vec3 axis=glm::vec3(0.0f, 0.0f, 1.0f)
        );

        bool collision(glm::vec3 point, glm::vec3& normal);
        void Draw(Shader &shader, Player &player, glm::mat4 model=glm::mat4(1.0f));

};

#endif
