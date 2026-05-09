#ifndef ENEMY_CLASS_H
#define ENEMY_CLASS_H

#include <glad/glad.h>
#include <vector>
#include "Texture.h"
#include <glm/glm.hpp>
#include "Block.h"

using namespace std;

class Enemy {
    public:
        // Texture skin;
        Block skin;
        glm::vec3 position;
        glm::vec3 orientation = glm::vec3(0.0f, 1.0f, -1.0f);
        glm::vec3 up = glm::vec3(0.0f, 1.0f, 0.0f);
        glm::vec3 velocity = glm::vec3(0.0f);
        glm::vec3 lastMovment = glm::vec3(0.0);
        glm::vec3 movment = glm::vec3(0.0f);
        bool isInsideMaze = false;
        const float g = -30;


        float speed = 0.5;
        float FOV;
        bool didReachPoint;

        Enemy(Texture skinTex, glm::vec3 scale, glm::vec3 center);
        
        void Draw(Shader &shader, Player &player, double dt);
        void ResolveEnemyCollision(glm::vec2 collisionNormal);
        void CheckIfEnemyIsInsideMaze(glm::vec3 mapMax, glm::vec3 mapMin);
        void GoToFloor(glm::vec3 floor, vector<glm::vec3> floors);


};

#endif