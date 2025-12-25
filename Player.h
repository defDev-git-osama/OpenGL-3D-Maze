#pragma once
#include "Camera.h"
#include <GLFW/glfw3.h>

class Player
{
public:
    Camera camera;

    float speed = 20.0f;
    float sensitivity = 0.1f;

    bool firstMouse = true;
    float lastX = 0.0f;
    float lastY = 0.0f;

    Player(float startX, float startY, float startZ, float windowWidth, float windowHeight)
        :camera(glm::vec3(startX, startY, startZ))
    {
        lastX = windowWidth * 0.5f;
        lastY = windowHeight * 0.5f;
    }

    // handle keyboard input
    void ProcessKeyboard(GLFWwindow* window, float dt)
    {
        bool forward = glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS;
        bool backward = glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS;
        bool left = glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS;
        bool right = glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS;
        bool up = glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS;
        bool down = glfwGetKey(window, GLFW_KEY_LEFT_CONTROL) == GLFW_PRESS;

        camera.ProcessKeyboard(forward, backward, left, right, up, down, dt);
    }

    // handle mouse movement
    void ProcessMouse(double xpos, double ypos)
    {
        if (firstMouse)
        {
            lastX = (float)xpos;
            lastY = (float)ypos;
            firstMouse = false;
        }

        float dx = (float)xpos - lastX;
        float dy = (float)ypos - lastY;

        lastX = (float)xpos;
        lastY = (float)ypos;

        camera.ProcessMouse(dx, dy);
    }

    // update called every frame
    void Update(GLFWwindow* window, float dt)
    {
        ProcessKeyboard(window, dt);
    }
};
