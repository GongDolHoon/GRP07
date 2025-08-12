#include "SolarSystem.h"

#include <iostream>
#include <string>
#include <vector>
#include <cmath>
#include <unordered_map>
#include <DirectXMath.h>
#include <d3d11.h>
#include <imgui.h>
#include <cfloat>

#include "..\01_Manager\RenderManager.h"
#include "..\01_Manager\WindowManager.h"
#include "..\01_Manager\InputManager.h"
#include "..\01_Manager\ResourceManager.h"
#include "..\01_Manager\TimeManager.h"
#include "..\01_Manager\ImGuiManager.h"
#include "..\02_Scene\Scene.h"
#include "..\02_Scene\GameObject.h"
#include "..\02_Scene\Skybox.h"
#include "..\02_Scene\Planet.h"
#include "..\02_Scene\PlanetData.h"
#include "..\03_Component\Camera.h"
#include "..\03_Component\MeshRenderer.h"
#include "..\03_Component\Rotator.h"
#include "..\03_Component\Orbiter.h"
#include "..\03_Component\Light.h"
#include "..\03_Component\Follower.h"
#include "..\04_Geometry\CubeMesh.h"
#include "..\04_Geometry\SphereMesh.h"
#include "..\05_Graphic\VertexShader.h"
#include "..\05_Graphic\PixelShader.h"

using namespace std;

const float sunScale = 1e-5f;
const float planetScale = 5e-5f;
const float orbitScale = 16e-8f;
constexpr float secondsPerDay = 24.0f * 60.0f * 60.0f;
constexpr float timeScale = 3e+5f;
constexpr float rotationScale = 1e+2f;

SolarSystem::SolarSystem(void)
	: _totalAssets(0)
	, _loadedAssets(0)
	, _loadingProgress(0.f)
	, _dayValue(1.f)
	, _dayScale(0.f)
{
}

