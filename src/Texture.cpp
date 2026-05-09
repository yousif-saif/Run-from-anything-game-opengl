#include "../header/Texture.h"
#include "stb/stb_image.h"
#include <glad/glad.h>


using namespace std;

Texture::Texture(const char* image, const char* texType) {
    int width;
    int height;
    int nChannels;
    type = texType;

    stbi_set_flip_vertically_on_load(true);
    unsigned char* bytes = stbi_load(image, &width, &height, &nChannels, 0);
    if (!bytes) {
        cout << "ERROR WHILE LOADING STBI IMAGE" << endl;
    }
    
    glGenTextures(1, &ID);
    glBindTexture(GL_TEXTURE_2D, ID);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

    cout << "CHANNELS " << nChannels << endl;
    if (nChannels == 4) {
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA, GL_UNSIGNED_BYTE, bytes);

    } else if (nChannels == 3) {
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGB, GL_UNSIGNED_BYTE, bytes);

    } else if (nChannels == 1) {
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RED, GL_UNSIGNED_BYTE, bytes);

    } else cout << "Automatic texture type recognition failed" << endl; // throw


    // glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, pixelType, bytes);
    glGenerateMipmap(GL_TEXTURE_2D);

    stbi_image_free(bytes);

}

void Texture::TexUnit(Shader& shader, const char* uniform, GLuint unit) {
    GLuint texUniform = glGetUniformLocation(shader.ID, uniform);
    shader.Activate();
    glUniform1i(texUniform, unit);
    
}

void Texture::Bind(GLuint slot) {
    unit = slot;
    glActiveTexture(GL_TEXTURE0 + slot);
    glBindTexture(GL_TEXTURE_2D, ID);
}

void Texture::Unbind() {
    glBindTexture(GL_TEXTURE_2D, 0);
}

void Texture::Delete() {
    glDeleteTextures(1, &ID);
}