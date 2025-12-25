#include <iostream>
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/gtc/type_ptr.hpp>

#include "ShaderClass.h"
#include "Player.h"
#include "Terrain.h"
#include "Texture.h"

#include "Maze.h"

const int WINDOW_WIDTH = 1600;
const int WINDOW_HEIGHT = 900;

Player* player = nullptr;
Terrain* terrain = nullptr;

// ---------------- CALLBACKS ----------------
void mouse_callback(GLFWwindow* window, double x, double y)
{
    player->ProcessMouse(x, y);
}

void framebuffer_callback(GLFWwindow* window, int w, int h)
{
    glViewport(0, 0, w, h);
}

// ---------------- WINDOW INIT --------------
GLFWwindow* InitWindow()
{
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* win = glfwCreateWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "Game", NULL, NULL);
    glfwMakeContextCurrent(win);

    gladLoadGL();
    glViewport(0, 0, WINDOW_WIDTH, WINDOW_HEIGHT);

    glEnable(GL_DEPTH_TEST);
    glfwSetInputMode(win, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

    return win;
}

// ---------------- PROJECTION ----------------
glm::mat4 GetProjection(int w, int h)
{
    return glm::perspective(glm::radians(60.0f),
        float(w) / float(h),
        0.5f,
        2000.0f);
}

// ---------------- MAIN LOOP ----------------
int main()
{
    GLFWwindow* window = InitWindow();

    glfwSetCursorPosCallback(window, mouse_callback);
    glfwSetFramebufferSizeCallback(window, framebuffer_callback);

    player = new Player(50, 30, 85, WINDOW_WIDTH, WINDOW_HEIGHT);

    Maze maze(20, 20, 4.0f, 0.35f, 3.0f, { 0, 30, 0 });
    maze.Generate(1234);
    maze.Scale(5.0f);


    float lastTime = glfwGetTime();
    Texture wallTex("assets/Textures/StoneBricks.jpg", GL_TEXTURE_2D, GL_TEXTURE0, GL_RGBA, GL_UNSIGNED_BYTE);
    Texture floorTex("assets/Textures/grass.jpg"   , GL_TEXTURE_2D, GL_TEXTURE1, GL_RGBA, GL_UNSIGNED_BYTE);
    

    while (!glfwWindowShouldClose(window))
    {
        
        glfwPollEvents();
        float now = glfwGetTime();
        float dt = now - lastTime;
        lastTime = now;

        player->Update(window, dt);

        glClearColor(0.15f, 0.18f, 0.25f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

   

        glm::mat4 model = glm::mat4(1);
        glm::mat4 view = player->camera.GetViewMatrix();
        glm::mat4 proj = GetProjection(WINDOW_WIDTH, WINDOW_HEIGHT);
        glm::vec3 viewPos = player->camera.position;
        glm::vec3 lightColor = glm::vec3(0.5f);
        glm::vec3 lightPos = viewPos +  glm::vec3(0, 20, 0);

        maze.SetTextures(&wallTex, &floorTex);  

        maze.Draw(view, proj,
            viewPos,
            lightPos,
            lightColor);



        glfwSwapBuffers(window);
    }


    delete player;
    glfwTerminate();
}
