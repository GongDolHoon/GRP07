#include "ResourceManager.h"

#include <fstream>
#include <sstream>
#include <iostream>
#include <filesystem>
#include <DirectXMath.h>
#include <nlohmann/json.hpp>

#include "..\01_Manager\RenderManager.h"
#include "..\04_Geometry\Mesh.h"
#include "..\04_Geometry\CircleLineMesh.h"
#include "..\05_Graphic\Texture.h"
#include "..\05_Graphic\Material.h"

ResourceManager::ResourceManager(ID3D11Device* device)
	: _device(device)
{
	if (_device != nullptr)
	{
		_device->GetImmediateContext(_context.GetAddressOf());
	}
}

ResourceManager::~ResourceManager(void)
{
	if (_context)
	{
		_context.Reset();
	}
}

bool ResourceManager::LoadOBJ(const std::string& name, const std::wstring& filePath)
{
	std::ifstream file(filePath);
	if (file.is_open() == false)
	{
		return false;
	}

	std::vector<DirectX::XMFLOAT3> positions;
	std::vector<DirectX::XMFLOAT3> normals;
	std::vector<DirectX::XMFLOAT2> texcoords;
	std::vector<Vertex> vertices;
	std::vector<uint32_t> indices;
	std::string line;

	while (std::getline(file, line))
	{
		std::istringstream iss(line);
		std::string prefix;
		iss >> prefix;

		if (prefix == "v")
		{
			DirectX::XMFLOAT3 pos{};
			iss >> pos.x >> pos.y >> pos.z;
			positions.push_back(pos);
		}
		else if (prefix == "vt")
		{
			DirectX::XMFLOAT2 uv{};
			iss >> uv.x >> uv.y;
			texcoords.push_back(uv);
		}
		else if (prefix == "vn")
		{
			DirectX::XMFLOAT3 normal{};
			iss >> normal.x >> normal.y >> normal.z;
			normals.push_back(normal);
		}
		else if (prefix == "f")
		{
			for (int i = 0; i < 3; ++i)
			{
				std::string vectorString;
				if (!(iss >> vectorString))
				{
					break;
				}

				int vIndex = 0;
				int tIndex = 0;
				int nIndex = 0;

				int matchCount = sscanf_s(vectorString.c_str(), "%d/%d/%d", &vIndex, &tIndex, &nIndex);
				if (matchCount != 3)
				{
					std::cerr << "ResourceManager::LoadOBJ failed to parse face data: " << vectorString << std::endl;
					return false;
				}

				Vertex v{};
				if (vIndex > 0)
				{
					v.position = positions[vIndex - 1];
				}
				if (nIndex > 0 && nIndex <= (int)normals.size())
				{
					v.normal = normals[nIndex - 1];
				}
				if (tIndex > 0 && tIndex <= (int)texcoords.size())
				{
					v.tex = texcoords[tIndex - 1];
				}

				vertices.push_back(v);
				indices.push_back(static_cast<uint32_t>(vertices.size() - 1));
			}
		}
	}

	auto mesh = std::make_unique<Mesh>();
	if (!mesh->Initialize(_device, vertices, indices))
	{
		return false;
	}

	_meshes[name] = std::move(mesh);

	return true;
}

Mesh* ResourceManager::GetMesh(const std::string& name)
{
	auto it = _meshes.find(name);
	if (it == _meshes.end())
	{
		return nullptr;
	}

	return it->second.get();
}

bool ResourceManager::LoadTexture(const std::string& name, const std::wstring& filePath)
{
	auto texture = std::make_shared<Texture>(_device, _context.Get());
	if (texture->Create(filePath) == false)
	{
		return false;
	}

	_textures.emplace(name, texture);
	return true;
}

std::shared_ptr<Texture> ResourceManager::GetTexture(const std::string& name)
{
	auto it = _textures.find(name);
	if (it == _textures.end())
	{
		return nullptr;
	}
	return it->second;
}

bool ResourceManager::CreateCircleLineMesh(const std::string& name, float radius, uint32_t segments, bool dotted)
{
	auto mesh = std::make_unique<CircleLineMesh>();
	if (mesh->Initialize(_device, radius, segments, dotted) == false)
	{
		return false;
	}
	_meshes[name] = std::move(mesh);

	return true;
}

