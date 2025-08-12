#pragma once

#include <wrl/client.h>
#include <d3d11.h>

class RasterizerState
{
public:
	RasterizerState(void);
	~RasterizerState(void) = default;

public:
	bool Initialize(ID3D11Device* device, const D3D11_RASTERIZER_DESC& desc);
	void Bind(ID3D11DeviceContext* context) const;

private:
	Microsoft::WRL::ComPtr<ID3D11RasterizerState> _state;
};