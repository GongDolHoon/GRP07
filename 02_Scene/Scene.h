#pragma once

#include <memory>
#include <vector>

class GameObject;
class Skybox;
class Camera;
class Light;

class Scene
{
public:
	Scene(void) = default;
	~Scene(void) = default;

public:
	void Initialize(void);
	void Update(void);
	void Render(void);

public:
	void AddGameObject(std::unique_ptr<GameObject> object);
	void RemoveGameObject(GameObject* object);

public:
	inline void SetSkybox(std::unique_ptr<Skybox> skybox) { _skybox = std::move(skybox); }
	inline Skybox* GetSkybox() const { return _skybox.get(); }
	inline void SetMainCamera(Camera* camera) { _mainCamera = camera; }
	inline Camera* GetMainCamera() const { return _mainCamera; }
	Light* GetMainLight() const;
	inline const std::vector<Light*>& GetLights() const { return _lights; }

private:
	std::vector<std::unique_ptr<GameObject>> _objects;
	std::unique_ptr<Skybox> _skybox;
	Camera* _mainCamera;
	std::vector<Light*> _lights;
};