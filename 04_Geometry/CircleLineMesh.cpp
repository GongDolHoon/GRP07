#include "CircleLineMesh.h"

#include <vector>
#include <DirectXMath.h>
#include <cmath>

bool CircleLineMesh::Initialize(ID3D11Device* device, float radius, uint32_t segments, bool dotted)
{
    if (segments < 3)
    {
        return false;
    }

    std::vector<Vertex> vertices;
    std::vector<uint32_t> indices;

    float step = DirectX::XM_2PI / static_cast<float>(segments);
    if (dotted == false)
    {
        for (uint32_t i = 0; i <= segments; ++i)
        {
            float angle = step * static_cast<float>(i);
            float x = cosf(angle) * radius;
            float z = sinf(angle) * radius;
            vertices.push_back(Vertex{{x, 0.f, z}, {0.f, 1.f, 0.f}, {0.f, 0.f}});
            indices.push_back(i);
        }
    }
    else
    {
        for (uint32_t i = 0; i < segments; ++i)
        {
            float angle = step * static_cast<float>(i);
            float x = cosf(angle) * radius;
            float z = sinf(angle) * radius;
            vertices.push_back(Vertex{{x, 0.f, z}, {0.f, 1.f, 0.f}, {0.f, 0.f}});
        }

        for (uint32_t i = 0; i < segments; ++i)
        {
            uint32_t next = (i + 1) % segments;
            indices.push_back(i);
            indices.push_back(next);
        }
    }

    return Mesh::Initialize(device, vertices, indices);
}
