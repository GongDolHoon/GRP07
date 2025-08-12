#pragma once

#include <wrl/client.h>
#include <d3d11.h>
#include <string>

class Texture
{
public:
	Texture(ID3D11Device* device, ID3D11DeviceContext* context);
	~Texture(void) = default;

public:
	bool Create(const std::wstring& filePath);

public:
	inline ID3D11ShaderResourceView* GetShaderResourceView(void) const { return _shaderResourceView.Get(); }

private:
	Microsoft::WRL::ComPtr<ID3D11Device> _device;
	Microsoft::WRL::ComPtr<ID3D11DeviceContext> _context;
	Microsoft::WRL::ComPtr<ID3D11ShaderResourceView> _shaderResourceView;
};