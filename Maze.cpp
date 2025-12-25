#include "Maze.h"

#include <stack>
#include <random>
#include <algorithm>
#include <utility>  

Maze::Maze(int widthCells, int heightCells,
    float cellSize, float wallThickness, float wallHeight,
    glm::vec3 origin, glm::vec3 wallColor,
    bool buildFloor, float floorThickness, glm::vec3 floorColor)
{
    m_w = std::max(1, widthCells);
    m_h = std::max(1, heightCells);

    m_cellSize = cellSize;
    m_wallT = wallThickness;
    m_wallH = wallHeight;

    m_origin = origin;

    m_wallColor = wallColor;
    m_buildFloor = buildFloor;
    m_floorT = floorThickness;
    m_floorColor = floorColor;

    m_cells.resize(m_w * m_h);
}
void Maze::Scale(float scale) {
    if (scale <= 0.0f) return;

    m_cellSize *= scale;
    m_wallT *= scale;
    m_wallH *= scale;
    m_floorT *= scale;

    BuildCubesFromWalls();
}
void Maze::Generate(uint32_t seed) {
    for (size_t i = 0; i < m_cells.size(); ++i) {
        m_cells[i].visited = false;
        m_cells[i].wall[N] = true;
        m_cells[i].wall[E] = true;
        m_cells[i].wall[S] = true;
        m_cells[i].wall[W] = true;
    }

    CarveMaze(seed);
    BuildCubesFromWalls();
}

void Maze::CarveMaze(uint32_t seed) {
    std::mt19937 rng;
    if (seed == 0) {
        std::random_device rd;
        rng.seed(rd());
    }
    else {
        rng.seed(seed);
    }

    int sx = 0, sz = 0;
    m_cells[Index(sx, sz)].visited = true;

    std::stack<std::pair<int, int>> st;
    st.push(std::make_pair(sx, sz));

    while (!st.empty()) {
        int x = st.top().first;
        int z = st.top().second;

        std::pair<int, int> candidates[4];
        int count = 0;

        
        if (InBounds(x, z - 1) && !m_cells[Index(x, z - 1)].visited)
            candidates[count++] = std::make_pair(x, z - 1);

        if (InBounds(x + 1, z) && !m_cells[Index(x + 1, z)].visited)
            candidates[count++] = std::make_pair(x + 1, z);

        if (InBounds(x, z + 1) && !m_cells[Index(x, z + 1)].visited)
            candidates[count++] = std::make_pair(x, z + 1);

        if (InBounds(x - 1, z) && !m_cells[Index(x - 1, z)].visited)
            candidates[count++] = std::make_pair(x - 1, z);

        if (count == 0) {
            st.pop();
            continue;
        }

        std::uniform_int_distribution<int> dist(0, count - 1);
        std::pair<int, int> next = candidates[dist(rng)];

        RemoveWallBetween(x, z, next.first, next.second);

        m_cells[Index(next.first, next.second)].visited = true;
        st.push(next);
    }
}

void Maze::RemoveWallBetween(int x, int z, int nx, int nz) {
    Cell& a = m_cells[Index(x, z)];
    Cell& b = m_cells[Index(nx, nz)];

    int dx = nx - x;
    int dz = nz - z;

    if (dx == 1 && dz == 0) {          // east
        a.wall[E] = false; b.wall[W] = false;
    }
    else if (dx == -1 && dz == 0) {  // west
        a.wall[W] = false; b.wall[E] = false;
    }
    else if (dx == 0 && dz == 1) {   // south
        a.wall[S] = false; b.wall[N] = false;
    }
    else if (dx == 0 && dz == -1) {  // north
        a.wall[N] = false; b.wall[S] = false;
    }
}

void Maze::RebuildCubes() {
    BuildCubesFromWalls();
}

void Maze::BuildCubesFromWalls() {
    m_walls.clear();
    m_floor.clear();

    if (m_buildFloor) {
        float fullW = m_w * m_cellSize;
        float fullH = m_h * m_cellSize;

        glm::vec3 center(
            m_origin.x + fullW * 0.5f,
            m_origin.y - m_floorT * 0.5f,
            m_origin.z + fullH * 0.5f
        );

        glm::vec3 scale(fullW, m_floorT, fullH);
        m_floor.push_back(Cube(center, scale, m_floorColor));
        m_floor.back().SetUVScale(glm::vec2((float)m_w, (float)m_h));

    }

    float yCenter = m_origin.y + m_wallH * 0.5f;

    for (int z = 0; z < m_h; ++z) {
        for (int x = 0; x < m_w; ++x) {
            const Cell& c = m_cells[Index(x, z)];

            float x0 = m_origin.x + x * m_cellSize;
            float z0 = m_origin.z + z * m_cellSize;

            // North wall (along X)
            if (c.wall[N]) {
                glm::vec3 pos(x0 + m_cellSize * 0.5f, yCenter, z0);
                glm::vec3 scl(m_cellSize, m_wallH, m_wallT);
                m_walls.push_back(Cube(pos, scl, m_wallColor));
            }

            // West wall (along Z)
            if (c.wall[W]) {
                glm::vec3 pos(x0, yCenter, z0 + m_cellSize * 0.5f);
                glm::vec3 scl(m_wallT, m_wallH, m_cellSize);
                m_walls.push_back(Cube(pos, scl, m_wallColor));
            }

            // East boundary only for last column
            if (x == m_w - 1 && c.wall[E]) {
                glm::vec3 pos(x0 + m_cellSize, yCenter, z0 + m_cellSize * 0.5f);
                glm::vec3 scl(m_wallT, m_wallH, m_cellSize);
                m_walls.push_back(Cube(pos, scl, m_wallColor));
            }

            // South boundary only for last row
            if (z == m_h - 1 && c.wall[S]) {
                glm::vec3 pos(x0 + m_cellSize * 0.5f, yCenter, z0 + m_cellSize);
                glm::vec3 scl(m_cellSize, m_wallH, m_wallT);
                m_walls.push_back(Cube(pos, scl, m_wallColor));
            }
        }
    }
}

void Maze::Draw(const glm::mat4& view,
    const glm::mat4& proj,
    const glm::vec3& viewPos,
    const glm::vec3& lightPos,
    const glm::vec3& lightColor) const
{
    // safe fallback if not set
    GLuint floorID = m_floorTex ? m_floorTex->ID : 0;
    GLuint wallID = m_wallTex ? m_wallTex->ID : 0;

    for (size_t i = 0; i < m_floor.size(); ++i)
        m_floor[i].Draw(view, proj, viewPos, lightPos, lightColor, floorID);

    for (size_t i = 0; i < m_walls.size(); ++i)
        m_walls[i].Draw(view, proj, viewPos, lightPos, lightColor, wallID);
}

