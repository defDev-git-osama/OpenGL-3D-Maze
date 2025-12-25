#pragma once
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

class Camera {
public:
    glm::vec3 position;
    float yaw;
    float pitch;
    float speed;
    float sensitivity;
    float startheight = 35;
    Camera(glm::vec3 startPos = glm::vec3(0.0f, 5.0f, 15.0f), float Speed = 20.0f, float Sensitivity = 0.1f)
    {
		position = startPos;
        speed = Speed;
		sensitivity = Sensitivity;
        yaw = -90.0f;
		pitch = 0.0f;

    }

    glm::mat4 GetViewMatrix() const
    {
        glm::vec3 front;
        front.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch)); 
        front.y = sin(glm::radians(pitch)); 
        front.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));
        glm::vec3 f = glm::normalize(front);
        return glm::lookAt(position, position + f, glm::vec3(0.0f, 1.0f, 0.0f));
    }

    void ProcessKeyboard(bool forward, bool backward, bool left, bool right, bool up, bool down, float dt)
    {
        glm::vec3 front;
        front.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
        front.y = sin(glm::radians(pitch));
        front.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));
        glm::vec3 f = glm::normalize(front);
        glm::vec3 r = glm::normalize(glm::cross(f, glm::vec3(0.0f, 1.0f, 0.0f)));

        float velocity = speed * dt;

        if (forward)  position += f * velocity;
        if (backward) position -= f * velocity;
        if (left)     position -= r * velocity;
        if (right)    position += r * velocity;
      
        position.y = startheight;
        if (up) position.y += velocity;
        if (down) position.y -= velocity;
    }

    void ProcessMouse(float dx, float dy)
    {
        dx *= sensitivity;
        dy *= sensitivity;

        yaw += dx;
        pitch -= dy;

        if (pitch > 89.0f)  pitch = 89.0f;
        if (pitch < -89.0f) pitch = -89.0f;
    }
};
