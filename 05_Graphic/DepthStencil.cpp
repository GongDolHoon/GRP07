#include "DepthStencil.h"

DepthStencil::DepthStencil(void)
	: _depthStencilBuffer(nullptr)
	, _depthStencilView(nullptr)
	, _depthStencilState(nullptr)
	, _skyboxDepthStencilState(nullptr)
	, _renderTargetView(nullptr)
{
}

bool DepthStencil::Initialize(ID3D11Device* device, ID3D11RenderTargetView* renderTargetView)
{
	_renderTargetView = renderTargetView;

	Microsoft::WRL::ComPtr<ID3D11Resource> resource;
	renderTargetView->GetResource(resource.GetAddressOf());
	Microsoft::WRL::ComPtr<ID3D11Texture2D> backBuffer;
	resource.As(&backBuffer);
	if (backBuffer == nullptr)
	{
		return false;
	}

	D3D11_TEXTURE2D_DESC backBufferDescription{};
	backBuffer->GetDesc(&backBufferDescription);

	D3D11_TEXTURE2D_DESC depthDescription{};
	depthDescription.Width = backBufferDescription.Width;
	depthDescription.Height = backBufferDescription.Height;
	depthDescription.MipLevels = 1;
	depthDescription.ArraySize = 1;
	depthDescription.Format = DXGI_FORMAT_D24_UNORM_S8_UINT;
	depthDescription.SampleDesc.Count = 1;
	depthDescription.BindFlags = D3D11_BIND_DEPTH_STENCIL;
	if (FAILED(device->CreateTexture2D(&depthDescription, nullptr, _depthStencilBuffer.GetAddressOf())))
	{
		return false;
	}
	if (FAILED(device->CreateDepthStencilView(_depthStencilBuffer.Get(), nullptr, _depthStencilView.GetAddressOf())))
	{
		return false;
	}

	D3D11_DEPTH_STENCIL_DESC skyboxDepthDescription{};
	skyboxDepthDescription.DepthEnable = TRUE;
	skyboxDepthDescription.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ZERO;
	skyboxDepthDescription.DepthFunc = D3D11_COMPARISON_LESS_EQUAL;
	if (FAILED(device->CreateDepthStencilState(&skyboxDepthDescription, _skyboxDepthStencilState.GetAddressOf())))
	{
		return false;
	}

	D3D11_DEPTH_STENCIL_DESC depthStencilDescription{};
	depthStencilDescription.DepthEnable = TRUE;
	depthStencilDescription.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ALL;
	depthStencilDescription.DepthFunc = D3D11_COMPARISON_LESS;
	if (FAILED(device->CreateDepthStencilState(&depthStencilDescription, _depthStencilState.GetAddressOf())))
	{
		return false;
	}

	return true;
}

void DepthStencil::Bind(ID3D11DeviceContext* context)
{
	context->OMSetDepthStencilState(_depthStencilState.Get(), 0);
	ID3D11RenderTargetView* rtv = _renderTargetView;
	context->OMSetRenderTargets(1, &rtv, _depthStencilView.Get());
}

void DepthStencil::BindSkybox(ID3D11DeviceContext* context)
{
	context->OMSetDepthStencilState(_skyboxDepthStencilState.Get(), 0);
	ID3D11RenderTargetView* rtv = _renderTargetView;
	context->OMSetRenderTargets(1, &rtv, _depthStencilView.Get());
}

void DepthStencil::Clear(ID3D11DeviceContext* context)
{
	context->ClearDepthStencilView(_depthStencilView.Get(), D3D11_CLEAR_DEPTH | D3D11_CLEAR_STENCIL, 1.0f, 0);
}

void DepthStencil::CleanUp(void)
{
	_skyboxDepthStencilState.Reset();
	_depthStencilState.Reset();
	_depthStencilView.Reset();
	_depthStencilBuffer.Reset();
	_renderTargetView = nullptr;
}
