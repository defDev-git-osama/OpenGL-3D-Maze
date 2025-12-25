#pragma once
#include <glad/glad.h>
#include <glm/glm.hpp>

#include "ShaderClass.h"

// A textured + lit cube (shared VAO/VBO + shared shader)
class Cube {
public:
    Cube(glm::vec3 position = { 0,0,0 },
        glm::vec3 scale = { 1,1,1 },
        glm::vec3 color = { 1,1,1 });

    void SetPosition(const glm::vec3& p) { m_pos = p; }
    void SetScale(const glm::vec3& s) { m_scale = s; }
    void SetColor(const glm::vec3& c) { m_color = c; }

    void SetRotation(float radians, glm::vec3 axis) { m_rot = radians; m_axis = axis; }

   
    void Draw(const glm::mat4& view,
        const glm::mat4& proj,
        const glm::vec3& viewPos,
        const glm::vec3& lightPos,
        const glm::vec3& lightColor,
        GLuint textureID) const;

    static void ShutdownGL();
    void SetUVScale(const glm::vec2& s) { m_uvScale = s; }


private:
    glm::vec3 m_pos = { 0,0,0 };
    glm::vec3 m_scale = { 1,1,1 };
    glm::vec3 m_color = { 1,1,1 };
    float     m_rot = 0.0f;
    glm::vec3 m_axis = { 0,1,0 };

    static void EnsureGL();
    static void InitShader();
    static void InitMesh();

    static bool   sReady;
    static GLuint sVAO;
    static GLuint sVBO;
    static Shader* sShader;

    // cached uniform locations
    static GLint s_uModel;
    static GLint s_uView;
    static GLint s_uProj;

    static GLint s_uViewPos;
    static GLint s_uLightPos;
    static GLint s_uLightColor;

    static GLint s_uTex;
    static GLint s_uObjectColor;
    static GLint s_uAmbientStrength;
    static GLint s_uShininess;
    static GLint s_uUVScale;

    glm::vec2 m_uvScale = { 1.0f, 1.0f };

};
