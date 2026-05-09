#ifndef PLAYER_CLASS_H
#define PLAYER_CLASS_H

#define GLM_ENABLE_EXPERIMENTAL


#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <glm/gtx/rotate_vector.hpp>
#include <glm/gtx/vector_angle.hpp>
#include "shaderClass.h"
#include <vector>
// #include "Block.h"

using std::vector;
class Player {
    public:    
        glm::vec3 position;
        glm::vec3 movment = glm::vec3(0.0f);
        glm::vec3 orientation = glm::vec3(0.0f, 0.0f, -1.0f);
        glm::vec3 up = glm::vec3(0.0f, 1.0f, 0.0f);
        glm::mat4 playerMatrix = glm::mat4(1.0f);
        double dt;

        int windowWidth;
        int windowHeight;
        float playerHeight;
        float playerWidth;
        float lookSensitivity = 100.0f;
    
        Player(int windowWidth, int windowHeight, float playerHeight, float playerWidth);

        void updateMatrix(float FOVdeg, float nearPlane, float farPlane);
        void Matrix(Shader *shader, const char* uniform);
        void Input(GLFWwindow* window, double dt);
        void ResolveCollision(glm::vec2 collisionNormal);
        glm::vec3 ClosestFloor(vector<glm::vec3> floors);
        glm::vec3 lastMovment = glm::vec3(0.0f);

    private:
        float mass;
        float speed = 1;
        float runSpeed = 2;
        bool isOnGround = true;
        glm::vec3 velocity = glm::vec3(0.0f);
        const float g = -30;
        const float jumpForce = 20.0f;
        bool isFirstClick = true;
        bool isFirstJump = true;
        bool fly = false;
        
        void checkGroundCollision();
        void jump(glm::vec3 forward);

};

#endif