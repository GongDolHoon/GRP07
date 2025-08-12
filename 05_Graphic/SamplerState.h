#pragma once

#include <wrl/client.h>
#include <d3d11.h>

class SamplerState
{
public:
	SamplerState(void);
	~SamplerState(void) = default;

public:
	bool Initialize(ID3D11Device* device, const D3D11_SAMPLER_DESC& desc);
	void Bind(ID3D11DeviceContext* context, UINT slot = 0) const;

private:
	Microsoft::WRL::ComPtr<ID3D11SamplerState> _state;
};