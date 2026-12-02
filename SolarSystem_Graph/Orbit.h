
#pragma once

#include <glad/glad.h>
#include <vector>
#include <cmath>

class Orbit
{
public:
    unsigned int VAO = 0;
    unsigned int VBO = 0;
    int segments = 128;

    Orbit(float radius)
    {
        const float PI = 3.1415926535f;
        std::vector<float> vertices;

        for (int i = 0; i < segments; i++)
        {
            float angle = 2.0f * PI * i / segments;

            vertices.push_back(radius * cosf(angle));
            vertices.push_back(0.0f);
            vertices.push_back(radius * sinf(angle));
        }

        glGenVertexArrays(1, &VAO);
        glGenBuffers(1, &VBO);

        glBindVertexArray(VAO);

        glBindBuffer(GL_ARRAY_BUFFER, VBO);
        glBufferData(
            GL_ARRAY_BUFFER,
            vertices.size() * sizeof(float),
            vertices.data(),
            GL_STATIC_DRAW
        );

        glVertexAttribPointer(
            0, 3, GL_FLOAT, GL_FALSE,
            3 * sizeof(float), (void*)0
        );

        glEnableVertexAttribArray(0);
        glBindVertexArray(0);
    }

    void draw() const
    {
        glBindVertexArray(VAO);
        glDrawArrays(GL_LINE_LOOP, 0, segments);
        glBindVertexArray(0);
    }

    ~Orbit()
    {
        glDeleteVertexArrays(1, &VAO);
        glDeleteBuffers(1, &VBO);
    }

    Orbit(const Orbit&) = delete;
    Orbit& operator=(const Orbit&) = delete;
};
