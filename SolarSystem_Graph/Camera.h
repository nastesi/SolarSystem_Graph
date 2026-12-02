
#pragma once

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include <cmath>

class Camera
{
public:
    glm::vec3 Position = glm::vec3(0.0f, 0.0f, 5.0f);
    glm::vec3 Front = glm::vec3(0.0f, 0.0f, -1.0f);
    glm::vec3 Up = glm::vec3(0.0f, 1.0f, 0.0f);

    float Yaw = -90.0f;
    float Pitch = 0.0f;

    float Speed = 5.0f;
    float Sensitivity = 0.1f;

    float lastX = 500.0f;
    float lastY = 350.0f;
    bool firstMouse = true;

    glm::mat4 getViewMatrix() const
    {
        return glm::lookAt(Position, Position + Front, Up);
    }

    void processKeyboard(GLFWwindow* window, float deltaTime)
    {
        float velocity = Speed * deltaTime;

        glm::vec3 right = glm::normalize(
            glm::cross(Front, glm::vec3(0.0f, 1.0f, 0.0f))
        );

        if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
            Position += Front * velocity;

        if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
            Position -= Front * velocity;

        if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
            Position -= right * velocity;

        if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
            Position += right * velocity;

        if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS)
            Position.y += velocity;

        if (glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS)
            Position.y -= velocity;
    }

    void processMouseMovement(double xpos, double ypos)
    {
        if (firstMouse)
        {
            lastX = static_cast<float>(xpos);
            lastY = static_cast<float>(ypos);
            firstMouse = false;
        }

        float xoffset = static_cast<float>(xpos) - lastX;
        float yoffset = lastY - static_cast<float>(ypos);

        lastX = static_cast<float>(xpos);
        lastY = static_cast<float>(ypos);

        Yaw += xoffset * Sensitivity;
        Pitch += yoffset * Sensitivity;

        if (Pitch > 89.0f)
            Pitch = 89.0f;

        if (Pitch < -89.0f)
            Pitch = -89.0f;

        glm::vec3 direction;

        direction.x = cos(glm::radians(Yaw)) *
            cos(glm::radians(Pitch));

        direction.y = sin(glm::radians(Pitch));

        direction.z = sin(glm::radians(Yaw)) *
            cos(glm::radians(Pitch));

        Front = glm::normalize(direction);
    }
};
