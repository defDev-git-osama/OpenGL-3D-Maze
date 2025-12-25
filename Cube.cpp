#include "Cube.h"

#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

// ---- static storage ----
bool   Cube::sReady = false;
GLuint Cube::sVAO = 0;
GLuint Cube::sVBO = 0;
Shader* Cube::sShader = nullptr;

GLint Cube::s_uModel = -1;
GLint Cube::s_uView = -1;
GLint Cube::s_uProj = -1;

GLint Cube::s_uViewPos = -1;
GLint Cube::s_uLightPos = -1;
GLint Cube::s_uLightColor = -1;

GLint Cube::s_uTex = -1;
GLint Cube::s_uObjectColor = -1;
GLint Cube::s_uAmbientStrength = -1;
GLint Cube::s_uShininess = -1;

GLint Cube::s_uUVScale = -1;


Cube::Cube(glm::vec3 position, glm::vec3 scale, glm::vec3 color)
    : m_pos(position), m_scale(scale), m_color(color) {
}

void Cube::EnsureGL() {
    if (sReady) return;
    sReady = true;
    InitShader();
    InitMesh();
}

void Cube::InitShader() {
    // Put these files here:
    // assets/shaders/cube.vert
    // assets/shaders/cube.frag
    sShader = new Shader("cube.vert", "cube.frag");

    s_uModel = glGetUniformLocation(sShader->ID, "uModel");
    s_uView = glGetUniformLocation(sShader->ID, "uView");
    s_uProj = glGetUniformLocation(sShader->ID, "uProj");

    s_uViewPos = glGetUniformLocation(sShader->ID, "uViewPos");
    s_uLightPos = glGetUniformLocation(sShader->ID, "uLightPos");
    s_uLightColor = glGetUniformLocation(sShader->ID, "uLightColor");

    s_uTex = glGetUniformLocation(sShader->ID, "uTex");
    s_uObjectColor = glGetUniformLocation(sShader->ID, "uObjectColor");
    s_uAmbientStrength = glGetUniformLocation(sShader->ID, "uAmbientStrength");
    s_uShininess = glGetUniformLocation(sShader->ID, "uShininess");

    s_uUVScale = glGetUniformLocation(sShader->ID, "uUVScale");

}

