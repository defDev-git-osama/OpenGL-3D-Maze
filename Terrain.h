#pragma once
#include <vector>
#include <glad/glad.h>
#include <glm/glm.hpp>
#include "Perlin.h"
#include <iostream>

class Terrain
{
public:
    GLuint vao = 0;
    GLuint vbo = 0;
    GLuint ebo = 0;

    GLsizei indexCount = 0;

    float minHeight = 9999.0f;
    float maxHeight = -9999.0f;
    float seaLevel = 0.0f;

    int resolution;
    float worldSize;

public:
    Terrain(int res, float size)
        : resolution(res), worldSize(size)
    {
    }

    ~Terrain()
    {
        Cleanup();
    }

    void Cleanup()
    {
        if (vao) glDeleteVertexArrays(1, &vao);
        if (vbo) glDeleteBuffers(1, &vbo);
        if (ebo) glDeleteBuffers(1, &ebo);
        vao = vbo = ebo = 0;
    }

    //---------------------------------------------------------
    // Generate Perlin Island Terrain
    //---------------------------------------------------------
    void Generate()
    {
        Cleanup();

        const int size = resolution;
        const float halfSize = worldSize * 0.5f;

        std::vector<float> vertices;   // x, y, z
        std::vector<unsigned int> indices;

        vertices.reserve(size * size * 3);
        indices.reserve((size - 1) * (size - 1) * 6);

        minHeight = 9999.0f;
        maxHeight = -9999.0f;

        // Noise parameters
        float noiseScale = 0.03f;
        float maxH = 25.0f;
        float seaOffset = 5.0f;

        //---------------------------------------------------------
        // BUILD VERTEX GRID
        //---------------------------------------------------------
        for (int z = 0; z < size; z++)
        {
            for (int x = 0; x < size; x++)
            {
                float u = x / float(size - 1);
                float v = z / float(size - 1);

                float worldX = u * worldSize - halfSize;
                float worldZ = v * worldSize - halfSize;

                // distance from center for island falloff
                float dx = u - 0.5f;
                float dz = v - 0.5f;
                float dist = sqrt(dx * dx + dz * dz);

                float islandMask = 1.0f - glm::smoothstep(0.3f, 0.75f, dist);

                // Perlin FBM
                float n = fbm2D(worldX * noiseScale, worldZ * noiseScale, 6, 2.0f, 0.5f);
                float height = (n * 0.5f + 0.5f) * islandMask * maxH - seaOffset;

                vertices.push_back(worldX);
                vertices.push_back(height);
                vertices.push_back(worldZ);

                minHeight = std::min(minHeight, height);
                maxHeight = std::max(maxHeight, height);
            }
        }

        //---------------------------------------------------------
        // BUILD TRIANGLE INDEX BUFFER
        //---------------------------------------------------------
        for (int z = 0; z < size - 1; z++)
        {
            for (int x = 0; x < size - 1; x++)
            {
                int i0 = z * size + x;
                int i1 = i0 + 1;
                int i2 = i0 + size;
                int i3 = i2 + 1;

                // Quad → 2 triangles
                indices.push_back(i0);
                indices.push_back(i1);
                indices.push_back(i2);

                indices.push_back(i1);
                indices.push_back(i3);
                indices.push_back(i2);
            }
        }

        indexCount = indices.size();
        seaLevel = 0.0f;

        //---------------------------------------------------------
        // GPU UPLOAD
        //---------------------------------------------------------
        glGenVertexArrays(1, &vao);
        glGenBuffers(1, &vbo);
        glGenBuffers(1, &ebo);

        glBindVertexArray(vao);

        glBindBuffer(GL_ARRAY_BUFFER, vbo);
        glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), vertices.data(), GL_STATIC_DRAW);

        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, ebo);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned int), indices.data(), GL_STATIC_DRAW);

        glEnableVertexAttribArray(0); // vec3 position
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);

        glBindVertexArray(0);

        std::cout << "Terrain generated (" << resolution << "x" << resolution
            << ") minH=" << minHeight << " maxH=" << maxHeight << "\n";
    }

    //---------------------------------------------------------
    // Draw terrain
    //---------------------------------------------------------
    void Draw()
    {
        glBindVertexArray(vao);
        glDrawElements(GL_TRIANGLES, indexCount, GL_UNSIGNED_INT, 0);
        glBindVertexArray(0);
    }
};
