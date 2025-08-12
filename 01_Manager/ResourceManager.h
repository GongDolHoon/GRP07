#pragma once

#include <d3d11.h>
#include <wrl/client.h>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

#include "..\02_Scene\PlanetData.h"

class Mesh;
class Texture;
class VertexShader;
class PixelShader;
class Material;

struct SystemConfig
{
    float sunRadiusKm;
    std::vector<PlanetData> planets;
};

class ResourceManager
{
public:
	ResourceManager(ID3D11Device* device);
	~ResourceManager(void);

public:
    bool LoadOBJ(const std::string& name, const std::wstring& filePath);
    Mesh* GetMesh(const std::string& name);
    bool LoadTexture(const std::string& name, const std::wstring& filePath);
    std::shared_ptr<Texture> GetTexture(const std::string& name);
    bool CreateCircleLineMesh(const std::string& name, float radius, uint32_t segments, bool dotted);
    bool CreateMaterial(const std::string& name, std::shared_ptr<VertexShader> vs, std::shared_ptr<PixelShader> ps, std::shared_ptr<Texture> tex);
    bool CreateMaterial(const std::string& name, std::shared_ptr<VertexShader> vs, std::shared_ptr<PixelShader> ps, std::shared_ptr<Texture> tex1, std::shared_ptr<Texture> tex2);
    Material* GetMaterial(const std::string& name);
    SystemConfig LoadPlanetConfigs(const std::wstring& path);

private:
	ID3D11Device* _device;
	Microsoft::WRL::ComPtr<ID3D11DeviceContext> _context;
	std::unordered_map<std::string, std::unique_ptr<Mesh>> _meshes;
	std::unordered_map<std::string, std::shared_ptr<Texture>> _textures;
	std::unordered_map<std::string, std::unique_ptr<Material>> _materials;
};