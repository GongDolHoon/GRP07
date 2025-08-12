#include "Texture.h"

#include <directxtk/WICTextureLoader.h>
#include <directxtk/DDSTextureLoader.h>
#include <algorithm>

Texture::Texture(ID3D11Device* device, ID3D11DeviceContext* context)
	: _device(device)
	, _context(context)
	, _shaderResourceView(nullptr)
{
}

bool Texture::Create(const std::wstring& filePath)
{
	std::wstring extension = filePath.substr(filePath.find_last_of(L'.') + 1);
	std::transform(extension.begin(), extension.end(), extension.begin(), ::towlower);

	HRESULT hr = E_FAIL;
	if (extension == L"dds")
	{
		hr = DirectX::CreateDDSTextureFromFileEx(_device.Get(), _context.Get(), filePath.c_str(), 0, D3D11_USAGE_DEFAULT, D3D11_BIND_SHADER_RESOURCE, 0, D3D11_RESOURCE_MISC_TEXTURECUBE, DirectX::DDS_LOADER_DEFAULT, nullptr, _shaderResourceView.GetAddressOf(), nullptr);
	}
	else
	{
		hr = DirectX::CreateWICTextureFromFile(_device.Get(), _context.Get(), filePath.c_str(), nullptr, _shaderResourceView.GetAddressOf());
	}

	return SUCCEEDED(hr);
}
