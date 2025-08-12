#include "CubeMesh.h"

#include <array>
#include <vector>

bool CubeMesh::Initialize(ID3D11Device* device)
{
    std::array<Vertex, 8> vertices = {
        Vertex{{-1.f, -1.f, -1.f}},
        Vertex{{-1.f,  1.f, -1.f}},
        Vertex{{ 1.f,  1.f, -1.f}},
        Vertex{{ 1.f, -1.f, -1.f}},
        Vertex{{-1.f, -1.f,  1.f}},
        Vertex{{-1.f,  1.f,  1.f}},
        Vertex{{ 1.f,  1.f,  1.f}},
        Vertex{{ 1.f, -1.f,  1.f}},
    };

    std::array<uint32_t, 36> indices = {
        0,1,2, 0,2,3,
        4,6,5, 4,7,6,
        4,5,1, 4,1,0,
        3,2,6, 3,6,7,
        1,5,6, 1,6,2,
        4,0,3, 4,3,7
    };

    std::vector<Vertex> verts(vertices.begin(), vertices.end());
    std::vector<uint32_t> inds(indices.begin(), indices.end());

    return Mesh::Initialize(device, verts, inds);
}
