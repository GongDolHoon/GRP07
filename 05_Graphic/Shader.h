#pragma once

#include <wrl/client.h>
#include <d3d11.h>
#include <d3dcompiler.h>
#include <string>

class Shader abstract
{
public:
	Shader(void);
	virtual ~Shader(void) = default;

public:
	virtual bool Create(ID3D11Device* device, const std::wstring& file, const std::string& entryPoint = "main") = 0;
	ID3DBlob* GetBlob(void) const;

protected:
	bool LoadShaderFromFile(ID3D11Device* device, const std::wstring& file, const std::string& entryPoint, const std::string& shaderModel);

protected:
	Microsoft::WRL::ComPtr<ID3D11Device> _device;
	Microsoft::WRL::ComPtr<ID3DBlob> _blob;
};