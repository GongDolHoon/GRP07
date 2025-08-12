#include "Scene.h"

#include <algorithm>

#include "GameObject.h"
#include "Skybox.h"
#include "..\03_Component\Camera.h"
#include "..\03_Component\Light.h"

void Scene::Initialize(void)
{
	for (const auto& object : _objects)
	{
		object->Initialize();
	}
}

void Scene::Update(void)
{
	GameObject* mainCameraOwner = nullptr;
	if (_mainCamera != nullptr)
	{
		mainCameraOwner = _mainCamera->GetOwner();
		if (mainCameraOwner != nullptr)
		{
			mainCameraOwner->Update();
		}
	}

	if (_skybox != nullptr)
	{
		_skybox->Update();
	}

	for (const auto& object : _objects)
	{
		if (object.get() != mainCameraOwner)
		{
			object->Update();
		}
	}
}

void Scene::Render(void)
{
	if (_skybox != nullptr)
	{
		_skybox->Render();
	}

	for (const auto& object : _objects)
	{
		object->Render();
	}
}

void Scene::AddGameObject(std::unique_ptr<GameObject> object)
{
	if (Light* light = object->GetComponent<Light>())
	{
		_lights.push_back(light);
	}

	_objects.emplace_back(std::move(object));
}

void Scene::RemoveGameObject(GameObject* object)
{
	auto iterator = std::remove_if(_objects.begin(), _objects.end(), [object](const std::unique_ptr<GameObject>& ptr)
		{
			return ptr.get() == object;
		});

	_objects.erase(iterator, _objects.end());

	if (object != nullptr)
	{
		Light* light = object->GetComponent<Light>();
		if (light != nullptr)
		{
			auto lightIter = std::remove(_lights.begin(), _lights.end(), light);
			_lights.erase(lightIter, _lights.end());
		}
	}
}

Light* Scene::GetMainLight() const
{
	if (_lights.empty())
	{
		return nullptr;
	}
	
	return _lights.front();
}
