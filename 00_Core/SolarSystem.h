#pragma once

#include "Engine.h"

#include <vector>
#include <string>
#include <utility>

class Scene;
class ResourceManager;
class GameObject;
class MeshRenderer;

class SolarSystem: public Engine
{
public:
	SolarSystem(void);
	~SolarSystem(void) override = default;

	SolarSystem(const SolarSystem&) = delete;
	SolarSystem(SolarSystem&&) = delete;
	SolarSystem& operator=(const SolarSystem&) = delete;
	SolarSystem& operator=(SolarSystem&&) = delete;

protected:
	virtual bool Initialize(HINSTANCE hInstance, const std::wstring& title, int width, int height) override;
	virtual void Update(void) override;
	virtual void Render(void) override;

private:
	std::unique_ptr<Scene> _scene;
	std::unique_ptr<ResourceManager> _resourceManager;
	std::vector<std::pair<std::string, GameObject*>> _buttonObjects;
	std::vector<std::pair<std::string, MeshRenderer*>> _orbitRenderers;
	size_t _totalAssets;
	size_t _loadedAssets;
	float _loadingProgress;
	float _dayValue;
	float _dayScale;
};