#include "Material.h"

Material::Material(void)
	: _samplerState(nullptr)
{
}

void Material::Bind(ID3D11DeviceContext* context)
{
	if (_vertexShader)
	{
		context->VSSetShader(_vertexShader->GetShader().Get(), nullptr, 0);
	}

	if (_pixelShader)
	{
		context->PSSetShader(_pixelShader->GetShader().Get(), nullptr, 0);
	}

	ID3D11ShaderResourceView* srv[2] = {
		_texture1 ? _texture1->GetShaderResourceView() : nullptr,
		_texture2 ? _texture2->GetShaderResourceView() : nullptr,
	};
	context->PSSetShaderResources(0, 2, srv);

	if (_samplerState)
	{
		context->PSSetSamplers(0, 1, &_samplerState);
	}
}
