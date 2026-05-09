#include <../header/Player.h>
#define GLM_ENABLE_EXPERIMENTAL

#include <../header/shaderClass.h>

using namespace std;

Player::Player(int windowWidth, int windowHeight, float playerHeight, float playerWidth) {
    Player::windowWidth = windowWidth;
    Player::windowHeight = windowHeight;
    Player::playerHeight = playerHeight;
    Player::playerWidth = playerWidth;
    Player::position = glm::vec3(0.0, playerHeight, playerWidth);

}


void Player::updateMatrix(float FOVdeg, float nearPlane, float farPlane) {
    glm::mat4 view = glm::mat4(1.0f);
    glm::mat4 projection = glm::mat4(1.0f);

    view = glm::lookAt(position, position + orientation, up);
    projection = glm::perspective(glm::radians(FOVdeg), (float)(windowWidth / windowHeight), nearPlane, farPlane);
    
    playerMatrix = projection * view;

}


void Player::Matrix(Shader *shader, const char* uniform) {
    glUniformMatrix4fv(glGetUniformLocation(shader->ID, uniform), 1, GL_FALSE, glm::value_ptr(playerMatrix));

}


void Player::Input(GLFWwindow* window, double dt) {
    glm::vec3 startPos = position;

    Player::dt = dt;
    velocity.y += g * dt;
    position += glm::vec3(velocity.x * dt, velocity.y * dt, velocity.z * dt);

    if (!fly) {
        checkGroundCollision();
    }

    glm::vec3 forward = glm::normalize(glm::vec3(orientation.x, 0.0f, orientation.z));
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS && isOnGround)   { movment += forward; }
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS && isOnGround)   { movment -= forward; }

    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS && isOnGround)   { movment -= glm::normalize(glm::cross(orientation, up)); }
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS && isOnGround)   { movment += glm::normalize(glm::cross(orientation, up)); }
    if (glfwGetKey(window, GLFW_KEY_LEFT_CONTROL) == GLFW_PRESS)      { movment -= up; }
    if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS)             { jump(forward); }
    if (glfwGetKey(window, GLFW_KEY_R) == GLFW_PRESS)                 { position = glm::vec3(0.0f, 0.0f, 0.0f); }
    if (glfwGetKey(window, GLFW_KEY_F) == GLFW_PRESS)                 { fly = !fly; }

    if (glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS)        { speed = 2; }
    else if (glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_RELEASE) { speed = 1; }

    if (glm::length(movment) > 0.0f) {
        movment = glm::normalize(movment) * speed;
        position += movment;
        movment = glm::vec3(0.0f);
    }
    
    lastMovment = position - startPos;


    if (glfwGetMouseButton(window, GLFW_MOUSE_BUTTON_LEFT) == GLFW_PRESS) {
        glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_HIDDEN);

        if (isFirstClick) {
            glfwSetCursorPos(window, (windowWidth / 2), (windowHeight / 2));
            isFirstClick = false;

        }

        double mouseX, mouseY;
        glfwGetCursorPos(window, &mouseX, &mouseY);

        float rotateX = lookSensitivity * (float)(mouseY - (windowHeight/2)) / windowHeight;
        float rotateY = lookSensitivity * (float)(mouseX - (windowHeight/2)) / windowHeight;

        glm::vec3 newOrientation = glm::rotate(orientation, glm::radians(-rotateX), glm::normalize(glm::cross(orientation, up)));


		if (glm::angle(newOrientation, up) >= glm::radians(5.0f) && glm::angle(newOrientation, -up) >= glm::radians(5.0f)) {
			orientation = newOrientation;
		}


        orientation = glm::rotate(orientation, glm::radians(-rotateY), up);
        glfwSetCursorPos(window, (windowWidth / 2), (windowHeight / 2));
        
    } else {
        glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
        isFirstClick = true;

    }

}


void Player::checkGroundCollision() {
    if (position.y - playerHeight <= 0) { 
        position.y = playerHeight;
        velocity = glm::vec3(0.0f);
        
        isOnGround = true;
    } else {
        isOnGround = false;
    }    
}       


void Player::jump(glm::vec3 forward) {
    if (!isOnGround) return;

    velocity.y = jumpForce;
    velocity += movment * (float)(speed * 30.0);

    isOnGround = false;
}

void Player::ResolveCollision(glm::vec2 collisionNormal) {
    float normalX = collisionNormal.x;
    float normalZ = collisionNormal.y;

    if (abs(normalX) > abs(normalZ)) { normalZ = 0.0f; normalX = normalX < 0.0f ? -1.0f : 1.0f; }
    else { normalX = 0.0f; normalZ = normalZ < 0.0f ? -1.0f : 1.0f; }

    glm::vec3 normal3d = glm::normalize(glm::vec3(normalX, 0.0f, normalZ));

    // Revert the bad movement that caused the collision
    position -= lastMovment;

    // Slide along the wall
    if (glm::dot(lastMovment, normal3d) < 0.0f) {
        lastMovment -= glm::dot(lastMovment, normal3d) * normal3d;
    }
    
    // Counteract any physics velocity shooting us into the wall
    if (glm::dot(velocity, normal3d) < 0.0f) {
        velocity -= glm::dot(velocity, normal3d) * normal3d;
    }

    // Apply the corrected movement
    position += lastMovment;
}

glm::vec3 Player::ClosestFloor(vector<glm::vec3> floors) {
    float closestDist = std::numeric_limits<float>::infinity();
    glm::vec3 floor;

    for (int i=0; i < floors.size(); i++) {
        float currDist = glm::distance(floors[i], position);
        if (currDist < closestDist) {
            floor = floors[i];
            closestDist = currDist;
        }
    }

    return floor;

}