bool ResourceManager::CreateMaterial(const std::string& name, std::shared_ptr<VertexShader> vs, std::shared_ptr<PixelShader> ps, std::shared_ptr<Texture> tex)
{
	auto material = std::make_unique<Material>();
	material->SetVertexShader(vs);
	material->SetPixelShader(ps);
	material->SetTexture1(tex);
	_materials.emplace(name, std::move(material));

	return true;
}

bool ResourceManager::CreateMaterial(const std::string& name, std::shared_ptr<VertexShader> vs, std::shared_ptr<PixelShader> ps, std::shared_ptr<Texture> tex1, std::shared_ptr<Texture> tex2)
{
	auto material = std::make_unique<Material>();
	material->SetVertexShader(vs);
	material->SetPixelShader(ps);
	material->SetTexture1(tex1);
	material->SetTexture2(tex2);
	_materials.emplace(name, std::move(material));

	return true;
}

Material* ResourceManager::GetMaterial(const std::string& name)
{
	auto it = _materials.find(name);
	if (it == _materials.end())
	{
		return nullptr;
	}

	return it->second.get();
}

SystemConfig ResourceManager::LoadPlanetConfigs(const std::wstring& path)
{
	SystemConfig result{};
	std::ifstream file(std::filesystem::path(path), std::ios::binary);
	if (!file.is_open())
	{
		return result;
	}

	nlohmann::json j;
	file >> j;

	result.sunRadiusKm = j["sun"].value("radiusKm", 0.0f);

	auto axisFromInclination = [](float degree)
		{
			float rad = degree * DirectX::XM_PI / 180.0f;
			return DirectX::XMFLOAT3{ 0.0f, cosf(rad), sinf(rad) };
		};

	for (const auto& p : j["planets"])
	{
		PlanetData info{};
		info.name = p.value("name", "");
		info.displayName = p.value("displayName", "");
		std::string tex = p.value("texture", "");
		info.texturePath = std::wstring(tex.begin(), tex.end());
		std::string optName = p.value("optionalTextureName", "");
		std::string optPath = p.value("optionalTexturePath", "");
		info.optionalTextureName = optName;
		info.optionalTexturePath = std::wstring(optPath.begin(), optPath.end());

		float radiusKm = p.value("radiusKm", 0.0f);
		float semiMajor = p.value("semiMajorAxisKm", 0.0f);
		float eccentricity = p.value("eccentricity", 0.0f);
		float orbitalPeriod = p.value("orbitalPeriodDays", 1.0f);
		float rotationPeriod = p.value("rotationPeriodDays", 1.0f) * 1e+2f;
		bool retrograde = p.value("retrograde", false);
		float inclination = p.value("inclination", 0.0f);
		float startDeg = p.value("orbitStartDegree", 0.0f);

		info.scale = radiusKm * 5e-5f;
		info.orbitRadius = semiMajor * 16e-8f;
		info.eccentricity = eccentricity;
		info.orbitSpeed = 2.0f * DirectX::XM_PI / (orbitalPeriod * 24.0f * 60.0f * 60.0f);
		float rotSpeed = 2.0f * DirectX::XM_PI / (rotationPeriod * 24.0f * 60.0f * 60.0f);
		if (retrograde) rotSpeed = -rotSpeed;
		info.rotationSpeed = rotSpeed;
		info.orbitAxis = axisFromInclination(inclination);
		info.orbitStartAngle = startDeg * DirectX::XM_PI / 180.0f;
		info.center = nullptr;
		info.renderType = RenderItemType::Planet;
		info.inclination = inclination;
		if (p.contains("initialRotation"))
		{
			auto rot = p["initialRotation"];
			info.initialRotation = {
					rot.size() > 0 ? rot[0].get<float>() : 0.f,
					rot.size() > 1 ? rot[1].get<float>() : 0.f,
					rot.size() > 2 ? rot[2].get<float>() : 0.f
			};
		}

		info.centerName = p.value("center", "");
		result.planets.push_back(info);
	}

	return result;
}
