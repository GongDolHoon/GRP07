#pragma once

#include <wrl/client.h>
#include <d3d11.h>
#include <cstring>

template <typename DATA>
class ConstantBuffer
{
public:
	ConstantBuffer(ID3D11Device* device = nullptr, ID3D11DeviceContext* context = nullptr)
		: _buffer(nullptr)
		, _device(device)
		, _context(context)
	{
	}
	~ConstantBuffer(void) = default;

public:
	bool Create()
	{
		D3D11_BUFFER_DESC desc{};
		desc.Usage = D3D11_USAGE_DYNAMIC;
		desc.ByteWidth = sizeof(DATA);
		desc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
		desc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
		desc.MiscFlags = 0;
		desc.StructureByteStride = 0;

		return SUCCEEDED(_device->CreateBuffer(&desc, nullptr, _buffer.GetAddressOf()));
	}

	void CopyData(const DATA& source)
	{
		D3D11_MAPPED_SUBRESOURCE mapped{};
		if (SUCCEEDED(_context->Map(_buffer.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &mapped)))
		{
			std::memcpy(mapped.pData, &source, sizeof(DATA));
			_context->Unmap(_buffer.Get(), 0);
		}
	}

public:
	Microsoft::WRL::ComPtr<ID3D11Buffer>& GetBuffer()
	{
		return _buffer;
	}

private:
	Microsoft::WRL::ComPtr<ID3D11Buffer> _buffer;
	ID3D11Device* _device;
	ID3D11DeviceContext* _context;
};