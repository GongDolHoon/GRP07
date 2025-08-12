#include "Mesh.h"

Mesh::Mesh(void)
	: _vertexBuffer()
	, _indexBuffer()
{
}

bool Mesh::Initialize(ID3D11Device* device, const std::vector<Vertex>& vertices, const std::vector<uint32_t> indices)
{
	if (!_vertexBuffer.Initialize(device, vertices.data(), sizeof(Vertex), static_cast<UINT>(vertices.size())))
	{
		return false;
	}

	if (!_indexBuffer.Initialize(device, indices.data(), static_cast<UINT>(indices.size())))
	{
		return false;
	}

	return true;
}

void Mesh::Bind(ID3D11DeviceContext* context) const
{
	_vertexBuffer.Bind(context);
	_indexBuffer.Bind(context);
}
