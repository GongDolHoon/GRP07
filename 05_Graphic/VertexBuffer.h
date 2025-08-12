#pragma once

#include <wrl/client.h>
#include <d3d11.h>

class VertexBuffer
{
public:
	VertexBuffer(void);
	~VertexBuffer(void) = default;

public:
	bool Initialize(ID3D11Device* device, const void* vertices, UINT stride, UINT count);
	void Bind(ID3D11DeviceContext* context) const;

private:
	Microsoft::WRL::ComPtr<ID3D11Buffer> _buffer;
	UINT _stride;
};