void Cube::InitMesh() {
   
    static const float v[] = {
        // back face (z-)
        -0.5f,-0.5f,-0.5f,  0,0,-1,   0,0,
         0.5f,-0.5f,-0.5f,  0,0,-1,   1,0,
         0.5f, 0.5f,-0.5f,  0,0,-1,   1,1,
         0.5f, 0.5f,-0.5f,  0,0,-1,   1,1,
        -0.5f, 0.5f,-0.5f,  0,0,-1,   0,1,
        -0.5f,-0.5f,-0.5f,  0,0,-1,   0,0,

        // front face (z+)
        -0.5f,-0.5f, 0.5f,  0,0, 1,   0,0,
         0.5f,-0.5f, 0.5f,  0,0, 1,   1,0,
         0.5f, 0.5f, 0.5f,  0,0, 1,   1,1,
         0.5f, 0.5f, 0.5f,  0,0, 1,   1,1,
        -0.5f, 0.5f, 0.5f,  0,0, 1,   0,1,
        -0.5f,-0.5f, 0.5f,  0,0, 1,   0,0,

        // left face (x-)
        -0.5f, 0.5f, 0.5f, -1,0,0,    1,1,
        -0.5f, 0.5f,-0.5f, -1,0,0,    0,1,
        -0.5f,-0.5f,-0.5f, -1,0,0,    0,0,
        -0.5f,-0.5f,-0.5f, -1,0,0,    0,0,
        -0.5f,-0.5f, 0.5f, -1,0,0,    1,0,
        -0.5f, 0.5f, 0.5f, -1,0,0,    1,1,

        // right face (x+)
         0.5f, 0.5f, 0.5f,  1,0,0,    0,1,
         0.5f, 0.5f,-0.5f,  1,0,0,    1,1,
         0.5f,-0.5f,-0.5f,  1,0,0,    1,0,
         0.5f,-0.5f,-0.5f,  1,0,0,    1,0,
         0.5f,-0.5f, 0.5f,  1,0,0,    0,0,
         0.5f, 0.5f, 0.5f,  1,0,0,    0,1,

         // bottom face (y-)
         -0.5f,-0.5f,-0.5f,  0,-1,0,   0,1,
          0.5f,-0.5f,-0.5f,  0,-1,0,   1,1,
          0.5f,-0.5f, 0.5f,  0,-1,0,   1,0,
          0.5f,-0.5f, 0.5f,  0,-1,0,   1,0,
         -0.5f,-0.5f, 0.5f,  0,-1,0,   0,0,
         -0.5f,-0.5f,-0.5f,  0,-1,0,   0,1,

         // top face (y+)
         -0.5f, 0.5f,-0.5f,  0, 1,0,   0,1,
          0.5f, 0.5f,-0.5f,  0, 1,0,   1,1,
          0.5f, 0.5f, 0.5f,  0, 1,0,   1,0,
          0.5f, 0.5f, 0.5f,  0, 1,0,   1,0,
         -0.5f, 0.5f, 0.5f,  0, 1,0,   0,0,
         -0.5f, 0.5f,-0.5f,  0, 1,0,   0,1
    };

    glGenVertexArrays(1, &sVAO);
    glGenBuffers(1, &sVBO);

    glBindVertexArray(sVAO);
    glBindBuffer(GL_ARRAY_BUFFER, sVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(v), v, GL_STATIC_DRAW);

    const GLsizei stride = 8 * sizeof(float);

    // location 0: position
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, stride, (void*)0);
    glEnableVertexAttribArray(0);

    // location 1: normal
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, stride, (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    // location 2: uv
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, stride, (void*)(6 * sizeof(float)));
    glEnableVertexAttribArray(2);

    glBindVertexArray(0);
}

void Cube::Draw(const glm::mat4& view,
    const glm::mat4& proj,
    const glm::vec3& viewPos,
    const glm::vec3& lightPos,
    const glm::vec3& lightColor,
    GLuint textureID) const
{
    EnsureGL();

    sShader->Activate();

    // model matrix
    glm::mat4 model(1.0f);
    model = glm::translate(model, m_pos);
    if (m_rot != 0.0f) model = glm::rotate(model, m_rot, m_axis);
    model = glm::scale(model, m_scale);
    if (s_uUVScale != -1)
        glUniform2f(s_uUVScale, m_uvScale.x, m_uvScale.y);

    glUniformMatrix4fv(s_uModel, 1, GL_FALSE, glm::value_ptr(model));
    glUniformMatrix4fv(s_uView, 1, GL_FALSE, glm::value_ptr(view));
    glUniformMatrix4fv(s_uProj, 1, GL_FALSE, glm::value_ptr(proj));

    // lighting uniforms
    glUniform3f(s_uViewPos, viewPos.x, viewPos.y, viewPos.z);
    glUniform3f(s_uLightPos, lightPos.x, lightPos.y, lightPos.z);
    glUniform3f(s_uLightColor, lightColor.x, lightColor.y, lightColor.z);

    // material uniforms
    glUniform3f(s_uObjectColor, m_color.x, m_color.y, m_color.z);

    if (s_uAmbientStrength != -1) glUniform1f(s_uAmbientStrength, 0.15f);
    if (s_uShininess != -1) glUniform1f(s_uShininess, 128.0f);

    // bind texture unit 0
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, textureID);
    if (s_uTex != -1) glUniform1i(s_uTex, 0);

    glBindVertexArray(sVAO);
    glDrawArrays(GL_TRIANGLES, 0, 36);
    glBindVertexArray(0);
}

void Cube::ShutdownGL() {
    if (sVBO) glDeleteBuffers(1, &sVBO);
    if (sVAO) glDeleteVertexArrays(1, &sVAO);
    sVBO = sVAO = 0;

    delete sShader;
    sShader = nullptr;

    sReady = false;
}
