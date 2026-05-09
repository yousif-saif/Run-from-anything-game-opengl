#ifndef SHADER_CLASS_H
#define SHADER_CLASS_H

#include <glad/glad.h>
#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <cerrno>

std::string get_file_content(const char* filename);

class Shader {
    public:
        GLuint ID;
        Shader(const char* vertFile, const char* fragFile);

        void Activate();
        void Delete();

};

#endif