bool SolarSystem::Initialize(HINSTANCE hInstance, const wstring& title, int width, int height)
{
	if (Engine::Initialize(hInstance, title, width, height) == false)
	{
		cout << "Engine Initializing failed.\n";
		return false;
	}

	_windowManager->SetResizeCallback([this](int width, int height)
		{
			_renderManager->OnResize(width, height);
			
			float viewportWidth = static_cast<float>(width) - _imguiManager->GetPanelWidth();
			_renderManager->SetViewport(viewportWidth, static_cast<float>(height));

			if (_scene != nullptr)
			{
				Camera* camera = _scene->GetMainCamera();
				if (camera != nullptr)
				{
					float aspect = viewportWidth / static_cast<float>(height);
					DirectX::XMMATRIX projection = DirectX::XMMatrixPerspectiveFovLH(DirectX::XM_PIDIV4, aspect, 0.1f, 1000.0f);
					camera->SetProjection(projection);
				}
			}
		});

	_scene = std::make_unique<Scene>();
	_resourceManager = std::make_unique<ResourceManager>(_renderManager->GetDevice());
	_totalAssets = 33;
	_dayScale = _dayValue * timeScale;

	std::vector<std::wstring> loadErrors;
	auto updateProgress = [this]()
		{
			_loadingProgress = static_cast<float>(_loadedAssets) / static_cast<float>(_totalAssets);

			_renderManager->BeginFrame();
			_imguiManager->BeginFrame();

			int windowWidth = _windowManager->GetWidth();
			int windowHeight = _windowManager->GetHeight();
			ImVec2 windowSize(300.f, 0.f);
			ImGui::SetNextWindowSize(windowSize, ImGuiCond_Always);
			ImGui::SetNextWindowPos(ImVec2(windowWidth * 0.5f, windowHeight * 0.5f), ImGuiCond_Always, ImVec2(0.5f, 0.5f));

			ImGui::Begin("Loading", nullptr, ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove);
			ImGui::ProgressBar(_loadingProgress, ImVec2(-FLT_MIN, 0.f));
			ImGui::End();

			_imguiManager->EndFrame();
			_renderManager->EndFrame();
		};
	auto checkLoad = [this, &loadErrors, &updateProgress](bool result, const std::wstring& path)
	{
		if (result == false)
		{
			loadErrors.push_back(path);
		}
		_loadedAssets++;
		updateProgress();
	};
	auto createOrbit = [&](const std::string& name, float radius, GameObject* center, float inclination, bool dotted)
		{
			checkLoad(_resourceManager->CreateCircleLineMesh(name, radius, 128, dotted), std::wstring(name.begin(), name.end()));

			auto orbit = std::make_unique<GameObject>();
			auto renderer = orbit->AddComponent<MeshRenderer>(_renderManager.get());

			renderer->SetMesh(_resourceManager->GetMesh(name));
			renderer->SetMaterial(_resourceManager->GetMaterial("orbitMat"));
			renderer->SetRenderType(RenderItemType::Orbit);
			renderer->SetTopology(dotted ? D3D11_PRIMITIVE_TOPOLOGY_LINELIST : D3D11_PRIMITIVE_TOPOLOGY_LINESTRIP);

			float rad = inclination * DirectX::XM_PI / 180.0f;
			orbit->GetTransform()->SetRotation({ rad, 0.0f, 0.0f });

			if (center != nullptr)
			{
				orbit->AddComponent<Follower>(center);
			}

			std::string displayName = name;
			size_t pos = displayName.find("Orbit");
			if (pos != std::string::npos)
			{
				displayName = displayName.substr(0, pos);
			}
			_orbitRenderers.emplace_back(displayName, renderer);

			_scene->AddGameObject(std::move(orbit));
		};

#pragma region Load shaders
	auto planetVertexShader = std::make_shared<VertexShader>();
	checkLoad(planetVertexShader->Create(_renderManager->GetDevice(), L"Shaders/PlanetVertexShader.hlsl"), L"Shaders/PlanetVertexShader.hlsl");
	auto planetPixelShader = std::make_shared<PixelShader>();
	checkLoad(planetPixelShader->Create(_renderManager->GetDevice(), L"Shaders/PlanetPixelShader.hlsl"), L"Shaders/PlanetPixelShader.hlsl");
	auto sunVertexShader = std::make_shared<VertexShader>();
	checkLoad(sunVertexShader->Create(_renderManager->GetDevice(), L"Shaders/SunVertexShader.hlsl"), L"Shaders/SunVertexShader.hlsl");
	auto sunPixelShader = std::make_shared<PixelShader>();
	checkLoad(sunPixelShader->Create(_renderManager->GetDevice(), L"Shaders/SunPixelShader.hlsl"), L"Shaders/SunPixelShader.hlsl");
	auto skyboxVertexShader = std::make_shared<VertexShader>();
	checkLoad(skyboxVertexShader->Create(_renderManager->GetDevice(), L"Shaders/SkyboxVertexShader.hlsl"), L"Shaders/SkyboxVertexShader.hlsl");
	auto skyboxPixelShader = std::make_shared<PixelShader>();
	checkLoad(skyboxPixelShader->Create(_renderManager->GetDevice(), L"Shaders/SkyboxPixelShader.hlsl"), L"Shaders/SkyboxPixelShader.hlsl");
	auto orbitVertexShader = std::make_shared<VertexShader>();
	checkLoad(orbitVertexShader->Create(_renderManager->GetDevice(), L"Shaders/OrbitVertexShader.hlsl"), L"Shaders/OrbitVertexShader.hlsl");
	auto orbitPixelShader = std::make_shared<PixelShader>();
	checkLoad(orbitPixelShader->Create(_renderManager->GetDevice(), L"Shaders/OrbitPixelShader.hlsl"), L"Shaders/OrbitPixelShader.hlsl");
#pragma endregion

#pragma region Add a skybox
	auto skybox = std::make_unique<Skybox>(_renderManager.get());
	skybox->Initialize(_renderManager->GetDevice());
	checkLoad(_resourceManager->LoadTexture("skyboxTex", L"Assets/SpaceSkybox.dds"), L"Assets/SpaceSkybox.dds");
	auto skyboxTex = _resourceManager->GetTexture("skyboxTex");
	_resourceManager->CreateMaterial("skyboxMat", skyboxVertexShader, skyboxPixelShader, skyboxTex);
	skybox->SetMaterial(_resourceManager->GetMaterial("skyboxMat"));
	skybox->SetScale(50.0f);
	_resourceManager->CreateMaterial("orbitMat", orbitVertexShader, orbitPixelShader, std::shared_ptr<Texture>());
#pragma endregion

	auto systemConfig = _resourceManager->LoadPlanetConfigs(L"Assets/PlanetConfiguration.json");

#pragma region Add the Sun
	auto sun = std::make_unique<GameObject>();
	auto sunRenderer = sun->AddComponent<MeshRenderer>(_renderManager.get());
	checkLoad(_resourceManager->LoadOBJ("sphere", L"Assets/Sphere.obj"), L"Assets/Sphere.obj");
	checkLoad(_resourceManager->LoadTexture("sun", L"Assets/Sun.jpg"), L"Assets/Sun.jpg");
	sunRenderer->SetMesh(_resourceManager->GetMesh("sphere"));
	auto sunTex = _resourceManager->GetTexture("sun");
	_resourceManager->CreateMaterial("sunMat", sunVertexShader, sunPixelShader, sunTex);
	sunRenderer->SetMaterial(_resourceManager->GetMaterial("sunMat"));
	sunRenderer->SetRenderType(RenderItemType::Sun);
	float sunRadius = systemConfig.sunRadiusKm * sunScale;
	sun->GetTransform()->SetScale({ sunRadius, sunRadius, sunRadius });
	float sunRotationSpeed = DirectX::XM_PI / (25.0f * secondsPerDay);
	sun->AddComponent<Rotator>(_timeManager.get(), DirectX::XMFLOAT3(0.f, sunRotationSpeed, 0.f), &_dayScale);
	auto sunLight = sun->AddComponent<Light>();
	sunLight->SetColor({ 1.0f, 0.95f, 0.8f });
	sunLight->SetIntensity(1.0f);
	sunLight->SetAmbientIntensity(0.08f);
	sunLight->SetSpecularIntensity(64.0f);
	float emissiveScale = 3e-2f;
	sunLight->SetEmissiveIntensity(2.0f * emissiveScale);
	sunLight->SetEmissiveColor({ 1.0f, 0.95f, 0.8f });
	auto sunptr = sun.get();
	_buttonObjects.emplace_back("Sun", sunptr);
	_scene->AddGameObject(std::move(sun));
#pragma endregion

#pragma region Add Planets
	std::unordered_map<std::string, GameObject*> centerObjects;
	centerObjects["sun"] = sunptr;

	for (const auto& info : systemConfig.planets)
	{
		PlanetData config = info;
		config.center = centerObjects[config.centerName];

		auto planet = std::make_unique<Planet>(config, _renderManager.get(), _resourceManager.get(), _timeManager.get(), planetVertexShader, planetPixelShader, &_dayScale, checkLoad);
		auto planetPtr = planet.get();
		_buttonObjects.emplace_back(config.displayName, planetPtr);
		_scene->AddGameObject(std::move(planet));
		createOrbit(config.name + "Orbit", config.orbitRadius, config.center, config.inclination, false);
		centerObjects[config.name] = planetPtr;

		if (config.name == "saturn")
		{
			auto saturnRing = std::make_unique<GameObject>();
			auto saturnRingRenderer = saturnRing->AddComponent<MeshRenderer>(_renderManager.get());
			checkLoad(_resourceManager->LoadOBJ("saturnRingMesh", L"Assets/SaturnRing_uv.obj"), L"Assets/SaturnRing_uv.obj");
			checkLoad(_resourceManager->LoadTexture("saturnRing", L"Assets/SaturnRing.png"), L"Assets/SaturnRing.png");
			saturnRingRenderer->SetMesh(_resourceManager->GetMesh("saturnRingMesh"));
			_resourceManager->CreateMaterial("saturnRingMat", planetVertexShader, planetPixelShader, _resourceManager->GetTexture("saturnRing"));
			saturnRingRenderer->SetMaterial(_resourceManager->GetMaterial("saturnRingMat"));
			saturnRingRenderer->SetRenderType(RenderItemType::Ring);
			float saturnRingScale = config.scale * 1.5f;
			saturnRing->GetTransform()->SetScale({ saturnRingScale, saturnRingScale, saturnRingScale });
			saturnRing->AddComponent<Orbiter>(_timeManager.get(), sunptr, config.orbitRadius, config.eccentricity, config.orbitSpeed, &_dayScale, config.orbitAxis, config.orbitStartAngle);
			saturnRing->AddComponent<Rotator>(_timeManager.get(), DirectX::XMFLOAT3(0.f, 1.f, 0.f), &_dayScale);
			_scene->AddGameObject(std::move(saturnRing));
		}
	}
#pragma endregion

#pragma region Define the main camera
	auto cameraObject = std::make_unique<GameObject>();
	auto camera = cameraObject->AddComponent<Camera>(_renderManager.get(), _inputManager.get(), _timeManager.get());
	float aspect = static_cast<float>(_windowManager->GetWidth()) / static_cast<float>(_windowManager->GetHeight());
	DirectX::XMMATRIX proj = DirectX::XMMatrixPerspectiveFovLH(DirectX::XM_PIDIV4, aspect, 0.1f, 1000.0f);
	camera->SetProjection(proj);
	cameraObject->GetTransform()->SetPosition({0.f, 50.f, 0.f});
	cameraObject->GetTransform()->SetRotation({DirectX::XM_PIDIV2, 0.f, 0.f});
	_scene->SetMainCamera(camera);
	_scene->AddGameObject(std::move(cameraObject));
#pragma endregion
	
	if (!loadErrors.empty())
	{
		std::wcerr << L"Failed to load the following assets:\n";
		std::wstring message = L"Failed to load the following assets:\n";
		for (const auto& path : loadErrors)
		{
			std::wcerr << L"  " << path << L"\n";
			message += L"  " + path + L"\n";
		}
		std::wcerr << L"Please verify the working directory and asset paths." << std::endl;
		message += L"Please verify the working directory and asset paths.";
		MessageBoxW(nullptr, message.c_str(), L"Asset Load Error", MB_OK);
		return false;
	}

	_scene->SetSkybox(std::move(skybox));
	_scene->Initialize();

	return true;
}

