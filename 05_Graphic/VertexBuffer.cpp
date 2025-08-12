#include "VertexBuffer.h"

VertexBuffer::VertexBuffer(void)
	: _buffer(nullptr)
	, _stride(0)
{
}

bool VertexBuffer::Initialize(ID3D11Device* device, const void* vertices, UINT stride, UINT count)
{
	_stride = stride;

	D3D11_BUFFER_DESC desc{};
	desc.Usage = D3D11_USAGE_IMMUTABLE;
	desc.ByteWidth = stride * count;
	desc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
	desc.CPUAccessFlags = 0;
	desc.StructureByteStride = stride;

	D3D11_SUBRESOURCE_DATA data{};
	data.pSysMem = vertices;

	return SUCCEEDED(device->CreateBuffer(&desc, &data, _buffer.GetAddressOf()));
}

void VertexBuffer::Bind(ID3D11DeviceContext* context) const
{
	UINT offset = 0;
	ID3D11Buffer* buffer = _buffer.Get();
	context->IASetVertexBuffers(0, 1, &buffer, &_stride, &offset);
}
