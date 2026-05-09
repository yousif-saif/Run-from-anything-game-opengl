#include "../header/Model.h"
#include "../header/Block.h"
#include "../header/Map.h"
#include <../header/Enemy.h>
#include <chrono>
#include <thread>
#include "stb/stb_image.h"



// #define GLM_ENABLE_EXPERIMENTAL
using namespace std;
using Clock = chrono::high_resolution_clock;
using Duration = chrono::duration<double>;

const unsigned int windowHeight = 800;
const unsigned int windowWidth = 800;
float FOV = 2000;

float skyboxVertices[] = {
	//   Coordinates
	-1.0f, -1.0f,  1.0f,
	 1.0f, -1.0f,  1.0f,
	 1.0f, -1.0f, -1.0f,
	-1.0f, -1.0f, -1.0f,
	-1.0f,  1.0f,  1.0f,
	 1.0f,  1.0f,  1.0f,
	 1.0f,  1.0f, -1.0f,
	-1.0f,  1.0f, -1.0f
};

unsigned int skyboxIndices[] = {
	1, 2, 6,
	6, 5, 1,
	0, 4, 7,
	7, 3, 0,
	4, 5, 6,
	6, 7, 4,
	0, 3, 2,
	2, 1, 0,
	0, 1, 5,
	5, 4, 0,
	3, 7, 6,
	6, 2, 3
};


vector<Vertex> vertices = 
{ //             COORDINATES                     /                NORMALS               /              COLORS            /       TexCoord     
    Vertex{glm::vec3(-5.0f, 0.0f, -5.0f),		     glm::vec3(0.0f, 1.0f, 0.0f),       glm::vec3(0.0f),    glm::vec2(0.0f, 0.0f)}, // bottom left
    Vertex{glm::vec3( 5.0f, 0.0f, -5.0f),		     glm::vec3(0.0f, 1.0f, 0.0f),       glm::vec3(0.0f),    glm::vec2(0.0f, 1.0f)}, // top left
    Vertex{glm::vec3( 5.0f, 0.0f,  5.0f),		     glm::vec3(0.0f, 1.0f, 0.0f),       glm::vec3(0.0f),    glm::vec2(1.0f, 1.0f)}, // top right
    Vertex{glm::vec3(-5.0f, 0.0f,  5.0f),		     glm::vec3(0.0f, 1.0f, 0.0f),       glm::vec3(0.0f),    glm::vec2(1.0f, 0.0f)} //  bottom right
};

vector<unsigned int> indices = {
    0, 1, 2,
    0, 2, 3
};


float squareVertices[] =
{
    // positions          // UV
    -5.0f, 0.0f, -5.0f,   0.0f, 0.0f,
     5.0f, 0.0f, -5.0f,   1.0f, 0.0f,
     5.0f, 0.0f,  5.0f,   1.0f, 1.0f,
    -5.0f, 0.0f,  5.0f,   0.0f, 1.0f
};


// unsigned int indices[] = {
//     0, 1, 2,
//     0, 2, 3
// };