void SolarSystem::Update(void)
{
	_dayScale = _dayValue * timeScale;

	if (_scene != nullptr)
	{
		_scene->Update();
	}
}

void SolarSystem::Render(void)
{
	_renderManager->BeginFrame();
	if (_scene != nullptr)
	{
		Light* light = _scene->GetMainLight();
		if (light != nullptr)
		{
			_renderManager->SetLightDirection(light->GetDirection());
 			_renderManager->SetLightColor(light->GetColor());
			_renderManager->SetLightIntensity(light->GetIntensity());

			DirectX::XMFLOAT3 lightPos = light->GetOwner()->GetTransform()->GetPosition();
			_renderManager->SetLightPosition(lightPos);
			_renderManager->SetAmbientIntensity(light->GetAmbientIntensity());
			_renderManager->SetSpecularIntensity(light->GetSpecularIntensity());
			_renderManager->SetEmissiveIntensity(light->GetEmissiveIntensity());
			_renderManager->SetEmissiveColor(light->GetEmissiveColor());
		}
		
		int windowWidth = _windowManager->GetWidth();
		int windowHeight = _windowManager->GetHeight();
		float viewportWidth = static_cast<float>(windowWidth) - _imguiManager->GetPanelWidth();
		_renderManager->SetViewport(viewportWidth, static_cast<float>(windowHeight));

		Camera* camera = _scene->GetMainCamera();
		if (camera != nullptr)
		{
			float aspect = viewportWidth / static_cast<float>(windowHeight);
			DirectX::XMMATRIX projection = DirectX::XMMatrixPerspectiveFovLH(DirectX::XM_PIDIV4, aspect, 0.1f, 1000.0f);
			camera->SetProjection(projection);
		}

		_scene->Render();
		_renderManager->SetViewport(static_cast<float>(windowWidth), static_cast<float>(windowHeight));
	}

	_imguiManager->Render(_timeManager->GetFPS(), _scene->GetMainCamera(), _buttonObjects, _orbitRenderers, _dayValue);
	_imguiManager->EndFrame();

	_renderManager->EndFrame();
}
