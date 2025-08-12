#include "InputLayout.h"

InputLayout::InputLayout(void)
	: _inputLayout(nullptr)
{
}

bool InputLayout::Initialize(ID3D11Device* device, const D3D11_INPUT_ELEMENT_DESC* layout, UINT numElements, ID3DBlob* shaderBlob)
{
	return SUCCEEDED(device->CreateInputLayout(layout, numElements, shaderBlob->GetBufferPointer(), shaderBlob->GetBufferSize(), _inputLayout.GetAddressOf()));
}

void InputLayout::Bind(ID3D11DeviceContext* context) const
{
	context->IASetInputLayout(_inputLayout.Get());
}
