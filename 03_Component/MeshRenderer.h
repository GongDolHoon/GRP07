#pragma once

#include "Component.h"

#include <memory>
#include <d3d11.h>

#include "..\05_Graphic\Material.h"

class Mesh;
class RenderManager;
enum class RenderItemType;

class MeshRenderer : public Component
{
public:
	MeshRenderer(GameObject* owner, RenderManager* renderManager);
	~MeshRenderer(void) = default;

public:
	inline void SetMesh(Mesh* mesh) { _mesh = mesh; }
	inline void SetMaterial(Material* material) { _material = material; }
	inline void SetRenderType(RenderItemType type) { _renderType = type; }
	inline void SetTopology(D3D11_PRIMITIVE_TOPOLOGY topology) { _topology = topology; }
	inline void SetVisible(bool visible) { _visible = visible; }
	inline bool IsVisible(void) const { return _visible; }

public:
	virtual void Initialize(void) override {};
	virtual void Update(void) override {};
	virtual void Render(void) override;

private:
	Mesh* _mesh;
	Material* _material;
	RenderManager* _renderManager;
	RenderItemType _renderType;
	D3D11_PRIMITIVE_TOPOLOGY _topology;
	bool _visible;
};