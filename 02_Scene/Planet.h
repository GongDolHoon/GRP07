#pragma once

#include "GameObject.h"

#include <functional>
#include <memory>

#include "PlanetData.h"

class RenderManager;
class ResourceManager;
class TimeManager;
class VertexShader;
class PixelShader;

class Planet : public GameObject
{
public:
	Planet(const PlanetData& data, RenderManager* renderManager, ResourceManager* resourceManager, TimeManager* timeManager, std::shared_ptr<VertexShader> vertexShader, std::shared_ptr<PixelShader> pixelShader, float* dayScale, const std::function<void(bool, const std::wstring&)>& checkLoad);
	~Planet(void) = default;
};