#include "RenderManager.h"

#include <d3dcompiler.h>
#include <DirectXMath.h>
#include <iostream>

#include "..\04_Geometry\Mesh.h"
#include "..\05_Graphic\RenderDevice.h"
#include "..\05_Graphic\Material.h"
#include "..\05_Graphic\VertexShader.h"

using namespace std;

struct PlanetConstantBufferData
{
	DirectX::XMMATRIX mvp;
	DirectX::XMMATRIX world;
	DirectX::XMFLOAT3 lightDirection;
	float lightIntensity;
	DirectX::XMFLOAT3 lightColor;
	float specularIntensity;
	DirectX::XMFLOAT3 ambientColor;
	float ambientIntensity;
	DirectX::XMFLOAT3 lightPosition;
	float padding;
	DirectX::XMFLOAT3 cameraPosition;
	float emissiveIntensity;
	DirectX::XMFLOAT3 emissiveColor;
	float padding2;
};

static_assert((sizeof(PlanetConstantBufferData) % 16) == 0, "PlanetConstantBufferData size must be 16-byte aligned");

struct SunConstantBufferData
{
	DirectX::XMMATRIX mvp;
	DirectX::XMFLOAT3 sunColor;
	float sunIntensity;
};

static_assert((sizeof(SunConstantBufferData) % 16) == 0, "SunConstantBufferData size must be 16-byte aligned");

struct SkyboxConstantBufferData
{
	DirectX::XMMATRIX mvp;
};

static_assert((sizeof(SkyboxConstantBufferData) % 16) == 0, "SkyboxConstantBufferData size must be 16-byte aligned");

struct OrbitConstantBufferData
{
	DirectX::XMMATRIX mvp;
	DirectX::XMFLOAT4 color;
};

static_assert((sizeof(OrbitConstantBufferData) % 16) == 0, "OrbitConstantBufferData size must be 16-byte aligned");

RenderManager::RenderManager(void)
	: _renderDevice(nullptr)
	, _depthStencil()
	, _planetConstantBuffer()
	, _sunConstantBuffer()
	, _skyboxConstantBuffer()
	, _orbitConstantBuffer()
	, _samplerState()
	, _defaultRasterizerState()
	, _skyboxRasterizerState()
	, _ringBlendState()
	, _view(DirectX::XMMatrixIdentity())
	, _projection(DirectX::XMMatrixIdentity())
	, _viewProjection(DirectX::XMMatrixIdentity())
	, _lightDirection(0.f, -1.f, 0.f)
	, _lightColor(1.f, 1.f, 1.f)
	, _lightPosition(0.f, 0.f, 0.f)
	, _lightIntensity(1.f)
	, _ambientColor(1.f, 1.f, 1.f)
	, _ambientIntensity(1.f)
	, _cameraPosition(0.f, 0.f, 0.f)
	, _specularIntensity(32.f)
	, _emissiveColor(0.f, 0.f, 0.f)
	, _emissiveIntensity(0.f)
	, _timeManager(nullptr)
{
}
 
RenderManager::~RenderManager(void)
{
	CleanUp();
}

