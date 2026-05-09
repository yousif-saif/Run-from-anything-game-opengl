#include "../header/enemy.h"


Enemy::Enemy(Texture skinTex, glm::vec3 scale, glm::vec3 center) :
    skin(skinTex, 0.0f, 20.0f, 20.0f, 0.0f, scale, center)
{
}


void Enemy::Draw(Shader &shader, Player &player, double dt) {
    velocity.y += g * dt;
    position += glm::vec3(velocity.x * dt, 0.0f, velocity.z * dt);
    glm::vec3 startPos = position;

    glm::mat4 model = glm::mat4(1.0f);
    
    glm::vec3 toPlayerVector = glm::normalize(player.position - position);
    Enemy::movment += Enemy::speed * toPlayerVector;

    if (glm::distance(position, player.position) <= 10.0f) {
        // cout << "LOSSSTTTT" << endl;
    }
    
    glm::vec3 flatDir = glm::normalize(glm::vec3(toPlayerVector.x, 0.0f, toPlayerVector.z));
    float angle = atan2(flatDir.x, flatDir.z);

    model = glm::translate(model, Enemy::position);
    model = glm::rotate(model, angle, glm::vec3(0.0f, 1.0f, 0.0f));
    model = glm::rotate(model, glm::radians(90.0f), glm::vec3(1.0f, 0.0f, 0.0f));
    model = glm::rotate(model, glm::radians(90.0f), glm::vec3(0.0f, 1.0f, 0.0f));

    if (glm::length(movment) > 0.0f) {
        movment = glm::normalize(movment) * speed;
        position += movment;
        movment = glm::vec3(0.0f);
    }

    // cout << "ENEMY X: " << position.x << " ENEMY Z: " << position.z << endl;
    
    lastMovment = position - startPos;
    Enemy::skin.Draw(shader, player, model);
    
}



void Enemy::CheckIfEnemyIsInsideMaze(glm::vec3 mapMax, glm::vec3 mapMin) {
    if (
        (Enemy::position.x < mapMax.x && Enemy::position.x > mapMin.x) && (Enemy::position.z < mapMax.z && Enemy::position.z > mapMin.z)
    ) { 
        Enemy::isInsideMaze = true;
        cout << "ENEMY IS INSIDE THE MAP";
    } else {
        Enemy::isInsideMaze = false;

    }
}

void Enemy::GoToFloor(glm::vec3 floor, vector<glm::vec3> floors) {
    for (int i=0; i < floors.size(); i++){
        if (floor == floors[i]) {
            return;
        } else {ca
            
        }
    }

}


void Enemy::ResolveEnemyCollision(glm::vec2 collisionNormal) {
    float normalX = collisionNormal.x;
    float normalZ = collisionNormal.y;

    if (abs(normalX) > abs(normalZ)) { normalZ = 0.0f; normalX = normalX < 0.0f ? -1.0f : 1.0f; }
    else { normalX = 0.0f; normalZ = normalZ < 0.0f ? -1.0f : 1.0f; }

    glm::vec3 normal3d = glm::normalize(glm::vec3(normalX, 0.0f, normalZ));

    // cout << "ENEMY NORMAL X: " << normal3d.x << "ENEMY NORMAL Z: " << normal3d.z << endl;
    position -= lastMovment;
    if (glm::dot(lastMovment, normal3d) < 0.0f) {
        lastMovment -= glm::dot(lastMovment, normal3d) * normal3d;
    }
    if (glm::dot(velocity, normal3d) < 0.0f) {
        velocity -= glm::dot(velocity, normal3d) * normal3d;
    }

    position += lastMovment;
}
