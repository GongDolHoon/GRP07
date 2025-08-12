#pragma once

#include <Windows.h>
#include <wrl/client.h>
#include <d3d11.h>
#include <dxgi.h>

class RenderDevice
{
public:
	RenderDevice(HWND hWnd);
	~RenderDevice(void) = default;

	RenderDevice(const RenderDevice&) = delete;
	RenderDevice(RenderDevice&&) = delete;
	RenderDevice& operator=(const RenderDevice&) = delete;
	RenderDevice& operator=(RenderDevice&&) = delete;

public:
	void RenderBegin(void);
	void RenderEnd(void);
	bool Resize(float width, float height);

public:
	inline ID3D11Device* GetDevice(void) const { return _device.Get(); }
	inline ID3D11DeviceContext* GetContext(void) const { return _context.Get(); }
	inline ID3D11RenderTargetView* GetRenderTargetView(void) const { return _renderTargetView.Get(); }
	void SetViewport(float width, float height, float topLeftX = 0.f, float topLeftY = 0.f);

private:
	void CreateDevice(void);
	void CreateSwapChain(HWND hWnd);
	void CreateRenderTarget(void);
	void CreateViewport(void);

private:
	Microsoft::WRL::ComPtr<ID3D11Device> _device;
	Microsoft::WRL::ComPtr<ID3D11DeviceContext> _context;
	Microsoft::WRL::ComPtr<IDXGISwapChain> _swapChain;
	Microsoft::WRL::ComPtr<ID3D11RenderTargetView> _renderTargetView;
	D3D11_VIEWPORT _viewport;
	float _width;
	float _height;
};