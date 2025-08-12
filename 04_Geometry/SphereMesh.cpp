#include "SphereMesh.h"

#include <vector>
#include <cstdint>
#include <cmath>
#include <DirectXMath.h>

bool SphereMesh::Initialize(ID3D11Device* device)
{
	const uint32_t latitudeBands = 20;
	const uint32_t longitudeBands = 20;

	std::vector<Vertex> vertices;
	std::vector<uint32_t> indices;

	for (uint32_t lat = 0; lat <= latitudeBands; ++lat)
	{
		float theta = static_cast<float>(lat) * DirectX::XM_PI / static_cast<float>(latitudeBands);
		float sinTheta = std::sin(theta);
		float cosTheta = std::cos(theta);

		for (uint32_t lon = 0; lon <= longitudeBands; ++lon)
		{
			float phi = static_cast<float>(lon) * DirectX::XM_2PI / static_cast<float>(longitudeBands);
			float sinPhi = std::sin(phi);
			float cosPhi = std::cos(phi);

			Vertex v{};
			v.position = { cosPhi * sinTheta, cosTheta, sinPhi * sinTheta };
			v.normal = v.position;
			v.tex = { static_cast<float>(lon) / static_cast<float>(longitudeBands),
			1.f - static_cast<float>(lat) / static_cast<float>(latitudeBands) };
			vertices.push_back(v);
		}
	}

	for (uint32_t lat = 0; lat < latitudeBands; ++lat)
	{
		for (uint32_t lon = 0; lon < longitudeBands; ++lon)
		{
			uint32_t first = lat * (longitudeBands + 1) + lon;
			uint32_t second = first + longitudeBands + 1;

			indices.push_back(first);
			indices.push_back(second);
			indices.push_back(first + 1);

			indices.push_back(second);
			indices.push_back(second + 1);
			indices.push_back(first + 1);
		}
	}

	return Mesh::Initialize(device, vertices, indices);
}
