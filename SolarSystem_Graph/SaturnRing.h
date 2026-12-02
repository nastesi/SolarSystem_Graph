
#pragma once

#include <glad/glad.h>
#include <vector>
#include <cmath>

class SaturnRing
{
private:
    unsigned int VAO = 0;
    unsigned int VBO = 0;
    unsigned int EBO = 0;
    GLsizei indexCount = 0;

public:
    SaturnRing(float innerRadius = 1.3f,
        float outerRadius = 2.1f,
        int segments = 128)
    {
        const float PI = 3.1415926535f;

        std::vector<float> vertices;
        std::vector<unsigned int> indices;

        for (int i = 0; i <= segments; i++)
        {
            float angle = 2.0f * PI * i / segments;

            float c = cosf(angle);
            float s = sinf(angle);

            vertices.insert(vertices.end(), {
                innerRadius * c, 0.0f, innerRadius * s,
                0.0f, 0.5f
            });

            vertices.insert(vertices.end(), {
                outerRadius * c, 0.0f, outerRadius * s,
                1.0f, 0.5f
            });

        }

        for (int i = 0; i < segments; i++)
        {
            unsigned int first = 2 * i;

            indices.insert(indices.end(), {
                first,
                first + 1,
                first + 2,

                first + 1,
                first + 3,
                first + 2
                });
        }

        indexCount = static_cast<GLsizei>(indices.size());

        glGenVertexArrays(1, &VAO);
        glGenBuffers(1, &VBO);
        glGenBuffers(1, &EBO);

        glBindVertexArray(VAO);

        glBindBuffer(GL_ARRAY_BUFFER, VBO);
        glBufferData(
            GL_ARRAY_BUFFER,
            vertices.size() * sizeof(float),
            vertices.data(),
            GL_STATIC_DRAW
        );

        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
        glBufferData(
            GL_ELEMENT_ARRAY_BUFFER,
            indices.size() * sizeof(unsigned int),
            indices.data(),
            GL_STATIC_DRAW
        );


        glVertexAttribPointer(
            0, 3, GL_FLOAT, GL_FALSE,
            5 * sizeof(float), (void*)0
        );
        glEnableVertexAttribArray(0);

        glVertexAttribPointer(
            1, 2, GL_FLOAT, GL_FALSE,
            5 * sizeof(float),
            (void*)(3 * sizeof(float))
        );
        glEnableVertexAttribArray(1);

        glBindVertexArray(0);
    }

    void draw() const
    {
        glBindVertexArray(VAO);
        glDrawElements(
            GL_TRIANGLES,
            indexCount,
            GL_UNSIGNED_INT,
            nullptr
        );
        glBindVertexArray(0);
    }

    ~SaturnRing()
    {
        glDeleteVertexArrays(1, &VAO);
        glDeleteBuffers(1, &VBO);
        glDeleteBuffers(1, &EBO);
    }

    SaturnRing(const SaturnRing&) = delete;
    SaturnRing& operator=(const SaturnRing&) = delete;
};
