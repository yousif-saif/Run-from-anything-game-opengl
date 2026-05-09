#include <iostream>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <cmath>

using namespace std;

// Vertex Shader source code
const char* vertexShaderSource = "#version 330 core\n"
"layout (location = 0) in vec3 aPos;\n"
"void main()\n"
"{\n"
"   gl_Position = vec4(aPos.x, aPos.y, aPos.z, 1.0);\n"
"}\0";
//Fragment Shader source code
const char* fragmentShaderSource = "#version 330 core\n"
"out vec4 FragColor;\n"
"void main()\n"
"{\n"
"   FragColor = vec4(0.8f, 0.3f, 0.02f, 1.0f);\n"
"}\n\0";




int main() {
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3); // OpenGL version (3.3)
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    // GLfloat vertices[] = {
    //     -0.5, -0.5 * float(sqrt(3)) / 3, 0.0,
    //     0.5, -0.5 * float(sqrt(3)) / 3, 0.0,
    //     0.0, 0.5 * float(sqrt(3)) * 2 / 3, 0.0,
    // };


	// GLfloat vertices[] =
	// {
	// 	-0.5f, -0.5f * float(sqrt(3)) / 3, 0.0f, // Lower left corner 0
	// 	0.5f, -0.5f * float(sqrt(3)) / 3, 0.0f, // Lower right corner 1
	// 	0.0f, 0.5f * float(sqrt(3)) * 2 / 3, 0.0f, // Upper corner 2
	// 	-0.5f / 2, 0.5f * float(sqrt(3)) / 6, 0.0f, // Inner left 3
	// 	0.5f / 2, 0.5f * float(sqrt(3)) / 6, 0.0f, // Inner right 4
	// 	0.0f, -0.5f * float(sqrt(3)) / 3, 0.0f // Inner down 5
	// };

    // GLuint indices[] = {
    //     0, 3, 5,
    //     3, 2, 4,
    //     5, 4, 1
    // };


    GLfloat vertices[] = {
        0.5, 0.5, 0.0, // top right corner
        -0.5, 0.5, 0.0, // top left corner
        -0.5, -0.5, 0.0, // lower left corner
        0.5, -0.5, 0.0 // lower right corner
	};

    GLuint indices[] = {
        0, 3, 1, 2
    };


    GLFWwindow* window = glfwCreateWindow(800, 600, "My First Window!", NULL, NULL);
    if (window == NULL) {
        cout << "Failed to create the window" << endl;
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);

    gladLoadGL();
    glViewport(0, 0, 800, 600);


    // upload and compile the vertex shader
    GLuint vertexShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertexShader, 1, &vertexShaderSource, NULL);
    glCompileShader(vertexShader);

    // upload and compile the fragment shader
    GLuint fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentShader, 1, &fragmentShaderSource, NULL);
    glCompileShader(fragmentShader);

    // make a program (object) that makes all the shaders work together
    GLuint shaderProgram = glCreateProgram();   
    glAttachShader(shaderProgram, vertexShader);
    glAttachShader(shaderProgram, fragmentShader);

    // link the program (explain what does linking mean here)
    glLinkProgram(shaderProgram);

    // Deletes shaders to save VRAM and GPU memory (they are the same ig)
    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    GLuint VAO, VBO, EBO;

    // order here is important
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);
    
    // Tell openGL to use/render the current VAO 
    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);


    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

    // 0 = start at the beggining
    // 4 = there are 4 vertecies
    // 4 * sizeof(float) = set the amout the file moves
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);


    glClearColor(0.07f, 0.2f, 0.3f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    glfwSwapBuffers(window);


    while (!glfwWindowShouldClose(window)) {        
        glClearColor(0.07f, 0.2f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        // tells openGL to use the shader program we made
        glUseProgram(shaderProgram);
        float timeValue = glfwGetTime();
        float red = sin(timeValue/2.0);
        float green = cos(timeValue/2.0);
        float blue = 0.3;

        int colorLocation = glGetUniformLocation(shaderProgram, "uColor");
        if (colorLocation == -1) {
            cout << "LOCATION NOT FOUND!" << endl;
        }

        glUniform3f(colorLocation, red, green, blue);

        glBindVertexArray(VAO);
        
        // draw the triangles
        // glDrawArrays(GL_TRIANGLES, 0, 3);
        glDrawElements(GL_TRIANGLE_STRIP, 8, GL_UNSIGNED_INT, 0);
        glfwSwapBuffers(window);


        glfwPollEvents();

    }


    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    glDeleteBuffers(1, &EBO);
    glDeleteProgram(shaderProgram);


    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}











// #include<iostream>
// #include<glad/glad.h>
// #include<GLFW/glfw3.h>

// int main()
// {
// 	// Initialize GLFW
// 	glfwInit();



// 	// Tell GLFW what version of OpenGL we are using 
// 	// In this case we are using OpenGL 3.3
// 	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
// 	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
// 	// Tell GLFW we are using the CORE profile
// 	// So that means we only have the modern functions
// 	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);



// 	// Create a GLFWwindow object of 800 by 800 pixels, naming it "YoutubeOpenGL"
// 	GLFWwindow* window = glfwCreateWindow(800, 800, "YoutubeOpenGL", NULL, NULL);
// 	// Error check if the window fails to create
// 	if (window == NULL)
// 	{
// 		std::cout << "Failed to create GLFW window" << std::endl;
// 		glfwTerminate();
// 		return -1;
// 	}
// 	// Introduce the window into the current context
// 	glfwMakeContextCurrent(window);



// 	//Load GLAD so it configures OpenGL
// 	gladLoadGL();
// 	// Specify the viewport of OpenGL in the Window
// 	// In this case the viewport goes from x = 0, y = 0, to x = 800, y = 800
// 	glViewport(0, 0, 800, 800);



// 	// Specify the color of the background
// 	glClearColor(0.07f, 0.13f, 0.17f, 1.0f);
// 	// Clean the back buffer and assign the new color to it
// 	glClear(GL_COLOR_BUFFER_BIT);
// 	// Swap the back buffer with the front buffer
// 	glfwSwapBuffers(window);



// 	// Main while loop
// 	while (!glfwWindowShouldClose(window))
// 	{
// 		// Take care of all GLFW events
// 		glfwPollEvents();
// 	}



// 	// Delete window before ending the program
// 	glfwDestroyWindow(window);
// 	// Terminate GLFW before ending the program
// 	glfwTerminate();
// 	return 0;
// }

