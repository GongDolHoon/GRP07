#pragma once

#include "Component.h"

#include <DirectXMath.h>

class Transform : public Component
{
public:
	Transform(GameObject* owner)
		: _position(0.f, 0.f, 0.f)
		, _rotation(0.f, 0.f, 0.f)
		, _scale(1.f, 1.f, 1.f)
	{
		_owner = owner;
	}

public:
	virtual void Initialize(void) override {}
	virtual void Update(void) override {}
	virtual void Render(void) override {}

public:
	inline DirectX::XMMATRIX GetWorldMatrix(void) const
	{
		DirectX::XMMATRIX pos = DirectX::XMMatrixTranslationFromVector(DirectX::XMLoadFloat3(&_position));
		DirectX::XMMATRIX rot = DirectX::XMMatrixRotationRollPitchYawFromVector(DirectX::XMLoadFloat3(&_rotation));
		DirectX::XMMATRIX scale = DirectX::XMMatrixScalingFromVector(DirectX::XMLoadFloat3(&_scale));
		
		return scale * rot * pos;
	}

public:
	inline DirectX::XMFLOAT3 GetPosition(void) const { return _position; }
	inline void SetPosition(const DirectX::XMFLOAT3& position) { _position = position; }
	inline DirectX::XMFLOAT3 GetRotation(void) const { return _rotation; }
	inline void SetRotation(const DirectX::XMFLOAT3& rotation) { _rotation = rotation; }
	inline DirectX::XMFLOAT3 GetScale(void) const { return _scale; }
	inline void SetScale(const DirectX::XMFLOAT3& scale) { _scale = scale; }

private:
	DirectX::XMFLOAT3 _position;
	DirectX::XMFLOAT3 _rotation;
	DirectX::XMFLOAT3 _scale;
};