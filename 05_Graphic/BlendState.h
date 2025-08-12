#pragma once

#include <wrl/client.h>
#include <d3d11.h>

class BlendState
{
public:
	BlendState(void);
	~BlendState(void) = default;

public:
	bool Initialize(ID3D11Device* device, const D3D11_BLEND_DESC& desc);
	void Bind(ID3D11DeviceContext* context, const float blendFactor[4] = nullptr, UINT sampleMask = 0xFFFFFFFF) const;

private:
	Microsoft::WRL::ComPtr<ID3D11BlendState> _state;
};