#include "SamplerState.h"

SamplerState::SamplerState(void)
	: _state(nullptr)
{
}

bool SamplerState::Initialize(ID3D11Device* device, const D3D11_SAMPLER_DESC& desc)
{
	return SUCCEEDED(device->CreateSamplerState(&desc, _state.GetAddressOf()));
}

void SamplerState::Bind(ID3D11DeviceContext* context, UINT slot) const
{
	ID3D11SamplerState* sampler = _state.Get();
	context->PSSetSamplers(slot, 1, &sampler);
}
