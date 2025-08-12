#pragma once

#include <wrl/client.h>
#include <d3d11.h>
#include <cstdint>

class IndexBuffer
{
public:
	IndexBuffer(void);
	~IndexBuffer(void) = default;

public:
	bool Initialize(ID3D11Device* device, const uint32_t* indices, UINT count);
	void Bind(ID3D11DeviceContext* context) const;
	inline UINT GetCount(void) const {return _count; }

private:
	Microsoft::WRL::ComPtr<ID3D11Buffer> _buffer;
	UINT _count;
};