
#pragma once

#include <glad/glad.h>
#include <stb_image.h>

#include <array>
#include <iostream>
#include <string>

class Skybox
{
private:
    GLuint VAO = 0;
    GLuint VBO = 0;
    GLuint cubemapTexture = 0;

public:
    Skybox(const std::array<std::string, 6>& faces)
    {
        const float vertices[] = {
            -1,  1, -1,  -1, -1, -1,   1, -1, -1,
             1, -1, -1,   1,  1, -1,  -1,  1, -1,

            -1, -1,  1,  -1, -1, -1,  -1,  1, -1,
            -1,  1, -1,  -1,  1,  1,  -1, -1,  1,

             1, -1, -1,   1, -1,  1,   1,  1,  1,
             1,  1,  1,   1,  1, -1,   1, -1, -1,

            -1, -1,  1,  -1,  1,  1,   1,  1,  1,
             1,  1,  1,   1, -1,  1,  -1, -1,  1,

            -1,  1, -1,   1,  1, -1,   1,  1,  1,
             1,  1,  1,  -1,  1,  1,  -1,  1, -1,

            -1, -1, -1,  -1, -1,  1,   1, -1, -1,
             1, -1, -1,  -1, -1,  1,   1, -1,  1
        };

        glGenVertexArrays(1, &VAO);
        glGenBuffers(1, &VBO);

        glBindVertexArray(VAO);
        glBindBuffer(GL_ARRAY_BUFFER, VBO);

        glBufferData(
            GL_ARRAY_BUFFER,
            sizeof(vertices),
            vertices,
            GL_STATIC_DRAW
        );

        glVertexAttribPointer(
            0, 3, GL_FLOAT, GL_FALSE,
            3 * sizeof(float), nullptr
        );

        glEnableVertexAttribArray(0);
        glBindVertexArray(0);

        glGenTextures(1, &cubemapTexture);
        glBindTexture(GL_TEXTURE_CUBE_MAP, cubemapTexture);

        stbi_set_flip_vertically_on_load(false);
        glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

        bool loaded = true;
        int expectedWidth = 0;
        int expectedHeight = 0;

        for (unsigned int i = 0; i < 6; i++)
        {
            int width = 0;
            int height = 0;
            int channels = 0;

            unsigned char* data = stbi_load(
                faces[i].c_str(),
                &width,
                &height,
                &channels,
                3
            );

            if (!data || width != height ||
                (expectedWidth != 0 &&
                    (width != expectedWidth || height != expectedHeight)))
            {
                std::cerr << "Invalid skybox face: "
                    << faces[i] << std::endl;

                loaded = false;
                stbi_image_free(data);
                break;
            }

            expectedWidth = width;
            expectedHeight = height;

            glTexImage2D(
                GL_TEXTURE_CUBE_MAP_POSITIVE_X + i,
                0,
                GL_RGB,
                width,
                height,
                0,
                GL_RGB,
                GL_UNSIGNED_BYTE,
                data
            );

            stbi_image_free(data);
        }

        glPixelStorei(GL_UNPACK_ALIGNMENT, 4);
        stbi_set_flip_vertically_on_load(true);

        if (!loaded)
        {
            glDeleteTextures(1, &cubemapTexture);
            cubemapTexture = 0;
            return;
        }

        glTexParameteri(
            GL_TEXTURE_CUBE_MAP,
            GL_TEXTURE_MIN_FILTER,
            GL_LINEAR
        );

        glTexParameteri(
            GL_TEXTURE_CUBE_MAP,
            GL_TEXTURE_MAG_FILTER,
            GL_LINEAR
        );

        glTexParameteri(
            GL_TEXTURE_CUBE_MAP,
            GL_TEXTURE_WRAP_S,
            GL_CLAMP_TO_EDGE
        );

        glTexParameteri(
            GL_TEXTURE_CUBE_MAP,
            GL_TEXTURE_WRAP_T,
            GL_CLAMP_TO_EDGE
        );

        glTexParameteri(
            GL_TEXTURE_CUBE_MAP,
            GL_TEXTURE_WRAP_R,
            GL_CLAMP_TO_EDGE
        );
    }

    bool isLoaded() const
    {
        return cubemapTexture != 0;
    }

    void draw() const
    {
        if (!isLoaded())
            return;

        glDepthFunc(GL_LEQUAL);
        glDepthMask(GL_FALSE);

        glBindVertexArray(VAO);

        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_CUBE_MAP, cubemapTexture);

        glDrawArrays(GL_TRIANGLES, 0, 36);

        glBindVertexArray(0);

        glDepthMask(GL_TRUE);
        glDepthFunc(GL_LESS);
    }

    ~Skybox()
    {
        glDeleteTextures(1, &cubemapTexture);
        glDeleteBuffers(1, &VBO);
        glDeleteVertexArrays(1, &VAO);
    }

    Skybox(const Skybox&) = delete;
    Skybox& operator=(const Skybox&) = delete;
};
