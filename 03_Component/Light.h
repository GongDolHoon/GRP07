#pragma once

#include "Component.h"
#include <DirectXMath.h>

class Light : public Component
{
public:
	Light(GameObject* owner);
	~Light(void) override = default;

public:
	virtual void Initialize(void) override {}
	virtual void Update(void) override {}
	virtual void Render(void) override {}

public:
    inline void SetDirection(const DirectX::XMFLOAT3& dir) { _direction = dir; }
    inline DirectX::XMFLOAT3 GetDirection(void) const { return _direction; }
    inline void SetColor(const DirectX::XMFLOAT3& color) { _color = color; }
    inline DirectX::XMFLOAT3 GetColor(void) const { return _color; }
    inline void SetAmbientColor(const DirectX::XMFLOAT3& color) { _ambientColor = color; }
    inline DirectX::XMFLOAT3 GetAmbientColor(void) const { return _ambientColor; }
    inline void SetDiffuseColor(const DirectX::XMFLOAT3& color) { _diffuseColor = color; }
    inline DirectX::XMFLOAT3 GetDiffuseColor(void) const { return _diffuseColor; }
    inline void SetSpecularColor(const DirectX::XMFLOAT3& color) { _specularColor = color; }
    inline DirectX::XMFLOAT3 GetSpecularColor(void) const { return _specularColor; }
    inline void SetEmissiveColor(const DirectX::XMFLOAT3& color) { _emissiveColor = color; }
    inline DirectX::XMFLOAT3 GetEmissiveColor(void) const { return _emissiveColor; }

    inline void SetIntensity(float intensity) { _intensity = intensity; }
    inline float GetIntensity(void) const { return _intensity; }
    inline void SetAmbientIntensity(float intensity) { _ambientIntensity = intensity; }
    inline float GetAmbientIntensity(void) const { return _ambientIntensity; }
    inline void SetDiffuseIntensity(float intensity) { _diffuseIntensity = intensity; }
    inline float GetDiffuseIntensity(void) const { return _diffuseIntensity; }
    inline void SetSpecularIntensity(float intensity) { _specularIntensity = intensity; }
    inline float GetSpecularIntensity(void) const { return _specularIntensity; }
    inline void SetEmissiveIntensity(float intensity) { _emissiveIntensity = intensity; }
    inline float GetEmissiveIntensity(void) const { return _emissiveIntensity; }

private:
	DirectX::XMFLOAT3 _direction;
	DirectX::XMFLOAT3 _color;
	DirectX::XMFLOAT3 _ambientColor;
	DirectX::XMFLOAT3 _diffuseColor;
	DirectX::XMFLOAT3 _specularColor;
	DirectX::XMFLOAT3 _emissiveColor;
	float _intensity;
	float _ambientIntensity;
	float _diffuseIntensity;
	float _specularIntensity;
	float _emissiveIntensity;
};