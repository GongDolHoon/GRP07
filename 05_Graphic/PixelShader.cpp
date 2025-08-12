#include "PixelShader.h"

PixelShader::PixelShader(void)
	: _ps(nullptr)
{
}

bool PixelShader::Create(ID3D11Device* device, const std::wstring& file, const std::string& entryPoint)
{
	if (!LoadShaderFromFile(device, file, entryPoint, "ps_5_0"))
	{
		return false;
	}

	return SUCCEEDED(_device->CreatePixelShader(_blob->GetBufferPointer(), _blob->GetBufferSize(), nullptr, _ps.GetAddressOf()));
}

Microsoft::WRL::ComPtr<ID3D11PixelShader>& PixelShader::GetShader(void)
{
	return _ps;
}
