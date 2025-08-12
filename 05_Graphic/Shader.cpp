#include "Shader.h"

#include <iostream>

Shader::Shader(void)
	: _device(nullptr)
	, _blob(nullptr)
{
}

ID3DBlob* Shader::GetBlob(void) const
{
	return _blob.Get();
}

bool Shader::LoadShaderFromFile(ID3D11Device* device, const std::wstring& file, const std::string& entryPoint, const std::string& shaderModel)
{
	_device = device;

    Microsoft::WRL::ComPtr<ID3DBlob> errorBlob;
    HRESULT hr = D3DCompileFromFile(file.c_str(), nullptr, nullptr, entryPoint.c_str(), shaderModel.c_str(), 0, 0, _blob.GetAddressOf(), errorBlob.GetAddressOf());
    if (FAILED(hr))
    {
        if (errorBlob)
        {
            std::cerr << static_cast<const char*>(errorBlob->GetBufferPointer());
            errorBlob.Reset();
        }
        return false;
    }

    return true;
}
