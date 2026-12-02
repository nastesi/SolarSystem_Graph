
#pragma once

#include <glad/glad.h>
#include <fstream>
#include <sstream>
#include <iostream>
#include <string>

class Shader
{
public:
    unsigned int ID = 0;

    Shader(const char* vertexPath, const char* fragmentPath)
    {
        std::string vertexCode = readFile(vertexPath);
        std::string fragmentCode = readFile(fragmentPath);

        if (vertexCode.empty() || fragmentCode.empty())
            return;

        unsigned int vertex = compile(GL_VERTEX_SHADER, vertexCode);
        unsigned int fragment = compile(GL_FRAGMENT_SHADER, fragmentCode);

        if (!vertex || !fragment)
        {
            glDeleteShader(vertex);
            glDeleteShader(fragment);
            return;
        }

        ID = glCreateProgram();
        glAttachShader(ID, vertex);
        glAttachShader(ID, fragment);
        glLinkProgram(ID);

        int success;
        glGetProgramiv(ID, GL_LINK_STATUS, &success);

        if (!success)
        {
            char log[1024];
            glGetProgramInfoLog(ID, 1024, nullptr, log);
            std::cerr << log << std::endl;
            glDeleteProgram(ID);
            ID = 0;
        }

        glDeleteShader(vertex);
        glDeleteShader(fragment);
    }

    ~Shader()
    {
        if (ID)
            glDeleteProgram(ID);
    }

    Shader(const Shader&) = delete;
    Shader& operator=(const Shader&) = delete;

    void use() const
    {
        glUseProgram(ID);
    }

private:
    static std::string readFile(const char* path)
    {
        std::ifstream file(path);

        if (!file)
        {
            std::cerr << "Cannot open: " << path << std::endl;
            return "";
        }

        std::stringstream buffer;
        buffer << file.rdbuf();
        return buffer.str();
    }

    static unsigned int compile(GLenum type, const std::string& source)
    {
        unsigned int shader = glCreateShader(type);
        const char* code = source.c_str();

        glShaderSource(shader, 1, &code, nullptr);
        glCompileShader(shader);

        int success;
        glGetShaderiv(shader, GL_COMPILE_STATUS, &success);

        if (!success)
        {
            char log[1024];
            glGetShaderInfoLog(shader, 1024, nullptr, log);
            std::cerr << log << std::endl;
            glDeleteShader(shader);
            return 0;
        }

        return shader;
    }
};
