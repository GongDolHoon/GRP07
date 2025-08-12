#include "RasterizerState.h"

RasterizerState::RasterizerState(void)
	: _state(nullptr)
{
}

bool RasterizerState::Initialize(ID3D11Device* device, const D3D11_RASTERIZER_DESC& desc)
{
	return SUCCEEDED(device->CreateRasterizerState(&desc, _state.GetAddressOf()));
}

void RasterizerState::Bind(ID3D11DeviceContext* context) const
{
	context->RSSetState(_state.Get());
}
