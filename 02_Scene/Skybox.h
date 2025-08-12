#pragma once

#include <memory>
#include <d3d11.h>

class RenderManager;
class CubeMesh;
class Material;

class Skybox
{
public:
	Skybox(RenderManager* renderManager);
	~Skybox(void);

public:
	bool Initialize(ID3D11Device* device);
	void SetMaterial(Material* material);
	void SetScale(float scale);
	void Update(void);
	void Render(void);

private:
	std::unique_ptr<CubeMesh> _mesh;
	Material* _material;
	RenderManager* _renderManager;
	float _scale;
};