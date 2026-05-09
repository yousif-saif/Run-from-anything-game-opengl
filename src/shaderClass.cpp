#include "../header/shaderClass.h"

using namespace std;

string get_file_content(const char* filename) {
    ifstream in(filename, ios::binary);

    if (in) {
        string contents;
        in.seekg(0, ios::end);
        contents.resize(in.tellg());

        in.seekg(0, ios::beg);
        in.read(&contents[0], contents.size());
        in.close();

        return contents;
    }
    cout << "Error code from get_file_content: " << errno << endl;
    throw (errno);

}


void checkCompile(GLuint shader, const char* name) {
    GLint success;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);

    if (!success) {
        char log[1024];
        glGetShaderInfoLog(shader, 1024, nullptr, log);
        cout << name << " SHADER FAILD TO COMPILE:\n" << log << endl;
    }

}

void checkLinking(GLuint shaderProgram) {
    GLint success;
    glGetProgramiv(shaderProgram, GL_LINK_STATUS, &success);
    
    if (!success) {
        char log[1024];
        glGetProgramInfoLog(shaderProgram, 1024, nullptr, log);
        cout << "SHADER LINKING FAILD:\n" << log << endl;
    }
    
}

Shader::Shader(const char* vertFile, const char* fragFile) {
    string vertexCode = get_file_content(vertFile);
    string fragmentCode = get_file_content(fragFile);

    const char* vertexSource = vertexCode.c_str();
    const char* fragmentSource = fragmentCode.c_str();

    // upload and compile the vertex shader
    GLuint vertexShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertexShader, 1, &vertexSource, NULL);
    glCompileShader(vertexShader);
    checkCompile(vertexShader, "VERTEX");

    // upload and compile the fragment shader
    GLuint fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentShader, 1, &fragmentSource, NULL);
    glCompileShader(fragmentShader);
    checkCompile(fragmentShader, "FRAGMENT");


    // make a program (object) that makes all the shaders work together
    ID = glCreateProgram();   
    glAttachShader(ID, vertexShader);
    glAttachShader(ID, fragmentShader);

    // link the program (explain what does linking mean here)
    glLinkProgram(ID);
    checkLinking(ID);
    
    // Deletes shaders to save VRAM and GPU memory (they are the same ig)
    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);


}

void Shader::Activate() {
    glUseProgram(ID);

    // GLint linked = 0;
    // glGetProgramiv(ID, GL_LINK_STATUS, &linked);
    // cout << "LINKED?: " << linked << endl;

    // if (!linked) {
    //     GLchar log[1024];
    //     glGetProgramInfoLog(ID, 1024, nullptr, log);
    //     cout << "LINK ERROR GNG" << endl;
    // }

}

void Shader::Delete() {
    glDeleteProgram(ID);
}