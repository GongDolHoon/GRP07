#pragma once

#include <wrl/client.h>	
#include <d3d11.h>
#include <DirectXMath.h>
#include <vector>

#include "..\05_Graphic\VertexBuffer.h"
#include "..\05_Graphic\IndexBuffer.h"

struct Vertex
{
	DirectX::XMFLOAT3 position;
	DirectX::XMFLOAT3 normal;
	DirectX::XMFLOAT2 tex;
};

class Mesh
{
public:
	Mesh(void);
	virtual ~Mesh(void) = default;

public:
	bool Initialize(ID3D11Device* device, const std::vector<Vertex>& vertices, const std::vector<uint32_t> indices);
	void Bind(ID3D11DeviceContext* context) const;
	
public:
	inline uint32_t GetIndexCount(void) const { return _indexBuffer.GetCount(); }

private:
	VertexBuffer _vertexBuffer;
	IndexBuffer _indexBuffer;
};