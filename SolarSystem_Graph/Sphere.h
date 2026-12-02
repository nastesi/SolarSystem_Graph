
#pragma once

#include <glad/glad.h>
#include <vector>
#include <cmath>

class Sphere
{
public:
    unsigned int VAO = 0, VBO = 0, EBO = 0;
    GLsizei indexCount = 0;

    Sphere(float radius = 1.0f, int sectors = 48, int stacks = 32)
    {
        const float PI = 3.1415926535f;

        std::vector<float> vertices;
        std::vector<unsigned int> indices;

        for (int i = 0; i <= stacks; i++)
        {
            float theta = PI * i / stacks;

            for (int j = 0; j <= sectors; j++)
            {
                float phi = 2.0f * PI * j / sectors;

                float x = radius * sinf(theta) * cosf(phi);
                float y = radius * cosf(theta);
                float z = radius * sinf(theta) * sinf(phi);

                float u = static_cast<float>(j) / sectors;
                float v = 1.0f - static_cast<float>(i) / stacks;

                vertices.insert(vertices.end(), { x, y, z, u, v });
            }
        }

        for (int i = 0; i < stacks; i++)
        {
            for (int j = 0; j < sectors; j++)
            {
                unsigned int first = i * (sectors + 1) + j;
                unsigned int second = first + sectors + 1;

                indices.insert(indices.end(), {
                    first, first + 1, second,
                    second, first + 1, second + 1
                    });
            }
        }

        indexCount = static_cast<GLsizei>(indices.size());

        glGenVertexArrays(1, &VAO);
        glGenBuffers(1, &VBO);
        glGenBuffers(1, &EBO);

        glBindVertexArray(VAO);

        glBindBuffer(GL_ARRAY_BUFFER, VBO);
        glBufferData(GL_ARRAY_BUFFER,
            vertices.size() * sizeof(float),
            vertices.data(), GL_STATIC_DRAW);

        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER,
            indices.size() * sizeof(unsigned int),
            indices.data(), GL_STATIC_DRAW);

        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE,
            5 * sizeof(float), (void*)0);
        glEnableVertexAttribArray(0);

        glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE,
            5 * sizeof(float), (void*)(3 * sizeof(float)));
        glEnableVertexAttribArray(1);

        glBindVertexArray(0);
    }

    void draw() const
    {
        glBindVertexArray(VAO);
        glDrawElements(GL_TRIANGLES, indexCount, GL_UNSIGNED_INT, 0);
        glBindVertexArray(0);
    }

    ~Sphere()
    {
        glDeleteVertexArrays(1, &VAO);
        glDeleteBuffers(1, &VBO);
        glDeleteBuffers(1, &EBO);
    }

    Sphere(const Sphere&) = delete;
    Sphere& operator=(const Sphere&) = delete;
};
