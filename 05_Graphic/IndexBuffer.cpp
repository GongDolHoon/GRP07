#include "IndexBuffer.h"

IndexBuffer::IndexBuffer(void)
	: _buffer(nullptr)
	, _count(0)
{
}

bool IndexBuffer::Initialize(ID3D11Device* device, const uint32_t* indices, UINT count)
{
	_count = count;

	D3D11_BUFFER_DESC desc{};
	desc.Usage = D3D11_USAGE_IMMUTABLE;
	desc.ByteWidth = sizeof(uint32_t) * count;
	desc.BindFlags = D3D11_BIND_INDEX_BUFFER;
	desc.CPUAccessFlags = 0;
	desc.StructureByteStride = sizeof(uint32_t);

	D3D11_SUBRESOURCE_DATA data{};
	data.pSysMem = indices;
	data.SysMemPitch = 0;
	data.SysMemSlicePitch = 0;

	return SUCCEEDED(device->CreateBuffer(&desc, &data, _buffer.GetAddressOf()));
}

void IndexBuffer::Bind(ID3D11DeviceContext* context) const
{
	context->IASetIndexBuffer(_buffer.Get(), DXGI_FORMAT_R32_UINT, 0);
}
