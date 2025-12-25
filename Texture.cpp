#include "Texture.h"
#include <filesystem>
#include <windows.h>
#include <limits.h>
Texture::Texture(const char* image, GLenum texType, GLenum slot, GLenum format, GLenum pixelType)
{
    type = texType;
    glGenTextures(1, &ID);
    glActiveTexture(slot);
    glBindTexture(texType, ID);

    glTexParameteri(texType, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(texType, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    glTexParameteri(texType, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(texType, GL_TEXTURE_WRAP_T, GL_REPEAT);

    int width, height, nrChannels;
    stbi_set_flip_vertically_on_load(true);
    unsigned char* data = stbi_load(image, &width, &height, &nrChannels, 0);

    if (data)
    {
        GLenum internalFormat; 
        GLenum dataFormat;

        if (nrChannels == 4) {
            internalFormat = GL_RGBA;
            dataFormat = GL_RGBA;
        }
        else if (nrChannels == 3) {
            internalFormat = GL_RGB;
            dataFormat = GL_RGB;
        }
        else if (nrChannels == 1) {
            internalFormat = GL_RED;
            dataFormat = GL_RED;
        }
        else {
            std::cout << "Unknown channel count: " << nrChannels << std::endl;
        }

        glTexImage2D(texType, 0, internalFormat, width, height, 0, dataFormat, pixelType, data);
        glGenerateMipmap(texType);
    }
    else {
        std::cout << "Failed to load texture: " << image << "\n";
        std::cout << "Reason: " << stbi_failure_reason() << "\n";

        char buf[MAX_PATH];
        GetCurrentDirectoryA(MAX_PATH, buf);
        std::cout << "Working dir: " << buf << "\n";
    }

    stbi_image_free(data);
    glBindTexture(texType, 0);
}



void Texture::texUnit(Shader& shader, const char* uniform, GLenum unit)
{

	GLuint texUnit = glGetUniformLocation(shader.ID, uniform);
	shader.Activate();
	glUniform1i(texUnit, unit);

}

void Texture::Bind() 
{
	glBindTexture(type, ID);
}

void Texture::Unbind() 
{
	glBindTexture(type, 0); 
}

void Texture::Delete() 
{
	glDeleteTextures(1, &ID);
}