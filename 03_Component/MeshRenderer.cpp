#include "MeshRenderer.h"

#include "..\01_Manager\RenderManager.h"
#include "..\02_Scene\GameObject.h"
#include "..\04_Geometry\Mesh.h"

MeshRenderer::MeshRenderer(GameObject* owner, RenderManager* renderManager)
	: _renderManager(renderManager)
	, _mesh(nullptr)
	, _material(nullptr)
	, _renderType(RenderItemType::None)
	, _topology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST)
	, _visible(true)
{
	_owner = owner;
}

void MeshRenderer::Render(void)
{
	if (_visible == false)
	{
		return;
	}

	if (_renderManager != nullptr && _mesh != nullptr)
	{
		DirectX::XMMATRIX world = _owner->GetTransform()->GetWorldMatrix();
		RenderItem item {_mesh, _material, _renderType, _topology};
		_renderManager->Draw(item, world);
	}
}
