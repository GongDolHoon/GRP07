#pragma once

#include <wrl/client.h>
#include <d3d11.h>
#include <d3dcompiler.h>

class InputLayout
{
public:
	InputLayout(void);
	~InputLayout(void) = default;

public:
	bool Initialize(ID3D11Device* device, const D3D11_INPUT_ELEMENT_DESC* layout, UINT numElements, ID3DBlob* shaderBlob);
	void Bind(ID3D11DeviceContext* context) const;

private:
	Microsoft::WRL::ComPtr<ID3D11InputLayout> _inputLayout;
};