#pragma once

#include "Shader.h"

class VertexShader : public Shader
{
public:
	VertexShader(void);
	~VertexShader(void) = default;

public:
	bool Create(ID3D11Device* device, const std::wstring& file, const std::string& entryPoint = "main") override;
	Microsoft::WRL::ComPtr<ID3D11VertexShader>& GetShader(void);

private:
	Microsoft::WRL::ComPtr<ID3D11VertexShader> _vs;
};