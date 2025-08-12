#pragma once

#include <d3d11.h>
#include <memory>

#include "VertexShader.h"
#include "PixelShader.h"
#include "Texture.h"

class Material
{
public:
	Material(void);
	~Material(void) = default;

public:
	inline void SetVertexShader(const std::shared_ptr<VertexShader>& vertexShader) { _vertexShader = vertexShader; }
	inline void SetPixelShader(const std::shared_ptr<PixelShader>& pixelShader) { _pixelShader = pixelShader; }
	inline void SetTexture1(const std::shared_ptr<Texture>& texture) { _texture1 = texture; }
	inline void SetTexture2(const std::shared_ptr<Texture>& texture) { _texture2 = texture; }
	inline void SetSamplerState(ID3D11SamplerState* samplerState) { _samplerState = samplerState; }

public:
	void Bind(ID3D11DeviceContext* context);

private:
	std::shared_ptr<VertexShader> _vertexShader;
	std::shared_ptr<PixelShader> _pixelShader;
	std::shared_ptr<Texture> _texture1;
	std::shared_ptr<Texture> _texture2;
	ID3D11SamplerState* _samplerState;
};