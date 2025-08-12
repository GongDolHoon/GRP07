#include "Planet.h"

#include "..\01_Manager\RenderManager.h"
#include "..\01_Manager\ResourceManager.h"
#include "..\01_Manager\TimeManager.h"
#include "..\03_Component\MeshRenderer.h"
#include "..\03_Component\Orbiter.h"
#include "..\03_Component\Rotator.h"
#include "..\05_Graphic\VertexShader.h"
#include "..\05_Graphic\PixelShader.h"
#include "..\05_Graphic\Texture.h"

Planet::Planet(const PlanetData& data, RenderManager* renderManager, ResourceManager* resourceManager, TimeManager* timeManager, std::shared_ptr<VertexShader> vertexShader, std::shared_ptr<PixelShader> pixelShader, float* dayScale, const std::function<void(bool, const std::wstring&)>& checkLoad)
{
	auto renderer = AddComponent<MeshRenderer>(renderManager);

	checkLoad(resourceManager->LoadTexture(data.name, data.texturePath), data.texturePath);
	std::shared_ptr<Texture> tex1 = resourceManager->GetTexture(data.name);
	std::shared_ptr<Texture> tex2;
	if (!data.optionalTextureName.empty() && !data.optionalTexturePath.empty())
	{
		checkLoad(resourceManager->LoadTexture(data.optionalTextureName, data.optionalTexturePath), data.optionalTexturePath);
		tex2 = resourceManager->GetTexture(data.optionalTextureName);
	}
	renderer->SetMesh(resourceManager->GetMesh("sphere"));
	std::string materialName = data.name + "Mat";
	if (tex2)
	{
		resourceManager->CreateMaterial(materialName, vertexShader, pixelShader, tex1, tex2);
	}
	else
	{
		resourceManager->CreateMaterial(materialName, vertexShader, pixelShader, tex1);
	}
	renderer->SetMaterial(resourceManager->GetMaterial(materialName));
	renderer->SetRenderType(data.renderType);
	GetTransform()->SetScale({ data.scale, data.scale, data.scale });
	GetTransform()->SetRotation(data.initialRotation);
	AddComponent<Orbiter>(timeManager, data.center, data.orbitRadius, data.eccentricity, data.orbitSpeed, dayScale, data.orbitAxis, data.orbitStartAngle);
	AddComponent<Rotator>(timeManager, DirectX::XMFLOAT3(0.f, data.rotationSpeed, 0.f), dayScale);
}
