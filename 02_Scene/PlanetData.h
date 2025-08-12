#pragma once

#include <DirectXMath.h>
#include <string>

class GameObject;
enum class RenderItemType;

struct PlanetData
{
    std::string name;
    std::wstring texturePath;
    std::string displayName;
    std::string optionalTextureName;
    std::wstring optionalTexturePath;
    float scale;
    float orbitRadius;
    float eccentricity;
    float orbitSpeed;
    float rotationSpeed;
    DirectX::XMFLOAT3 orbitAxis;
    float orbitStartAngle;
    GameObject* center;
    std::string centerName;
    DirectX::XMFLOAT3 initialRotation;
    RenderItemType renderType;
    float inclination;
};