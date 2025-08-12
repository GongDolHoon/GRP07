#include "BlendState.h"

BlendState::BlendState(void)
	: _state(nullptr)
{
}

bool BlendState::Initialize(ID3D11Device* device, const D3D11_BLEND_DESC& desc)
{
	return SUCCEEDED(device->CreateBlendState(&desc, _state.GetAddressOf()));
}

void BlendState::Bind(ID3D11DeviceContext* context, const float blendFactor[4], UINT sampleMask) const
{
	context->OMSetBlendState(_state.Get(), blendFactor, sampleMask);
}
