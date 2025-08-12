#pragma once

#include "Shader.h"

class PixelShader : public Shader
{
public:
	PixelShader(void);
	~PixelShader(void) = default;

public:
	bool Create(ID3D11Device* device, const std::wstring& file, const std::string& entryPoint = "main") override;
	Microsoft::WRL::ComPtr<ID3D11PixelShader>& GetShader(void);

private:
	Microsoft::WRL::ComPtr<ID3D11PixelShader> _ps;
};
