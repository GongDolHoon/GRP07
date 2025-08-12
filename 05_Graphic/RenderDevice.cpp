#include "RenderDevice.h"

#include <iostream>

RenderDevice::RenderDevice(HWND hWnd)
	: _device(nullptr)
	, _context(nullptr)
	, _swapChain(nullptr)
	, _renderTargetView(nullptr)
	, _viewport{}
	, _width(0.f)
	, _height(0.f)
{
	RECT rect{};
	GetClientRect(hWnd, &rect);
	_width = static_cast<float>(rect.right - rect.left);
	_height = static_cast<float>(rect.bottom - rect.top);

	CreateDevice();
	if (_device == nullptr || _context == nullptr)
	{
		return;
	}

	CreateSwapChain(hWnd);
	if (_swapChain == nullptr)
	{
		_device.Reset();
		_context.Reset();
		return;
	}

	CreateRenderTarget();
	if (_renderTargetView == nullptr)
	{
		_swapChain.Reset();
		_device.Reset();
		_context.Reset();
		return;
	}

	CreateViewport();
}

void RenderDevice::RenderBegin(void)
{
	float emptyBackground[4] = {0.f, 0.f, 0.f, 1.f};
	_context->ClearRenderTargetView(_renderTargetView.Get(), emptyBackground);
}

void RenderDevice::RenderEnd(void)
{
	_swapChain->Present(1, 0);
}

void RenderDevice::SetViewport(float width, float height, float topLeftX, float topLeftY)
{
	_viewport.TopLeftX = topLeftX;
	_viewport.TopLeftY = topLeftY;
	_viewport.Width = width;
	_viewport.Height = height;
	_viewport.MinDepth = 0.f;
	_viewport.MaxDepth = 1.f;
	_width = width;
	_height = height;
	_context->RSSetViewports(1, &_viewport);
}

void RenderDevice::CreateDevice(void)
{
	UINT flags = 0;
#ifdef _DEBUG
	flags |= D3D11_CREATE_DEVICE_DEBUG;
#endif
	D3D_FEATURE_LEVEL featureLevel;
	HRESULT hr = D3D11CreateDevice(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, flags, nullptr, 0, D3D11_SDK_VERSION, _device.GetAddressOf(), &featureLevel, _context.GetAddressOf());
	if (FAILED(hr))
	{
		std::cerr << "D3D11CreateDevice failed: 0x" << std::hex << hr << std::endl;
		_device.Reset();
		_context.Reset();
	}
}

void RenderDevice::CreateSwapChain(HWND hWnd)
{
	Microsoft::WRL::ComPtr<IDXGIDevice> dxgiDevice;
	HRESULT hr = _device.As(&dxgiDevice);
	if (FAILED(hr))
	{
		std::cerr << "_device.As for IDXGIDevice failed: 0x" << std::hex << hr << std::endl;
		return;
	}
	Microsoft::WRL::ComPtr<IDXGIAdapter> adapter;
	hr = dxgiDevice->GetAdapter(adapter.GetAddressOf());
	if (FAILED(hr))
	{
		std::cerr << "GetAdapter failed: 0x" << std::hex << hr << std::endl;
		return;
	}
	Microsoft::WRL::ComPtr<IDXGIFactory> factory;
	hr = adapter->GetParent(__uuidof(IDXGIFactory), reinterpret_cast<void**>(factory.GetAddressOf()));
	if (FAILED(hr))
	{
		std::cerr << "GetParent failed: 0x" << std::hex << hr << std::endl;
		return;
	}

	DXGI_SWAP_CHAIN_DESC desc{};
	desc.BufferDesc.Width = static_cast<UINT>(_width);
	desc.BufferDesc.Height = static_cast<UINT>(_height);
	desc.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
	desc.SampleDesc.Count = 1;
	desc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
	desc.BufferCount = 1;
	desc.OutputWindow = hWnd;
	desc.Windowed = TRUE;
	hr = factory->CreateSwapChain(_device.Get(), &desc, _swapChain.GetAddressOf());
	if (FAILED(hr))
	{
		std::cerr << "CreateSwapChain failed: 0x" << std::hex << hr << std::endl;
		_swapChain.Reset();
	}
}

void RenderDevice::CreateRenderTarget(void)
{
	Microsoft::WRL::ComPtr<ID3D11Texture2D> backBuffer;
	HRESULT hr = _swapChain->GetBuffer(0, __uuidof(ID3D11Texture2D), reinterpret_cast<void**>(backBuffer.GetAddressOf()));
	if (FAILED(hr))
	{
		std::cerr << "GetBuffer failed: 0x" << std::hex << hr << std::endl;
		return;
	}
	hr = _device->CreateRenderTargetView(backBuffer.Get(), nullptr, _renderTargetView.GetAddressOf());
	if (FAILED(hr))
	{
		std::cerr << "CreateRenderTargetView failed: 0x" << std::hex << hr << std::endl;
		_renderTargetView.Reset();
		return;
	}
	_context->OMSetRenderTargets(1, _renderTargetView.GetAddressOf(), nullptr);
}

void RenderDevice::CreateViewport(void)
{
	_viewport.TopLeftX = 0.f;
	_viewport.TopLeftY = 0.f;
	_viewport.Width = _width;
	_viewport.Height = _height;
	_viewport.MinDepth = 0.f;
	_viewport.MaxDepth = 1.f;
	_context->RSSetViewports(1, &_viewport);
}

bool RenderDevice::Resize(float width, float height)
{
	if (_swapChain == nullptr)
	{
		return false;
	}

	_context->OMSetRenderTargets(0, nullptr, nullptr);
	_renderTargetView.Reset();

	HRESULT hr = _swapChain->ResizeBuffers(0, static_cast<UINT>(width), static_cast<UINT>(height), DXGI_FORMAT_UNKNOWN, 0);
	if (FAILED(hr))
	{
		std::cerr << "ResizeBuffers failed: 0x" << std::hex << hr << std::endl;
		return false;
	}

	_width = width;
	_height = height;

	CreateRenderTarget();
	CreateViewport();

	return _renderTargetView != nullptr;
}
