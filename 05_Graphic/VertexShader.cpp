#include "VertexShader.h"

VertexShader::VertexShader(void)
	: _vs(nullptr)
{
}

bool VertexShader::Create(ID3D11Device* device, const std::wstring& file, const std::string& entryPoint)
{
	if (!LoadShaderFromFile(device, file, entryPoint, "vs_5_0"))
	{
		return false;
	}

	return SUCCEEDED(_device->CreateVertexShader(_blob->GetBufferPointer(), _blob->GetBufferSize(), nullptr, _vs.GetAddressOf()));
}

Microsoft::WRL::ComPtr<ID3D11VertexShader>& VertexShader::GetShader(void)
{
	return _vs;
}