bool RenderManager::Initialize(HWND hWnd)
{
	_renderDevice = std::make_unique<RenderDevice>(hWnd);
	if (_renderDevice->GetDevice() == nullptr || _renderDevice->GetContext() == nullptr || _renderDevice->GetRenderTargetView() == nullptr)
	{
		std::cerr << "RenderDevice initialization failed." << std::endl;
		CleanUp();
		return false;
	}

	ID3D11Device* device = _renderDevice->GetDevice();
	ID3D11DeviceContext* context = _renderDevice->GetContext();

	if (_depthStencil.Initialize(device, _renderDevice->GetRenderTargetView()) == false)
	{
		std::cerr << "DepthStencil initialization failed." << std::endl;
		CleanUp();
		return false;
	}
	_depthStencil.Bind(context);
	
	VertexShader planetVertexShader;
	if (planetVertexShader.Create(device, L"Shaders/PlanetVertexShader.hlsl") == false)
	{
		std::cerr << "Planet vertex shader creation failed." << std::endl;
		CleanUp();
		return false;
	}

	D3D11_INPUT_ELEMENT_DESC layoutDescription[] = {
		{"POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0},
		{"NORMAL", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 12, D3D11_INPUT_PER_VERTEX_DATA, 0} ,
		{"TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT, 0, 24, D3D11_INPUT_PER_VERTEX_DATA, 0}
	};
	if (_inputLayout.Initialize(device, layoutDescription, 3, planetVertexShader.GetBlob()) == false)
	{
		std::cerr << "Input layout initialization failed." << std::endl;
		CleanUp();
		return false;
	}

	VertexShader skyboxVertexShader;
	if (skyboxVertexShader.Create(device, L"Shaders/SkyboxVertexShader.hlsl") == false)
	{
		std::cerr << "Skybox vertex shader creation failed." << std::endl;
		CleanUp();
		return false;
	}
	
	D3D11_INPUT_ELEMENT_DESC skyboxLayout[] = {
			{"POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0},
	};
	if (_skyboxInputLayout.Initialize(device, skyboxLayout, ARRAYSIZE(skyboxLayout), skyboxVertexShader.GetBlob()) == false)
	{
		std::cerr << "Skybox input layout initialization failed." << std::endl;
		CleanUp();
		return false;
	}

	_planetConstantBuffer = ConstantBuffer<PlanetConstantBufferData>(device, context);
	_sunConstantBuffer = ConstantBuffer<SunConstantBufferData>(device, context);
	_skyboxConstantBuffer = ConstantBuffer<SkyboxConstantBufferData>(device, context);
	_orbitConstantBuffer = ConstantBuffer<OrbitConstantBufferData>(device, context);
	if (_planetConstantBuffer.Create() == false || _sunConstantBuffer.Create() == false || _skyboxConstantBuffer.Create() == false || _orbitConstantBuffer.Create() == false)
	{
		std::cerr << "Constant buffer creation failed." << std::endl;
		CleanUp();
		return false;
	}

	D3D11_SAMPLER_DESC samplerDescription{};
	samplerDescription.Filter = D3D11_FILTER_MIN_MAG_MIP_LINEAR;
	samplerDescription.AddressU = D3D11_TEXTURE_ADDRESS_WRAP;
	samplerDescription.AddressV = D3D11_TEXTURE_ADDRESS_WRAP;
	samplerDescription.AddressW = D3D11_TEXTURE_ADDRESS_WRAP;
	if (_samplerState.Initialize(device, samplerDescription) == false)
	{
		std::cerr << "Sampler state initialization failed." << std::endl;
		CleanUp();
		return false;
	}

	D3D11_RASTERIZER_DESC defaultRasterizerDesc{};
	defaultRasterizerDesc.FillMode = D3D11_FILL_SOLID;
	defaultRasterizerDesc.CullMode = D3D11_CULL_BACK;
	defaultRasterizerDesc.FrontCounterClockwise = FALSE;
	if (_defaultRasterizerState.Initialize(device, defaultRasterizerDesc) == false)
	{
		std::cerr << "Default rasterizer state initialization failed." << std::endl;
		CleanUp();
		return false;
	}

	D3D11_RASTERIZER_DESC skyboxRasterizerDesc = defaultRasterizerDesc;
	skyboxRasterizerDesc.FrontCounterClockwise = TRUE;
	if (_skyboxRasterizerState.Initialize(device, skyboxRasterizerDesc) == false)
	{
		std::cerr << "Skybox rasterizer state initialization failed." << std::endl;
		CleanUp();
		return false;
	}

	D3D11_BLEND_DESC ringBlendDesc{};
	ringBlendDesc.RenderTarget[0].BlendEnable = TRUE;
	ringBlendDesc.RenderTarget[0].SrcBlend = D3D11_BLEND_SRC_ALPHA;
	ringBlendDesc.RenderTarget[0].DestBlend = D3D11_BLEND_INV_SRC_ALPHA;
	ringBlendDesc.RenderTarget[0].BlendOp = D3D11_BLEND_OP_ADD;
	ringBlendDesc.RenderTarget[0].SrcBlendAlpha = D3D11_BLEND_ONE;
	ringBlendDesc.RenderTarget[0].DestBlendAlpha = D3D11_BLEND_ZERO;
	ringBlendDesc.RenderTarget[0].BlendOpAlpha = D3D11_BLEND_OP_ADD;
	ringBlendDesc.RenderTarget[0].RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_ALL;
	if (_ringBlendState.Initialize(device, ringBlendDesc) == false)
	{
		std::cerr << "Ring blend state initialization failed." << std::endl;
		CleanUp();
		return false;
	}

	_defaultRasterizerState.Bind(context);

	return true;
}

void RenderManager::BeginFrame()
{
	_renderDevice->RenderBegin();
	_depthStencil.Clear(_renderDevice->GetContext());
}

void RenderManager::EndFrame()
{
	_renderDevice->RenderEnd();
}

void RenderManager::CleanUp()
{
	if (_renderDevice)
	{
		ID3D11DeviceContext* context = _renderDevice->GetContext();
		if (context != nullptr)
		{
			context->ClearState();
		}
		_renderDevice.reset();
	}
	_depthStencil.CleanUp();
}

void RenderManager::Draw(const RenderItem& item, const DirectX::XMMATRIX& worldMatrix)
{
	if (item.mesh == nullptr || item.material == nullptr)
	{
		return;
	}

	ID3D11DeviceContext* context = _renderDevice->GetContext();

	switch (item.type)
	{
	case RenderItemType::Skybox:
	{
		_skyboxRasterizerState.Bind(context);
		_depthStencil.BindSkybox(context);

		DirectX::XMMATRIX view = _view;
		view.r[3] = DirectX::XMVectorSet(0.f, 0.f, 0.f, 1.f);

		SkyboxConstantBufferData cb{};
		cb.mvp = DirectX::XMMatrixTranspose(worldMatrix * view * _projection);
		_skyboxConstantBuffer.CopyData(cb);
		item.mesh->Bind(context);
		_skyboxInputLayout.Bind(context);
		context->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

		ID3D11Buffer* skyboxConstantBuffer = _skyboxConstantBuffer.GetBuffer().Get();
		context->VSSetConstantBuffers(0, 1, &skyboxConstantBuffer);
		context->PSSetConstantBuffers(0, 1, &skyboxConstantBuffer);
		item.material->Bind(context);
		_samplerState.Bind(context);
		context->DrawIndexed(item.mesh->GetIndexCount(), 0, 0);
		_defaultRasterizerState.Bind(context);
		_depthStencil.Bind(context);
		break;
	}
	case RenderItemType::Sun:
	{
		SunConstantBufferData cb{};
		cb.mvp = DirectX::XMMatrixTranspose(worldMatrix * _viewProjection);
		cb.sunColor = _lightColor;
		cb.sunIntensity = _lightIntensity;

		_sunConstantBuffer.CopyData(cb);
		item.mesh->Bind(context);
		_inputLayout.Bind(context);
		context->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

		ID3D11Buffer* sunConstantBuffer = _sunConstantBuffer.GetBuffer().Get();
		context->VSSetConstantBuffers(0, 1, &sunConstantBuffer);
		context->PSSetConstantBuffers(0, 1, &sunConstantBuffer);
		item.material->Bind(context);
		_samplerState.Bind(context);
		context->DrawIndexed(item.mesh->GetIndexCount(), 0, 0);
		break;
	}
	case RenderItemType::Planet:
	{
		PlanetConstantBufferData cb{};
		cb.mvp = DirectX::XMMatrixTranspose(worldMatrix * _viewProjection);
		cb.world = DirectX::XMMatrixTranspose(worldMatrix);
		cb.lightDirection = _lightDirection;
		cb.lightIntensity = _lightIntensity;
		cb.lightColor = _lightColor;
		cb.specularIntensity = _specularIntensity;
		cb.ambientColor = _ambientColor;
		cb.ambientIntensity = _ambientIntensity;
		cb.lightPosition = _lightPosition;
		cb.padding = 0.f;
		cb.cameraPosition = _cameraPosition;
		cb.emissiveIntensity = _emissiveIntensity;
		cb.emissiveColor = _emissiveColor;
		cb.padding2 = 0.f;

		_planetConstantBuffer.CopyData(cb);
		item.mesh->Bind(context);
		_inputLayout.Bind(context);
		context->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

		ID3D11Buffer* planetConstantBuffer = _planetConstantBuffer.GetBuffer().Get();
		context->VSSetConstantBuffers(0, 1, &planetConstantBuffer);
		context->PSSetConstantBuffers(0, 1, &planetConstantBuffer);

		item.material->Bind(context);
		_samplerState.Bind(context);
		context->DrawIndexed(item.mesh->GetIndexCount(), 0, 0);
		break;
	}
	case RenderItemType::Ring:
	{
		PlanetConstantBufferData cb{};
		cb.mvp = DirectX::XMMatrixTranspose(worldMatrix * _viewProjection);
		cb.world = DirectX::XMMatrixTranspose(worldMatrix);
		cb.lightDirection = _lightDirection;
		cb.lightIntensity = _lightIntensity;
		cb.lightColor = _lightColor;
		cb.specularIntensity = _specularIntensity;
		cb.ambientColor = _ambientColor;
		cb.ambientIntensity = _ambientIntensity;
		cb.lightPosition = _lightPosition;
		cb.padding = 0.f;
		cb.cameraPosition = _cameraPosition;
		cb.emissiveIntensity = _emissiveIntensity;
		cb.emissiveColor = _emissiveColor;
		cb.padding2 = 0.f;

		_planetConstantBuffer.CopyData(cb);
		item.mesh->Bind(context);
		_inputLayout.Bind(context);
		context->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

		ID3D11Buffer* planetConstantBuffer = _planetConstantBuffer.GetBuffer().Get();
		context->VSSetConstantBuffers(0, 1, &planetConstantBuffer);
		context->PSSetConstantBuffers(0, 1, &planetConstantBuffer);

		item.material->Bind(context);
		_samplerState.Bind(context);
		_skyboxRasterizerState.Bind(context);
		_ringBlendState.Bind(context);
		context->DrawIndexed(item.mesh->GetIndexCount(), 0, 0);
		context->OMSetBlendState(nullptr, nullptr, 0xffffffff);
		_defaultRasterizerState.Bind(context);
		break;
	}
	case RenderItemType::Orbit:
	{
		OrbitConstantBufferData cb{};
		cb.mvp = DirectX::XMMatrixTranspose(worldMatrix * _viewProjection);
		cb.color = DirectX::XMFLOAT4(1.f, 1.f, 1.f, 0.3f);

		_orbitConstantBuffer.CopyData(cb);
		item.mesh->Bind(context);
		_inputLayout.Bind(context);
		context->IASetPrimitiveTopology(item.topology);

		ID3D11Buffer* orbitConstantBuffer = _orbitConstantBuffer.GetBuffer().Get();
		context->VSSetConstantBuffers(0, 1, &orbitConstantBuffer);
		context->PSSetConstantBuffers(0, 1, &orbitConstantBuffer);

		item.material->Bind(context);
		_samplerState.Bind(context);
		_ringBlendState.Bind(context);
		context->DrawIndexed(item.mesh->GetIndexCount(), 0, 0);
		context->OMSetBlendState(nullptr, nullptr, 0xffffffff);
		break;
	}
	}
}

bool RenderManager::OnResize(int width, int height)
{
	if (_renderDevice == nullptr)
	{
		return false;
	}
	if (_renderDevice->Resize(static_cast<float>(width), static_cast<float>(height)) == false)
	{
		return false;
	}

	_depthStencil.CleanUp();
	if (_depthStencil.Initialize(_renderDevice->GetDevice(), _renderDevice->GetRenderTargetView()) == false)
	{
		return false;
	}
	_depthStencil.Bind(_renderDevice->GetContext());

	return true;
}
