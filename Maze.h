#pragma once
#include <vector>
#include <cstdint>
#include <glm/glm.hpp>
#include "Cube.h"
#include "Texture.h"

class Maze {
public:
    // width/height are in CELLS
    // origin is the (0,0) corner on XZ plane, Y is up
    Maze(int widthCells,
        int heightCells,
        float cellSize = 4.0f,
        float wallThickness = 0.35f,
        float wallHeight = 3.0f,
        glm::vec3 origin = { 0, 0, 0 },
        glm::vec3 wallColor = { 1, 1, 1},
        bool buildFloor = true,
        float floorThickness = 0.2f,
        glm::vec3 floorColor = { 1, 1, 1 });

    void Generate(uint32_t seed = 0);
    void RebuildCubes();
    void Scale(float scale);
    void Draw(const glm::mat4& view,
        const glm::mat4& proj,
        const glm::vec3& viewPos,
        const glm::vec3& lightPos,
        const glm::vec3& lightColor) const;

    void SetTextures(Texture* wall, Texture* floor) {
        m_wallTex = wall;
        m_floorTex = floor;
    }

private:
    enum Dir { N = 0, E = 1, S = 2, W = 3 };

    struct Cell {
        bool visited = false;
        bool wall[4] = { true, true, true, true }; // N,E,S,W
    };

    int m_w = 0, m_h = 0;
    float m_cellSize = 4.0f;
    float m_wallT = 0.35f;
    float m_wallH = 3.0f;
    glm::vec3 m_origin = { 0,0,0 };

    glm::vec3 m_wallColor = { 1,1,1 };
    glm::vec3 m_floorColor = { 1,1,1 };
    bool  m_buildFloor = true;
    float m_floorT = 0.2f;

    std::vector<Cell> m_cells;

    std::vector<Cube> m_walls;
    std::vector<Cube> m_floor;


    Texture* m_wallTex = nullptr;
    Texture* m_floorTex = nullptr;

private:
    int  Index(int x, int z) const { return z * m_w + x; }
    bool InBounds(int x, int z) const { return x >= 0 && x < m_w && z >= 0 && z < m_h; }

    void CarveMaze(uint32_t seed);
    void BuildCubesFromWalls();
    void RemoveWallBetween(int x, int z, int nx, int nz);
};