int main() {
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3); // OpenGL version (3.3)
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);



    GLFWwindow* window = glfwCreateWindow(windowWidth, windowHeight, "3D rotating pyrmid", NULL, NULL);
    if (window == NULL) {
        cout << "Failed to create the window" << endl;
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);

    gladLoadGL();
    glViewport(0, 0, windowWidth, windowHeight);



    Shader shaderProgram("C://Users/msi/Desktop/learning_openGL/shaders/default.vert", "C://Users/msi/Desktop/learning_openGL/shaders/default.frag");
    Shader skyboxShader("C://Users/msi/Desktop/learning_openGL/shaders/sky.vert", "C://Users/msi/Desktop/learning_openGL/shaders/sky.frag");
    Shader floorShader("C://Users/msi/Desktop/learning_openGL/shaders/floor.vert", "C://Users/msi/Desktop/learning_openGL/shaders/floor.frag");
    Shader enemyShader("C://Users/msi/Desktop/learning_openGL/shaders/enemy.vert", "C://Users/msi/Desktop/learning_openGL/shaders/enemy.frag");

    // Shader lightShader("C://Users/msi/Desktop/learning_openGL/shaders/light.vert", "C://Users/msi/Desktop/learning_openGL/shaders/light.frag");

    glm::vec4 lightColor = glm::vec4(1.0, 1.0, 1.0, 1.0);
    glm::vec3 lightPos = glm::vec3(0.5, 0.5, 0.5);
    glm::mat4 lightModel = glm::mat4(1.0);
    lightModel = glm::translate(lightModel, lightPos);


    Player player(windowWidth, windowHeight, 20.0f, 2.0f);

    Texture enemyTex("C://Users/msi/Desktop/learning_openGL/Textures/enemy.png", "diffuse");
    Enemy enemy(enemyTex, glm::vec3(5.0f), glm::vec3(0.0f));

    // ==========================================================

    glm::vec3 scale = glm::vec3(5.0f);
    glm::vec3 center = glm::vec3(0.0f);
    // Block floor(floorTexture, 0.0f, 1, 1, 0, scale, center);
    Block enemyBlock(enemyTex, 0.0f, 10.0f, 10.0f, 0.0f, scale, glm::vec3(10.0f, 20.0f, 0.0f));

    glm::vec3 mapScale = glm::vec3(30.0f);
    Map map(glm::vec3(0.0f), mapScale);

    // Texture grassTex("C://Users/msi/Desktop/learning_openGL/Textures/grass.png", "diffuse");
    Texture skyTex("C://Users/msi/Desktop/learning_openGL/Textures/sky.png", "diffuse");

    // glm::vec3 skyScale = glm::vec3(10.0f, 10.0f, 10.0f);
    // Block grassFloor(grassTex, 0.0f, 20.0f, 20.0f, 0.0f, scale, center);

    // Block sky(skyTex, 0.0f, 20.0f, 20.0f, 20.0f, scale, center);


    
	// Create VAO, VBO, and EBO for the skybox
	unsigned int skyboxVAO, skyboxVBO, skyboxEBO;
	glGenVertexArrays(1, &skyboxVAO);
	glGenBuffers(1, &skyboxVBO);
	glGenBuffers(1, &skyboxEBO);
	glBindVertexArray(skyboxVAO);
	glBindBuffer(GL_ARRAY_BUFFER, skyboxVBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(skyboxVertices), &skyboxVertices, GL_STATIC_DRAW);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, skyboxEBO);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(skyboxIndices), &skyboxIndices, GL_STATIC_DRAW);
	glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
	glEnableVertexAttribArray(0);
	glBindBuffer(GL_ARRAY_BUFFER, 0);
	glBindVertexArray(0);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);


    // Texture floorTex("C://Users/msi/Desktop/learning_openGL/Textures/grass.png", "diffuse");
    // Block floor(floorTex, 0.0f, 1.0f, 1.0f, 0.0f, scale, center);



    string facesCubeMap[6] = {
        "C://Users/msi/Desktop/learning_openGL/Textures/sky/right.jpg",
        "C://Users/msi/Desktop/learning_openGL/Textures/sky/left.jpg",
        "C://Users/msi/Desktop/learning_openGL/Textures/sky/top.jpg",
        "C://Users/msi/Desktop/learning_openGL/Textures/sky/bottom.jpg",
        "C://Users/msi/Desktop/learning_openGL/Textures/sky/front.jpg",
        "C://Users/msi/Desktop/learning_openGL/Textures/sky/back.jpg"
    };

    GLuint cubemapTex;
    glGenTextures(1, &cubemapTex);
    glBindTexture(GL_TEXTURE_CUBE_MAP, cubemapTex);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_REPEAT);


    for (int i=0; i < 6; i++) {
        int width, height, nChannels;
        stbi_set_flip_vertically_on_load(false);
        unsigned char* data = stbi_load(facesCubeMap[i].c_str(), &width, &height, &nChannels, 0);

        GLenum type = nChannels == 3 ? GL_RGB : GL_RGBA;

        if (data) {
            glTexImage2D(
                GL_TEXTURE_CUBE_MAP_POSITIVE_X + i,
                0,
                type,
                width,
                height,
                0,
                type,
                GL_UNSIGNED_BYTE,
                data
            );
        } else {
            cout << "FAILED TO LOAD SKY TEXTURE" << endl;
        }

        stbi_image_free(data);


    }



    shaderProgram.Activate();
    glUniform4f(glGetUniformLocation(shaderProgram.ID, "lightColor"), lightColor.x, lightColor.y, lightColor.z, lightColor.w);
    glUniform3f(glGetUniformLocation(shaderProgram.ID, "lightPos"), lightPos.x, lightPos.y, lightPos.z);
    // glUniformMatrix4fv(glGetUniformLocation(shaderProgram.ID, "model"), 1, GL_FALSE, glm::value_ptr(objectModel));

    skyboxShader.Activate();
    glUniform1i(glGetUniformLocation(skyboxShader.ID, "skybox"), 0);

    // ===================================================
    // VAO floorVAO;
    // floorVAO.Bind();

    // VBO floorVBO(vertices);
    // EBO floorEBO(indices);

    // floorVAO.LinkAttrib(floorVBO, 0, 3, GL_FLOAT, sizeof(Vertex), (void*)0);
    // floorVAO.LinkAttrib(floorVBO, 1, 2, GL_FLOAT, sizeof(Vertex), (void*)(9*sizeof(float)));

    // floorVAO.Unbind();
    // floorVBO.Unbind();
    // floorEBO.Unbind();



    // GLuint floorVAO, floorVBO, floorEBO;
    // glGenVertexArrays(1, &floorVAO);
    // glBindVertexArray(floorVAO);
    
    // glGenBuffers(1, &floorVBO);
    // glBindBuffer(GL_ARRAY_BUFFER, floorVBO);
    // glBufferData(GL_ARRAY_BUFFER, sizeof(squareVertices), squareVertices, GL_STATIC_DRAW);

    // glGenBuffers(1, &floorEBO);
    // glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, floorEBO);
    // glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

    // glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5*sizeof(float), (void*)0);
    // glEnableVertexAttribArray(0);

    // glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5*sizeof(float), (void*)(3*sizeof(float)));
    // glEnableVertexAttribArray(1);
    // ===================================================
    

    glm::mat4 model = glm::mat4(1.0f);
    map.LoadChunks(floorShader, player, 32, glm::vec3(0.0f, 0.0f, 0.0f), true);

    glEnable(GL_DEPTH_TEST);    
    auto lastFrameTime = Clock::now();
    while (!glfwWindowShouldClose(window)) {
        auto currentFrameTime = Clock::now();
        Duration deltaTime = currentFrameTime - lastFrameTime;
        lastFrameTime = currentFrameTime;
        double dt = deltaTime.count();
        glClearColor(0.07f, 0.2f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);


        player.Input(window, dt);
        
        glm::vec2 collisionNormal;
        int maxCollisions = 4;
        while (map.checkCollison(player.position, collisionNormal) && maxCollisions > 0) {
            player.ResolveCollision(collisionNormal);
            maxCollisions--;
        }

        player.updateMatrix(45.0f, 0.1f, FOV);
        model = glm::translate(model, player.position + player.orientation * 1.0f);

        shaderProgram.Activate();
        map.Draw(shaderProgram, player);
        
        // grassFloor.Draw(shaderProgram, player);
        glm::mat4 view = glm::mat4(1.0f);
        glm::mat4 projection = glm::mat4(1.0f);
        view = glm::mat4(glm::mat3(glm::lookAt(player.position, player.position + player.orientation, player.up)));
        projection = glm::perspective(glm::radians(45.0f), (float)windowWidth / windowHeight, 0.1f, FOV);

        glDepthFunc(GL_LEQUAL);
        skyboxShader.Activate();
        glUniformMatrix4fv(glGetUniformLocation(skyboxShader.ID, "view"), 1, GL_FALSE, glm::value_ptr(view));
        glUniformMatrix4fv(glGetUniformLocation(skyboxShader.ID, "projection"), 1, GL_FALSE, glm::value_ptr(projection));
        

        glBindVertexArray(skyboxVAO);
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_CUBE_MAP, cubemapTex);
        glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_INT, 0);
        glBindVertexArray(0);
        glDepthFunc(GL_LESS);

        floorShader.Activate();
        glUniformMatrix4fv(glGetUniformLocation(floorShader.ID, "projection"), 1, GL_FALSE, glm::value_ptr(projection));

        // map.LoadOneChunk(floorShader, player);

        map.DrawFloor(floorShader, player);

        projection = glm::mat4(1.0f);

        view = glm::mat4(glm::lookAt(player.position, player.position + player.orientation, player.up));
        projection = glm::perspective(glm::radians(45.0f), (float)windowWidth/windowHeight, 0.1f, FOV);

        glUniformMatrix4fv(glGetUniformLocation(enemyShader.ID, "view"), 1, GL_FALSE, glm::value_ptr(view));
        glUniformMatrix4fv(glGetUniformLocation(enemyShader.ID, "projection"), 1, GL_FALSE, glm::value_ptr(projection));
        glUniformMatrix4fv(glGetUniformLocation(enemyShader.ID, "view"), 1, GL_FALSE, glm::value_ptr(view));
        enemy.Draw(enemyShader, player, dt);

        
        glm::vec2 enemyCollisionNormal;
        int maxEnemyCollisions = 4;
        bool collided = map.checkCollison(enemy.position, enemyCollisionNormal);
        while (collided && maxEnemyCollisions > 0) {
            enemy.ResolveEnemyCollision(enemyCollisionNormal);
            maxEnemyCollisions--;
        }

        enemy.CheckIfEnemyIsInsideMaze(map.mapMax, map.mapMin);
        // glm::vec3 floor = player.ClosestFloor(map.floors);
        // enemy.GoToFloor(floor, floors);
        
        

        glfwSwapBuffers(window);
        glfwPollEvents();
        this_thread::sleep_for(chrono::milliseconds(1));
    }

    shaderProgram.Delete();
    skyboxShader.Delete();
    floorShader.Delete();

    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}

