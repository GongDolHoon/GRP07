#include "Skybox.h"

#include <d3d11.h>

#include "..\\01_Manager\\RenderManager.h"
#include "..\\04_Geometry\\CubeMesh.h"
#include "..\\05_Graphic\\Material.h"

Skybox::Skybox(RenderManager* renderManager)
	: _mesh(std::make_unique<CubeMesh>())
	, _material(nullptr)
	, _renderManager(renderManager)
	, _scale(10000.f)
{
}

Skybox::~Skybox(void)
{
}

bool Skybox::Initialize(ID3D11Device* device)
{
	return _mesh->Initialize(device);
}

void Skybox::SetMaterial(Material* material)
{
	_material = material;
}

void Skybox::SetScale(float scale)
{
	_scale = scale;
}

void Skybox::Update(void)
{
	
}

void Skybox::Render(void)
{
	if (_renderManager != nullptr)
	{
		DirectX::XMMATRIX world = DirectX::XMMatrixScaling(_scale, _scale, _scale);
		RenderItem item{ _mesh.get(), _material, RenderItemType::Skybox, D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST };
		_renderManager->Draw(item, world);
	}
}
