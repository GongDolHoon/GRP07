#pragma once

#include <wrl/client.h>
#include <d3d11.h>
#include <DirectXMath.h> 
#include <memory>

#include "..\05_Graphic\InputLayout.h"
#include "..\05_Graphic\ConstantBuffer.h"
#include "..\05_Graphic\RasterizerState.h"
#include "..\05_Graphic\SamplerState.h"
#include "..\05_Graphic\RenderDevice.h"
#include "..\05_Graphic\DepthStencil.h"
#include "..\05_Graphic\BlendState.h"

class Mesh;
class Material;
class TimeManager;

struct PlanetConstantBufferData;
struct SunConstantBufferData;
struct SkyboxConstantBufferData;
struct OrbitConstantBufferData;

enum class RenderItemType
{
	Skybox = 1,
	Sun = 2,
	Planet = 3,
	Ring = 4,
	Orbit = 5,
	None = 0,
};

struct RenderItem
{
	const Mesh* mesh;
	Material* material;
	RenderItemType type;
	D3D11_PRIMITIVE_TOPOLOGY topology;
};

class RenderManager
{
public:
	RenderManager(void);
	~RenderManager(void);

	RenderManager(const RenderManager&) = delete;
	RenderManager(RenderManager&&) = delete;
	RenderManager& operator=(const RenderManager&) = delete;
	RenderManager& operator=(RenderManager&&) = delete;

public:
	bool Initialize(HWND hWnd);
	void BeginFrame(void);
	void EndFrame(void);
	void CleanUp(void);
	void Draw(const RenderItem& item, const DirectX::XMMATRIX& worldMatrix);
	bool OnResize(int width, int height);

public:
	inline ID3D11Device* GetDevice(void) const { return _renderDevice ? _renderDevice->GetDevice() : nullptr; }
	inline ID3D11DeviceContext* GetContext(void) const { return _renderDevice ? _renderDevice->GetContext() : nullptr; }
	inline void SetViewport(float width, float height, float topLeftX = 0.f, float topLeftY = 0.f) { if (_renderDevice) _renderDevice->SetViewport(width, height, topLeftX, topLeftY); }
	inline void SetTimeManager(TimeManager* timeManager) { _timeManager = timeManager; }
	inline void SetViewProjection(const DirectX::XMMATRIX& viewMatrix, const DirectX::XMMATRIX& projectionMatrix) { _view = viewMatrix; _projection = projectionMatrix; _viewProjection = viewMatrix * projectionMatrix; }
	inline void SetLightDirection(const DirectX::XMFLOAT3& direction) { _lightDirection = direction; }
	inline void SetLightColor(const DirectX::XMFLOAT3& color) { _lightColor = color; }
	inline void SetLightIntensity(float intensity) { _lightIntensity = intensity; }
	inline void SetLightPosition(const DirectX::XMFLOAT3& position) { _lightPosition = position; }
	inline void SetAmbientColor(const DirectX::XMFLOAT3& color) { _ambientColor = color; }
	inline void SetAmbientIntensity(float intensity) { _ambientIntensity = intensity; }
	inline void SetCameraPosition(const DirectX::XMFLOAT3& position) { _cameraPosition = position; }
	inline void SetSpecularIntensity(float intensity) { _specularIntensity = intensity; }
	inline void SetEmissiveColor(const DirectX::XMFLOAT3& color) { _emissiveColor = color; }
	inline void SetEmissiveIntensity(float intensity) { _emissiveIntensity = intensity; }

private:
	std::unique_ptr<RenderDevice> _renderDevice;
	DepthStencil _depthStencil;
	InputLayout _inputLayout;
	InputLayout _skyboxInputLayout;
	ConstantBuffer<PlanetConstantBufferData> _planetConstantBuffer;
	ConstantBuffer<SunConstantBufferData> _sunConstantBuffer;
	ConstantBuffer<SkyboxConstantBufferData> _skyboxConstantBuffer;
	ConstantBuffer<OrbitConstantBufferData> _orbitConstantBuffer;
	SamplerState _samplerState;
	RasterizerState _defaultRasterizerState;
	RasterizerState _skyboxRasterizerState;
	BlendState _ringBlendState;
	DirectX::XMMATRIX _view;
	DirectX::XMMATRIX _projection;
	DirectX::XMMATRIX _viewProjection;
	DirectX::XMFLOAT3 _lightDirection;
	DirectX::XMFLOAT3 _lightColor;
	DirectX::XMFLOAT3 _lightPosition;
	float _lightIntensity;
	DirectX::XMFLOAT3 _ambientColor;
	float _ambientIntensity;
	DirectX::XMFLOAT3 _cameraPosition;
	float _specularIntensity;
	DirectX::XMFLOAT3 _emissiveColor;
	float _emissiveIntensity;
	TimeManager* _timeManager;
};