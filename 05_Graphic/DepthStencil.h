#pragma once

#include <wrl/client.h>
#include <d3d11.h>

class DepthStencil
{
public:
	DepthStencil(void);
	~DepthStencil(void) = default;

public:
	bool Initialize(ID3D11Device* device, ID3D11RenderTargetView* renderTargetView);
	void Bind(ID3D11DeviceContext* context);
	void BindSkybox(ID3D11DeviceContext* context);
	void Clear(ID3D11DeviceContext* context);
	void CleanUp(void);

private:
	Microsoft::WRL::ComPtr<ID3D11Texture2D> _depthStencilBuffer;
	Microsoft::WRL::ComPtr<ID3D11DepthStencilView> _depthStencilView;
	Microsoft::WRL::ComPtr<ID3D11DepthStencilState> _depthStencilState;
	Microsoft::WRL::ComPtr<ID3D11DepthStencilState> _skyboxDepthStencilState;
	ID3D11RenderTargetView* _renderTargetView;
};
