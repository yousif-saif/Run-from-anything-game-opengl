// #include <iostream>
// #include <glad/glad.h>
// #include <GLFW/glfw3.h>
// #include <cmath>

// #include "../header/EBO.h"
// #include "../header/VBO.h"
// #include "../header/VAO.h"
// #include "../header/shaderClass.h"
// #include "../header/Texture.h"
// #include <glm/glm.hpp>
// #include <glm/gtc/matrix_transform.hpp>
// #include <glm/gtc/type_ptr.hpp>
// #include <stb/stb_image.h>
// #include <../header/Camera.h>


#include "../header/Mesh.h"


// #define GLM_ENABLE_EXPERIMENTAL
using namespace std;


const unsigned int height = 800;
const unsigned int width = 800;

int main() {
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3); // OpenGL version (3.3)
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    Vertex vertices[] =
    { //             COORDINATES                 /             COLORS               /              NORMALS            /       TexCoord     
        Vertex{glm::vec3(-1.0f, -0.5f,  1.0f),		glm::vec3(0.0f, 0.0f, 0.0f),		glm::vec3(0.0f, 1.0f, 0.0f),    glm::vec2(0.0f, 0.0f)},
        Vertex{glm::vec3(-1.0f, -0.5f, -1.0f),		glm::vec3(0.0f, 0.0f, 0.0f),		glm::vec3(0.0f, 1.0f, 0.0f),    glm::vec2(0.0f, 1.0f)},
        Vertex{glm::vec3( 1.0f, -0.5f, -1.0f),		glm::vec3(0.0f, 0.0f, 0.0f),		glm::vec3(0.0f, 1.0f, 0.0f),    glm::vec2(1.0f, 1.0f)},
        Vertex{glm::vec3( 1.0f, -0.5f,  1.0f),		glm::vec3(0.0f, 0.0f, 0.0f),		glm::vec3(0.0f, 1.0f, 0.0f),    glm::vec2(1.0f, 0.0f)}
    };

    // Indices for vertices order
    GLuint indices[] =
    {
        0, 1, 2,
        0, 2, 3
    };

    Vertex lightVertices[] =
    { //     COORDINATES     //
        Vertex{glm::vec3(-0.1f, -0.1f,  0.1f)},
        Vertex{glm::vec3(-0.1f, -0.1f, -0.1f)},
        Vertex{glm::vec3( 0.1f, -0.1f, -0.1f)},
        Vertex{glm::vec3( 0.1f, -0.1f,  0.1f)},
        Vertex{glm::vec3(-0.1f,  0.1f,  0.1f)},
        Vertex{glm::vec3(-0.1f,  0.1f, -0.1f)},
        Vertex{glm::vec3( 0.1f,  0.1f, -0.1f)},
        Vertex{glm::vec3( 0.1f,  0.1f,  0.1f)},
    };

    GLuint lightIndices[] =
    {
        0, 1, 2,
        0, 2, 3,
        0, 4, 7,
        0, 7, 3,
        3, 7, 6,
        3, 6, 2,
        2, 6, 5,
        2, 5, 1,
        1, 5, 4,
        1, 4, 0,
        4, 5, 6,
        4, 6, 7
    };



    GLFWwindow* window = glfwCreateWindow(width, height, "3D rotating pyrmid", NULL, NULL);
    if (window == NULL) {
        cout << "Failed to create the window" << endl;
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);

    gladLoadGL();
    glViewport(0, 0, width, height);

    Texture textures[] = {
        Texture("C://Users/msi/Desktop/learning_openGL/Textures/planks.png", "diffuse", 0),
        Texture("C://Users/msi/Desktop/learning_openGL/Textures/planksSpec.png", "specular", 1)
    };


    Shader shaderProgram("C://Users/msi/Desktop/learning_openGL/shaders/default.vert", "C://Users/msi/Desktop/learning_openGL/shaders/default.frag");
    vector<Vertex> verts(vertices, vertices + sizeof(vertices) / sizeof(Vertex));
    vector<Texture> tex(textures, textures + sizeof(textures) / sizeof(Texture));
    vector<GLuint> inds(indices, indices + sizeof(indices)   / sizeof(GLuint));
    Mesh floor(verts, inds, tex);



    Shader lightShader("C://Users/msi/Desktop/learning_openGL/shaders/light.vert", "C://Users/msi/Desktop/learning_openGL/shaders/light.frag");
    vector<Vertex> lightVerts(lightVertices, lightVertices + sizeof(lightVertices) / sizeof(Vertex));
    vector<GLuint> lightInds(lightIndices, lightIndices + sizeof(lightIndices) / sizeof(GLuint));
    Mesh light(lightVerts, lightInds, tex);


    glm::vec4 lightColor = glm::vec4(1.0, 1.0, 1.0, 1.0);
    glm::vec3 lightPos = glm::vec3(0.5, 0.5, 0.5);
    glm::mat4 lightModel = glm::mat4(1.0);
    lightModel = glm::translate(lightModel, lightPos);

    glm::vec3 objectPos = glm::vec3(0.0, 0.0, 0.0);
    glm::mat4 objectModel = glm::mat4(1.0);
    objectModel = glm::translate(objectModel, objectPos);

    
    Camera camera(width, height, glm::vec3(0.0f, 0.0f, 2.0f));


    lightShader.Activate();
    glUniformMatrix4fv(glGetUniformLocation(lightShader.ID, "model"), 1, GL_FALSE, glm::value_ptr(lightModel));
    glUniform4f(glGetUniformLocation(lightShader.ID, "lightColor"), lightColor.x, lightColor.y, lightColor.z, lightColor.w);


    shaderProgram.Activate();
    glUniformMatrix4fv(glGetUniformLocation(shaderProgram.ID, "model"), 1, GL_FALSE, glm::value_ptr(objectModel));
    glUniform4f(glGetUniformLocation(shaderProgram.ID, "lightColor"), lightColor.x, lightColor.y, lightColor.z, lightColor.w);
    glUniform3f(glGetUniformLocation(shaderProgram.ID, "lightPos"), lightPos.x, lightPos.y, lightPos.z);


    glEnable(GL_DEPTH_TEST);


    while (!glfwWindowShouldClose(window)) {
        glClearColor(0.07f, 0.2f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);


        camera.Input(window);
        camera.updateMatrix(45.0f, 0.1f, 100.0f);


        floor.Draw(shaderProgram, camera);
        light.Draw(lightShader, camera);


        // shaderProgram.Activate();
        // floor.VAO1.Bind();

        // floor.textures[0].TexUnit(shaderProgram, "diffuse0", 0);
        // floor.textures[0].Bind();

        // floor.textures[1].TexUnit(shaderProgram, "specular0", 1);
        // floor.textures[1].Bind();

        
        // glUniform3f(glGetUniformLocation(shaderProgram.ID, "camPos"), camera.position.x, camera.position.y, camera.position.z);
        // camera.Matrix(&shaderProgram, "camMatrix");
        // glDrawElements(GL_TRIANGLES, floor.indices.size(), GL_UNSIGNED_INT, 0);



        
        // lightShader.Activate();
        // light.VAO1.Bind();

        // light.textures[0].TexUnit(lightShader, "diffuse0", 0);
        // light.textures[0].Bind();

        // light.textures[1].TexUnit(lightShader, "specular0", 1);
        // light.textures[1].Bind();

        // glUniform3f(glGetUniformLocation(lightShader.ID, "camPos"), camera.position.x, camera.position.y, camera.position.z);
        // camera.Matrix(&lightShader, "camMatrix");
        // glDrawElements(GL_TRIANGLES, light.indices.size(), GL_UNSIGNED_INT, 0);



        glfwSwapBuffers(window);
        glfwPollEvents();

    }

    shaderProgram.Delete();
    lightShader.Delete();


    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}

