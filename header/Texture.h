#ifndef TEXTURE_CLASS_H
#define TEXTURE_CLASS_H

#include <glad/glad.h>
#include "shaderClass.h"

class Texture {
    public:
        GLuint ID;
        GLuint unit;
        const char* type;

        Texture(const char* image, const char* texType);

        void TexUnit(Shader& shader, const char* uniform, GLuint unit); 
        void Bind(GLuint slot);
        void Unbind();
        void Delete();



};

#endif
